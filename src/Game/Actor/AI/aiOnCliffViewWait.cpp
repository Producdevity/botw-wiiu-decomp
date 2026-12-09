// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOnCliffViewWait.h"

namespace uking::ai {

void OnCliffViewWait::loadParams_() {
    botw::abi::call<void>(0x0295f99cu, this); // base::loadParams_
    getMapUnitParam(&mOnCliffTurn_m, "OnCliffTurn");
}

BOTW_EXPORT(0x027e2f5c, &OnCliffViewWait::loadParams_);

} // namespace uking::ai
