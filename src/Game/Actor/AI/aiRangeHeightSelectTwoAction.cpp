// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRangeHeightSelectTwoAction.h"

namespace uking::ai {

void RangeHeightSelectTwoAction::loadParams_() {
    botw::abi::call<void>(0x02851b98u, this); // base::loadParams_
    getStaticParam(&mMaxY_s, "MaxY");
    getStaticParam(&mMinY_s, "MinY");
}

BOTW_EXPORT(0x0284edc4, &RangeHeightSelectTwoAction::loadParams_);

} // namespace uking::ai
