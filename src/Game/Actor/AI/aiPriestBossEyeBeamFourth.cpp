// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossEyeBeamFourth.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossEyeBeamFourth::loadParams_() {
    botw::abi::call<void>(0x028162a4u, this); // uking::ai::PriestBossEyeBeam::loadParams_
    getStaticParam(&mAtDirType_s, "AtDirType");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtType_s, "AtType");
    getStaticParam(&mAtShieldBreakPower_s, "AtShieldBreakPower");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mAtPowerReduce_s, "AtPowerReduce");
    getStaticParam(&mAtPower_s, "AtPower");
    getStaticParam(&mAtDamage_s, "AtDamage");
    getStaticParam(&mSearchEndAngle_s, "SearchEndAngle");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mFacePos_a, "FacePos");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossEyeBeamFourth::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02815934u, this, heap);
}

void PriestBossEyeBeamFourth::leave_() { botw::abi::call<void>(0x028160d4u, this); }

bool PriestBossEyeBeamFourth::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d338u, 0x1048d33cu, 0x1013d670u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d334u, 0x1048d330u, 0x1013d660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013d650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013d640u>>(type);
}

BOTW_EXPORT(0x02818328, &PriestBossEyeBeamFourth::loadParams_);

BOTW_EXPORT(0x02817718, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028154e0u>);
BOTW_EXPORT(0x0281776c, &PriestBossEyeBeamFourth::init_);
BOTW_EXPORT(0x02818324, &PriestBossEyeBeamFourth::leave_);
BOTW_EXPORT(0x02818b68, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02818bd8, &PriestBossEyeBeamFourth::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
