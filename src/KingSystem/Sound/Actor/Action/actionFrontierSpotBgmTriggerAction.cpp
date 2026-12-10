// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class FrontierSpotBgmTriggerAction : public act::ai::ActionBase {
  public:
    void loadParams_();

    sead::SafeString mBgmName;
    gptr<const be<f32>> mFadeInSec;
    gptr<const be<bool>> mIsUseArea;
    sead::SafeString mAreaName;
    sead::SafeString mOptionName;
};
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mBgmName, 0x10);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mFadeInSec, 0x18);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mIsUseArea, 0x1c);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mAreaName, 0x20);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mOptionName, 0x28);

void FrontierSpotBgmTriggerAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1bf0u));
        const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
        getDynamicParamImpl<0x035026e4u, true>(&mBgmName, key.ptr(), pmf.ptr(), default_val);
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1c18u));
        botw::abi::call<void>(kGetMapUnitParamFloat, this, &mFadeInSec, key.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1c00u));
        botw::abi::call<void>(kGetMapUnitParamBool, this, &mIsUseArea, key.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1bf0u));
        botw::abi::call<void>(kGetMapUnitParamString, this, &mAreaName, key.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1bf8u));
        botw::abi::call<void>(kGetMapUnitParamString, this, &mOptionName, key.ptr());
    }
#endif
}

BOTW_EXPORT(0x03502424, &FrontierSpotBgmTriggerAction::loadParams_);

} // namespace ksys::snd
