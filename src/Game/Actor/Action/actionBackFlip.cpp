// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackFlip.h"

namespace uking::action {

void BackFlip::loadParams_() {
    botw::abi::call<void>(0x020ec0a8u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mPosRestRatio_s, "PosRestRatio");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mNearGrHeight_s, "NearGrHeight");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

BOTW_EXPORT(0x020f7dfc, &BackFlip::loadParams_);

} // namespace uking::action
