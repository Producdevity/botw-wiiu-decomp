// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimalASPlay.h"

namespace uking::action {

void ForkAnimalASPlay::loadParams_() {
    getStaticParam(&mAllowChangeableFrame_s, "AllowChangeableFrame");
    getStaticParam(&mSelectNextGearType_s, "SelectNextGearType");
    getStaticParam(&mSelectNextGear_s, "SelectNextGear");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x021e810c, &ForkAnimalASPlay::loadParams_);

} // namespace uking::action
