#include "Game/Actor/AI/aiSandwormRoot.h"

#include <array>
#include <bit>

#include "Game/Actor/AI/aiGuest.h"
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
        ensureActorRttiInit(0x10485cd8u, 0x10485cdcu, 0x1014e0e0u);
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

SandwormRoot* SandwormRoot::construct(SandwormRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SandwormRoot*>(kOperatorNew, 0x1a0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    fieldAt<be<u32>>(self, 0x130u) = 0u;
    fieldAt<be<u32>>(self, 0x134u) = 0u;
    self->mVtable = gptr<const void>::from_raw(0x1014e2acu);

    fieldAt<be<u32>>(self, 0x158u) = 0x1014e0f0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x138u);
    fieldAt<be<u32>>(self, 0x144u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x148u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x14cu) = 0u;
    fieldAt<be<u32>>(self, 0x150u) = 0u;
    fieldAt<u8>(self, 0x154u) = 0u;
    fieldAt<be<u32>>(self, 0x158u) = 0x1014e1b8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x15cu);
    fieldAt<be<u32>>(self, 0x168u) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const be<u32> val_e1ec = botw::global_at<be<u32>, 0x1014e1ecu>();
    fieldAt<be<u32>>(self, 0x16cu) = actor_raw;
    fieldAt<be<u32>>(self, 0x170u) = val_e1ec;
    fieldAt<be<u32>>(self, 0x174u) = val_e1ec;
    fieldAt<be<u32>>(self, 0x178u) = val_e1ec;

    for (u32 off = 0x17cu; off < 0x18cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x18cu) = 0x1014e110u;
    fieldAt<be<u32>>(self, 0x18cu) = 0x1014e284u;
    fieldAt<be<u32>>(self, 0x190u) = botw::global_at<be<u32>, 0x1014e1f0u>();

    fieldAt<be<u32>>(self, 0x194u) = 0x101af4e8u;
    fieldAt<be<u32>>(self, 0x198u) = botw::global_at<be<u32>, 0x1014e1f4u>();
    fieldAt<be<u32>>(self, 0x19cu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool SandwormRoot::handleMessage_(const ksys::Message* message) {
    const u32* type_ptr = detail::vcallAt<const u32*>(message, 0x00, 0x24);
    const u32 msg_type = detail::readField<u32>(type_ptr, 0x00);
    void* msg_data = nullptr;
    if (msg_type != 0x08000042u ||
        (msg_data = detail::vcallAt<void*>(message, 0x00, 0x2c)) == nullptr) {
        return botw::abi::call<bool>(0x025e85f0u, this, message);
    }

    void* msg_lock = detail::addOffset(msg_data, 0x0c);
    acquireGuestSpinLock(msg_lock);
    botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(this, 0x15c), msg_data);
    botw::abi::call<void>(0x04005140u);
    releaseGuestSpinLock(msg_lock);

    detail::writeField<u8>(this, 0x154, 1u);
    const void* payload = detail::vcallAt<const void*>(message, 0x00, 0x14);
    detail::copyWords(detail::fieldPtr(this, 0x144), payload, 4u);

    botw::abi::call<void>(0x02b54c7cu, detail::ptrOf(mActor), 0u);
    void* life = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (life != nullptr) {
        botw::GuestLocal<detail::LocalStorage<0x0c>> link_buf{};
        detail::writeField<u8>(link_buf.ptr(), 0x00, 0u);
        detail::writeField<u32>(link_buf.ptr(), 0x04, 0u);
        detail::writeField<u8>(link_buf.ptr(), 0x08, 0u);

        const u32 link_res = resolveActorLink(detail::fieldPtr(this, 0x15c), link_buf.ptr());
        if (link_res != 0u) {
            sendLifeDamageReq(life, link_buf.ptr());
        }
        botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
    }
    return true;
}

void SandwormRoot::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x0294e318u, actor) == 0u &&
        botw::abi::call<u32>(0x02b53ef4u, actor) != 0u) {
        botw::abi::call<void>(0x02b53f80u, actor);
    }

    ensureActorRttiInit(0x10488d50u, 0x1048a3b0u, 0x1014e1a8u);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x1048a3b0u)) != 0u &&
        actor != nullptr) {
        botw::abi::call<void>(0x02480da0u, actor);
    }

    const f32 zero = detail::readGlobal<f32>(0x1014e224u);
    if (detail::readField<u8>(this, 0x154) != 0u) {
        botw::abi::call<void>(0x02b53f80u, actor);
        detail::writeField<u8>(this, 0x154, 0u);
        botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x138));
        detail::vcallAt<void>(detail::fieldPtr(this, 0x138), 0x20, 0x1c);
        if (!(detail::readField<f32>(this, 0x170) > zero)) {
            const u32 val_28 = detail::readGlobal<u32>(0x1014e228u);
            const u32 val_00 = detail::readGlobal<u32>(0x1014e200u);
            detail::writeField<u32>(this, 0x170, val_28);
            detail::writeField<u32>(this, 0x174, val_28);
            detail::writeField<u32>(this, 0x178, val_00);
        }
    } else if (detail::readField<f32>(this, 0x170) > zero) {
        botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x16c));
        if (!(detail::readField<f32>(this, 0x170) > zero)) {
            ensureActorRttiInit(0x104867bcu, 0x104867b8u, 0x1014e198u);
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
                            detail::globalPtr<const char>(0x1014e234u));
                        const auto* target_name =
                            botw::abi::call<const sead::SafeString*>(0x030e0578u, link_buf.ptr());
                        if (safeStringContains(target_name, needle.ptr())) {
                            void* model_mgr = detail::readPtr(actor, 0x330);
                            if (model_mgr != nullptr) {
                                botw::GuestLocal<sead::SafeString> bone_name(
                                    detail::globalPtr<const char>(0x1014e22cu));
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
    botw::abi::call<void>(0x0288903cu, this);
}

bool SandwormRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d880u, 0x1048d884u, 0x1014e138u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014e0d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014e0c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014e0b0u>>(type);
}

BOTW_EXPORT(0x02888a28, &SandwormRoot::construct);
BOTW_EXPORT(0x0288927c, &SandwormRoot::calc_);
BOTW_EXPORT(0x0288a3cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288a408, &aiPostLeave);
BOTW_EXPORT(0x0288a580, &SandwormRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
