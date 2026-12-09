// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeCircleMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WizzrobeCircleMove::loadParams_() {
    botw::abi::call<void>(0x02549d1cu, this); // base::loadParams_
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mRadiusTimer_s, "RadiusTimer");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIsAttCentral_s, "IsAttCentral");
}

bool WizzrobeCircleMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02549d0cu, this, heap);
}

void WizzrobeCircleMove::leave_() { botw::abi::call<void>(0x02549d18u, this); }

BOTW_EXPORT(0x0297fabc, &WizzrobeCircleMove::loadParams_);

BOTW_EXPORT(0x0297f844, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02549cb8u>);
BOTW_EXPORT(0x0297f898, &WizzrobeCircleMove::init_);
BOTW_EXPORT(0x0297fab8, &WizzrobeCircleMove::leave_);
BOTW_EXPORT(0x02980350, &aiHandlePendingChildChange);

} // namespace uking::ai
