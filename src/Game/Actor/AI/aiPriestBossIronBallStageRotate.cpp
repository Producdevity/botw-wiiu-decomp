// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossIronBallStageRotate.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossIronBallStageRotate::loadParams_() {
    botw::abi::call<void>(0x0282665cu, this); // uking::ai::PriestBossIronBall::loadParams_
    getStaticParam(&mIronBallSummonRadius_s, "IronBallSummonRadius");
    getStaticParam(&mIronBallSummonArchAngle_s, "IronBallSummonArchAngle");
    getStaticParam(&mIronBallSummonOffsetY_s, "IronBallSummonOffsetY");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossIronBallStageRotate::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02825cc0u, this, heap);
}

bool PriestBossIronBallStageRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d410u, 0x1048d414u, 0x1013fe58u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d3f8u, 0x1048d3fcu, 0x1013fe28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013fe18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013fe08u>>(type);
}

BOTW_EXPORT(0x0282b02c, &PriestBossIronBallStageRotate::loadParams_);

BOTW_EXPORT(0x0282af60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028249c8u>);
BOTW_EXPORT(0x0282afb4, &PriestBossIronBallStageRotate::init_);
BOTW_EXPORT(0x0282b814, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282b85c, &PriestBossIronBallStageRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
