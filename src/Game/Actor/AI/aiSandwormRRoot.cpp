// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormRRoot.h"

#include <array>
#include <bit>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

void ensureActorRttiInit(u32 flag_addr, u32 type_addr, u32 value) {
    if (detail::readGlobal<u32>(flag_addr) == 0u) {
        detail::writeGlobal<u32>(flag_addr, 1u);
        detail::writeGlobal<u32>(type_addr, value);
    }
}

u32 resolveActorLink(const void* link_slot, void* link_buf) {
    const u32 id = detail::readField<u32>(link_slot, 0x04);
    if (id == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, link_buf, nullptr);
        return 0u;
    }
    void* mgr_id = detail::readPtr(link_slot, 0x00);
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr_id);
    const u32 gen = detail::readField<u8>(link_slot, 0x08);
    void* resolved = botw::abi::call<void*>(0x0378d8dcu, mgr_id, id, gen);
    u32 res = 0u;
    if (resolved != nullptr) {
        ensureActorRttiInit(0x10485cd8u, 0x10485cdcu, 0x1014e468u);
        if (detail::vcallAt<u32>(resolved, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
            resolved = nullptr;
        }
        res = botw::abi::call<u32>(0x031f9dc0u, link_buf, resolved);
    }
    if (lock != nullptr) {
        botw::abi::call<void>(0x030bb69cu, lock);
    }
    return res;
}

void sendLifeDamageReq(void* life, void* link_buf) {
    botw::GuestLocal<detail::LocalStorage<0x18>> req{};
    botw::abi::call<void>(0x02aeff1cu, req.ptr());
    const u32 sender = botw::abi::call<u32>(0x030e1accu, link_buf);
    detail::writeField<u32>(req.ptr(), 0x04, sender);
    detail::writeField<u32>(req.ptr(), 0x10, 4u);
    detail::writeField<u32>(req.ptr(), 0x14, 0x16u);
    if (detail::readPtr(life, 0x00) != nullptr) {
        void* life_lock = detail::addOffset(life, 0x14);
        acquireGuestSpinLock(life_lock);
        detail::vcallAt<void>(detail::readPtr(life, 0x00), 0x00, 0x2c, req.ptr());
        botw::abi::call<void>(0x04005140u);
        releaseGuestSpinLock(life_lock);
    }
}

s32 safeStringLen(const char* str, u8 nul) {
    s32 len = 0;
    while (static_cast<u8>(str[len]) != nul) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

bool safeStringContains(const sead::SafeString* haystack, const sead::SafeString* needle) {
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    detail::vcallAt<void>(haystack, 0x04, 0x1c);
    const char* hs = detail::ptrOf(haystack->mStringTop);
    const s32 hs_len = safeStringLen(hs, nul);

    detail::vcallAt<void>(needle, 0x04, 0x1c);
    const char* ns = detail::ptrOf(needle->mStringTop);
    const s32 ns_len = safeStringLen(ns, nul);

    const s32 max_off = hs_len - ns_len;
    if (max_off < 0)
        return false;

    for (s32 off = 0; off <= max_off; ++off) {
        botw::GuestLocal<sead::SafeString> sub(hs + off);
        detail::vcallAt<void>(sub.ptr(), 0x04, 0x1c);
        detail::vcallAt<void>(sub.ptr(), 0x04, 0x1c);
        const char* ss = detail::ptrOf(sub->mStringTop);
        detail::vcallAt<void>(needle, 0x04, 0x1c);
        const char* n2 = detail::ptrOf(needle->mStringTop);
        if (ss == n2 || ns_len < 1)
            return true;

        s32 rem = ns_len;
        const char* pa = ss;
        const char* pb = n2;
        while (static_cast<u8>(*pa) == static_cast<u8>(*pb)) {
            if (static_cast<u8>(*pa) == nul || --rem == 0)
                return true;
            ++pa;
            ++pb;
        }
    }
    return false;
}

} // namespace

SandwormRRoot* SandwormRRoot::construct(SandwormRRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SandwormRRoot*>(detail::allocObject(0x1a8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1014e628u);

    detail::writeField<u32>(self, 0x130, 0u);
    detail::writeField<u32>(self, 0x134, 0u);
    detail::writeField<u32>(self, 0x138, 0u);

    detail::writeGuestPtr(self, 0x15c, 0x1014e478u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x13c));
    detail::writeField<u32>(self, 0x148, 0xffffffffu);
    detail::writeField<u32>(self, 0x14c, 0xffffffffu);
    detail::writeField<u32>(self, 0x150, 0u);
    detail::writeField<u32>(self, 0x154, 0u);
    detail::writeField<u8>(self, 0x158, 0u);
    detail::writeGuestPtr(self, 0x15c, 0x1014e540u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x160));
    detail::writeField<u32>(self, 0x16c, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1014e574u);
    detail::writeField<u32>(self, 0x170, detail::readField<u32>(self, 0x0));
    detail::writeField<u32>(self, 0x174, f_val);
    detail::writeField<u32>(self, 0x178, f_val);
    detail::writeField<u32>(self, 0x17c, f_val);

    for (s32 off = 0x180; off < 0x190; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x190, 0x1014e498u);
    detail::writeField<u32>(self, 0x194, detail::guestAddrOf(self));
    detail::writeGuestPtr(self, 0x190, 0x1014e798u);

    detail::writeGuestPtr(self, 0x198, 0x101af4e8u);
    detail::writeField<u32>(self, 0x19c, detail::readGlobal<u32>(0x1014e578u));
    detail::writeField<u32>(self, 0x1a0, 0u);
    detail::writeField<u8>(self, 0x1a4, 0u);
    return self;
}

void SandwormRRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mSandOffset_s, "SandOffset");
    getStaticParam(&mWeakPointDamageRate_s, "WeakPointDamageRate");
    getStaticParam(&mWeakChimicalDamageRate_s, "WeakChimicalDamageRate");
}

bool SandwormRRoot::handleMessage_(const ksys::Message& message) {
    const u32* type_ptr = detail::vcallAt<const u32*>(&message, 0x00, 0x24);
    const u32 msg_type = detail::readField<u32>(type_ptr, 0x00);
    void* msg_data = nullptr;
    if (msg_type != 0x08000042u ||
        (msg_data = detail::vcallAt<void*>(&message, 0x00, 0x2c)) == nullptr) {
        return botw::abi::call<bool>(0x025e85f0u, this, &message);
    }

    void* msg_lock = detail::addOffset(msg_data, 0x0c);
    acquireGuestSpinLock(msg_lock);
    botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(this, 0x160), msg_data);
    botw::abi::call<void>(0x04005140u);
    releaseGuestSpinLock(msg_lock);

    detail::writeField<u8>(this, 0x158, 1u);
    const void* payload = detail::vcallAt<const void*>(&message, 0x00, 0x14);
    detail::copyWords(detail::fieldPtr(this, 0x148), payload, 4u);

    botw::abi::call<void>(0x02b54c7cu, detail::ptrOf(mActor), 0u);
    void* life = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (life != nullptr) {
        botw::GuestLocal<detail::LocalStorage<0x0c>> link_buf{};
        detail::writeField<u8>(link_buf.ptr(), 0x00, 0u);
        detail::writeField<u32>(link_buf.ptr(), 0x04, 0u);
        detail::writeField<u8>(link_buf.ptr(), 0x08, 0u);

        const u32 link_res = resolveActorLink(detail::fieldPtr(this, 0x160), link_buf.ptr());
        if (link_res != 0u) {
            sendLifeDamageReq(life, link_buf.ptr());
        }
        botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
    }
    return true;
}

void SandwormRRoot::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x0294e318u, actor) == 0u &&
        botw::abi::call<u32>(0x02b53ef4u, actor) != 0u) {
        botw::abi::call<void>(0x02b53f80u, actor);
    }

    ensureActorRttiInit(0x10488d50u, 0x1048a3b0u, 0x1014e530u);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x1048a3b0u)) != 0u &&
        actor != nullptr) {
        botw::abi::call<void>(0x02480da0u, actor);
    }

    const f32 zero = detail::readGlobal<f32>(0x1014e5a8u);
    if (detail::readField<u8>(this, 0x158) != 0u) {
        botw::abi::call<void>(0x02b53f80u, actor);
        detail::writeField<u8>(this, 0x158, 0u);
        botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x13c));
        detail::vcallAt<void>(detail::fieldPtr(this, 0x13c), 0x20, 0x1c);
        if (!(detail::readField<f32>(this, 0x174) > zero)) {
            const u32 val_ac = detail::readGlobal<u32>(0x1014e5acu);
            const u32 val_84 = detail::readGlobal<u32>(0x1014e584u);
            detail::writeField<u32>(this, 0x174, val_ac);
            detail::writeField<u32>(this, 0x178, val_ac);
            detail::writeField<u32>(this, 0x17c, val_84);
        }
    } else if (detail::readField<f32>(this, 0x174) > zero) {
        botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x170));
        if (!(detail::readField<f32>(this, 0x174) > zero)) {
            ensureActorRttiInit(0x104867bcu, 0x104867b8u, 0x1014e520u);
            if (actor != nullptr &&
                detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u &&
                actor != nullptr) {
                botw::GuestLocal<std::array<be<u32>, 12>> mtx_buf{};
                detail::copyWords(mtx_buf.ptr(), detail::addOffset(actor, 0x1f8), 12u);

                botw::GuestLocal<detail::LocalStorage<0x0c>> link_buf{};
                detail::writeField<u8>(link_buf.ptr(), 0x00, 0u);
                detail::writeField<u32>(link_buf.ptr(), 0x04, 0u);
                detail::writeField<u8>(link_buf.ptr(), 0x08, 0u);

                void* life = detail::vcallAt<void*>(actor, 0xe8, 0x3fc);
                for (u32 idx = 0u; idx < 2u; ++idx) {
                    const u32 key = botw::abi::call<u32>(0x0247fdf4u, idx);
                    void* slot =
                        botw::abi::call<void*>(0x031271f0u, detail::addOffset(actor, 0xbf0), key);
                    const u32 link_res = resolveActorLink(slot, link_buf.ptr());
                    if (link_res == 0u)
                        continue;

                    if (botw::abi::call<u32>(0x030e0f04u, link_buf.ptr()) != 0u) {
                        botw::GuestLocal<sead::SafeString> needle(
                            detail::globalPtr<const char>(0x1014e5b8u));
                        const auto* target_name =
                            botw::abi::call<const sead::SafeString*>(0x030e0578u, link_buf.ptr());
                        if (safeStringContains(target_name, needle.ptr())) {
                            void* model_mgr = detail::readPtr(actor, 0x330);
                            if (model_mgr != nullptr) {
                                botw::GuestLocal<sead::SafeString> bone_name(
                                    detail::globalPtr<const char>(0x1014e5b0u));
                                const s32 packed =
                                    botw::abi::call<s32>(0x03985f28u, model_mgr, bone_name.ptr());
                                const s32 hi = packed >> 16;
                                const s32 lo = static_cast<s16>(packed & 0xffff);
                                if (hi != -1 && lo != -1) {
                                    void* model = nullptr;
                                    if (static_cast<u32>(hi) <
                                        detail::readField<u32>(model_mgr, 0x1c)) {
                                        model = detail::readPtr(detail::readPtr(model_mgr, 0x24),
                                                                hi * 4);
                                    }
                                    detail::vcallAt<void>(detail::readPtr(model, 0x00), 0x74, 0x74,
                                                          mtx_buf.ptr(), lo);
                                }
                            }
                            botw::abi::call<void>(0x030e0e24u, link_buf.ptr(), mtx_buf.ptr(), 0u,
                                                  0u, 0u, 0u, 7u, 0xffffffffu);
                            botw::abi::call<void>(0x02b54c7cu, actor, 0u);
                            if (life != nullptr) {
                                sendLifeDamageReq(life, link_buf.ptr());
                            }
                        }
                    }
                }
                botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
            }
        }
    }

    botw::abi::call<void>(0x025e7950u, this);
    botw::abi::call<void>(0x0288ad24u, this);

    if (botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0x12ad8456u) != 0u) {
        s32 count = botw::abi::call<s32>(0x0294ca64u, detail::ptrOf(mActor));
        for (s32 i = 0; i < count; ++i) {
            const u8 mask = static_cast<u8>(1u << (static_cast<u32>(i) & 0x3fu));
            if ((detail::readField<u8>(this, 0x1a4) & mask) != 0u &&
                botw::abi::call<u32>(0x0294d734u, detail::ptrOf(mActor), static_cast<u32>(i)) ==
                    0u) {
                detail::writeField<u8>(this, 0x1a4,
                                       static_cast<u8>(detail::readField<u8>(this, 0x1a4) & ~mask));
                void* cur_actor = detail::ptrOf(mActor);
                ensureActorRttiInit(0x10488d50u, 0x1048a3b0u, 0x1014e530u);
                if (cur_actor != nullptr &&
                    detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x1048a3b0u)) !=
                        0u &&
                    cur_actor != nullptr) {
                    botw::abi::call<void>(0x024814e0u, cur_actor, static_cast<u32>(i));
                }
            }
            count = botw::abi::call<s32>(0x0294ca64u, detail::ptrOf(mActor));
        }
    }
}

bool SandwormRRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d890u, 0x1048d894u, 0x1014e4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014e458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014e448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014e438u>>(type);
}

BOTW_EXPORT(0x0288a680, &SandwormRRoot::construct);
BOTW_EXPORT(0x0288af64, &SandwormRRoot::calc_);
BOTW_EXPORT(0x0288b708, &SandwormRRoot::loadParams_);

BOTW_EXPORT(0x0288c3d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288c58c, &SandwormRRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
