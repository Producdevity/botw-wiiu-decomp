#include "Game/Actor/AI/aiChildHaveSelect.h"

namespace uking::ai {

bool ChildHaveSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7e4u, 0x1048b7e8u, 0x100da290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da270u>>(type);
}

BOTW_EXPORT(0x025408a4, (&constructAiZero<ChildHaveSelect, kAiCtor, 0x100da2f4u>));
BOTW_EXPORT(0x02540910, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02540be8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02540c24, &aiPostLeave);
BOTW_EXPORT(0x02540c30, &ChildHaveSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
