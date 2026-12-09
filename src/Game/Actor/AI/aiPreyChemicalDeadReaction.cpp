#include "Game/Actor/AI/aiPreyChemicalDeadReaction.h"

namespace uking::ai {

bool PreyChemicalDeadReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d090u, 0x1048d094u, 0x101380d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101380c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101380b8u>>(type);
}

bool PreyChemicalDeadReaction::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool PreyChemicalDeadReaction::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PreyChemicalDeadReaction::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027ecd60, (&constructAiZero<PreyChemicalDeadReaction, kAiCtor, 0x1013812cu>));
BOTW_EXPORT(0x027ecdc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ed2f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ed32c, &aiPostLeave);
BOTW_EXPORT(0x027ed338, &PreyChemicalDeadReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ed3f4, &PreyChemicalDeadReaction::isChangeable);
BOTW_EXPORT(0x027ed430, &PreyChemicalDeadReaction::isFinished);
BOTW_EXPORT(0x027ed46c, &PreyChemicalDeadReaction::isFailed);

} // namespace uking::ai
