// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniNeckSpinBeam.h"

namespace uking::action {

void GuardianMiniNeckSpinBeam::loadParams_() {
    botw::abi::call<void>(0x02112678u, this); // uking::action::BeamNeckSpin::loadParams_
    getStaticParam(&mSpinNum_s, "SpinNum");
    getStaticParam(&mMaxLengthTime_s, "MaxLengthTime");
    getStaticParam(&mIsStraight_s, "IsStraight");
}

BOTW_EXPORT(0x02273e44, &GuardianMiniNeckSpinBeam::loadParams_);

} // namespace uking::action
