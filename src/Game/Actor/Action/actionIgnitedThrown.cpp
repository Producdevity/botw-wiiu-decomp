// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIgnitedThrown.h"

namespace uking::action {

bool IgnitedThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489620u, 0x10489624u, 0x10070ca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10070c90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10070c80u>>(type);
}

bool IgnitedThrown::init_(sead::Heap* heap) { return true; }

void IgnitedThrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mDamageScale_s, "DamageScale");
    getStaticParam(&mFinishWaterDepth_s, "FinishWaterDepth");
    getStaticParam(&mIsScaling_s, "IsScaling");
    getStaticParam(&mIsFinishedByOneHit_s, "IsFinishedByOneHit");
    getStaticParam(&mIsFadeIn_s, "IsFadeIn");
    getStaticParam(&mIsAbleGuard_s, "IsAbleGuard");
    getStaticParam(&mIsForceOnly_s, "IsForceOnly");
    getStaticParam(&mAS_s, "AS");
}

BOTW_EXPORT(0x022a3258, &IgnitedThrown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022a2524, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a2704, &IgnitedThrown::init_);
BOTW_EXPORT(0x022a301c, &IgnitedThrown::loadParams_);

} // namespace uking::action
