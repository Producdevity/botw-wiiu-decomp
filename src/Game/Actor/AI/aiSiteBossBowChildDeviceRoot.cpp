// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowChildDeviceRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SiteBossBowChildDeviceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dad8u, 0x1048dadcu, 0x1015509cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015508cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015507cu>>(type);
}

bool SiteBossBowChildDeviceRoot::init_(sead::Heap* heap) { return true; }

void SiteBossBowChildDeviceRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = rawPtr(mActor);
    if (void* phys1 = rawPtr(fieldAt<gptr<void>>(actor, 0xF4))) {
        botw::abi::call<void>(0x03487920u, phys1);
        botw::abi::call<void>(0x0348cfa4u, phys1, 0.0f);
        actor = rawPtr(mActor);
    }
    if (void* phys2 = rawPtr(fieldAt<gptr<void>>(actor, 0xF8)))
        botw::abi::call<void>(0x03487920u, phys2);

    botw::GuestCString wait_battle("Wait_Battle");
    botw::abi::call<void>(0x037b8798u, this, wait_battle.cstr(), 1, 1, 0);
    aiChangeChildRaw(this, rodataStr<0x101550d4u>("生成待機"));

    fieldAt<be<bool>>(this, 0x32) = false;
    fieldAt<be<s32>>(this, 0x40) = 7;
    fieldAt<be<s32>>(this, 0x44) = 7;
    botw::abi::call<void>(0x0383ec68u, rawPtr(mActor), 25, 0, 0);

    if (void* eff = virtualCall<void*>(rawPtr(mActor), 0xE8u, 96)) {
        botw::abi::call<void>(0x03195b04u, eff);
        botw::abi::call<void>(0x03198230u, eff, 1);
    }

    fieldAt<be<f32>>(this, 0x60) = 300.0f;
    fieldAt<be<s32>>(this, 0x2C) = *mCount_m;
    fieldAt<be<f32>>(this, 0x68) = -1.0f;
    fieldAt<be<f32>>(this, 0x64) = 300.0f;
    fieldAt<be<f32>>(this, 0x6C) = *mXRotateSpeed_s;
    botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(this, 0x48),
                          &fieldAt<u8>(rawPtr(mActor), 0x4B4));
}

void SiteBossBowChildDeviceRoot::leave_() {}

void SiteBossBowChildDeviceRoot::loadParams_() {
    getStaticParam(&mXRotateSpeed_s, "XRotateSpeed");
    getStaticParam(&mSlowRate_s, "SlowRate");
    getMapUnitParam(&mCount_m, "Count");
}

BOTW_EXPORT(0x028af854, &SiteBossBowChildDeviceRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028acaec, &SiteBossBowChildDeviceRoot::init_);
BOTW_EXPORT(0x028acaf4, &SiteBossBowChildDeviceRoot::enter_);
BOTW_EXPORT(0x028aeb04, &SiteBossBowChildDeviceRoot::leave_);
BOTW_EXPORT(0x028aeb08, &SiteBossBowChildDeviceRoot::loadParams_);
} // namespace uking::ai
