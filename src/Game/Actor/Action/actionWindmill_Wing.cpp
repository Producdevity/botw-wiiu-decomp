// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindmill_Wing.h"

namespace uking::action {

void Windmill_Wing::loadParams_() {
    getStaticParam(&mStartFrameRange_s, "StartFrameRange");
    getStaticParam(&mASPlaySpeedMin_s, "ASPlaySpeedMin");
    getStaticParam(&mASPlaySpeedMax_s, "ASPlaySpeedMax");
    getStaticParam(&mASPlaySpeedMinWindPower_s, "ASPlaySpeedMinWindPower");
    getStaticParam(&mASPlaySpeedMaxWindPower_s, "ASPlaySpeedMaxWindPower");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mIsTurnToWindDir_s, "IsTurnToWindDir");
}

BOTW_EXPORT(0x02469a6c, &Windmill_Wing::loadParams_);

} // namespace uking::action
