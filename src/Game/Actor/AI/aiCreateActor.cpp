// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCreateActor.h"

namespace uking::ai {

void CreateActor::loadParams_() {
    getStaticParam(&mCreatePriorityState_s, "CreatePriorityState");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mActorName_s, "ActorName");
}

BOTW_EXPORT(0x02558070, &CreateActor::loadParams_);

} // namespace uking::ai
