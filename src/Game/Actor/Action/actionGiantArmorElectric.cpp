// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantArmorElectric.h"

namespace uking::action {

void GiantArmorElectric::loadParams_() {
    botw::abi::call<void>(0x02257db8u, this); // uking::action::GiantArmorAction::loadParams_
    getStaticParam(&mTimeMin_s, "TimeMin");
}

BOTW_EXPORT(0x022587dc, &GiantArmorElectric::loadParams_);

} // namespace uking::action
