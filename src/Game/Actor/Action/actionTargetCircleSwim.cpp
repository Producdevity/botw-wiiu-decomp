// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTargetCircleSwim.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TargetCircleSwim::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abb4u, 0x1048abb8u, 0x100b029cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e0u, 0x104892e4u, 0x100b028cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b027cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b026cu>>(type);
}

void TargetCircleSwim::loadParams_() {
    botw::abi::call<void>(0x0241ef88u, this);
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
}

void TargetCircleSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0241e5c0u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100b02b0u), 0u, 0u, 0u, -1.0f);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b6157cu, detail::fieldPtr(this, 0x70), res_1);
}

void TargetCircleSwim::leave_() {
    botw::abi::call<void>(0x0241ef84u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x70), res_1);
}

BOTW_EXPORT(0x0241fd44, &TargetCircleSwim::enter_);
BOTW_EXPORT(0x0241fda8, &TargetCircleSwim::leave_);
BOTW_EXPORT(0x0241fde8, &TargetCircleSwim::loadParams_);
BOTW_EXPORT(0x02420114, &TargetCircleSwim::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
