// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHideBarrelCarried.h"

namespace uking::action {

void HideBarrelCarried::loadParams_() {
    botw::abi::call<void>(0x02133554u, this); // uking::action::Carried::loadParams_
    getStaticParam(&mCutLength_s, "CutLength");
}

BOTW_EXPORT(0x0227aa58, &HideBarrelCarried::loadParams_);

} // namespace uking::action
