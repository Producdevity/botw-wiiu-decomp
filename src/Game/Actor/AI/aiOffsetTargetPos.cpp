// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOffsetTargetPos.h"

namespace uking::ai {

void OffsetTargetPos::loadParams_() {
    botw::abi::call<void>(0x02919b40u, this); // base::loadParams_
    getStaticParam(&mDir_s, "Dir");
    getStaticParam(&mOffset_s, "Offset");
    getStaticParam(&mMinDist_s, "MinDist");
    getStaticParam(&mSideDist_s, "SideDist");
    getStaticParam(&mIsRandSide_s, "IsRandSide");
}

BOTW_EXPORT(0x027e0ac4, &OffsetTargetPos::loadParams_);

} // namespace uking::ai
