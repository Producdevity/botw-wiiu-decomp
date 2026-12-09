#include "Game/Actor/AI/aiEquipHaveSelector.h"

namespace uking::ai {

bool EquipHaveSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bef4u, 0x1048bef8u, 0x100f4e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4e68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4e58u>>(type);
}

bool EquipHaveSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x026049a4, (&constructAiZero<EquipHaveSelector, kAiCtor, 0x100f4ec4u>));
BOTW_EXPORT(0x02604a14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02604dd8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02604e14, &aiPostLeave);
BOTW_EXPORT(0x02604e20, &EquipHaveSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02604edc, &EquipHaveSelector::isChangeable);

} // namespace uking::ai
