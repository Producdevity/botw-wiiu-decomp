#include "Game/Actor/AI/aiTwnObjDlcFlightTrainingTarget.h"

namespace uking::ai {

bool TwnObjDlcFlightTrainingTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0f8u, 0x1048e0fcu, 0x1016c8c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c8b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c8a0u>>(type);
}

BOTW_EXPORT(0x02945d38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02946464, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029464a0, &aiPostLeave);
BOTW_EXPORT(0x029464ac, &TwnObjDlcFlightTrainingTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
