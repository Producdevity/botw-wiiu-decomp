#include "Game/Actor/AI/aiSiteBossArrowRainAttack.h"

namespace uking::ai {

bool SiteBossArrowRainAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028c3348u, this, heap);
}

void SiteBossArrowRainAttack::loadParams_() { botw::abi::call<void>(0x028c3c90u, this); }

BOTW_EXPORT(0x028a9a40, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028c32d4u>);
BOTW_EXPORT(0x028a9a94, &SiteBossArrowRainAttack::init_);
BOTW_EXPORT(0x028aa18c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028aa1c8, &aiPostLeave);

BOTW_EXPORT(0x028a9c5c, &SiteBossArrowRainAttack::loadParams_);

} // namespace uking::ai
