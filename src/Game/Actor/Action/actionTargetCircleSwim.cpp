// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTargetCircleSwim.h"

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

BOTW_EXPORT(0x0241fde8, &TargetCircleSwim::loadParams_);
BOTW_EXPORT(0x02420114, &TargetCircleSwim::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
