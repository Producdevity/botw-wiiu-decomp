#include "Game/Actor/AI/aiEnemyNotice.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void EnemyNotice::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

bool EnemyNotice::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd74u, 0x1048bd78u, 0x100ee018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100edff8u>>(type);
}

void EnemyNotice::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
}

BOTW_EXPORT(0x025cbf0c, &EnemyNotice::loadParams_);
BOTW_EXPORT(0x025cba50, (&constructAiZero<EnemyNotice, kAiCtor, 0x100ee090u>));
BOTW_EXPORT(0x025cbf04, &EnemyNotice::leave_);
BOTW_EXPORT(0x025cc5a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025cc5dc, &aiPostLeave);
BOTW_EXPORT(0x025cc5e8, &EnemyNotice::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025cc6a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
