#include "Game/Actor/AI/aiGuardianMiniNoWeaponSelect.h"

namespace uking::ai {

bool GuardianMiniNoWeaponSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c408u, 0x1048c4c4u, 0x1010a450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a430u>>(type);
}

bool GuardianMiniNoWeaponSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianMiniNoWeaponSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool GuardianMiniNoWeaponSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0268d398, (&constructAiZero<GuardianMiniNoWeaponSelect, kAiCtor, 0x1010a538u>));
BOTW_EXPORT(0x0268d404, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0268ddb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0268ddf0, &aiPostLeave);
BOTW_EXPORT(0x0268ddfc, &GuardianMiniNoWeaponSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268deb8, &GuardianMiniNoWeaponSelect::isChangeable);
BOTW_EXPORT(0x0268def4, &GuardianMiniNoWeaponSelect::isFailed);
BOTW_EXPORT(0x0268df30, &GuardianMiniNoWeaponSelect::isFinished);

} // namespace uking::ai
