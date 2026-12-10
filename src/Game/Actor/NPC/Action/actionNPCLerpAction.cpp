// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/Action/actionNPCLerpAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NPCLerpAction::loadParams_() {
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mArriveDist_s, "ArriveDist");
    getStaticParam(&mIsRotateByRot_s, "IsRotateByRot");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetRot_d, "TargetRot");
}

void NPCLerpAction::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x033255b8, &NPCLerpAction::leave_);
BOTW_EXPORT(0x033255f0, &NPCLerpAction::loadParams_);

} // namespace uking::action
