#include "Game/Actor/AI/aiSimpleEscapeFromTarget.h"

namespace uking::ai {

bool SimpleEscapeFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b414u, 0x1048b410u, 0x1015376cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015375cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015374cu>>(type);
}

BOTW_EXPORT(0x028a2d28, (&constructAiZero<SimpleEscapeFromTarget, kAiCtor, 0x101537f8u>));
BOTW_EXPORT(0x028a2de4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a3f08, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a3f44, &aiPostLeave);
BOTW_EXPORT(0x028a3f50, &SimpleEscapeFromTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
