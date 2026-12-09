#include "Game/Actor/AI/aiSeqTargetTwoAction.h"

namespace uking::ai {

bool SeqTargetTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d658u, 0x1048d65cu, 0x10150994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10150984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10150974u>>(type);
}

BOTW_EXPORT(0x02895838, (&constructAiZero<SeqTargetTwoAction, kAiCtor, 0x10150a0cu>));
BOTW_EXPORT(0x0289627c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028962b8, &aiPostLeave);
BOTW_EXPORT(0x028962c4, &SeqTargetTwoAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02896380, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
