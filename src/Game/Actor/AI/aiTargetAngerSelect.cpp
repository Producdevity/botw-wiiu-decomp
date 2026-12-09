#include "Game/Actor/AI/aiTargetAngerSelect.h"

namespace uking::ai {

bool TargetAngerSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de34u, 0x1048de38u, 0x10164b48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10164b38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10164b28u>>(type);
}

BOTW_EXPORT(0x02919ff0, (&constructAiZero<TargetAngerSelect, kAiCtor, 0x10164bdcu>));
BOTW_EXPORT(0x0291a054, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291a6dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291a718, &aiPostLeave);
BOTW_EXPORT(0x0291a724, &TargetAngerSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
