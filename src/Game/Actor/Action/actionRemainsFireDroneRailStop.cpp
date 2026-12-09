// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireDroneRailStop.h"

namespace uking::action {

void RemainsFireDroneRailStop::loadParams_() {
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

bool RemainsFireDroneRailStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a254u, 0x1048a250u, 0x100930e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100930d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100930c8u>>(type);
}

BOTW_EXPORT(0x02378c50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02379800, &RemainsFireDroneRailStop::loadParams_);
BOTW_EXPORT(0x02379f84, &RemainsFireDroneRailStop::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
