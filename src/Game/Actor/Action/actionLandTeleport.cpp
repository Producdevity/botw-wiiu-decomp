// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandTeleport.h"

namespace uking::action {

void LandTeleport::loadParams_() {
    botw::abi::call<void>(0x02421aa8u, this); // uking::action::TeleportBase::loadParams_
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mDistY_s, "DistY");
    getStaticParam(&mSearchClosestPointRadius_s, "SearchClosestPointRadius");
    getStaticParam(&mIsNormalizeAxisY_s, "IsNormalizeAxisY");
}

BOTW_EXPORT(0x022cc3e4, &LandTeleport::loadParams_);

} // namespace uking::action
