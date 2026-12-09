// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormTackleMove.h"

namespace uking::action {

void SandwormTackleMove::loadParams_() {
    botw::abi::call<void>(0x0241b7c4u, this); // base::loadParams_
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mEatRadius_s, "EatRadius");
    getStaticParam(&mEatNode_s, "EatNode");
    getStaticParam(&mEatOffset_s, "EatOffset");
}

bool SandwormTackleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3f0u, 0x1048a3ecu, 0x10098334u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a3e8u, 0x1048a3e4u, 0x100982c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489c30u, 0x10489c34u, 0x100982b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100982a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098294u>>(type);
}

bool SandwormTackleMove::isFailed() const { return false; }

BOTW_EXPORT(0x023985b0, &SandwormTackleMove::loadParams_);

BOTW_EXPORT(0x02398a08, &SandwormTackleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02398b48, &SandwormTackleMove::isFailed);

} // namespace uking::action
