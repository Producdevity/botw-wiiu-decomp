// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitShockWaveByContact.h"

namespace uking::action {

bool ForkEmitShockWaveByContact::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a84u, 0x10488a88u, 0x10051d84u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888e4u, 0x104888e8u, 0x10051d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051d54u>>(type);
}

bool ForkEmitShockWaveByContact::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02201940u, this, heap);
}
void ForkEmitShockWaveByContact::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02201ae4u, this, params);
}
void ForkEmitShockWaveByContact::calc_() { botw::abi::tail_call<void>(0x02201dbcu, this); }
void ForkEmitShockWaveByContact::leave_() { botw::abi::tail_call<void>(0x02201e58u, this); }

void ForkEmitShockWaveByContact::loadParams_() {
    botw::abi::call<void>(0x02201e5cu, this);
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

BOTW_EXPORT(0x02202650, &ForkEmitShockWaveByContact::loadParams_);
BOTW_EXPORT(0x02202640, &ForkEmitShockWaveByContact::init_);
BOTW_EXPORT(0x02202644, &ForkEmitShockWaveByContact::enter_);
BOTW_EXPORT(0x02202648, &ForkEmitShockWaveByContact::calc_);
BOTW_EXPORT(0x0220264c, &ForkEmitShockWaveByContact::leave_);
BOTW_EXPORT(0x022025ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022012c0u>);
BOTW_EXPORT(0x022028c8, &ForkEmitShockWaveByContact::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
