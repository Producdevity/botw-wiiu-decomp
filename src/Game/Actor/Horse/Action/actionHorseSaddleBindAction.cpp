// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSaddleBindAction.h"

namespace uking::action {

void HorseSaddleBindAction::loadParams_() {
    botw::abi::call<void>(0x032d0290u, this); // base::loadParams_
    getDynamicParam(&mIsLeftBind_d, "IsLeftBind");
    getDynamicParam(&mIsRightBind_d, "IsRightBind");
    getDynamicParam(&mIsZelda_d, "IsZelda");
    getDynamicParam(&mRider_d, "Rider");
    getDynamicParam(&mHorse_d, "Horse");
}

BOTW_EXPORT(0x032ceeb4, &HorseSaddleBindAction::loadParams_);

} // namespace uking::action
