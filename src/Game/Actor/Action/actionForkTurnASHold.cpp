// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkTurnASHold.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkTurnASHold::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e64u, 0x10488e68u, 0x1005b0e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488804u, 0x10488808u, 0x1005b0d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1005b0c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b0b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b0a8u>>(type);
}

void ForkTurnASHold::calc_() {
    botw::abi::call<void>(0x021e7098u, this);
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x104);
    if (res_2 != 0) {
        return;
    }
    botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), 0.0f);
}

BOTW_EXPORT(0x02226adc, &ForkTurnASHold::calc_);
BOTW_EXPORT(0x02226a88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e703cu>);
BOTW_EXPORT(0x02226c64, &ForkTurnASHold::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02226a24, &constructActionWithPad<ForkTurnASHold, 0x1005b104u, 0x021e6fd0u, 0x70u>);

} // namespace uking::action
