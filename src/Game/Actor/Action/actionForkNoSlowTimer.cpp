// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoSlowTimer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkNoSlowTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c90u, 0x10488c94u, 0x10056b20u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881a0u, 0x104881a4u, 0x10056b10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488198u, 0x1048819cu, 0x10056b00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10056af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056ad0u>>(type);
}

bool ForkNoSlowTimer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02225984u, this, heap);
}
void ForkNoSlowTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02225988u, this, params);
}
void ForkNoSlowTimer::calc_() { botw::abi::tail_call<void>(0x02225a20u, this); }
void ForkNoSlowTimer::leave_() { botw::abi::tail_call<void>(0x02225aacu, this); }
void ForkNoSlowTimer::loadParams_() { botw::abi::tail_call<void>(0x02225540u, this); }

BOTW_EXPORT(0x02216458, &ForkNoSlowTimer::init_);
BOTW_EXPORT(0x0221645c, &ForkNoSlowTimer::enter_);
BOTW_EXPORT(0x02216460, &ForkNoSlowTimer::calc_);
BOTW_EXPORT(0x02216464, &ForkNoSlowTimer::leave_);
BOTW_EXPORT(0x02216468, &ForkNoSlowTimer::loadParams_);
BOTW_EXPORT(0x02216404, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022254ecu>);
BOTW_EXPORT(0x0221669c, &ForkNoSlowTimer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022163a0, &constructActionWithPad<ForkNoSlowTimer, 0x10056b48u, 0x0222547cu, 0x14u>);

} // namespace uking::action
