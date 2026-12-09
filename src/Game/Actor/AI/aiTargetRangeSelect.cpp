// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetRangeSelect.h"

namespace uking::ai {

void TargetRangeSelect::loadParams_() {
    botw::abi::call<void>(0x02787fa4u, this); // base::loadParams_
    getStaticParam(&mIsXZOnly_s, "IsXZOnly");
}

BOTW_EXPORT(0x02930770, &TargetRangeSelect::loadParams_);

} // namespace uking::ai
