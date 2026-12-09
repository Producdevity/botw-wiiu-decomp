// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeSceneBase.h"

namespace uking::action {

void ChangeSceneBase::loadParams_() {
    getDynamicParam(&mStartType_d, "StartType");
    getDynamicParam(&mEvflName_d, "EvflName");
    getDynamicParam(&mEntryPointName_d, "EntryPointName");
}

BOTW_EXPORT(0x021399f4, &ChangeSceneBase::loadParams_);

} // namespace uking::action
