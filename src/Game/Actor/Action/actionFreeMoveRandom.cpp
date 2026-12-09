// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveRandom.h"

namespace uking::action {

void FreeMoveRandom::loadParams_() {
    botw::abi::call<void>(0x0222aadcu, this); // uking::action::FreeMove::loadParams_
    getStaticParam(&mRandVertical_s, "RandVertical");
    getStaticParam(&mRandHorizontal_s, "RandHorizontal");
    getStaticParam(&mRandSpeedMax_s, "RandSpeedMax");
    getStaticParam(&mRandSpeedMin_s, "RandSpeedMin");
    getStaticParam(&mTargetDistance_s, "TargetDistance");
    getStaticParam(&mHeightMax_s, "HeightMax");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mMoveAreaRadius_s, "MoveAreaRadius");
}

BOTW_EXPORT(0x0222d098, &FreeMoveRandom::loadParams_);

} // namespace uking::action
