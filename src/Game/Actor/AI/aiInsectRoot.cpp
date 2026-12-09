// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInsectRoot.h"

namespace uking::ai {

void InsectRoot::loadParams_() {
    botw::abi::call<void>(0x02534b3cu, this); // uking::ai::CapturedActorRoot::loadParams_
    getStaticParam(&mIsEscapeInWater_s, "IsEscapeInWater");
}

BOTW_EXPORT(0x026d48a8, &InsectRoot::loadParams_);

} // namespace uking::ai
