// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class CustomDuckingStartAction : public act::ai::ActionBase {
  public:
    void loadParams_();

    gptr<const be<f32>> mVolume;
    gptr<const be<f32>> mFadeOutSec;
    gptr<const be<f32>> mFadeInSec;
    gptr<const be<f32>> mStartDelaySec;
    sead::SafeString mTargetGroups;
    sead::SafeString mExceptGroups;
};
BOTW_CHECK_OFFSET(CustomDuckingStartAction, mVolume, 0x10);
BOTW_CHECK_OFFSET(CustomDuckingStartAction, mFadeOutSec, 0x14);
BOTW_CHECK_OFFSET(CustomDuckingStartAction, mFadeInSec, 0x18);
BOTW_CHECK_OFFSET(CustomDuckingStartAction, mStartDelaySec, 0x1c);
BOTW_CHECK_OFFSET(CustomDuckingStartAction, mTargetGroups, 0x20);
BOTW_CHECK_OFFSET(CustomDuckingStartAction, mExceptGroups, 0x28);

void CustomDuckingStartAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    const auto load_f32 = [this](gptr<const be<f32>>* out, u32 key_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::GuestLocal<gptr<const be<f32>>> default_val(
            botw::abi::call<const be<f32>*>(kGetDefaultFloat));
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x034fe2e4u;
        getDynamicParamImpl<0x034fe570u, false>(out, key.ptr(), pmf.ptr(), default_val.ptr());
    };
    const auto load_str = [this](sead::SafeString* out, u32 key_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
        getDynamicParamImpl<0x034fe3c0u, true>(out, key.ptr(), pmf.ptr(), default_val);
    };

    load_f32(&mVolume, 0x102d10c8u);
    load_f32(&mFadeOutSec, 0x102d10ecu);
    load_f32(&mFadeInSec, 0x102d10d0u);
    load_f32(&mStartDelaySec, 0x102d10dcu);
    load_str(&mTargetGroups, 0x102d10f8u);
    load_str(&mExceptGroups, 0x102d1108u);
#endif
}

BOTW_EXPORT(0x034fdb64, &CustomDuckingStartAction::loadParams_);

} // namespace ksys::snd
