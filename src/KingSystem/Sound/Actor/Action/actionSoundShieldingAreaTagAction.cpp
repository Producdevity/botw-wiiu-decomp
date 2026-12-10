// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class SoundShieldingAreaTagAction {
  public:
    static constexpr u32 kGetMapUnitParam0 = 0x030ea03cu;
    static constexpr u32 kGetMapUnitParam1 = 0x030ea0ccu;

    void loadParams_();

    BOTW_PAD(0x00, 0x1c);
    gptr<const f32> mAttenuation;
    gptr<const s32> mPriority;
};
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mAttenuation, 0x1c);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mPriority, 0x20);

void SoundShieldingAreaTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key0(sead::SafeString::fromGuestAddr(0x102d3b98u));
    botw::abi::call<void>(kGetMapUnitParam0, this, &mAttenuation, key0.ptr());
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102d3ba8u));
    botw::abi::call<void>(kGetMapUnitParam1, this, &mPriority, key1.ptr());
#endif
}

BOTW_EXPORT(0x0350dc64, &SoundShieldingAreaTagAction::loadParams_);

} // namespace ksys::snd
