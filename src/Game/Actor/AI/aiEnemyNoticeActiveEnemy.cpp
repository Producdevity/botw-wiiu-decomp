#include "Game/Actor/AI/aiEnemyNoticeActiveEnemy.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void EnemyNoticeActiveEnemy::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

bool EnemyNoticeActiveEnemy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd7cu, 0x1048bd80u, 0x100ee1c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee1b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ee1a8u>>(type);
}

BOTW_EXPORT(0x025cc8d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025cd02c, &EnemyNoticeActiveEnemy::leave_);
BOTW_EXPORT(0x025cdb38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025cdb74, &aiPostLeave);
BOTW_EXPORT(0x025cdb80, &EnemyNoticeActiveEnemy::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
