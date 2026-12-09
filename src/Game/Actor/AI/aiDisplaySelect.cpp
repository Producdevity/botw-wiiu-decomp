#include "Game/Actor/AI/aiDisplaySelect.h"

namespace uking::ai {

bool DisplaySelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba20u, 0x1048ba24u, 0x100e0eb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0ea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0e90u>>(type);
}

bool DisplaySelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool DisplaySelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02564670, (&constructAiZero<DisplaySelect, kAiCtor, 0x100e0f00u>));
BOTW_EXPORT(0x025646e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025649f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02564a30, &aiPostLeave);
BOTW_EXPORT(0x02564a3c, &DisplaySelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02564af8, &DisplaySelect::isFinished);

BOTW_EXPORT(0x02564b34, &DisplaySelect::isFailed);

} // namespace uking::ai
