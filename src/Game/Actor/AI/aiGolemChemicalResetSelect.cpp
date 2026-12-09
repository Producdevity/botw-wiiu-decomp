#include "Game/Actor/AI/aiGolemChemicalResetSelect.h"

namespace uking::ai {

bool GolemChemicalResetSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c238u, 0x1048c23cu, 0x10101aa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10101a94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10101a84u>>(type);
}

BOTW_EXPORT(0x02659318, (&constructAiZero<GolemChemicalResetSelect, kAiCtor, 0x10101b1cu>));
BOTW_EXPORT(0x02659384, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02659670, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026596ac, &aiPostLeave);
BOTW_EXPORT(0x026596b8, &GolemChemicalResetSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
