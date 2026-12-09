// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterDepthMoveBase.h"

namespace uking::action {

void WaterDepthMoveBase::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mWaterFloatRadius_s, "WaterFloatRadius");
    getStaticParam(&mWaterFloatCycleTime_s, "WaterFloatCycleTime");
    getStaticParam(&mASName_s, "ASName");
}

bool WaterDepthMoveBase::init_(sead::Heap* heap) { return true; }

bool WaterDepthMoveBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af2cu, 0x1048af30u, 0x100ba948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba928u>>(type);
}

BOTW_EXPORT(0x0245ae00, &WaterDepthMoveBase::loadParams_);

BOTW_EXPORT(0x0245a998, &WaterDepthMoveBase::init_);
BOTW_EXPORT(0x0245bb0c, &WaterDepthMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
