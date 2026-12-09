#include "Game/Actor/AI/aiExceededImpulseCheck.h"

namespace uking::ai {

bool ExceededImpulseCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf4cu, 0x1048bf50u, 0x100f5fb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5fa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5f94u>>(type);
}

BOTW_EXPORT(0x0260a268, (&constructAiZero<ExceededImpulseCheck, kAiCtor, 0x100f5fe8u>));
BOTW_EXPORT(0x0260a2cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0260a480, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0260a4bc, &aiPostLeave);
BOTW_EXPORT(0x0260a4c8, &ExceededImpulseCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
