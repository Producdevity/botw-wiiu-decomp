#include "Game/Actor/AI/aiLandHumEnemyFindBaitWeapon.h"

namespace uking::ai {

bool LandHumEnemyFindBaitWeapon::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool LandHumEnemyFindBaitWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c83cu, 0x1048c840u, 0x10119714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10119704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101196f4u>>(type);
}

BOTW_EXPORT(0x026f65fc, (&constructAiZero<LandHumEnemyFindBaitWeapon, kAiCtor, 0x101197c4u>));
BOTW_EXPORT(0x026f6668, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026f66bc, &LandHumEnemyFindBaitWeapon::isChangeable);
BOTW_EXPORT(0x026f6ff8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f7034, &aiPostLeave);
BOTW_EXPORT(0x026f7040, &LandHumEnemyFindBaitWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
