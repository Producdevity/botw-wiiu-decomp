// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiActorName.h"

namespace uking::action {

void EventPlayUiActorName::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mActorType_d, "ActorType");
    getDynamicParam(&mActorName_d, "ActorName");
}

BOTW_EXPORT(0x021aefd4, &EventPlayUiActorName::loadParams_);

} // namespace uking::action
