// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class EnvSeEmitPointRootAI {
  public:
    static constexpr u32 kGetMapUnitParamString = 0x030e9be0u;

    void loadParams_();

    BOTW_PAD(0x00, 0x20);
    gptr<const char> mSoundName;
    gptr<const char> mEmitType;
};
BOTW_CHECK_OFFSET(EnvSeEmitPointRootAI, mSoundName, 0x20);
BOTW_CHECK_OFFSET(EnvSeEmitPointRootAI, mEmitType, 0x24);

void EnvSeEmitPointRootAI::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key0(sead::SafeString::fromGuestAddr(0x102d40acu));
    botw::abi::call<void>(kGetMapUnitParamString, this, &mSoundName, key0.ptr());
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102d40c4u));
    botw::abi::call<void>(kGetMapUnitParamString, this, &mEmitType, key1.ptr());
#endif
}

BOTW_EXPORT(0x0350f1fc, &EnvSeEmitPointRootAI::loadParams_);

} // namespace ksys::snd
