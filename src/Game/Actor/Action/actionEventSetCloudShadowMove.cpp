// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetCloudShadowMove.h"

namespace uking::action {

void EventSetCloudShadowMove::loadParams_() {
    getDynamicParam(&msetSpeed_x_d, "setSpeed_x");
    getDynamicParam(&msetSpeed_y_d, "setSpeed_y");
}

BOTW_EXPORT(0x021bb964, &EventSetCloudShadowMove::loadParams_);

} // namespace uking::action
