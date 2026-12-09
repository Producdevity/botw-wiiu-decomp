#include "Game/Actor/AI/aiCapturedActorReactionChemical.h"

namespace uking::ai {

bool CapturedActorReactionChemical::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b72cu, 0x1048b730u, 0x100d7ec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7eb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d7ea4u>>(type);
}

BOTW_EXPORT(0x02533714, (&constructAiZero<CapturedActorReactionChemical, kAiCtor, 0x100d7f68u>));
BOTW_EXPORT(0x02533780, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02533f34, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02533f70, &aiPostLeave);
BOTW_EXPORT(0x02533f7c, &CapturedActorReactionChemical::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
