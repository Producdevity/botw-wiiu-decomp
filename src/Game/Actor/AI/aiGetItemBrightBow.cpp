// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGetItemBrightBow.h"

namespace uking::ai {

void GetItemBrightBow::loadParams_() {
    botw::abi::call<void>(0x02651530u, this); // base::loadParams_
    getStaticParam(&mGetRadius_s, "GetRadius");
}

BOTW_EXPORT(0x02650d9c, &GetItemBrightBow::loadParams_);

} // namespace uking::ai
