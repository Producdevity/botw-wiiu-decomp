// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/Action/actionNPCTurnAction.h"

namespace uking::action {

void NPCTurnAction::loadParams_() {
    getStaticParam(&mTurnFrame_s, "TurnFrame");
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x03328888, &NPCTurnAction::loadParams_);

} // namespace uking::action
