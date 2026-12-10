// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormNavMove.h"

namespace uking::action {

bool SandwormNavMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3dcu, 0x1048a3e0u, 0x10098000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489bf0u, 0x10489bf4u, 0x10097ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x10097fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10097fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097fb0u>>(type);
}

void SandwormNavMove::leave_() { botw::abi::tail_call<void>(0x02306cb8u, this); }

void SandwormNavMove::loadParams_() {
    botw::abi::call<void>(0x02307ebcu, this);
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

BOTW_EXPORT(0x023972d8, &SandwormNavMove::loadParams_);
BOTW_EXPORT(0x023972d4, &SandwormNavMove::leave_);
BOTW_EXPORT(0x02397810, &SandwormNavMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
