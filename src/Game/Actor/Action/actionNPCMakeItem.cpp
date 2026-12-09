// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCMakeItem.h"

namespace uking::action {

void NPCMakeItem::loadParams_() {
    getDynamicParam(&mShopType_d, "ShopType");
    getDynamicParam(&mIncludePorch_d, "IncludePorch");
}

BOTW_EXPORT(0x0231a124, &NPCMakeItem::loadParams_);

} // namespace uking::action
