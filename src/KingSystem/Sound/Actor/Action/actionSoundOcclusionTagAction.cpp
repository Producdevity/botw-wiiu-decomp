// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class SoundOcclusionTagAction {
  public:
    static constexpr u32 kGetMapUnitParamString = 0x030e9be0u;

    void loadParams_();

    BOTW_PAD(0x00, 0x24);
    sead::SafeString mTagName;
};
BOTW_CHECK_OFFSET(SoundOcclusionTagAction, mTagName, 0x24);

void SoundOcclusionTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d34fcu));
    botw::abi::call<void>(kGetMapUnitParamString, this, &mTagName, key.ptr());
#endif
}

BOTW_EXPORT(0x0350b168, &SoundOcclusionTagAction::loadParams_);

} // namespace ksys::snd
