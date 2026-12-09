#include "Game/Actor/AI/aiDrawnWeaponSelector.h"

namespace uking::ai {

bool DrawnWeaponSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool DrawnWeaponSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb10u, 0x1048bb14u, 0x100e4948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e4938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e4928u>>(type);
}

BOTW_EXPORT(0x02581a5c, (&constructAiZero<DrawnWeaponSelector, kAiCtor, 0x100e4a34u>));
BOTW_EXPORT(0x02581ac0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02581f54, &DrawnWeaponSelector::isFinished);
BOTW_EXPORT(0x02582250, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258228c, &aiPostLeave);
BOTW_EXPORT(0x02582298, &DrawnWeaponSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
