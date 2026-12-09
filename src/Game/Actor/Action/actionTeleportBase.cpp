// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleportBase.h"

namespace uking::action {

void TeleportBase::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEffectName_s, "EffectName");
    getStaticParam(&mIsLifeGageKeep_s, "IsLifeGageKeep");
}

BOTW_EXPORT(0x02421aa8, &TeleportBase::loadParams_);

} // namespace uking::action
