// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemWarp.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SystemWarp::loadParams_() { getDynamicParam(&mTargetPos_d, "TargetPos"); }

bool SystemWarp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab4cu, 0x1048ab50u, 0x100af2b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100af2a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100af298u>>(type);
}

BOTW_EXPORT(0x0241aee8, &constructAction<SystemWarp, 0x100af2dcu>);
BOTW_EXPORT(0x0241af54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0241b034, &SystemWarp::loadParams_);
BOTW_EXPORT(0x0241b450, &SystemWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
