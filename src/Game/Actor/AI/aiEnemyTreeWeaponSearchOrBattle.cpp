#include "Game/Actor/AI/aiEnemyTreeWeaponSearchOrBattle.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void EnemyTreeWeaponSearchOrBattle::leave_() {
    if (botw::abi::call<bool>(0x0378da88u, mTargetLink))
        botw::abi::call<void>(0x02b38a6cu, mWeaponHandle, mTargetLink, true);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));
}

bool EnemyTreeWeaponSearchOrBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be98u, 0x1048be94u, 0x100f3970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f3960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f3950u>>(type);
}

BOTW_EXPORT(0x025fc3d4, &EnemyTreeWeaponSearchOrBattle::leave_);
BOTW_EXPORT(0x025fc9ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fca28, &aiPostLeave);
BOTW_EXPORT(0x025fca34, &EnemyTreeWeaponSearchOrBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
