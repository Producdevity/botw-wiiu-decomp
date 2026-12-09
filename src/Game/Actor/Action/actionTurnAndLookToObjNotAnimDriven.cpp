// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndLookToObjNotAnimDriven.h"

namespace uking::action {

void TurnAndLookToObjNotAnimDriven::loadParams_() {
    botw::abi::call<void>(0x02432958u, this); // uking::action::TurnAndLookToObjBase::loadParams_
    getDynamicParam(&mRotSpdMax_d, "RotSpdMax");
    getDynamicParam(&mRotSpdMin_d, "RotSpdMin");
    getDynamicParam(&mRotInitSpd_d, "RotInitSpd");
    getDynamicParam(&mRotAccel_d, "RotAccel");
    getDynamicParam(&mRotRate_d, "RotRate");
}

BOTW_EXPORT(0x02436e84, &TurnAndLookToObjNotAnimDriven::loadParams_);

} // namespace uking::action
