// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenEnduranceFloorNumber.h"

namespace uking::action {

void OpenEnduranceFloorNumber::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
    getDynamicParam(&mGameDataIntFloorNum_d, "GameDataIntFloorNum");
}

BOTW_EXPORT(0x0234af90, &OpenEnduranceFloorNumber::loadParams_);

} // namespace uking::action
