#include "Game/Actor/AI/aiSpearWeaponSelect.h"

namespace uking::ai {

bool SpearWeaponSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dbf8u, 0x1048dbfcu, 0x1015c7c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015c7b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015c7a4u>>(type);
}

bool SpearWeaponSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool SpearWeaponSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x028eb1a0, (&constructAiZero<SpearWeaponSelect, kAiCtor, 0x1015c7f4u>));
BOTW_EXPORT(0x028eb204, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028eb358, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028eb394, &aiPostLeave);
BOTW_EXPORT(0x028eb3a0, &SpearWeaponSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028eb45c, &SpearWeaponSelect::isFinished);
BOTW_EXPORT(0x028eb498, &SpearWeaponSelect::isFailed);

} // namespace uking::ai
