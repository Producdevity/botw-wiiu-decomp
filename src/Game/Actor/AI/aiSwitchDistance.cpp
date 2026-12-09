// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwitchDistance.h"

namespace uking::ai {

void SwitchDistance::loadParams_() {
    botw::abi::call<void>(0x02912b28u, this); // base::loadParams_
    getStaticParam(&mOnDis_s, "OnDis");
    getStaticParam(&mOffsetDis_s, "OffsetDis");
    getStaticParam(&mChangeSeq_s, "ChangeSeq");
}

BOTW_EXPORT(0x02912e18, &SwitchDistance::loadParams_);

} // namespace uking::ai
