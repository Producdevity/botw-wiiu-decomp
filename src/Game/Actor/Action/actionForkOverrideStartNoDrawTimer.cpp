// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOverrideStartNoDrawTimer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkOverrideStartNoDrawTimer::loadParams_() { getStaticParam(&mTime_s, "Time"); }

bool ForkOverrideStartNoDrawTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d28u, 0x10488d2cu, 0x10057fdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057fbcu>>(type);
}

BOTW_EXPORT(0x0221a4ec, &constructAction<ForkOverrideStartNoDrawTimer, 0x10058048u>);
BOTW_EXPORT(0x0221a558, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221a670, &ForkOverrideStartNoDrawTimer::loadParams_);
BOTW_EXPORT(0x0221a978, &ForkOverrideStartNoDrawTimer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
