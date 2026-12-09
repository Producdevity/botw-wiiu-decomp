#include "Game/Actor/AI/aiTargetPosDirLRSelect.h"

namespace uking::ai {

bool TargetPosDirLRSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosDirLRSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df44u, 0x1048df48u, 0x101683a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168388u>>(type);
}

BOTW_EXPORT(0x0292a998, (&constructAiZero<TargetPosDirLRSelect, kAiCtor, 0x10168420u>));
BOTW_EXPORT(0x0292aa08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292b094, &TargetPosDirLRSelect::isFinished);
BOTW_EXPORT(0x0292b650, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292b68c, &aiPostLeave);
BOTW_EXPORT(0x0292b698, &TargetPosDirLRSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
