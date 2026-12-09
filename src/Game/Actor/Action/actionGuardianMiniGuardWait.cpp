// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardWait.h"

namespace uking::action {

void GuardianMiniGuardWait::loadParams_() {
    botw::abi::call<void>(0x022749f0u, this); // base::loadParams_
    getStaticParam(&mGuardASName_s, "GuardASName");
}

BOTW_EXPORT(0x02272140, &GuardianMiniGuardWait::loadParams_);

} // namespace uking::action
