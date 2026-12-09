// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnToActor.h"

namespace uking::action {

void TurnToActor::loadParams_() {
    botw::abi::call<void>(0x03119b20u, this); // base::loadParams_
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mDemoASName_d, "DemoASName");
}

BOTW_EXPORT(0x03118038, &TurnToActor::loadParams_);

} // namespace uking::action
