// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowDungeonRotate.h"

namespace uking::action {

void FollowDungeonRotate::loadParams_() {
    getStaticParam(&mIsChangeableOnEnter_s, "IsChangeableOnEnter");
    getStaticParam(&mIsSetNoHit_s, "IsSetNoHit");
}

BOTW_EXPORT(0x021dbfb0, &FollowDungeonRotate::loadParams_);

} // namespace uking::action
