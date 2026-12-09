// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorWaterDepthSelect.h"

namespace uking::ai {

bool ActorWaterDepthSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b144u, 0x1048b148u, 0x100c6714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c66f4u>>(type);
}

bool ActorWaterDepthSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool ActorWaterDepthSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ActorWaterDepthSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

void ActorWaterDepthSelect::loadParams_() {
    getStaticParam(&mDeepDepth_s, "DeepDepth");
    getStaticParam(&mOnEnterOnly_s, "OnEnterOnly");
    getStaticParam(&mForceDeepChange_s, "ForceDeepChange");
}

BOTW_EXPORT(0x024bce88, (&constructAiZero<ActorWaterDepthSelect, kAiCtor, 0x100c6778u>));
BOTW_EXPORT(0x024bcf14, &ksys::act::ai::ActionBase::destroyBaseDefault<kAiDtor>);
BOTW_EXPORT(0x024bd15c, &ActorWaterDepthSelect::loadParams_);
BOTW_EXPORT(0x024bd264, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024bd2a0, &aiPostLeave);
BOTW_EXPORT(0x024bd2ac, &ActorWaterDepthSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024bd368, &ActorWaterDepthSelect::isFailed);
BOTW_EXPORT(0x024bd3a4, &ActorWaterDepthSelect::isFinished);
BOTW_EXPORT(0x024bd3e0, &ActorWaterDepthSelect::isChangeable);

} // namespace uking::ai
