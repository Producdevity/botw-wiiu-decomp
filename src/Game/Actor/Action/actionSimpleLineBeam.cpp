// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleLineBeam.h"

namespace uking::action {

void SimpleLineBeam::loadParams_() {
    getStaticParam(&mIsGuarantee_s, "IsGuarantee");
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mIsGuardPierces_s, "IsGuardPierces");
    getStaticParam(&mIsSetAtIgnoreObstacle_s, "IsSetAtIgnoreObstacle");
}

BOTW_EXPORT(0x023ba6f0, &SimpleLineBeam::loadParams_);

} // namespace uking::action
