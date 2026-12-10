// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class EventBgmStopAction : public act::ai::ActionBase {
  public:
    void loadParams_();

    gptr<const be<f32>> mFadeSec;
    sead::SafeString mBgmName;
};
BOTW_CHECK_OFFSET(EventBgmStopAction, mFadeSec, 0x10);
BOTW_CHECK_OFFSET(EventBgmStopAction, mBgmName, 0x14);

void EventBgmStopAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1aa8u));
        botw::GuestLocal<gptr<const be<f32>>> default_val(
            botw::abi::call<const be<f32>*>(kGetDefaultFloat));
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x03501c20u;
        getDynamicParamImpl<0x03501eacu, false>(&mFadeSec, key.ptr(), pmf.ptr(), default_val.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1ab0u));
        const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
        getDynamicParamImpl<0x03501cfcu, true>(&mBgmName, key.ptr(), pmf.ptr(), default_val);
    }
#endif
}

BOTW_EXPORT(0x03501954, &EventBgmStopAction::loadParams_);

} // namespace ksys::snd
