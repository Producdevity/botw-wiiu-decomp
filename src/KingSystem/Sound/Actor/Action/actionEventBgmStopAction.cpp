// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class EventBgmStopAction : public act::ai::ActionBase {
  public:
    static void destroy(EventBgmStopAction* self, s32 flags);
    bool oneShot_();
    bool init_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    gptr<const be<f32>> mFadeSec;
    sead::SafeString mBgmName;
};
BOTW_CHECK_OFFSET(EventBgmStopAction, mFadeSec, 0x10);
BOTW_CHECK_OFFSET(EventBgmStopAction, mBgmName, 0x14);

void EventBgmStopAction::destroy(EventBgmStopAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x030eb73cu, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool EventBgmStopAction::oneShot_() {
#if BOTW_GUEST_LAYOUT
    void* mgr = botw::abi::call<void*>(0x0351958cu);
    botw::abi::call<void>(0x035276bcu, mgr, &mBgmName, static_cast<f32>(*mFadeSec));
    return true;
#else
    return true;
#endif
}

bool EventBgmStopAction::init_() { return true; }

bool EventBgmStopAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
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
    if (check_rtti(0x1048fd5cu, 0x10494010u, 0x102d1a98u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d1a88u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d1a78u);
#else
    (void)type_info;
    return false;
#endif
}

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

BOTW_EXPORT(0x035018b8, &EventBgmStopAction::destroy);
BOTW_EXPORT(0x0350190c, &EventBgmStopAction::oneShot_);
BOTW_EXPORT(0x0350194c, &EventBgmStopAction::init_);
BOTW_EXPORT(0x03501954, &EventBgmStopAction::loadParams_);
BOTW_EXPORT(0x03502048, &EventBgmStopAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
