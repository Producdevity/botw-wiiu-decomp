// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCLerpAction : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotateSpeed_s{};
    gptr<const be<f32>> mArriveDist_s{};
    gptr<const be<bool>> mIsRotateByRot_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetRot_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCLerpAction, mRotateSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(NPCLerpAction, mArriveDist_s, 0x14);
        BOTW_CHECK_OFFSET(NPCLerpAction, mIsRotateByRot_s, 0x18);
        BOTW_CHECK_OFFSET(NPCLerpAction, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(NPCLerpAction, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(NPCLerpAction, mTargetRot_d, 0x28);
    }
};
BOTW_CHECK_SIZE(NPCLerpAction, 0x2c);

} // namespace uking::action
