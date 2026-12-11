// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class FrontierSpotBgmTriggerAction : public act::ai::ActionBase {
  public:
    static FrontierSpotBgmTriggerAction* construct(FrontierSpotBgmTriggerAction* self,
                                                   const void* param);
    static void destroy(FrontierSpotBgmTriggerAction* self, s32 flags);
    bool init_(void* heap);
    void enter_();
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    sead::SafeString mBgmName;
    gptr<const be<f32>> mFadeInSec;
    gptr<const be<bool>> mIsUseArea;
    sead::SafeString mAreaName;
    sead::SafeString mOptionName;
    gptr<void> mBgmTrigger;
};
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mBgmName, 0x10);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mFadeInSec, 0x18);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mIsUseArea, 0x1c);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mAreaName, 0x20);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mOptionName, 0x28);
BOTW_CHECK_OFFSET(FrontierSpotBgmTriggerAction, mBgmTrigger, 0x30);

FrontierSpotBgmTriggerAction*
FrontierSpotBgmTriggerAction::construct(FrontierSpotBgmTriggerAction* self, const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<FrontierSpotBgmTriggerAction*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1c38u;
    self->mBgmName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mFadeInSec = nullptr;
    self->mIsUseArea = nullptr;
    self->mAreaName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mOptionName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mBgmTrigger = nullptr;
    return self;
#else
    (void)param;
    return self;
#endif
}

void FrontierSpotBgmTriggerAction::destroy(FrontierSpotBgmTriggerAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1c38u;
    if (self->mBgmTrigger) {
        botw::abi::call<void>(0x035487d8u, reinterpret_cast<u8*>(self->mBgmTrigger.get()) + 4);
        if (self->mBgmTrigger) {
            const u32 vtbl = *reinterpret_cast<const be<u32>*>(self->mBgmTrigger.get());
            const u32 dtor = *botw::guest_to_host<const be<u32>>(vtbl + 0x0cu);
            botw::abi::call<void>(dtor, self->mBgmTrigger.get(), 3);
        }
        self->mBgmTrigger = nullptr;
    }
    botw::abi::call<void>(0x030eb73cu, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool FrontierSpotBgmTriggerAction::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    auto* g = botw::guest_to_host<gptr<u8>>(0x1047f028u)->get();
    if (g[0x50] == 0)
        return true;
    auto* trigger = botw::abi::call<u8*>(0x0308e5a0u, 776u, heap, 4u);
    if (trigger) {
        botw::GuestLocal<be<s32>> mode(1);
        trigger = botw::abi::call<u8*>(0x03552e54u, trigger, mode.ptr());
    }
    mBgmTrigger = trigger;
    if (!trigger)
        return false;
    *reinterpret_cast<be<u32>*>(trigger + 0x2c0) =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(trigger + 0x2c0)) | 0x1000u;
    botw::GuestLocal<be<s32>> zero(0);
    botw::abi::call<void>(0x03553260u, mBgmTrigger.get(), heap, &mAreaName, zero.ptr(),
                          mActor.get());
    botw::abi::call<void>(0x0354879cu, reinterpret_cast<u8*>(mBgmTrigger.get()) + 4);
    return true;
#else
    (void)heap;
    return false;
#endif
}

void FrontierSpotBgmTriggerAction::enter_() {
#if BOTW_GUEST_LAYOUT
    if (!mBgmTrigger)
        return;
    void* mgr = botw::abi::call<void*>(0x035195f0u);
    if (mgr)
        botw::abi::call<void>(0x03517110u, mgr, mBgmTrigger.get());
#endif
}

void FrontierSpotBgmTriggerAction::calc_() {}

void FrontierSpotBgmTriggerAction::leave_() {
#if BOTW_GUEST_LAYOUT
    if (!mBgmTrigger)
        return;
    void* mgr = botw::abi::call<void*>(0x035195f0u);
    if (mgr)
        botw::abi::call<void>(0x035171ccu, mgr, mBgmTrigger.get());
#endif
}

bool FrontierSpotBgmTriggerAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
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
    if (check_rtti(0x1048fdb8u, 0x10494014u, 0x102d1be0u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d1bd0u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d1bc0u);
#else
    (void)type_info;
    return false;
#endif
}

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

BOTW_EXPORT(0x035021fc, &FrontierSpotBgmTriggerAction::destroy);
BOTW_EXPORT(0x03502298, &FrontierSpotBgmTriggerAction::init_);
BOTW_EXPORT(0x03502390, &FrontierSpotBgmTriggerAction::enter_);
BOTW_EXPORT(0x035023d8, &FrontierSpotBgmTriggerAction::calc_);
BOTW_EXPORT(0x035023dc, &FrontierSpotBgmTriggerAction::leave_);
BOTW_EXPORT(0x03502424, &FrontierSpotBgmTriggerAction::loadParams_);
BOTW_EXPORT(0x0350289c, &FrontierSpotBgmTriggerAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
