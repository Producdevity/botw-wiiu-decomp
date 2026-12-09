// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiHorseRiddenByNPCBase.h"

namespace uking::ai {

void HorseRiddenByNPCBase::loadParams_() {
    getStaticParam(&mIsEscapeFromSameActorType_s, "IsEscapeFromSameActorType");
}

BOTW_EXPORT(0x032c1900, &HorseRiddenByNPCBase::loadParams_);

} // namespace uking::ai
