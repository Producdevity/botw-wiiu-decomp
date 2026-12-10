// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchWindmill.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwitchWindmill::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab2cu, 0x1048ab30u, 0x100aea68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aea58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aea48u>>(type);
}

void SwitchWindmill::loadParams_() {
    getStaticParam(&mSwRadTh_s, "SwRadTh");
    getStaticParam(&mSwRadAllowance_s, "SwRadAllowance");
    getStaticParam(&mRotAccel_s, "RotAccel");
    getStaticParam(&mMaxRotSpeed_s, "MaxRotSpeed");
    getStaticParam(&mTargetNodeName_s, "TargetNodeName");
}

bool SwitchWindmill::init_(sead::Heap* heap) {
    (void)heap;
    detail::writeField<f32>(this, 0xbc, 0.0f);
    detail::writeField<f32>(this, 0xc0, 0.0f);
    return true;
}

void SwitchWindmill::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x03124a4cu, detail::fieldPtr(this, 0x30), &mTargetNodeName_s);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x30), 0u);
    botw::abi::call<void>(0x0398863cu, detail::fieldPtr(this, 0x14), val_1, &mTargetNodeName_s);
}

void SwitchWindmill::leave_() {
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x30));
    botw::abi::call<void>(0x03988318u, detail::fieldPtr(this, 0x14));
}

BOTW_EXPORT(0x02418ea0, &SwitchWindmill::init_);
BOTW_EXPORT(0x02418eb8, &SwitchWindmill::enter_);
BOTW_EXPORT(0x02419244, &SwitchWindmill::leave_);
BOTW_EXPORT(0x02419488, &SwitchWindmill::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02419280, &SwitchWindmill::loadParams_);

} // namespace uking::action
