// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnToEmptySpace.h"

namespace uking::action {

void TurnToEmptySpace::loadParams_() {
    botw::abi::call<void>(0x02436e84u,
                          this); // uking::action::TurnAndLookToObjNotAnimDriven::loadParams_
    getStaticParam(&mCheckDistance_s, "CheckDistance");
    getStaticParam(&mCheckAngOffset_s, "CheckAngOffset");
    getStaticParam(&mCheckShapeRadius_s, "CheckShapeRadius");
    getStaticParam(&mCastOffset_s, "CastOffset");
    getStaticParam(&mCheckAngOffsetX_s, "CheckAngOffsetX");
}

BOTW_EXPORT(0x0243b554, &TurnToEmptySpace::loadParams_);

} // namespace uking::action
