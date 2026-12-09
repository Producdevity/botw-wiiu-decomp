// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationTurnWithAnim.h"

namespace uking::action {

void PlayerDestinationTurnWithAnim::loadParams_() {
    botw::abi::call<void>(0x02c81c48u, this); // base::loadParams_
    getDynamicParam(&mIsWaitASFinish_d, "IsWaitASFinish");
    getDynamicParam(&mUsePartBind_d, "UsePartBind");
    getDynamicParam(&mASName_d, "ASName");
}

BOTW_EXPORT(0x02c84500, &PlayerDestinationTurnWithAnim::loadParams_);

} // namespace uking::action
