// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatWait.h"

namespace uking::action {

void WaterFloatWait::loadParams_() {
    botw::abi::call<void>(0x0245f138u, this); // uking::action::WaterFloatImmobile::loadParams_
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsEndWhenASFinished_s, "IsEndWhenASFinished");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0245f7c4, &WaterFloatWait::loadParams_);

} // namespace uking::action
