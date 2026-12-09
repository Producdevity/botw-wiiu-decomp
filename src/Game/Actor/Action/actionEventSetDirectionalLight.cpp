// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetDirectionalLight.h"

namespace uking::action {

void EventSetDirectionalLight::loadParams_() {
    getDynamicParam(&mangleX_d, "angleX");
    getDynamicParam(&mangleY_d, "angleY");
}

BOTW_EXPORT(0x021bcd5c, &EventSetDirectionalLight::loadParams_);

} // namespace uking::action
