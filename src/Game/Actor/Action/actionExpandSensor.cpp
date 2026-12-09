// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExpandSensor.h"

namespace uking::action {

void ExpandSensor::loadParams_() {
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
    getStaticParam(&mAtkType_s, "AtkType");
    getStaticParam(&mOffLength_s, "OffLength");
    getStaticParam(&mOnLength_s, "OnLength");
}

BOTW_EXPORT(0x021cc6c0, &ExpandSensor::loadParams_);

} // namespace uking::action
