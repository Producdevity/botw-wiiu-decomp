// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLumberjackTree.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

void initFixedSafeString64(void* base, s32 offset) {
    void* str = detail::addOffset(base, offset);
    detail::writeField<u32>(str, 0x0, detail::guestAddrOf(detail::addOffset(str, 0x0c)));
    detail::writeGuestPtr(str, 0x4, 0x10263950u);
    detail::writeField<u32>(str, 0x8, 0x40u);
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeField<u8>(detail::addOffset(str, 0x0c), 0x0, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(str, 0x4, 0x1012069cu);
}

s32 calcSafeStringLen(const u8* s, u8 nul) {
    s32 len = 0;
    while (*s != nul) {
        ++len;
        ++s;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

s32 findSubString(void* haystack_str, u32 needle_addr, u8 nul) {
    detail::vcallAt<void>(haystack_str, 0x04, 0x1c);
    const s32 h_len = calcSafeStringLen(detail::readPtr<const u8>(haystack_str, 0x0), nul);
    void* needle_str = detail::globalPtr(needle_addr);
    detail::vcallAt<void>(needle_str, 0x04, 0x1c);
    const s32 n_len = calcSafeStringLen(detail::readPtr<const u8>(needle_str, 0x0), nul);
    const s32 max_idx = h_len - n_len;
    if (max_idx < 0)
        return -1;
    const u32 h_base = detail::readField<u32>(haystack_str, 0x0);
    for (s32 i = 0; i <= max_idx; ++i) {
        botw::GuestLocal<detail::LocalStorage<0x08>> sub;
        detail::writeField<u32>(sub.ptr(), 0x0, h_base + static_cast<u32>(i));
        detail::writeGuestPtr(sub.ptr(), 0x4, 0x10263910u);
        botw::abi::call<void>(detail::readGlobal<u32>(0x10263910u + 0x1cu), sub.ptr());
        detail::vcallAt<void>(sub.ptr(), 0x04, 0x1c);
        detail::vcallAt<void>(needle_str, 0x04, 0x1c);
        const u32 s1_addr = detail::readField<u32>(sub.ptr(), 0x0);
        const u32 s2_addr = detail::readField<u32>(needle_str, 0x0);
        if (s1_addr == s2_addr || n_len <= 0)
            return i;
        const u8* s1 = detail::globalPtr<const u8>(s1_addr);
        const u8* s2 = detail::globalPtr<const u8>(s2_addr);
        s32 rem = n_len;
        bool matched = true;
        while (true) {
            const u8 c1 = *s1;
            const u8 c2 = *s2;
            if (c1 != c2) {
                matched = false;
                break;
            }
            if (c1 == nul)
                break;
            --rem;
            if (rem == 0)
                break;
            ++s1;
            ++s2;
        }
        if (matched)
            return i;
    }
    return -1;
}

void copySafeString(void* dst_buf_str, void* src_str, u8 nul) {
    const u32 dst_addr = detail::readField<u32>(dst_buf_str, 0x0);
    detail::vcallAt<void>(src_str, 0x04, 0x1c);
    const u32 src_addr = detail::readField<u32>(src_str, 0x0);
    if (dst_addr == src_addr)
        return;
    detail::vcallAt<void>(src_str, 0x04, 0x1c);
    s32 len = calcSafeStringLen(detail::readPtr<const u8>(src_str, 0x0), nul);
    const s32 cap = detail::readField<s32>(dst_buf_str, 0x8);
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(kOSBlockMoveAddr, detail::globalPtr(dst_addr),
                          detail::globalPtr(src_addr), static_cast<u32>(len), 0u);
    detail::writeField<u8>(detail::globalPtr(dst_addr), len, nul);
}

void appendSafeString(void* dst_buf_str, void* src_str, u8 nul) {
    const u32 dst_addr = detail::readField<u32>(dst_buf_str, 0x0);
    detail::vcallAt<void>(dst_buf_str, 0x04, 0x1c);
    const s32 cur_len = calcSafeStringLen(detail::readPtr<const u8>(dst_buf_str, 0x0), nul);
    const s32 clamped_cur = (cur_len < 0) ? 0 : cur_len;
    detail::vcallAt<void>(src_str, 0x04, 0x1c);
    s32 src_len = calcSafeStringLen(detail::readPtr<const u8>(src_str, 0x0), nul);
    const s32 avail = detail::readField<s32>(dst_buf_str, 0x8) - clamped_cur;
    if (src_len >= avail)
        src_len = avail - 1;
    if (src_len > 0) {
        detail::vcallAt<void>(src_str, 0x04, 0x1c);
        botw::abi::call<void>(kOSBlockMoveAddr,
                              detail::globalPtr(dst_addr + static_cast<u32>(clamped_cur)),
                              detail::readPtr(src_str, 0x0), static_cast<u32>(src_len), 0u);
        if (clamped_cur + src_len > cur_len)
            detail::writeField<u8>(detail::globalPtr(dst_addr), clamped_cur + src_len, nul);
    }
}

void* getLumberjackGParam(void* actor) {
    void* p39c = detail::readPtr(actor, 0x39c);
    void* p78 = detail::readPtr(p39c, 0x78);
    void* arr = detail::readPtr(p78, 0x244);
    if (detail::readField<u32>(p78, 0x240) > 0x25u)
        arr = detail::addOffset(arr, 0x25 * 4);
    return detail::readPtr(arr, 0x0);
}

} // namespace

LumberjackTree* LumberjackTree::construct(LumberjackTree* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<LumberjackTree*>(detail::allocObject(0x204u));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10120a28u);
    detail::writeField<u32>(self, 0x20, 0u);

    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    detail::writeField<u32>(self, 0x2c, 0u);
    detail::writeField<u32>(self, 0x30, 0u);
    detail::writeGuestPtr(self, 0x34, 0x101209f0u);
    detail::writeField<u32>(self, 0x38, detail::guestAddrOf(self));

    const u32 f_884 = detail::readGlobal<u32>(0x10120884u);
    const u32 f_888 = detail::readGlobal<u32>(0x10120888u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x44, detail::guestAddrOf(detail::addOffset(self, 0x3c)));
    detail::writeField<u32>(self, 0x48, 0u);
    detail::writeGuestPtr(self, 0x4c, 0x10120a18u);
    detail::writeField<u32>(self, 0x50, f_888);
    detail::writeField<u32>(self, 0x54, f_888);
    detail::writeField<u32>(self, 0x58, f_884);

    void* link_slot = detail::addOffset(self, 0x5c);
    botw::abi::call<void>(0x0378dca0u, link_slot);
    detail::writeField<u32>(link_slot, 0x0c, 0xffffffffu);
    detail::writeField<u32>(link_slot, 0x10, 0xffffffffu);
    detail::writeField<u32>(link_slot, 0x14, 0u);
    detail::writeField<u32>(link_slot, 0x18, 0u);
    detail::writeField<u8>(link_slot, 0x1c, 0u);
    detail::writeGuestPtr(link_slot, 0x20, 0x1012084cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(link_slot, 0x24));
    detail::writeField<u32>(link_slot, 0x30, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x90, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x94, 0x0800001au);
    detail::writeField<u8>(self, 0x98, 0u);
    detail::writeGuestPtr(self, 0x9c, 0x1012086cu);

    botw::abi::call<void>(0x02b37314u, detail::addOffset(self, 0xa0));
    botw::abi::call<void>(0x02b38fa4u, detail::addOffset(self, 0xd4),
                          detail::globalPtr(detail::readField<u32>(self, 0x0)));

    initFixedSafeString64(self, 0xf4);
    initFixedSafeString64(self, 0x140);

    detail::writeField<u8>(self, 0x18c, 0xffu);
    detail::writeField<u32>(self, 0x190, detail::readGlobal<u32>(0x1012088cu));
    for (s32 off = 0x194; off <= 0x198; ++off) {
        detail::writeField<u8>(self, off, 0u);
    }
    for (s32 off = 0x19c; off < 0x1c0; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    detail::writeGuestPtr(self, 0x1c0, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c4, 0x10263910u);
    detail::writeField<u32>(self, 0x1c8, 0u);
    detail::writeField<u32>(self, 0x1cc, 0u);
    detail::writeField<u32>(self, 0x1d0, 0u);

    detail::writeField<u32>(self, 0x1ec, 0u);
    detail::writeField<u8>(self, 0x1f0, 0u);
    detail::writeField<u8>(self, 0x1f1, 0u);
    detail::writeField<u32>(self, 0x1f4, 0u);
    detail::writeField<u32>(self, 0x1f8, 0u);
    detail::writeField<u32>(self, 0x1fc, f_884);
    detail::writeField<u8>(self, 0x200, 0u);
    detail::writeField<u8>(self, 0x201, 0u);
    detail::writeField<u8>(self, 0x202, 0u);
    return self;
}

bool LumberjackTree::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca84u, 0x1048ca80u, 0x1012074cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012073cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012065cu>>(type);
}

bool LumberjackTree::init_(sead::Heap* heap) {
    detail::writeField<u32>(this, 0x20, 0u);
    detail::writeField<u32>(this, 0x50,
                            detail::readField<u32>(detail::ptrOf(mCutOffsetLower_s), 0x0));
    detail::writeField<u32>(this, 0x54,
                            detail::readField<u32>(detail::ptrOf(mCutOffsetUpper_s), 0x0));
    void* actor = detail::ptrOf(mActor);
    void* actor_name = detail::addOffset(actor, 0x04);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);

    if (findSubString(actor_name, 0x104e1b50u, nul) != -1) {
        detail::writeField<u8>(this, 0x18c, 1u);
        if (botw::abi::call<u32>(0x03394870u, actor, 0x023f59a2u) == 0u) {
            if (botw::abi::call<u32>(0x03394870u, actor, 0x170cf1e2u) != 0u)
                botw::abi::call<void>(0x02956de0u, actor, 1u, 0u);
            else
                botw::abi::call<void>(0x0295703cu, actor);
        }
        if (botw::abi::call<u32>(0x03394870u, actor, 0x80e91296u) == 0u)
            detail::writePtr(this, 0x1f8, botw::abi::call<void*>(0x0345cf7cu, heap));
    } else if (findSubString(actor_name, 0x104e1b58u, nul) != -1) {
        detail::writeField<u8>(this, 0x18c, 2u);
        botw::abi::call<void>(0x02957048u, actor);
    } else {
        void* param = getLumberjackGParam(actor);
        if (detail::readField<u8>(param, 0x3c) == 0u) {
            detail::writeField<u8>(this, 0x18c, 0xffu);
        } else {
            botw::abi::call<void>(0x02956cb8u, actor);
            detail::writeField<u8>(this, 0x18c, 0u);
        }
    }

    const s32 tree_type = static_cast<s32>(static_cast<s8>(detail::readField<u8>(this, 0x18c)));
    if (tree_type == -1) {
        detail::writeField<s32>(detail::ptrOf(mLumberjackType_a), 0x0, -1);
    } else {
        void* mem = botw::abi::call<void*>(0x0308e5a0u, 0x200u, heap, 4u);
        void* obj = mem ? botw::abi::call<void*>(0x0326f500u, mem) : nullptr;
        detail::writePtr(this, 0x20, obj);
        if (!obj)
            return false;
        botw::abi::call<void>(0x0326fb28u, obj, tree_type, actor, heap);
        detail::writeField<s32>(detail::ptrOf(mLumberjackType_a), 0x0, tree_type);
    }

    void* param_a = getLumberjackGParam(actor);
    if (detail::readField<u8>(detail::readPtr(param_a, 0x4c), 0x0) == nul) {
        copySafeString(detail::addOffset(this, 0xf4), actor_name, nul);
        appendSafeString(detail::addOffset(this, 0xf4), detail::globalPtr(0x104e1b58u), nul);
    } else {
        copySafeString(detail::addOffset(this, 0xf4), detail::addOffset(param_a, 0x4c), nul);
    }

    void* param_b = getLumberjackGParam(actor);
    if (detail::readField<u8>(detail::readPtr(param_b, 0x60), 0x0) == nul) {
        copySafeString(detail::addOffset(this, 0x140), actor_name, nul);
        appendSafeString(detail::addOffset(this, 0x140), detail::globalPtr(0x104e1b50u), nul);
    } else {
        copySafeString(detail::addOffset(this, 0x140), detail::addOffset(param_b, 0x60), nul);
    }

    for (s32 i = 0; i < 6; ++i)
        detail::writeField<s32>(this, 0x1d4 + i * 4, -1);

    if (tree_type == 1)
        botw::abi::call<void>(0x02734d88u, this, 1u);
    else if (tree_type == 2)
        botw::abi::call<void>(0x02734d88u, this, 0u);
    return true;
}

void LumberjackTree::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* model_list = detail::readPtr(actor, 0x330);
    botw::abi::call<void>(0x02735c44u, this);

    detail::writeField<u8>(this, 0xbc, 0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(this, 0xa0));
    detail::vcallAt<void>(detail::addOffset(this, 0xa0), 0x20, 0x1c);

    detail::writeField<u8>(this, 0x78, 0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(this, 0x5c));
    detail::vcallAt<void>(detail::addOffset(this, 0x5c), 0x20, 0x1c);

    if (void* p20 = detail::readPtr(this, 0x20))
        botw::abi::call<void>(0x0326fcc8u, p20);

    if (static_cast<s8>(detail::readField<u8>(this, 0x18c)) == 0) {
        void* body_name = botw::abi::call<void*>(0x02c19610u);
        detail::vcallAt<void>(body_name, 0x04, 0x1c);
        botw::GuestLocal<detail::LocalStorage<0x08>> name_str;
        detail::writeField<u32>(name_str.ptr(), 0x0, detail::readField<u32>(body_name, 0x0));
        detail::writeGuestPtr(name_str.ptr(), 0x4, 0x10263910u);
        void* found =
            botw::abi::call<void*>(0x034bcbbcu, detail::readPtr(actor, 0x3a0), name_str.ptr());
        if (found) {
            void* body = nullptr;
            if (detail::readField<u32>(found, 0x0c) != 0u)
                body = detail::readPtr(detail::readPtr(found, 0x14), 0x0);
            if (body) {
                if (void* filter = detail::readPtr(body, 0x64)) {
                    for (u32 layer : {0x27u, 0x28u}) {
                        botw::GuestLocal<be<u32>> l1(layer);
                        const u32 mask = botw::abi::call<u32>(0x0332ec0cu, l1.ptr());
                        botw::GuestLocal<be<u32>> l2(layer);
                        const u32 word_idx = botw::abi::call<u32>(0x0332ebe4u, l2.ptr());
                        const s32 off = (word_idx < 2u) ? static_cast<s32>(word_idx * 4u) : 0;
                        detail::writeField<u32>(filter, 0x0c + off,
                                                detail::readField<u32>(filter, 0x0c + off) | mask);
                        detail::writeField<u32>(filter, 0x14 + off,
                                                detail::readField<u32>(filter, 0x14 + off) & ~mask);
                    }
                }
            }
        }
        botw::abi::call<void>(0x02735d88u, this);

        void* name2 = botw::abi::call<void*>(0x02c19614u);
        detail::vcallAt<void>(name2, 0x04, 0x1c);
        detail::writeField<u32>(name_str.ptr(), 0x0, detail::readField<u32>(name2, 0x0));
        detail::writeGuestPtr(name_str.ptr(), 0x4, 0x10263910u);
        void* found2 =
            botw::abi::call<void*>(0x034bcbbcu, detail::readPtr(actor, 0x3a0), name_str.ptr());
        if (found2) {
            botw::GuestLocal<detail::LocalStorage<0x08>> key1;
            detail::writeGuestPtr(key1.ptr(), 0x0, 0x101208d0u);
            detail::writeGuestPtr(key1.ptr(), 0x4, 0x10263910u);
            void* rb = botw::abi::call<void*>(0x034a9a10u, found2, key1.ptr());
            if (!rb) {
                botw::GuestLocal<detail::LocalStorage<0x08>> key2;
                detail::writeGuestPtr(key2.ptr(), 0x0, 0x101208e0u);
                detail::writeGuestPtr(key2.ptr(), 0x4, 0x10263910u);
                rb = botw::abi::call<void*>(0x034a9a10u, found2, key2.ptr());
            }
            if (rb) {
                botw::GuestLocal<be<u32>> mode(6u);
                botw::abi::call<void>(0x03487850u, rb, mode.ptr());
            }
        }
    }

    detail::writeField<u32>(this, 0x190, detail::readGlobal<u32>(0x1012088cu));
    const s8 type_s8 = static_cast<s8>(detail::readField<u8>(this, 0x18c));
    if (type_s8 == 0 || type_s8 == -1) {
        void* name3 = botw::abi::call<void*>(0x02c19614u);
        detail::vcallAt<void>(name3, 0x04, 0x1c);
        if (void* comp =
                botw::abi::call<void*>(0x037a7ef0u, actor, detail::readField<u32>(name3, 0x0))) {
            botw::abi::call<void>(0x034a9ae0u, comp);
        }
        const u32 global_name = botw::abi::call<u32>(0x033a4354u);
        botw::abi::call<void>(0x0339d5e4u, actor, global_name);
        if (model_list) {
            void* first = nullptr;
            if (detail::readField<u32>(model_list, 0x1c) != 0u)
                first = detail::readPtr(detail::readPtr(model_list, 0x24), 0x0);
            if (detail::readField<u32>(first, 0x0) != 0u) {
                botw::GuestLocal<detail::LocalStorage<0x1cu>> buf_str;
                detail::writeField<u32>(
                    buf_str.ptr(), 0x00,
                    detail::guestAddrOf(detail::addOffset(buf_str.ptr(), 0x0c)));
                detail::writeGuestPtr(buf_str.ptr(), 0x04, 0x10263950u);
                detail::writeField<u32>(buf_str.ptr(), 0x08, 0x10u);
                botw::abi::call<void>(0x030b0fbcu, buf_str.ptr());
                detail::writeField<u8>(detail::addOffset(buf_str.ptr(), 0x0c), 0x0,
                                       detail::readGlobal<u8>(0x10263a00u));
                detail::writeGuestPtr(buf_str.ptr(), 0x04, 0x10120704u);
                for (u32 i = 0; i < 6u; ++i) {
                    botw::abi::call<void>(0x030b0e10u, buf_str.ptr(),
                                          detail::globalPtr(0x101208f0u));
                    botw::abi::call<void>(0x030b0f34u, buf_str.ptr(),
                                          detail::globalPtr(0x101208c8u), i);
                    const s32 res = static_cast<s32>(
                        botw::abi::call<u32>(0x039860ecu, model_list, buf_str.ptr()));
                    if ((res >> 16) != -1 && static_cast<s16>(res) != -1) {
                        detail::writeField<s32>(this, 0x1d4 + static_cast<s32>(i * 4u),
                                                static_cast<s32>(static_cast<s16>(res)));
                    }
                }
            }
        }
    }

    detail::writeField<u8>(this, 0x195, 0u);
    detail::writeField<u32>(this, 0x1ec, 0u);
    detail::writeField<u8>(this, 0x197, 0u);
    detail::writeField<u8>(this, 0x1f1, 0u);
    detail::writeField<u8>(this, 0x198, 0u);
    detail::writeField<u8>(this, 0x1f0, 0u);
    detail::writeField<u8>(this, 0x196, 0u);
    detail::writeField<u8>(this, 0x194, 0u);
    detail::writeField<u32>(this, 0x1fc, detail::readGlobal<u32>(0x10120884u));

    if (static_cast<s8>(detail::readField<u8>(this, 0x18c)) == 0 &&
        botw::abi::call<u32>(0x02735f68u, this) != 0u) {
        botw::GuestLocal<detail::LocalStorage<0x0c>> pos;
        detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
        detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
        detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
        botw::abi::call<void>(0x02735ff4u, this);
        if (void* p1f4 = detail::readPtr(this, 0x1f4)) {
            detail::writeField<u32>(p1f4, 0x14, detail::readField<u32>(pos.ptr(), 0x0));
            detail::writeField<u32>(p1f4, 0x18, detail::readField<u32>(pos.ptr(), 0x4));
            detail::writeField<u32>(p1f4, 0x1c, detail::readField<u32>(pos.ptr(), 0x8));
        }
        void* mgr = detail::addOffset(detail::readGlobalPtr(0x1047c210u), 0x71cc);
        botw::abi::call<void>(0x031b04c4u, mgr, actor, pos.ptr());
    }

    detail::writeField<u8>(this, 0x202, 0u);
    detail::writeField<u8>(this, 0x201, 0u);
    detail::writeField<u8>(this, 0x200, 0u);

    if (static_cast<s8>(detail::readField<u8>(this, 0x18c)) == 1) {
        botw::abi::call<void>(0x03394870u, actor, 0x0f5e860eu);
        botw::abi::call<void>(0x02736164u, this);
    } else {
        void* move_dir = detail::readPtr(this, 0x1d0);
        detail::writeField<u32>(move_dir, 0x0, detail::readGlobal<u32>(0x10549dd0u));
        detail::writeField<u32>(move_dir, 0x4, detail::readGlobal<u32>(0x10549dd4u));
        detail::writeField<u32>(move_dir, 0x8, detail::readGlobal<u32>(0x10549dd8u));
        botw::abi::call<void>(0x027361e8u, this);
    }
    botw::GuestLocal<detail::LocalStorage<0x0c>> out_pos;
    detail::writeField<u32>(out_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(out_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(out_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
    botw::abi::call<void>(0x02b70518u, actor, detail::readPtr(this, 0x1cc), out_pos.ptr());
}

void LumberjackTree::calc_() {
    void* actor = detail::ptrOf(mActor);
    s8 tree_type = static_cast<s8>(detail::readField<u8>(this, 0x18c));
    detail::writeField<u32>(this, 0x58, detail::readField<u32>(actor, 0x214));

    if (tree_type == 0) {
        botw::abi::call<void>(0x0379c1b4u, actor, 19u, 1u);
        tree_type = static_cast<s8>(detail::readField<u8>(this, 0x18c));
        if (tree_type == 0) {
            void* obj = detail::readPtr(this, 0x20);
            if (obj != nullptr && ((detail::readField<u16>(obj, 0x04) >> 10) & 1u) != 0u &&
                detail::readField<u8>(this, 0x198) == 0u) {
                const f32 px = detail::readField<f32>(actor, 0x204);
                const f32 pz = detail::readField<f32>(actor, 0x224);
                void* player_pos = detail::readGlobalPtr(0x1046cd00u);
                const f32 dz = pz - detail::readField<f32>(player_pos, 0xa4);
                const f32 dx = px - detail::readField<f32>(player_pos, 0x9c);
                const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
                const f32 thresh = detail::readGlobal<f32>(0x10120928u);
                const u32 flags_364 = detail::readField<u32>(actor, 0x364);
                if (dist_sq < thresh)
                    detail::writeField<u32>(actor, 0x364, flags_364 | 0x2000u);
                else
                    detail::writeField<u32>(actor, 0x364, flags_364 & 0xffffdfffu);
                botw::abi::call<void>(0x0379c1b4u, actor, 19u, 1u);
                if (void* comp = detail::readPtr(actor, 0x3b0))
                    detail::writeField<u32>(comp, 0x10, detail::readField<u32>(comp, 0x10) | 0x40u);
                tree_type = static_cast<s8>(detail::readField<u8>(this, 0x18c));
            }
        }
    }

    if (tree_type == 0 || tree_type == -1) {
        botw::abi::call<void>(0x027366f0u, this);
        tree_type = static_cast<s8>(detail::readField<u8>(this, 0x18c));
    }

    const u32 one_bits = detail::readGlobal<u32>(0x1012088cu);
    const f32 one_f = detail::readGlobal<f32>(0x1012088cu);
    if (tree_type == 1) {
        void* fade_obj = detail::readPtr(this, 0x1f8);
        if (fade_obj == nullptr || (detail::readField<u16>(fade_obj, 0x24) & 1u) == 0u)
            return;
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x1fc), one_f);
        void* cur_actor = detail::ptrOf(mActor);
        void* rigid_body = detail::readPtr(cur_actor, 0xf4);
        if (detail::readGlobal<u32>(0x10486440u) == 0u) {
            detail::writeGlobal<u32>(0x10486440u, 1u);
            detail::writeGlobal<u32>(0x104864a4u, 0x101207fcu);
        }
        bool is_special = false;
        if (cur_actor != nullptr &&
            detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u &&
            cur_actor != nullptr) {
            is_special = detail::vcallAt<u32>(cur_actor, 0xe8, 0x4ac) != 0u;
        }
        if (is_special ||
            detail::readGlobal<f32>(0x10463288u) < detail::readField<f32>(this, 0x1fc)) {
            botw::abi::call<void>(0x03458474u, detail::readPtr(this, 0x1f8));
        } else if (rigid_body != nullptr) {
            const f32 damp = detail::readGlobal<f32>(0x1012092cu);
            void* zero_vec = detail::globalPtr(0x10549dd0u);
            botw::abi::call<void>(0x03489708u, rigid_body, zero_vec, damp);
            botw::abi::call<void>(0x03489868u, rigid_body, zero_vec, damp);
            botw::GuestLocal<detail::LocalStorage<0x14>> com_buf;
            botw::abi::call<void>(0x0348957cu, rigid_body, com_buf.ptr());

            botw::GuestLocal<detail::LocalStorage<0x18>> bounds;
            const u32 min_bits = detail::readGlobal<u32>(0x10120894u);
            const u32 max_bits = detail::readGlobal<u32>(0x10120898u);
            detail::writeField<u32>(bounds.ptr(), 0x00, min_bits);
            detail::writeField<u32>(bounds.ptr(), 0x04, min_bits);
            detail::writeField<u32>(bounds.ptr(), 0x08, min_bits);
            detail::writeField<u32>(bounds.ptr(), 0x0c, max_bits);
            detail::writeField<u32>(bounds.ptr(), 0x10, max_bits);
            detail::writeField<u32>(bounds.ptr(), 0x14, max_bits);
            botw::abi::call<void>(0x0348c6c4u, rigid_body, bounds.ptr());

            const f32 height = detail::readField<f32>(bounds.ptr(), 0x10) -
                               detail::readField<f32>(bounds.ptr(), 0x04);
            detail::writeField<f32>(com_buf.ptr(), 0x04,
                                    detail::readField<f32>(com_buf.ptr(), 0x04) + height);
            const f32 imp_scale = detail::readGlobal<f32>(0x10463284u);
            void* move_dir = detail::readPtr(this, 0x1d0);
            botw::GuestLocal<detail::LocalStorage<0x0c>> impulse;
            detail::writeField<f32>(impulse.ptr(), 0x00,
                                    detail::readField<f32>(move_dir, 0x00) * imp_scale);
            detail::writeField<f32>(impulse.ptr(), 0x04,
                                    detail::readField<f32>(move_dir, 0x04) * imp_scale);
            detail::writeField<f32>(impulse.ptr(), 0x08,
                                    detail::readField<f32>(move_dir, 0x08) * imp_scale);
            const f32 mass = botw::abi::call<f32>(0x0348cd20u, rigid_body);
            detail::writeField<f32>(impulse.ptr(), 0x00,
                                    detail::readField<f32>(impulse.ptr(), 0x00) * mass);
            detail::writeField<f32>(impulse.ptr(), 0x04,
                                    detail::readField<f32>(impulse.ptr(), 0x04) * mass);
            detail::writeField<f32>(impulse.ptr(), 0x08,
                                    detail::readField<f32>(impulse.ptr(), 0x08) * mass);
            botw::abi::call<void>(0x0348c8fcu, rigid_body, impulse.ptr(), com_buf.ptr());
        }
        tree_type = static_cast<s8>(detail::readField<u8>(this, 0x18c));
    }

    if (tree_type != 0)
        return;

    if (void* obj = detail::readPtr(this, 0x20)) {
        if (detail::readField<u8>(this, 0x78) != 0u) {
            if (botw::abi::call<u32>(0x0326ff08u, obj) == 0u) {
                detail::vcallAt<void>(detail::fieldPtr(this, 0x140), 0x04, 0x1c);
                const u32 arg_140 = detail::readField<u32>(this, 0x140);
                detail::vcallAt<void>(detail::fieldPtr(this, 0xf4), 0x04, 0x1c);
                botw::abi::call<void>(0x0326ffd8u, detail::readPtr(this, 0x20), arg_140,
                                      detail::readField<u32>(this, 0xf4));
            }
            if (botw::abi::call<u32>(0x0326ff48u, detail::readPtr(this, 0x20)) != 0u) {
                botw::abi::call<void>(0x02b38a6cu, detail::fieldPtr(this, 0x90),
                                      detail::fieldPtr(this, 0x80), 1u);
                detail::writeField<u8>(this, 0x78, 0u);
                botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x5c));
                detail::vcallAt<void>(detail::fieldPtr(this, 0x5c), 0x20, 0x1c);
            }
        }
    }

    if (detail::readField<u8>(this, 0xbc) != 0u) {
        detail::writeField<u8>(this, 0x1f0, 1u);
        botw::abi::call<void>(0x02736b38u, this);
    } else {
        const u32 can_hit = detail::vcallAt<u32>(actor, 0xe8, 0x3ec);
        void* hit = botw::abi::call<void*>(0x02b62bc8u, actor);
        const u32 zero_bits = detail::readGlobal<u32>(0x10120884u);
        const f32 zero_f = detail::readGlobal<f32>(0x10120884u);
        u32 hit_power = 0xffffffffu;
        s32 hit_type = -1;
        f32 dmg_val = zero_f;
        u32 has_hit_info = 0u;

        botw::GuestLocal<detail::LocalStorage<0x0c>> hit_pos;
        botw::GuestLocal<detail::LocalStorage<0x0c>> hit_dir;
        botw::GuestLocal<detail::LocalStorage<0x30>> hit_mtx;
        detail::copyWords(hit_pos.ptr(), detail::globalPtr(0x10549dd0u), 3u);
        detail::copyWords(hit_dir.ptr(), detail::globalPtr(0x10549dd0u), 3u);
        detail::copyWords(hit_mtx.ptr(), detail::globalPtr(0x10549860u), 12u);

        if (hit != nullptr) {
            hit_power = detail::vcallAt<u32>(hit, 0x1c, 0x24);
            hit_type = detail::vcallAt<s32>(hit, 0x1c, 0x44);
            detail::vcallAt<void>(hit, 0x1c, 0x104, hit_pos.ptr());
            dmg_val = botw::abi::call<f32>(0x03c6fcf0u, hit_pos.ptr());
            has_hit_info = detail::vcallAt<u32>(hit, 0x1c, 0x11c, hit_mtx.ptr());
            detail::vcallAt<void>(hit, 0x1c, 0xdc, hit_dir.ptr());
        }

        if (can_hit != 0u && hit_type != -1 &&
            ((static_cast<u32>(hit_type) - 0x1du) < 3u ||
             detail::vcallAt<u32>(hit, 0x1c, 0x4c, 5u) != 0u)) {
            detail::writeField<u8>(this, 0x1f0, 1u);
            botw::GuestLocal<detail::LocalStorage<0x0c>> actor_pos;
            detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
            detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
            detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

            botw::GuestLocal<detail::LocalStorage<0x0c>> mtx_col3;
            detail::writeField<u32>(mtx_col3.ptr(), 0x0,
                                    detail::readField<u32>(hit_mtx.ptr(), 0x0c));
            detail::writeField<u32>(mtx_col3.ptr(), 0x4,
                                    detail::readField<u32>(hit_mtx.ptr(), 0x1c));
            detail::writeField<u32>(mtx_col3.ptr(), 0x8,
                                    detail::readField<u32>(hit_mtx.ptr(), 0x2c));

            void* move_dir = detail::readPtr(this, 0x1d0);
            if (has_hit_info == 0u) {
                detail::copyWords(move_dir, hit_pos.ptr(), 3u);
            } else {
                botw::abi::call<void>(0x02736b50u, this, move_dir, mtx_col3.ptr(), actor_pos.ptr());
            }

            if (hit != nullptr) {
                const u32 attacker = detail::vcallAt<u32>(hit, 0x1c, 0x12c);
                if (botw::abi::call<u32>(0x02b71cf8u, attacker, 0u) != 0u) {
                    botw::GuestLocal<detail::LocalStorage<0xa0>> effect_arg;
                    detail::copyWords(effect_arg.ptr(), detail::globalPtr(0x10549860u), 12u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x30, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x34, one_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x38, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x3c, one_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x40, one_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x44, one_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x48, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x4c, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x50, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x54, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x58, zero_bits);
                    botw::abi::call<void>(0x0333b900u, detail::fieldPtr(effect_arg.ptr(), 0x5c),
                                          0u);
                    botw::abi::call<void>(0x0333b900u, detail::fieldPtr(effect_arg.ptr(), 0x68),
                                          0u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x0c,
                                            detail::readField<u32>(mtx_col3.ptr(), 0x0));
                    detail::writeField<u32>(effect_arg.ptr(), 0x1c,
                                            detail::readField<u32>(mtx_col3.ptr(), 0x4));
                    detail::writeField<u32>(effect_arg.ptr(), 0x2c,
                                            detail::readField<u32>(mtx_col3.ptr(), 0x8));
                    detail::writeField<u32>(effect_arg.ptr(), 0x74, 10u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x78, 0u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x7c, 0u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x80, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x84, zero_bits);
                    detail::writeField<u32>(effect_arg.ptr(), 0x88, 0u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x8c, 0u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x90, 0u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x94, 0u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x98, 2u);
                    detail::writeField<u8>(effect_arg.ptr(), 0x9c, 6u);
                    detail::writeField<u32>(effect_arg.ptr(), 0x90,
                                            detail::vcallAt<u32>(hit, 0x1c, 0x12c));
                    detail::writeField<u8>(
                        effect_arg.ptr(), 0x9c,
                        static_cast<u8>(detail::readField<u8>(effect_arg.ptr(), 0x9c) & 0xfbu));
                    botw::abi::call<void>(0x0336b958u, detail::readGlobalPtr(0x1046dd70u),
                                          effect_arg.ptr());
                    botw::abi::call<void>(0x0333bcecu, detail::fieldPtr(effect_arg.ptr(), 0x68),
                                          2u);
                    botw::abi::call<void>(0x0333bcecu, detail::fieldPtr(effect_arg.ptr(), 0x5c),
                                          2u);
                }
            }
            botw::abi::call<void>(0x02736a50u, this);
        }

        void* comp_488 = detail::readPtr(actor, 0x488);
        if ((comp_488 != nullptr && detail::readField<f32>(comp_488, 0x14) > zero_f) ||
            dmg_val > zero_f) {
            detail::writeField<s32>(this, 0x1ec, detail::floatToS32(static_cast<f64>(dmg_val)));
            botw::abi::call<void>(0x0379a0d0u, actor, 1u, 2u, 0x0800001cu,
                                  detail::fieldPtr(this, 0x1ec), 0u);
        }

        if (can_hit != 0u && hit_type != -1) {
            const f32 hit_power_f = static_cast<f32>(static_cast<f64>(hit_power));
            const u32 max_hp = detail::vcallAt<u32>(actor, 0xe8, 0xf4);
            const f32 max_hp_f = static_cast<f32>(static_cast<f64>(max_hp));
            const f32 ratio = hit_power_f / max_hp_f;
            if (static_cast<s8>(detail::readField<u8>(this, 0x18c)) == 0) {
                if (hit_power_f > zero_f) {
                    botw::GuestLocal<detail::LocalStorage<0x0c>> out_dir;
                    detail::vcallAt<void>(hit, 0x1c, 0xdc, out_dir.ptr());
                    void* obj = detail::readPtr(this, 0x20);
                    if (obj != nullptr && detail::readField<u32>(actor, 0x43c) == 0u) {
                        detail::vcallAt<void>(detail::fieldPtr(this, 0x140), 0x04, 0x1c);
                        const u32 arg_140 = detail::readField<u32>(this, 0x140);
                        detail::vcallAt<void>(detail::fieldPtr(this, 0xf4), 0x04, 0x1c);
                        const u32 arg_f4 = detail::readField<u32>(this, 0xf4);
                        const u32 attacker = detail::vcallAt<u32>(hit, 0x1c, 0x12c);
                        botw::abi::call<void>(0x0327048cu, detail::readPtr(this, 0x20),
                                              out_dir.ptr(), 0u, arg_140, arg_f4, attacker, 1u,
                                              ratio);
                    }
                }
                void* hp_ptr = detail::vcallAt<void*>(actor, 0xe8, 0x2bc);
                if (hp_ptr != nullptr && detail::readField<s32>(hp_ptr, 0x0) < 1) {
                    botw::GuestLocal<detail::LocalStorage<0x0c>> actor_pos;
                    detail::writeField<u32>(actor_pos.ptr(), 0x0,
                                            detail::readField<u32>(actor, 0x204));
                    detail::writeField<u32>(actor_pos.ptr(), 0x4,
                                            detail::readField<u32>(actor, 0x214));
                    detail::writeField<u32>(actor_pos.ptr(), 0x8,
                                            detail::readField<u32>(actor, 0x224));
                    botw::GuestLocal<detail::LocalStorage<0x0c>> mtx_col3;
                    detail::writeField<u32>(mtx_col3.ptr(), 0x0,
                                            detail::readField<u32>(hit_mtx.ptr(), 0x0c));
                    detail::writeField<u32>(mtx_col3.ptr(), 0x4,
                                            detail::readField<u32>(hit_mtx.ptr(), 0x1c));
                    detail::writeField<u32>(mtx_col3.ptr(), 0x8,
                                            detail::readField<u32>(hit_mtx.ptr(), 0x2c));
                    void* move_dir = detail::readPtr(this, 0x1d0);
                    if (has_hit_info == 0u) {
                        detail::copyWords(move_dir, hit_pos.ptr(), 3u);
                    } else {
                        botw::abi::call<void>(0x02736b50u, this, move_dir, mtx_col3.ptr(),
                                              actor_pos.ptr());
                    }
                    botw::abi::call<void>(0x02736a50u, this);
                }
            }
        }
    }

    if (void* obj = detail::readPtr(this, 0x20))
        botw::abi::call<void>(0x03270a9cu, obj);
    botw::abi::call<void>(0x02736f9cu, this);

    if (detail::readField<u8>(this, 0x197) != 0u || detail::readField<u8>(this, 0x198) != 0u) {
        if (void* comp = detail::readPtr(actor, 0x3b0)) {
            detail::writeField<u32>(comp, 0x54, 0u);
            detail::writeField<u32>(comp, 0x08, detail::readField<u32>(comp, 0x08));
            detail::writeField<u32>(comp, 0x0c, detail::readField<u32>(comp, 0x0c) & 0xffffffbfu);
        }
    }
}

void LumberjackTree::loadParams_() {
    getStaticParam(&mFallInterval_s, "FallInterval");
    getStaticParam(&mFellImpRate_s, "FellImpRate");
    getStaticParam(&mFellRotRate_s, "FellRotRate");
    getStaticParam(&mCutOffsetLower_s, "CutOffsetLower");
    getStaticParam(&mCutOffsetUpper_s, "CutOffsetUpper");
    getStaticParam(&mAlphaLower_s, "AlphaLower");
    getStaticParam(&mAlphaSpeed_s, "AlphaSpeed");
    getMapUnitParam(&mCutRate_m, "CutRate");
    getMapUnitParam(&mAngleY_m, "AngleY");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getAITreeVariable(&mLumberjackType_a, "LumberjackType");
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
    getAITreeVariable(&mMoveDirection_a, "MoveDirection");
}

bool LumberjackTree::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x02734640, &LumberjackTree::construct);
BOTW_EXPORT(0x02735190, &LumberjackTree::init_);
BOTW_EXPORT(0x027361f8, &LumberjackTree::enter_);
BOTW_EXPORT(0x027373a8, &LumberjackTree::calc_);
BOTW_EXPORT(0x02738ae8, &LumberjackTree::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02737df8, &LumberjackTree::loadParams_);

BOTW_EXPORT(0x02738ba4, &LumberjackTree::hasPreDeleteCb);

} // namespace uking::ai
