// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTurnAndLookToObject.h"

namespace uking::action {

void PlayerTurnAndLookToObject::loadParams_() {
    botw::abi::call<void>(0x02caf1f8u, this); // base::loadParams_
    getDynamicParam(&mIsUseSlowTurn_d, "IsUseSlowTurn");
    getDynamicParam(&mIsTurnToLookAtPos_d, "IsTurnToLookAtPos");
}

BOTW_EXPORT(0x02cead7c, &PlayerTurnAndLookToObject::loadParams_);

} // namespace uking::action
