// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossReaction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SiteBossReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsChangeEffectiveDamage_s, "IsChangeEffectiveDamage");
}

bool SiteBossReaction::init_(sead::Heap* heap) { return true; }

bool SiteBossReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db3cu, 0x1048db38u, 0x101574e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x101574d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101574c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101574b4u>>(type);
}

BOTW_EXPORT(0x028c0f50, &SiteBossReaction::loadParams_);

BOTW_EXPORT(0x028bf738, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028bf78c, &SiteBossReaction::init_);
BOTW_EXPORT(0x028c194c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028c1994, &SiteBossReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
