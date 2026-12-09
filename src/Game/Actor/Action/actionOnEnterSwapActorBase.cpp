// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnEnterSwapActorBase.h"

namespace uking::action {

void OnEnterSwapActorBase::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mOnGroundPos_s, "OnGroundPos");
}

BOTW_EXPORT(0x02342dd0, &OnEnterSwapActorBase::loadParams_);

} // namespace uking::action
