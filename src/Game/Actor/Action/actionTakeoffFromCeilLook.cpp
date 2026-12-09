// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTakeoffFromCeilLook.h"

namespace uking::action {

void TakeoffFromCeilLook::loadParams_() {
    getStaticParam(&mDescentSpeed_s, "DescentSpeed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
}

BOTW_EXPORT(0x0241d744, &TakeoffFromCeilLook::loadParams_);

} // namespace uking::action
