// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonChangeState.h"

namespace uking::action {

void GanonChangeState::loadParams_() { getDynamicParam(&mTargetPos_d, "TargetPos"); }

bool GanonChangeState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f94u, 0x10488f90u, 0x1005f794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f784u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f774u>>(type);
}

BOTW_EXPORT(0x0223f090, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223fc78, &GanonChangeState::loadParams_);
BOTW_EXPORT(0x02240370, &GanonChangeState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
