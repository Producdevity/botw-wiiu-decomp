// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/Action/actionNPCLerpAction.h"

namespace uking::action {

void NPCLerpAction::loadParams_() {
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mArriveDist_s, "ArriveDist");
    getStaticParam(&mIsRotateByRot_s, "IsRotateByRot");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetRot_d, "TargetRot");
}

BOTW_EXPORT(0x033255f0, &NPCLerpAction::loadParams_);

} // namespace uking::action
