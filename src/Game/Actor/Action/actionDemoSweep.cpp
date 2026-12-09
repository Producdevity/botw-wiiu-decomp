// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoSweep.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoSweep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e68u, 0x10487e6cu, 0x10030adcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030accu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030abcu>>(type);
}

bool DemoSweep::init_(sead::Heap* heap) { return true; }

void DemoSweep::leave_() {}

void DemoSweep::loadParams_() { getDynamicParam(&mDynScalingTime_d, "DynScalingTime"); }

BOTW_EXPORT(0x0215a914, &DemoSweep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0215a244, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0215a298, &DemoSweep::init_);
BOTW_EXPORT(0x0215a4f4, &DemoSweep::leave_);
BOTW_EXPORT(0x0215a4f8, &DemoSweep::loadParams_);

BOTW_EXPORT(0x0215a1d8, &constructAction<DemoSweep, 0x10030b4cu>);

} // namespace uking::action
