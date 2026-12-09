#include "Game/Actor/AI/aiDeadOrOtherState.h"

namespace uking::ai {

bool DeadOrOtherState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b954u, 0x1048b958u, 0x100df4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100df4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100df4d4u>>(type);
}

BOTW_EXPORT(0x0255e948, (&constructAiZero<DeadOrOtherState, kAiCtor, 0x100df538u>));
BOTW_EXPORT(0x0255ece8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255ed24, &aiPostLeave);
BOTW_EXPORT(0x0255ed30, &DeadOrOtherState::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255edec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
