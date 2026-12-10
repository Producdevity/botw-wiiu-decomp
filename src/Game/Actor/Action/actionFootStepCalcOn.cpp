#include "Game/Actor/Action/actionFootStepCalcOn.h"

namespace uking::action {

bool FootStepCalcOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdacu, 0x10492814u, 0x1028e228u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1028e218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1028e208u>>(type);
}

void FootStepCalcOn::loadParams_() {
    getDynamicParam(&mActor_d, "Actor");
    getDynamicParam(&mInstanceName_d, "InstanceName");
}

void FootStepCalcOn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x031af104u, this, 1u);
}

void FootStepCalcOn::leave_() { botw::abi::tail_call<void>(0x031af104u, this, 0u); }

BOTW_EXPORT(0x031af38c, &FootStepCalcOn::enter_);
BOTW_EXPORT(0x031af398, &FootStepCalcOn::leave_);
BOTW_EXPORT(0x031af3a0, &FootStepCalcOn::loadParams_);
BOTW_EXPORT(0x031af0a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x031affac, &FootStepCalcOn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
