// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRushAttack.h"

namespace uking::action {

void EnemyRushAttack::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDisableUpdateTargetRadius_s, "DisableUpdateTargetRadius");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mMovePredictionRate_s, "MovePredictionRate");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0218b580, &EnemyRushAttack::loadParams_);

} // namespace uking::action
