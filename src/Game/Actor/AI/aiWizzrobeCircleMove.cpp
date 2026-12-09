// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeCircleMove.h"

namespace uking::ai {

void WizzrobeCircleMove::loadParams_() {
    botw::abi::call<void>(0x02549d1cu, this); // base::loadParams_
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mRadiusTimer_s, "RadiusTimer");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIsAttCentral_s, "IsAttCentral");
}

BOTW_EXPORT(0x0297fabc, &WizzrobeCircleMove::loadParams_);

} // namespace uking::ai
