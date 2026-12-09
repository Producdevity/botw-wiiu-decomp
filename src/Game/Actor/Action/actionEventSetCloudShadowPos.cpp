// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetCloudShadowPos.h"

namespace uking::action {

void EventSetCloudShadowPos::loadParams_() {
    getDynamicParam(&msetPos_x_d, "setPos_x");
    getDynamicParam(&msetPos_y_d, "setPos_y");
}

BOTW_EXPORT(0x021bc044, &EventSetCloudShadowPos::loadParams_);

} // namespace uking::action
