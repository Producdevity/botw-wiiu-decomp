// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLinearFlyAttackBase.h"

namespace uking::action {

void LinearFlyAttackBase::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAttackSpeed_s, "AttackSpeed");
    getStaticParam(&mAttackSlowDownRatio_s, "AttackSlowDownRatio");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x022e6a50, &LinearFlyAttackBase::loadParams_);

} // namespace uking::action
