// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenItemDownloadDemo.h"

namespace uking::action {

void OpenItemDownloadDemo::loadParams_() {
    getDynamicParam(&mItemType_d, "ItemType");
    getDynamicParam(&mIsEquip_d, "IsEquip");
    getDynamicParam(&mIsPowerUp_d, "IsPowerUp");
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

BOTW_EXPORT(0x0234d9c0, &OpenItemDownloadDemo::loadParams_);

} // namespace uking::action
