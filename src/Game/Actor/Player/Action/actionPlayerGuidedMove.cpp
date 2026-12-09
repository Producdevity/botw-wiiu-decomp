// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuidedMove.h"

namespace uking::action {

void PlayerGuidedMove::loadParams_() {
    getStaticParam(&mDecSpdDist_s, "DecSpdDist");
    getDynamicParam(&mStickValue_d, "StickValue");
    getStaticParam(&mForceTurnDist_s, "ForceTurnDist");
}

bool PlayerGuidedMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe44u, 0x10490eb8u, 0x101ccd80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ccd70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ccd60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ccd50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ccd40u>>(type);
}

bool PlayerGuidedMove::isChangeable() const { return false; }

void PlayerGuidedMove::leave_() {}

BOTW_EXPORT(0x02c81090, &PlayerGuidedMove::loadParams_);

BOTW_EXPORT(0x02c816b4, &PlayerGuidedMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c817f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c81848, &PlayerGuidedMove::isChangeable);
BOTW_EXPORT(0x02c81850, &PlayerGuidedMove::leave_);

} // namespace uking::action
