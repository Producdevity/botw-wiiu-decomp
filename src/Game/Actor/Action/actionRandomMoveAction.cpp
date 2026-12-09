// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRandomMoveAction.h"

namespace uking::action {

void RandomMoveAction::loadParams_() {
    getStaticParam(&mIsSuccessWhenGoalReached_s, "IsSuccessWhenGoalReached");
}

bool RandomMoveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x102821c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102821b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102821a8u>>(type);
}

BOTW_EXPORT(0x03116c8c, &RandomMoveAction::loadParams_);

BOTW_EXPORT(0x03116dd0, &RandomMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03116e94, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
