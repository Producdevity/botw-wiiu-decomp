// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGerudoHeroSoulGiftRoot.h"

namespace uking::ai {

void GerudoHeroSoulGiftRoot::loadParams_() {
    botw::abi::call<void>(0x026a82ccu, this); // uking::ai::HeroSoulGiftRoot::loadParams_
    getStaticParam(&mMaxLength_s, "MaxLength");
}

BOTW_EXPORT(0x0264dd9c, &GerudoHeroSoulGiftRoot::loadParams_);

} // namespace uking::ai
