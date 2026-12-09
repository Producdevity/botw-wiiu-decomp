// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolfBallRoot.h"

namespace uking::ai {

void GolfBallRoot::loadParams_() {
    getStaticParam(&mIntSmashJudgeFrame_s, "IntSmashJudgeFrame");
    getStaticParam(&mIntSmashContinueFrame_s, "IntSmashContinueFrame");
    getStaticParam(&mFloatJudgeSmash_s, "FloatJudgeSmash");
    getStaticParam(&mFloatJudgeStop_s, "FloatJudgeStop");
}

BOTW_EXPORT(0x02669564, &GolfBallRoot::loadParams_);

} // namespace uking::ai
