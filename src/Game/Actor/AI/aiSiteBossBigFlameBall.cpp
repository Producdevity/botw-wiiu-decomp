// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBigFlameBall.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SiteBossBigFlameBall::loadParams_() {
    botw::abi::call<void>(0x028b1a38u, this); // uking::ai::SiteBossFlameBall::loadParams_
    getStaticParam(&mDestOffset_s, "DestOffset");
    getStaticParam(&mDestOffset1_s, "DestOffset1");
    getMapUnitParam(&mSpeed_m, "Speed");
    getMapUnitParam(&mRotOffset_m, "RotOffset");
}

bool SiteBossBigFlameBall::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028b1728u, this, heap);
}

void SiteBossBigFlameBall::leave_() { botw::abi::call<void>(0x028b1a34u, this); }

BOTW_EXPORT(0x028ab6fc, &SiteBossBigFlameBall::loadParams_);

BOTW_EXPORT(0x028ab5e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028b16d4u>);
BOTW_EXPORT(0x028ab638, &SiteBossBigFlameBall::init_);
BOTW_EXPORT(0x028ab6f8, &SiteBossBigFlameBall::leave_);
BOTW_EXPORT(0x028abbec, &aiHandlePendingChildChange);

} // namespace uking::ai
