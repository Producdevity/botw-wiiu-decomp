// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiHorseRiddenByEnemyAI.h"

namespace uking::ai {

bool HorseRiddenByEnemyAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901d0u, 0x10492d88u, 0x102aa6c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa6b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa6a0u>>(type);
}

bool HorseRiddenByEnemyAI::init_(sead::Heap* heap) { return true; }

void HorseRiddenByEnemyAI::loadParams_() {
    getStaticParam(&mAngryASPeriods_s, "AngryASPeriods");
    getStaticParam(&mFramesRetryNormalActionAtFailed_s, "FramesRetryNormalActionAtFailed");
}

BOTW_EXPORT(0x032dc2ec, &HorseRiddenByEnemyAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032da704, &HorseRiddenByEnemyAI::init_);
BOTW_EXPORT(0x032db824, &HorseRiddenByEnemyAI::loadParams_);

} // namespace uking::ai
