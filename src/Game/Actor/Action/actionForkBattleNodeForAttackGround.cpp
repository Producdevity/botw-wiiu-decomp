// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkBattleNodeForAttackGround.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkBattleNodeForAttackGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048899cu, 0x10488998u, 0x1004f320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f300u>>(type);
}

bool ForkBattleNodeForAttackGround::init_(sead::Heap* heap) { return true; }

void ForkBattleNodeForAttackGround::loadParams_() {
    getStaticParam(&mIsOffsetFromBaseBone_s, "IsOffsetFromBaseBone");
    getStaticParam(&mAttackPosOffset_s, "AttackPosOffset");
}

BOTW_EXPORT(0x021f6fe0, &ForkBattleNodeForAttackGround::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021f692c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f6980, &ForkBattleNodeForAttackGround::init_);
BOTW_EXPORT(0x021f6dd4, &ForkBattleNodeForAttackGround::loadParams_);

BOTW_EXPORT(0x021f68bc, &constructAction<ForkBattleNodeForAttackGround, 0x1004f380u>);

} // namespace uking::action
