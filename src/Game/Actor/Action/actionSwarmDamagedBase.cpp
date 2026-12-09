// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmDamagedBase.h"

namespace uking::action {

void SwarmDamagedBase::loadParams_() {
    getStaticParam(&mIgnoreHitGroundTime_s, "IgnoreHitGroundTime");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mRiseSpeedMin_s, "RiseSpeedMin");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mIsCreateDeadActor_s, "IsCreateDeadActor");
    getMapUnitParam(&mSubUnitNum_m, "SubUnitNum");
    getMapUnitParam(&mPatternID_m, "PatternID");
}

BOTW_EXPORT(0x0240840c, &SwarmDamagedBase::loadParams_);

} // namespace uking::action
