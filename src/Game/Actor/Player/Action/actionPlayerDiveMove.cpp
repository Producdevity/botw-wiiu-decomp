// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDiveMove.h"

namespace uking::action {

void PlayerDiveMove::loadParams_() {
    getStaticParam(&mAnmDrivenDist_s, "AnmDrivenDist");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool PlayerDiveMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fee0u, 0x10490f84u, 0x101cd854u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd814u>>(type);
}

bool PlayerDiveMove::isChangeable() const { return false; }

BOTW_EXPORT(0x02c86444, &PlayerDiveMove::loadParams_);

BOTW_EXPORT(0x02c86aa0, &PlayerDiveMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c86be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c86c34, &PlayerDiveMove::isChangeable);

} // namespace uking::action
