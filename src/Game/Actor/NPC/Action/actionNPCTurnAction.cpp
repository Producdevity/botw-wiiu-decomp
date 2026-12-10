// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/Action/actionNPCTurnAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NPCTurnAction::loadParams_() {
    getStaticParam(&mTurnFrame_s, "TurnFrame");
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void NPCTurnAction::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x03328850, &NPCTurnAction::leave_);
BOTW_EXPORT(0x03328888, &NPCTurnAction::loadParams_);

} // namespace uking::action
