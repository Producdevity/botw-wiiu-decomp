// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseMeanderRun.h"

namespace uking::action {

void BattleCloseMeanderRun::loadParams_() {
    botw::abi::call<void>(0x020f464cu, this); // base::loadParams_
    getStaticParam(&mMeanderWidth_s, "MeanderWidth");
    getStaticParam(&mMeanderSpeed_s, "MeanderSpeed");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
}

BOTW_EXPORT(0x0210c578, &BattleCloseMeanderRun::loadParams_);

} // namespace uking::action
