#include "Game/Actor/AI/aiEquipConditionSelect.h"

namespace uking::ai {

bool EquipConditionSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048beecu, 0x1048bef0u, 0x100f4d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4ce4u>>(type);
}

BOTW_EXPORT(0x02604520, (&constructAiZero<EquipConditionSelect, kAiCtor, 0x100f4d48u>));
BOTW_EXPORT(0x0260458c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026048a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026048dc, &aiPostLeave);
BOTW_EXPORT(0x026048e8, &EquipConditionSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
