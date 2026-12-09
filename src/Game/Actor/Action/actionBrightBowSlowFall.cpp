// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBrightBowSlowFall.h"

namespace uking::action {

bool BrightBowSlowFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487aecu, 0x10487ae8u, 0x10028550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028530u>>(type);
}

bool BrightBowSlowFall::init_(sead::Heap* heap) { return true; }

void BrightBowSlowFall::loadParams_() {
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mFloatWaveCycle_s, "FloatWaveCycle");
    getStaticParam(&mFloatWaveWidth_s, "FloatWaveWidth");
    getStaticParam(&mFloatHeight_s, "FloatHeight");
    getStaticParam(&mFloatSpring_s, "FloatSpring");
    getStaticParam(&mFloatDamper_s, "FloatDamper");
    getStaticParam(&mFallBrakeHeight_s, "FallBrakeHeight");
    getStaticParam(&mFallBrake_s, "FallBrake");
    getStaticParam(&mAttractionRange_s, "AttractionRange");
    getStaticParam(&mAttractionRate_s, "AttractionRate");
    getStaticParam(&mTailEffectKeyName_s, "TailEffectKeyName");
    getStaticParam(&mInitRotate_s, "InitRotate");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
}

BOTW_EXPORT(0x0212f3d8, &BrightBowSlowFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0212e5d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212e624, &BrightBowSlowFall::init_);
BOTW_EXPORT(0x0212f110, &BrightBowSlowFall::loadParams_);

} // namespace uking::action
