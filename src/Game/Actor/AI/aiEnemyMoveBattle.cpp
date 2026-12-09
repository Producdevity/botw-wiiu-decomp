// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyMoveBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyMoveBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mLimitMoveTime_s, "LimitMoveTime");
    getStaticParam(&mMoveDist_s, "MoveDist");
}

bool EnemyMoveBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd58u, 0x1048bd54u, 0x100ecd28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100ecd08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eccf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ecce8u>>(type);
}

bool EnemyMoveBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025bd4dc, &EnemyMoveBattle::loadParams_);

BOTW_EXPORT(0x025bc344, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025bdba0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025bdc28, &EnemyMoveBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025bdd24, &EnemyMoveBattle::isChangeable);

} // namespace uking::ai
