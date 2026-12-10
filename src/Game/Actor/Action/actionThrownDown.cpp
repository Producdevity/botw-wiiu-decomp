// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrownDown.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ThrownDown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac5cu, 0x1048ac60u, 0x100b1b04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x100b1af4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b1ad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b1ac4u>>(type);
}

bool ThrownDown::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0236adf8u, this, heap);
}
void ThrownDown::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0236b44cu, this, params);
}
void ThrownDown::calc_() { botw::abi::tail_call<void>(0x0236b7f8u, this); }
void ThrownDown::leave_() { botw::abi::tail_call<void>(0x0236bf90u, this); }

void ThrownDown::loadParams_() {
    botw::abi::call<void>(0x0236c0a4u, this);
    getDynamicParam(&mSetupSpeed_d, "SetupSpeed");
}

BOTW_EXPORT(0x0242709c, &ThrownDown::loadParams_);
BOTW_EXPORT(0x0242708c, &ThrownDown::init_);
BOTW_EXPORT(0x02427090, &ThrownDown::enter_);
BOTW_EXPORT(0x02427094, &ThrownDown::calc_);
BOTW_EXPORT(0x02427098, &ThrownDown::leave_);
BOTW_EXPORT(0x02427038, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0236ac44u>);
BOTW_EXPORT(0x02427678, &ThrownDown::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02426fcc, &constructActionWithPad<ThrownDown, 0x100b1b44u, 0x0236aa4cu, 0x9cu>);

} // namespace uking::action
