// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonFallAttack.h"

namespace uking::action {

bool GanonFallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fa4u, 0x10488fa0u, 0x1005fdb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005fda8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005fd98u>>(type);
}

bool GanonFallAttack::init_(sead::Heap* heap) { return true; }

void GanonFallAttack::loadParams_() {
    getStaticParam(&mIsEmitShockWave_s, "IsEmitShockWave");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0224421c, &GanonFallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02242e90, &GanonFallAttack::init_);
BOTW_EXPORT(0x02243b84, &GanonFallAttack::loadParams_);

} // namespace uking::action
