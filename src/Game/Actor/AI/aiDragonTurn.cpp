#include "Game/Actor/AI/aiDragonTurn.h"

namespace uking::ai {

bool DragonTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb04u, 0x1048bb00u, 0x100e4560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e4550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e4540u>>(type);
}

void DragonTurn::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAvoidStartDistance_s, "AvoidStartDistance");
    getDynamicParam(&mTargetVec_d, "TargetVec");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0258061c, &DragonTurn::loadParams_);
BOTW_EXPORT(0x0257eba4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02580fe4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02581020, &aiPostLeave);
BOTW_EXPORT(0x0258102c, &DragonTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
