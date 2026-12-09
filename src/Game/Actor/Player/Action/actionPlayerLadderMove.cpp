// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderMove.h"

namespace uking::action {

void PlayerLadderMove::loadParams_() { getStaticParam(&mDownMoveSpeed_s, "DownMoveSpeed"); }

bool PlayerLadderMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff88u, 0x10491028u, 0x101d2870u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2830u>>(type);
}

bool PlayerLadderMove::isChangeable() const { return true; }

void PlayerLadderMove::leave_() {}

BOTW_EXPORT(0x02ca65e0, &PlayerLadderMove::loadParams_);

BOTW_EXPORT(0x02ca68d8, &PlayerLadderMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca6a18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ca6a6c, &PlayerLadderMove::isChangeable);
BOTW_EXPORT(0x02ca6a74, &PlayerLadderMove::leave_);

} // namespace uking::action
