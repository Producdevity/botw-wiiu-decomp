#include "Game/Actor/AI/aiTurnForLookingAround.h"

namespace uking::ai {

bool TurnForLookingAround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0ecu, 0x1048e0e8u, 0x1016c584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c564u>>(type);
}

BOTW_EXPORT(0x02944638, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02944e54, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02944e90, &aiPostLeave);
BOTW_EXPORT(0x02944e9c, &TurnForLookingAround::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
