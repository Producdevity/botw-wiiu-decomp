// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkForceGetUp.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkForceGetUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ac4u, 0x10488ac8u, 0x10052980u>,
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x10052970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052950u>>(type);
}

bool ForkForceGetUp::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e4384u, this, heap);
}
void ForkForceGetUp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021e45b4u, this, params);
}
void ForkForceGetUp::calc_() { botw::abi::tail_call<void>(0x021e46b4u, this); }
void ForkForceGetUp::leave_() { botw::abi::tail_call<void>(0x021e4860u, this); }
void ForkForceGetUp::loadParams_() { botw::abi::tail_call<void>(0x021e4924u, this); }

bool ForkForceGetUp::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x58);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02205f94, &ForkForceGetUp::isFinished);
BOTW_EXPORT(0x02205db0, &ForkForceGetUp::init_);
BOTW_EXPORT(0x02205db4, &ForkForceGetUp::enter_);
BOTW_EXPORT(0x02205db8, &ForkForceGetUp::calc_);
BOTW_EXPORT(0x02205dbc, &ForkForceGetUp::leave_);
BOTW_EXPORT(0x02205dc0, &ForkForceGetUp::loadParams_);
BOTW_EXPORT(0x02205d5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e4268u>);
BOTW_EXPORT(0x02205e98, &ForkForceGetUp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02205cf8, &constructActionWithPad<ForkForceGetUp, 0x10052998u, 0x021e4194u, 0x4cu>);

} // namespace uking::action
