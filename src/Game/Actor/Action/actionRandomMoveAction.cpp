// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRandomMoveAction.h"

namespace uking::action {

void RandomMoveAction::loadParams_() {
    getStaticParam(&mIsSuccessWhenGoalReached_s, "IsSuccessWhenGoalReached");
}

BOTW_EXPORT(0x03116c8c, &RandomMoveAction::loadParams_);

} // namespace uking::action
