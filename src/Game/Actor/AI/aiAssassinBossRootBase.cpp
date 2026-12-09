// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossRootBase.h"

namespace uking::ai {

void AssassinBossRootBase::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mChangeModeLifeRatio_s, "ChangeModeLifeRatio");
    getStaticParam(&mRockBallDamage_s, "RockBallDamage");
}

bool AssassinBossRootBase::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025e7548u, this, heap);
}

bool AssassinBossRootBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b438u, 0x1048b43cu, 0x100cf170u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100cf108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cf0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cf080u>>(type);
}

BOTW_EXPORT(0x024f6a10, &AssassinBossRootBase::loadParams_);

BOTW_EXPORT(0x024f5ed4, &AssassinBossRootBase::init_);
BOTW_EXPORT(0x024f7de4, &AssassinBossRootBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
