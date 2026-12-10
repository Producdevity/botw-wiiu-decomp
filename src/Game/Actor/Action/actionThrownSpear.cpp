// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrownSpear.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ThrownSpear::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac68u, 0x1048ac64u, 0x100b1cacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b1c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b1c8cu>>(type);
}

void ThrownSpear::loadParams_() { getStaticParam(&mRotSpeedZ_s, "RotSpeedZ"); }

void ThrownSpear::calc_() { botw::abi::tail_call<void>(0x02427844u, this); }
void ThrownSpear::leave_() { botw::abi::tail_call<void>(0x02427d78u, this); }

void ThrownSpear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02427834, &ThrownSpear::enter_);
BOTW_EXPORT(0x02427d74, &ThrownSpear::calc_);
BOTW_EXPORT(0x02427e24, &ThrownSpear::leave_);
BOTW_EXPORT(0x02428138, &ThrownSpear::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024277e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02427e28, &ThrownSpear::loadParams_);

BOTW_EXPORT(0x02427774, &constructAction<ThrownSpear, 0x100b1d14u>);

} // namespace uking::action
