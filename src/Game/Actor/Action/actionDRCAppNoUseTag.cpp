// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDRCAppNoUseTag.h"

namespace uking::action {

void DRCAppNoUseTag::loadParams_() {
    botw::abi::call<void>(0x021073a8u, this); // base::loadParams_
    getMapUnitParam(&mDRCAppNoUseCause_m, "DRCAppNoUseCause");
}

BOTW_EXPORT(0x0216fb0c, &DRCAppNoUseTag::loadParams_);

} // namespace uking::action
