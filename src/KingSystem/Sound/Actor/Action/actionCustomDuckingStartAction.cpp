// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class CustomDuckingStartAction : public act::ai::ActionBase {
  public:
    static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
    static constexpr u32 kStartCustomDucking = 0x03575244u;
    static constexpr u32 kSoundMgrInstance = 0x1047c390u;

    bool oneShot_();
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

bool CustomDuckingStartAction::oneShot_() {
#if BOTW_GUEST_LAYOUT
    struct DuckingArg {
        sead::SafeString target_groups;
        sead::SafeString except_groups;
        be<f32> volume;
        be<f32> fade_out_sec;
        be<f32> fade_in_sec;
        be<f32> start_delay_sec;
    };
    BOTW_CHECK_SIZE(DuckingArg, 0x20);
    botw::GuestLocal<DuckingArg> arg;
    arg->target_groups = sead::SafeString::fromGuestAddr(0x10263a00u);
    arg->except_groups = sead::SafeString::fromGuestAddr(0x10263a00u);
    botw::abi::call<void>(kSafeStringCopy, &arg->target_groups, &mTargetGroups);
    botw::abi::call<void>(kSafeStringCopy, &arg->except_groups, &mExceptGroups);
    arg->volume = *mVolume;
    arg->fade_out_sec = *mFadeOutSec;
    arg->fade_in_sec = *mFadeInSec;
    arg->start_delay_sec = *mStartDelaySec;

    auto* snd_mgr = botw::guest_to_host<gptr<u8>>(kSoundMgrInstance)->get();
    void* ducking_mgr = reinterpret_cast<gptr<void>*>(snd_mgr + 0x4c)->get();
    botw::abi::call<void>(kStartCustomDucking, ducking_mgr, arg.ptr());
    return true;
#else
    return true;
#endif
}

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

BOTW_EXPORT(0x034fdab4, &CustomDuckingStartAction::oneShot_);
BOTW_EXPORT(0x034fdb64, &CustomDuckingStartAction::loadParams_);

} // namespace ksys::snd
