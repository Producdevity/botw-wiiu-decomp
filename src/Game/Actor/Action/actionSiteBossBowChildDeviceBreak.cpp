// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowChildDeviceBreak.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SiteBossBowChildDeviceBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6c0u, 0x1048a6bcu, 0x100a04dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a04ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a04bcu>>(type);
}

bool SiteBossBowChildDeviceBreak::init_(sead::Heap* heap) { return true; }

void SiteBossBowChildDeviceBreak::leave_() {}

void SiteBossBowChildDeviceBreak::loadParams_() {
    getStaticParam(&mReactionTime_s, "ReactionTime");
    getStaticParam(&mIsDelete_s, "IsDelete");
}

void SiteBossBowChildDeviceBreak::calc_() {
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x18));
    f32 fval_1 = detail::readField<f32>(this, 0x18);
    if (fval_1 > 1.1920929e-07f) {
        if (fval_1 > 5.0f) {
            return;
        }
        u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x03197c64u, res_2);
        return;
    } else {
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_3 == 0) {
            botw::abi::call<void>(0x0378a24cu, detail::ptrOf(mActor), 0u);
            detail::setFinished(this);
            return;
        }
        botw::abi::call<void>(0x03485f68u, val_3);
        botw::abi::call<void>(0x0378a24cu, detail::ptrOf(mActor), 0u);
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x023be7a0, &SiteBossBowChildDeviceBreak::calc_);
BOTW_EXPORT(0x023be9c0, &SiteBossBowChildDeviceBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023be594, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023be5e8, &SiteBossBowChildDeviceBreak::init_);
BOTW_EXPORT(0x023be854, &SiteBossBowChildDeviceBreak::leave_);
BOTW_EXPORT(0x023be858, &SiteBossBowChildDeviceBreak::loadParams_);

} // namespace uking::action
