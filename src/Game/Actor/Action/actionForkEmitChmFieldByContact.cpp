// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitChmFieldByContact.h"

namespace uking::action {

bool ForkEmitChmFieldByContact::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a64u, 0x10488a68u, 0x10051250u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888d4u, 0x104888d8u, 0x10051240u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x10051230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051210u>>(type);
}

bool ForkEmitChmFieldByContact::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0222654cu, this, heap);
}
void ForkEmitChmFieldByContact::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02226550u, this, params);
}
void ForkEmitChmFieldByContact::calc_() { botw::abi::tail_call<void>(0x022265a0u, this); }
void ForkEmitChmFieldByContact::leave_() { botw::abi::tail_call<void>(0x02226640u, this); }

void ForkEmitChmFieldByContact::loadParams_() {
    botw::abi::call<void>(0x02226644u, this);
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

BOTW_EXPORT(0x021ff034, &ForkEmitChmFieldByContact::loadParams_);
BOTW_EXPORT(0x021ff024, &ForkEmitChmFieldByContact::init_);
BOTW_EXPORT(0x021ff028, &ForkEmitChmFieldByContact::enter_);
BOTW_EXPORT(0x021ff02c, &ForkEmitChmFieldByContact::calc_);
BOTW_EXPORT(0x021ff030, &ForkEmitChmFieldByContact::leave_);
BOTW_EXPORT(0x021fefd0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022264f8u>);
BOTW_EXPORT(0x021ff2dc, &ForkEmitChmFieldByContact::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
