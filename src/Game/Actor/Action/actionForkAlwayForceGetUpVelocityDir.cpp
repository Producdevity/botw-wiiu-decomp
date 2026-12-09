// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwayForceGetUpVelocityDir.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAlwayForceGetUpVelocityDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887f0u, 0x104887ecu, 0x1004b148u>,
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x1004b138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b118u>>(type);
}

bool ForkAlwayForceGetUpVelocityDir::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e4384u, this, heap);
}
void ForkAlwayForceGetUpVelocityDir::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021e45b4u, this, params);
}
void ForkAlwayForceGetUpVelocityDir::calc_() { botw::abi::tail_call<void>(0x021e46b4u, this); }
void ForkAlwayForceGetUpVelocityDir::leave_() { botw::abi::tail_call<void>(0x021e4860u, this); }
void ForkAlwayForceGetUpVelocityDir::loadParams_() {
    botw::abi::tail_call<void>(0x021e4924u, this);
}

BOTW_EXPORT(0x021e3b68, &ForkAlwayForceGetUpVelocityDir::init_);
BOTW_EXPORT(0x021e3b6c, &ForkAlwayForceGetUpVelocityDir::enter_);
BOTW_EXPORT(0x021e3b70, &ForkAlwayForceGetUpVelocityDir::calc_);
BOTW_EXPORT(0x021e3b74, &ForkAlwayForceGetUpVelocityDir::leave_);
BOTW_EXPORT(0x021e3b78, &ForkAlwayForceGetUpVelocityDir::loadParams_);
BOTW_EXPORT(0x021e3b14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e4268u>);
BOTW_EXPORT(0x021e3df0, &ForkAlwayForceGetUpVelocityDir::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021e3ab0,
    &constructActionWithPad<ForkAlwayForceGetUpVelocityDir, 0x1004b170u, 0x021e4194u, 0x4cu>);

} // namespace uking::action
