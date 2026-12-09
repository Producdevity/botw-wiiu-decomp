// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowRoot.h"

namespace uking::ai {

void SiteBossBowRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mArrowRainAttackPower_s, "ArrowRainAttackPower");
    getStaticParam(&mAtMinPower_s, "AtMinPower");
    getStaticParam(&mReflectArrowAttackPower_s, "ReflectArrowAttackPower");
    getStaticParam(&mDemoName_s, "DemoName");
}

BOTW_EXPORT(0x028b1154, &SiteBossBowRoot::loadParams_);

} // namespace uking::ai
