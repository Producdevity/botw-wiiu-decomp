// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReboundHit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ReboundHit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1d0u, 0x1048a1d4u, 0x100918b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100918a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091890u>>(type);
}

void ReboundHit::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mGravityRate_s, "GravityRate");
}

BOTW_EXPORT(0x0236f4d8, &ReboundHit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0236f594, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0236f360, &ReboundHit::loadParams_);

BOTW_EXPORT(0x0236f204, &constructAction<ReboundHit, 0x100918e4u>);

} // namespace uking::action
