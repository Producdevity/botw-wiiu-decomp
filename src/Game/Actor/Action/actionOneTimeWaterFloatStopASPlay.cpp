// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOneTimeWaterFloatStopASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool OneTimeWaterFloatStopASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f9cu, 0x10489fa0u, 0x1008af30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x1008af20u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x1008af10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008af00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008aef0u>>(type);
}

void OneTimeWaterFloatStopASPlay::loadParams_() {
    botw::abi::call<void>(0x0245f138u, this);
    getStaticParam(&mIgnoreSameAS_s, "IgnoreSameAS");
    getStaticParam(&mASName_s, "ASName");
}

void OneTimeWaterFloatStopASPlay::calc_() {
    botw::abi::call<void>(0x0245f00cu, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02345a3c, &OneTimeWaterFloatStopASPlay::calc_);
BOTW_EXPORT(0x02345a8c, &OneTimeWaterFloatStopASPlay::loadParams_);
BOTW_EXPORT(0x02345ba8, &OneTimeWaterFloatStopASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
