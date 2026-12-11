// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossNormalReaction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossNormalReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, this, params);
    if (auto* dmg = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u))
        virtualCall<void>(dmg, 0x1cu, 10u, 0u, mField48);
    mField6d = 0u;
    *rawPtr(mPriestBossUrbosasFuryEShock_a) = false;
}

void PriestBossNormalReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsUseQuickRecover_s, "IsUseQuickRecover");
    getAITreeVariable(&mPriestBossUrbosasFuryEShock_a, "PriestBossUrbosasFuryEShock");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossNormalReaction::init_(sead::Heap* heap) { return true; }

bool PriestBossNormalReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d4bcu, 0x1048d4c0u, 0x101412e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x10141290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10141280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10141270u>>(type);
}

BOTW_EXPORT(0x02833578, &PriestBossNormalReaction::enter_);
BOTW_EXPORT(0x02833aec, &PriestBossNormalReaction::loadParams_);

BOTW_EXPORT(0x02833570, &PriestBossNormalReaction::init_);
BOTW_EXPORT(0x02834020, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02834070, &PriestBossNormalReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
