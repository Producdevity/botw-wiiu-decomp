// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

struct SoundShieldingHandle {
    BOTW_PAD(0x00, 0x228);
    be<f32> mAttenuation;
    BOTW_PAD(0x22c, 0x44);
    be<u8> mActive;
};
BOTW_CHECK_OFFSET(SoundShieldingHandle, mAttenuation, 0x228);
BOTW_CHECK_OFFSET(SoundShieldingHandle, mActive, 0x270);

class SoundShieldingAreaTagAction {
  public:
    static constexpr u32 kAreaActionBaseEnter = 0x0327eeccu;
    static constexpr u32 kAreaActionBaseCalc = 0x0327eed4u;
    static constexpr u32 kCheckShieldingHandle = 0x03580de8u;
    static constexpr u32 kIsInsideArea = 0x0350dbd8u;
    static constexpr u32 kGetMapUnitParam0 = 0x030ea03cu;
    static constexpr u32 kGetMapUnitParam1 = 0x030ea0ccu;

    void enter_();
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    BOTW_PAD(0x00, 0x1c);
    gptr<const f32> mAttenuation;
    gptr<const s32> mPriority;
    BOTW_PAD(0x24, 0x48);
    be<f32> mAttenuationValue;
    BOTW_PAD(0x70, 0x04);
    gptr<SoundShieldingHandle> mHandle;
};
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mAttenuation, 0x1c);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mPriority, 0x20);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mAttenuationValue, 0x6c);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mHandle, 0x74);

void SoundShieldingAreaTagAction::enter_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kAreaActionBaseEnter, this);
    if (botw::abi::call<s32>(kCheckShieldingHandle, mHandle.get()) == 0)
        mHandle->mActive = 1;
#endif
}

void SoundShieldingAreaTagAction::calc_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kAreaActionBaseCalc, this);
    if (botw::abi::call<bool>(kIsInsideArea, this))
        mHandle->mAttenuation = mAttenuationValue;
    else
        mHandle->mAttenuation = 0.0f;
#endif
}

void SoundShieldingAreaTagAction::leave_() { mHandle->mActive = 0; }

void SoundShieldingAreaTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key0(sead::SafeString::fromGuestAddr(0x102d3b98u));
    botw::abi::call<void>(kGetMapUnitParam0, this, &mAttenuation, key0.ptr());
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102d3ba8u));
    botw::abi::call<void>(kGetMapUnitParam1, this, &mPriority, key1.ptr());
#endif
}

bool SoundShieldingAreaTagAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtable_addr) {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        if (*guard == 0) {
            *guard = 1;
            *botw::guest_to_host<be<u32>>(info_addr) = vtable_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x10486d7cu, 0x104940d8u, 0x102d3b78u))
        return true;
    if (check_rtti(0x10486d78u, 0x10486e2cu, 0x102d3b68u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d3b58u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d3b48u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350db90, &SoundShieldingAreaTagAction::enter_);
BOTW_EXPORT(0x0350dbfc, &SoundShieldingAreaTagAction::calc_);
BOTW_EXPORT(0x0350dc54, &SoundShieldingAreaTagAction::leave_);
BOTW_EXPORT(0x0350dc64, &SoundShieldingAreaTagAction::loadParams_);
BOTW_EXPORT(0x0350de00, &SoundShieldingAreaTagAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
