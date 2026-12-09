// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAttentionAI.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NPCAttentionAI::loadParams_() {
    getStaticParam(&mDurationTime_s, "DurationTime");
    getStaticParam(&mTurnAngleDiff_s, "TurnAngleDiff");
    getStaticParam(&mIsUseSight_s, "IsUseSight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool NPCAttentionAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce0cu, 0x1048ce10u, 0x1012d568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d548u>>(type);
}

BOTW_EXPORT(0x02790138, &NPCAttentionAI::loadParams_);

BOTW_EXPORT(0x0278fdd8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02790690, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027906d8, &NPCAttentionAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
