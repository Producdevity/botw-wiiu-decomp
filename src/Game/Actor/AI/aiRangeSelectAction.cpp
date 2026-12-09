// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRangeSelectAction.h"

namespace uking::ai {

void RangeSelectAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsSelectEveryFrame_s, "IsSelectEveryFrame");
    getStaticParam(&mIsRangeXZ_s, "IsRangeXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028508e0, &RangeSelectAction::loadParams_);

} // namespace uking::ai
