#include "Game/Actor/AI/aiGanonBeastReaction.h"

namespace uking::ai {

bool GanonBeastReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c114u, 0x1048c118u, 0x100fc91cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fc90cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fc8fcu>>(type);
}

BOTW_EXPORT(0x02637604, (&constructAiZero<GanonBeastReaction, kAiCtor, 0x100fc9f8u>));
BOTW_EXPORT(0x02637694, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02637c4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02637c88, &aiPostLeave);
BOTW_EXPORT(0x02637c94, &GanonBeastReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
