// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCReaction.h"

namespace uking::ai {

void NPCReaction::loadParams_() {
    getDynamicParam(&mReactionId_d, "ReactionId");
    getDynamicParam(&mIsReceiveInterest2_d, "IsReceiveInterest2");
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mGazeASName_d, "GazeASName");
    getDynamicParam(&mStaggerDir_d, "StaggerDir");
}

void NPCReaction::leave_() {}

bool NPCReaction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce88u, 0x1048ce8cu, 0x101302c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101302b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101302a0u>>(type);
}

BOTW_EXPORT(0x027b3c60, &NPCReaction::loadParams_);

BOTW_EXPORT(0x027b374c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b3c5c, &NPCReaction::leave_);
BOTW_EXPORT(0x027b4d38, &NPCReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
