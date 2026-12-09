// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetImpulseDamageMin.h"

namespace uking::action {

void SetImpulseDamageMin::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsGuardable_s, "IsGuardable");
    getStaticParam(&mIsGuarantee_s, "IsGuarantee");
}

BOTW_EXPORT(0x023a696c, &SetImpulseDamageMin::loadParams_);

} // namespace uking::action
