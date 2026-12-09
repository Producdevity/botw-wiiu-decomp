// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseReinsBindAction.h"

namespace uking::action {

void HorseReinsBindAction::loadParams_() {
    botw::abi::call<void>(0x032ce088u, this); // base::loadParams_
    getDynamicParam(&mIsLeftBind_d, "IsLeftBind");
    getDynamicParam(&mIsRightBind_d, "IsRightBind");
    getDynamicParam(&mRider_d, "Rider");
    getDynamicParam(&mHorse_d, "Horse");
}

BOTW_EXPORT(0x032ccabc, &HorseReinsBindAction::loadParams_);

} // namespace uking::action
