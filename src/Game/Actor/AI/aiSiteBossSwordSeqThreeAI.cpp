// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordSeqThreeAI.h"

namespace uking::ai {

void SiteBossSwordSeqThreeAI::loadParams_() {
    getStaticParam(&mIsSkipLastAction_s, "IsSkipLastAction");
    getDynamicParam(&mIsResetEndTime_d, "IsResetEndTime");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mIsNoCharge_d, "IsNoCharge");
    getDynamicParam(&mIsRestart_d, "IsRestart");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mOldTargetPos_d, "OldTargetPos");
}

BOTW_EXPORT(0x028e42f4, &SiteBossSwordSeqThreeAI::loadParams_);

} // namespace uking::ai
