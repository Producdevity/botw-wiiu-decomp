// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class EnvSeEmitPointRootAI {
  public:
    static constexpr u32 kGetMapUnitParamString = 0x030e9be0u;

    static void destroy(EnvSeEmitPointRootAI* self, s32 flags);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    BOTW_PAD(0x00, 0x20);
    gptr<const be<f32>> mStartTime;
    gptr<const be<f32>> mEndTime;
};
BOTW_CHECK_OFFSET(EnvSeEmitPointRootAI, mStartTime, 0x20);
BOTW_CHECK_OFFSET(EnvSeEmitPointRootAI, mEndTime, 0x24);

void EnvSeEmitPointRootAI::destroy(EnvSeEmitPointRootAI* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x037b7d90u, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)self;
    (void)flags;
#endif
}

void EnvSeEmitPointRootAI::calc_() {
#if BOTW_GUEST_LAYOUT
    const f32 cur_time = botw::abi::call<f32>(0x0350ed7cu, this);
    botw::GuestLocal<sead::SafeString> play_name(sead::SafeString::fromGuestAddr(0x102d409cu));
    if (botw::abi::call<bool>(0x037b82e8u, this, play_name.ptr())) {
        const f32 margin = *botw::guest_to_host<const be<f32>>(0x102d4098u);
        if (!(static_cast<f32>(*mStartTime) + margin > cur_time) &&
            !(cur_time > static_cast<f32>(*mEndTime) - margin)) {
            botw::abi::call<void>(0x0350ef50u, this);
        }
    } else {
        botw::GuestLocal<sead::SafeString> stop_name(sead::SafeString::fromGuestAddr(0x102d40a4u));
        if (botw::abi::call<bool>(0x037b82e8u, this, stop_name.ptr())) {
            if (cur_time < static_cast<f32>(*mStartTime) ||
                static_cast<f32>(*mEndTime) < cur_time) {
                botw::abi::call<void>(0x0350f024u, this);
            }
        }
    }
#endif
}

void EnvSeEmitPointRootAI::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key0(sead::SafeString::fromGuestAddr(0x102d40acu));
    botw::abi::call<void>(kGetMapUnitParamString, this, &mStartTime, key0.ptr());
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102d40c4u));
    botw::abi::call<void>(kGetMapUnitParamString, this, &mEndTime, key1.ptr());
#endif
}

bool EnvSeEmitPointRootAI::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    const auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtbl_addr) -> bool {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        auto* info = botw::guest_to_host<be<u32>>(info_addr);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *info = vtbl_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x10490198u, 0x104940e0u, 0x102d4050u))
        return true;
    if (check_rtti(0x10485ed8u, 0x10486e88u, 0x102d4040u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d4030u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350ed20, &EnvSeEmitPointRootAI::destroy);
BOTW_EXPORT(0x0350f0d4, &EnvSeEmitPointRootAI::calc_);
BOTW_EXPORT(0x0350f1fc, &EnvSeEmitPointRootAI::loadParams_);
BOTW_EXPORT(0x0350f384, &EnvSeEmitPointRootAI::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
