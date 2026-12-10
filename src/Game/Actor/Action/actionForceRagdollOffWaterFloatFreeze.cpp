// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceRagdollOffWaterFloatFreeze.h"

namespace uking::action {

bool ForceRagdollOffWaterFloatFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488784u, 0x10488788u, 0x1004a210u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048874cu, 0x10488750u, 0x1004a1f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x1004a1e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x1004a1d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a1c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a1b0u>>(type);
}

void ForceRagdollOffWaterFloatFreeze::loadParams_() {
    botw::abi::call<void>(0x0245da40u, this);
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

BOTW_EXPORT(0x021e00a0, &ForceRagdollOffWaterFloatFreeze::loadParams_);
BOTW_EXPORT(0x021e035c, &ForceRagdollOffWaterFloatFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
