// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMove2HomePos.h"

namespace uking::action {

void Move2HomePos::loadParams_() {
    botw::abi::call<void>(0x022fcadcu, this); // base::loadParams_
    getStaticParam(&mVibDirection_s, "VibDirection");
    getStaticParam(&mVibPattern_s, "VibPattern");
    getStaticParam(&mVibPower_s, "VibPower");
    getStaticParam(&mVibRange_s, "VibRange");
    getStaticParam(&mIsVibration_s, "IsVibration");
}

BOTW_EXPORT(0x022f85a0, &Move2HomePos::loadParams_);

} // namespace uking::action
