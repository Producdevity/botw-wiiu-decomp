// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChildSelector.h"

namespace uking::ai {

void ChildSelector::loadParams_() {
    getStaticParam(&mIsNoChildForceEnd_s, "IsNoChildForceEnd");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
}

BOTW_EXPORT(0x02541120, &ChildSelector::loadParams_);

} // namespace uking::ai
