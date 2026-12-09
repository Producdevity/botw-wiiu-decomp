// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeScheduleAnchor.h"

namespace uking::action {

void ChangeScheduleAnchor::loadParams_() {
    getDynamicParam(&mScheduleName_d, "ScheduleName");
    getDynamicParam(&mAnchorUniqueName_d, "AnchorUniqueName");
}

BOTW_EXPORT(0x0213c3e0, &ChangeScheduleAnchor::loadParams_);

} // namespace uking::action
