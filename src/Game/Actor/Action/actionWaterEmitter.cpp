// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterEmitter.h"

namespace uking::action {

void WaterEmitter::loadParams_() {
    getStaticParam(&mEffectType_s, "EffectType");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mOffset_s, "Offset");
    getStaticParam(&mVelocityDir_s, "VelocityDir");
}

BOTW_EXPORT(0x0245c0ec, &WaterEmitter::loadParams_);

} // namespace uking::action
