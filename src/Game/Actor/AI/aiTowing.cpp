// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTowing.h"

namespace uking::ai {

void Towing::loadParams_() {
    getStaticParam(&mKeepMaxTime_s, "KeepMaxTime");
    getStaticParam(&mStopTowingDef_s, "StopTowingDef");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mAddSpeed_s, "AddSpeed");
    getStaticParam(&mStandardSpeed_s, "StandardSpeed");
    getStaticParam(&mBrakeDecSpeed_s, "BrakeDecSpeed");
    getStaticParam(&mAttFrontRate_s, "AttFrontRate");
    getStaticParam(&mSandCheckLength_s, "SandCheckLength");
    getStaticParam(&mSandCheckAngle_s, "SandCheckAngle");
}

BOTW_EXPORT(0x0293a11c, &Towing::loadParams_);

} // namespace uking::ai
