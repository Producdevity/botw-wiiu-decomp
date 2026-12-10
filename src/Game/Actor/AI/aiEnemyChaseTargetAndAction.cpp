// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyChaseTargetAndAction.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyChaseTargetAndAction::leave_() {
    botw::abi::call<void>(0x0277eed0u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));
}

void EnemyChaseTargetAndAction::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mLostDist_s, "LostDist");
    getStaticParam(&mLostSpeed_s, "LostSpeed");
    getStaticParam(&mLostAng_s, "LostAng");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool EnemyChaseTargetAndAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc48u, 0x1048bc4cu, 0x100e8c40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x100e8c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e8c20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e8c10u>>(type);
}

bool EnemyChaseTargetAndAction::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0259b958, &EnemyChaseTargetAndAction::leave_);
BOTW_EXPORT(0x0259b98c, &EnemyChaseTargetAndAction::loadParams_);

BOTW_EXPORT(0x0259b598, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0277e850u>);
BOTW_EXPORT(0x0259ca18, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0259ca64, &EnemyChaseTargetAndAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0259cb60, &EnemyChaseTargetAndAction::isChangeable);

} // namespace uking::ai
