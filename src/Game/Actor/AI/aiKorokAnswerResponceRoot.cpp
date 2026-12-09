// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokAnswerResponceRoot.h"

namespace uking::ai {

void KorokAnswerResponceRoot::loadParams_() {
    getMapUnitParam(&mEffectDispSize_m, "EffectDispSize");
    getMapUnitParam(&mIsNoResponceSound_m, "IsNoResponceSound");
    getMapUnitParam(&mEffectDispActorName_m, "EffectDispActorName");
    getMapUnitParam(&mEffectDIspOffset_m, "EffectDIspOffset");
}

BOTW_EXPORT(0x026e9b20, &KorokAnswerResponceRoot::loadParams_);

} // namespace uking::ai
