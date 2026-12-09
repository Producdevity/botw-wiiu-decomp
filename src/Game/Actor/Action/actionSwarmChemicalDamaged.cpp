// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmChemicalDamaged.h"

namespace uking::action {

void SwarmChemicalDamaged::loadParams_() {
    botw::abi::call<void>(0x024073dcu, this); // base::loadParams_
    getStaticParam(&mResetChemicalTimer_s, "ResetChemicalTimer");
    getStaticParam(&mIsResetAllObject_s, "IsResetAllObject");
}

BOTW_EXPORT(0x02406750, &SwarmChemicalDamaged::loadParams_);

} // namespace uking::action
