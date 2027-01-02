// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAttack.h"

#include <bit>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void acquireGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

struct FixedString32 {
    be<u32> string_top;
    be<u32> vtable;
    be<s32> buffer_size;
    u8 buffer[32];
};

bool isAssassinBossActor(void* actor) {
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1001e148u);
    }
    if (actor == nullptr)
        return false;
    return detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u;
}

void initFixedString32(FixedString32* str) {
    detail::writePtr(str, 0x0, detail::fieldPtr(str, 0x0c));
    str->vtable = 0x10263950u;
    str->buffer_size = 32;
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeField<u8>(detail::readPtr(str, 0x0), 0x0, detail::readGlobal<u8>(0x10263a00u));
    str->vtable = 0x1001e0a0u;
}

void* resolveHeap(sead::Heap* heap) {
    if (heap != nullptr)
        return heap;
    return botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
}

} // namespace

AssassinBossIronBallAttack* AssassinBossIronBallAttack::construct(AssassinBossIronBallAttack* self,
                                                                  const InitArg* arg) {
    if (!self) {
        self = static_cast<AssassinBossIronBallAttack*>(detail::allocObject(0x34u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1001e1b0u);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x10263910u);
    for (s32 off = 0x20; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    return self;
}

void AssassinBossIronBallAttack::destroy(AssassinBossIronBallAttack* self, u32 flags) {
    if (self == nullptr)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1001e1b0u);

    void* actor = detail::ptrOf(self->mActor);
    if (isAssassinBossActor(actor)) {
        botw::GuestLocal<FixedString32> name;
        initFixedString32(&*name);
        for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(self->mIronBallNum_s), 0x0); ++i) {
            detail::vcallAt<void>(detail::fieldPtr(self, 0x18), 0x4, 0x1c);
            botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e158u),
                                  detail::readPtr(self, 0x18), i);
            botw::abi::call<void>(0x03126cb0u, detail::fieldPtr(actor, 0xbf0), &*name);
        }
    }

    void* elem_buf = detail::readPtr(self, 0x24);
    if (elem_buf != nullptr) {
        s32 count = detail::readField<s32>(self, 0x20);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::fieldPtr(elem_buf, i * 92);
            detail::vcallAt<void>(elem, 0x0c, 0x0c, 2u);
            count = detail::readField<s32>(self, 0x20);
            elem_buf = detail::readPtr(self, 0x24);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x24));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x24));
        detail::writeField<u32>(self, 0x20, 0u);
        detail::writePtr(self, 0x24, nullptr);
    }

    if (detail::readPtr(self, 0x2c) != nullptr) {
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x2c));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x2c));
        detail::writeField<u32>(self, 0x28, 0u);
        detail::writePtr(self, 0x2c, nullptr);
    }

    botw::abi::call<void>(0x030eb73cu, detail::fieldPtr(self, 0x4), 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void AssassinBossIronBallAttack::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
}

bool AssassinBossIronBallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487708u, 0x1048770cu, 0x1001e118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e050u>>(type);
}

void AssassinBossIronBallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = botw::abi::call<u32>(0x024f1a28u, this);
    if (res_1 == 0) {
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100ce76cu), params);
        return;
    }
    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100ce764u), params);
}

bool AssassinBossIronBallAttack::init_(sead::Heap* heap) {
    s32 iron_ball_num = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
    if (iron_ball_num > 0) {
        void* alloc_heap = resolveHeap(heap);
        void* buf = detail::vcallAt<void*>(alloc_heap, 0x0c, 0x34,
                                           static_cast<u32>(iron_ball_num) * 0x5cu, 4u);
        if (buf != nullptr) {
            const s32 count = iron_ball_num > 0 ? iron_ball_num : 1;
            for (s32 i = 0; i < count; ++i) {
                void* elem = detail::fieldPtr(buf, i * 0x5c);
                detail::writeField<u32>(elem, 0x00, 0u);
                detail::writeField<u8>(elem, 0x08, 0u);
                detail::writeField<u32>(elem, 0x0c, 0x1001e0e8u);
                detail::writeField<u32>(elem, 0x04, 0x08000037u);
                detail::writeField<u32>(elem, 0x0c, 0x1001e100u);

                void* sub = detail::fieldPtr(elem, 0x10);
                botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(sub, 0x00));
                botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(sub, 0x0c));
                detail::writeField<u32>(sub, 0x18, detail::readGlobal<u32>(0x10549dd0u));
                detail::writeField<u32>(sub, 0x1c, detail::readGlobal<u32>(0x10549dd4u));
                detail::writeField<u32>(sub, 0x20, detail::readGlobal<u32>(0x10549dd8u));
                detail::writeField<u32>(sub, 0x40, 0u);
                detail::writeField<u32>(sub, 0x44, 0u);
                detail::writeField<u32>(sub, 0x3c, 0u);
                detail::writeField<u32>(sub, 0x48, 0u);
            }
            mIronBalls.mSize = iron_ball_num;
            mIronBalls.mBuffer = static_cast<IronBallSlot*>(buf);
        }
    }
    if (detail::ptrOf(mIronBalls.mBuffer) == nullptr)
        return false;

    iron_ball_num = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
    if (iron_ball_num > 0) {
        void* alloc_heap = resolveHeap(heap);
        void* buf =
            detail::vcallAt<void*>(alloc_heap, 0x0c, 0x34, static_cast<u32>(iron_ball_num), 4u);
        if (buf != nullptr) {
            mSpawnedFlags.mSize = iron_ball_num;
            mSpawnedFlags.mBuffer = static_cast<be<u8>*>(buf);
        }
    }
    if (detail::ptrOf(mSpawnedFlags.mBuffer) == nullptr)
        return false;

    void* actor = detail::ptrOf(mActor);
    if (isAssassinBossActor(actor)) {
        botw::GuestLocal<FixedString32> name;
        initFixedString32(&*name);

        for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0); ++i) {
            detail::vcallAt<void>(detail::fieldPtr(this, 0x18), 0x4, 0x1c);
            botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e160u),
                                  detail::readPtr(this, 0x18), i);
            botw::abi::call<u32>(0x03126af4u, detail::fieldPtr(actor, 0xbf0), &*name, heap);
        }
    }

    for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0); ++i) {
        IronBallSlot& slot = mIronBalls[static_cast<u32>(i)];
#if BOTW_GUEST_LAYOUT
        detail::writeField<u32>(&slot, 0x0, mActor.raw() + 0x3d4u);
#else
        detail::writeField<u32>(&slot, 0x0, 0x3d4u);
#endif
    }
    return true;
}

void AssassinBossIronBallAttack::enterImpl_(ksys::act::ai::InlineParamPack*) {
    mField30 = 0u;
    mFlags.set(Flag_Changeable);
    const s32 count = static_cast<s32>(mSpawnedFlags.mSize);
    for (s32 i = 0; i < count; ++i)
        detail::writeField<u8>(detail::ptrOf(mSpawnedFlags.mBuffer), i, 0u);
}

void AssassinBossIronBallAttack::calc_() {
    botw::GuestLocal<sead::SafeString> key;
    detail::writeField<u32>(&*key, 0x0, detail::readGlobal<u32>(0x1001e048u));
    detail::writeField<u32>(&*key, 0x4, detail::readGlobal<u32>(0x1001e04cu));

    void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x47u, 0u, 0u, 0u, key.ptr(), 1u) == 0u)
        return;

    void* actor = detail::ptrOf(mActor);
    if (!isAssassinBossActor(actor))
        return;

    botw::GuestLocal<FixedString32> name;
    initFixedString32(&*name);

    s32 iron_ball_num = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
    f32 min_dist = detail::readGlobal<f32>(0x1001e168u);
    s32 best_idx = -1;
    void* link_target = nullptr;

    if (iron_ball_num <= 0) {
        detail::vcallAt<void>(detail::fieldPtr(this, 0x18), 0x4, 0x1c);
        botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e16cu),
                              detail::readPtr(this, 0x18), -1);
        link_target = botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), &*name);
    } else {
        for (s32 i = 0; i < iron_ball_num; ++i) {
            if (static_cast<u8>(mSpawnedFlags[static_cast<u32>(i)]) == 0u) {
                detail::vcallAt<void>(detail::fieldPtr(this, 0x18), 0x4, 0x1c);
                botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e16cu),
                                      detail::readPtr(this, 0x18), i);
                void* link_info =
                    botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), &*name);

                botw::GuestLocal<detail::LocalStorage<0x0c>> actor_ref;
                detail::writeField<u8>(actor_ref.ptr(), 0x0, 0u);
                detail::writeField<u32>(actor_ref.ptr(), 0x4, 0u);
                detail::writeField<u8>(actor_ref.ptr(), 0x8, 0u);

                const s32 link_id = detail::readField<s32>(link_info, 0x4);
                if (link_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), 0u);
                } else {
                    void* link_mgr = detail::readPtr(link_info, 0x0);
                    void* handle = botw::abi::call<void*>(0x0378d87cu, link_mgr);
                    void* target = botw::abi::call<void*>(0x0378d8dcu, link_mgr, link_id,
                                                          detail::readField<u8>(link_info, 0x8));
                    if (target != nullptr) {
                        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                            detail::writeGlobal<u32>(0x10485cd8u, 1u);
                            detail::writeGlobal<u32>(0x10485cdcu, 0x1001e0d8u);
                        }
                        if (detail::vcallAt<u32>(target, 0xe8, 0x0c,
                                                 detail::globalPtr(0x10485cdcu)) == 0u) {
                            target = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), target);
                    }
                    if (handle != nullptr)
                        botw::abi::call<void>(0x030bb69cu, handle);
                }

                void* mtx = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
                botw::GuestLocal<sead::Vector3f> pos;
                detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(mtx, 0x0c));
                detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(mtx, 0x1c));
                detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(mtx, 0x2c));
                const f32 dist =
                    botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), detail::fieldPtr(actor, 0x850));
                if (min_dist > dist) {
                    min_dist = dist;
                    best_idx = i;
                }
                botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
            }
            iron_ball_num = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
        }
        detail::vcallAt<void>(detail::fieldPtr(this, 0x18), 0x4, 0x1c);
        botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e16cu),
                              detail::readPtr(this, 0x18), best_idx);
        link_target = botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), &*name);
    }

    botw::GuestLocal<sead::Vector3f> vec_a;
    botw::GuestLocal<sead::Vector3f> vec_b;
    detail::vcallAt<void>(this, 0x0c, 0x104, vec_a.ptr());
    detail::vcallAt<void>(this, 0x0c, 0x10c, vec_b.ptr());

    void* base_actor = detail::ptrOf(mActor);
    const u32 pos_x = detail::readField<u32>(base_actor, 0x204);
    const u32 pos_y = detail::readField<u32>(base_actor, 0x214);
    const u32 pos_z = detail::readField<u32>(base_actor, 0x224);
    const u32 attack_type = detail::readField<u32>(detail::ptrOf(mAttackType_s), 0x0);

    IronBallSlot& slot = mIronBalls[static_cast<u32>(best_idx)];
    void* const lock_addr = detail::fieldPtr(&slot, 0x58);
    acquireGuestSpinLock(lock_addr);

    botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(&slot, 0x10), base_actor, 0u);
    botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(&slot, 0x1c),
                          detail::fieldPtr(actor, 0x844));

    detail::writeField<u32>(&slot, 0x4c, 0u);
    detail::writeField<u32>(&slot, 0x28, pos_x);
    detail::writeField<u32>(&slot, 0x2c, pos_y);
    detail::writeField<u32>(&slot, 0x30, pos_z);
    detail::copyWords(detail::fieldPtr(&slot, 0x34), vec_a.ptr(), 3u);
    detail::writeField<u32>(&slot, 0x50, attack_type);
    detail::copyWords(detail::fieldPtr(&slot, 0x40), vec_b.ptr(), 3u);
    detail::writeField<u32>(&slot, 0x54, 0u);

    botw::abi::call<void>(0x02022594u);
    releaseGuestSpinLock(lock_addr);

    IronBallSlot& slot_after = mIronBalls[static_cast<u32>(best_idx)];
    botw::abi::call<u32>(0x02b38a6cu, &slot_after, link_target, 1u);
    mSpawnedFlags[static_cast<u32>(best_idx)] = 1u;
}

BOTW_EXPORT(0x020ef940, &AssassinBossIronBallAttack::construct);
BOTW_EXPORT(0x020efa3c, &AssassinBossIronBallAttack::destroy);
BOTW_EXPORT(0x020efc48, &AssassinBossIronBallAttack::init_);
BOTW_EXPORT(0x020f0014, &AssassinBossIronBallAttack::enterImpl_);
BOTW_EXPORT(0x020f0054, &AssassinBossIronBallAttack::calc_);
BOTW_EXPORT(0x024f1cb0, &AssassinBossIronBallAttack::enter_);
BOTW_EXPORT(0x020f0540, &AssassinBossIronBallAttack::loadParams_);
BOTW_EXPORT(0x020f0ad8, &AssassinBossIronBallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024f19cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
