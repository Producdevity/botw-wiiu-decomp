// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSnowBallNormal.h"

namespace uking::ai {

void SnowBallNormal::loadParams_() {
    botw::abi::call<void>(0x02614fc8u, this); // uking::ai::FixableLiftable::loadParams_
    getStaticParam(&mScaleRate_s, "ScaleRate");
    getStaticParam(&mScaleMax_s, "ScaleMax");
    getStaticParam(&mCarryScaleLimit_s, "CarryScaleLimit");
    getStaticParam(&mSendSignalLinearVelTh_s, "SendSignalLinearVelTh");
    getStaticParam(&mSendSignalScaleTh_s, "SendSignalScaleTh");
    getStaticParam(&mScaleMin_s, "ScaleMin");
    getStaticParam(&mDeleteUnderWaterDepth_s, "DeleteUnderWaterDepth");
    getStaticParam(&mMaxImpulseMassRate_s, "MaxImpulseMassRate");
    getStaticParam(&mAttReturnOnOffset_s, "AttReturnOnOffset");
    getStaticParam(&mScaleIncreaseDistance_s, "ScaleIncreaseDistance");
    getStaticParam(&mItemDropSetScaleOffset_s, "ItemDropSetScaleOffset");
    getStaticParam(&mItemDropDeleteScaleOffset_s, "ItemDropDeleteScaleOffset");
    getStaticParam(&mMinImpulseRatio_s, "MinImpulseRatio");
}

BOTW_EXPORT(0x028ea174, &SnowBallNormal::loadParams_);

} // namespace uking::ai
