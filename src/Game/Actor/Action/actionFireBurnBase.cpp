// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFireBurnBase.h"

namespace uking::action {

void FireBurnBase::loadParams_() {
    getStaticParam(&mChemicalRigidOn_s, "ChemicalRigidOn");
    getMapUnitParam(&mInitBurnState_m, "InitBurnState");
}

BOTW_EXPORT(0x021d06ec, &FireBurnBase::loadParams_);

} // namespace uking::action
