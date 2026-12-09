// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOnLeaveChildDelete.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkOnLeaveChildDelete::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d00u, 0x10488d04u, 0x10057bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057b98u>>(type);
}

bool ForkOnLeaveChildDelete::init_(sead::Heap* heap) { return true; }

void ForkOnLeaveChildDelete::loadParams_() { getStaticParam(&mForceDelete_s, "ForceDelete"); }

void ForkOnLeaveChildDelete::calc_() {}

BOTW_EXPORT(0x02219db4, &ForkOnLeaveChildDelete::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02219b78, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02219bcc, &ForkOnLeaveChildDelete::init_);
BOTW_EXPORT(0x02219c94, &ForkOnLeaveChildDelete::loadParams_);

BOTW_EXPORT(0x02219b0c, &constructAction<ForkOnLeaveChildDelete, 0x10057becu>);
BOTW_EXPORT(0x02219be4, &ForkOnLeaveChildDelete::calc_);

} // namespace uking::action
