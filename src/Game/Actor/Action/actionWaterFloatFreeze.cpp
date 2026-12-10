// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatFreeze.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaterFloatFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048874cu, 0x10488750u, 0x100bb22cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bb21cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bb20cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bb1fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bb1ecu>>(type);
}

void WaterFloatFreeze::loadParams_() {
    botw::abi::call<void>(0x0245f138u, this);
    getAITreeVariable(&mIsKeepFreeze_a, "IsKeepFreeze");
}

BOTW_EXPORT(0x0245da40, &WaterFloatFreeze::loadParams_);
BOTW_EXPORT(0x0245dd60, &WaterFloatFreeze::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0245d664, &constructActionWithPad<WaterFloatFreeze, 0x100bb290u, 0x0245ef94u, 0x2cu>);

} // namespace uking::action
