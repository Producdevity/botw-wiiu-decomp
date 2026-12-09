#include "Game/Actor/AI/aiEnemyWarnNoticeEndChase.h"

namespace uking::ai {

bool EnemyWarnNoticeEndChase::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02600b38u, this, heap);
}

void EnemyWarnNoticeEndChase::leave_() { botw::abi::call<void>(0x0260210cu, this); }

bool EnemyWarnNoticeEndChase::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyWarnNoticeEndChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048beccu, 0x1048bed0u, 0x100f4508u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bec4u, 0x1048bec8u, 0x100f44f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f44e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f44d8u>>(type);
}

bool EnemyWarnNoticeEndChase::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyWarnNoticeEndChase::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void EnemyWarnNoticeEndChase::loadParams_() { botw::abi::call<void>(0x02602164u, this); }

BOTW_EXPORT(0x025ffb68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02600a98u>);
BOTW_EXPORT(0x025ffbbc, &EnemyWarnNoticeEndChase::init_);
BOTW_EXPORT(0x025ffff4, &EnemyWarnNoticeEndChase::leave_);
BOTW_EXPORT(0x026005c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02600604, &aiPostLeave);
BOTW_EXPORT(0x026006d8, &EnemyWarnNoticeEndChase::isChangeable);
BOTW_EXPORT(0x02600714, &EnemyWarnNoticeEndChase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02600610, &EnemyWarnNoticeEndChase::isFinished);
BOTW_EXPORT(0x02600674, &EnemyWarnNoticeEndChase::isFailed);

BOTW_EXPORT(0x025ffff8, &EnemyWarnNoticeEndChase::loadParams_);

} // namespace uking::ai
