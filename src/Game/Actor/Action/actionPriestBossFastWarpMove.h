// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossFastWarpMove : public ksys::act::ai::Action {
  public:
    static PriestBossFastWarpMove* construct(PriestBossFastWarpMove* self, const InitArg* arg);
    bool isFinished() const;
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mAfterImage0AppearFrame_s{};
    gptr<const be<f32>> mAfterImage1AppearFrame_s{};
    gptr<const be<f32>> mAppearFrame_s{};
    sead::SafeString mASName_s{};
    gptr<be<f32>> mCurrentFrame_d{};
    gptr<be<bool>> mIsCloseMove_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveDstPos_d{};
    gptr<sead::Vector3f> mAfterImage0Pos_d{};
    gptr<sead::Vector3f> mAfterImage1Pos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mAfterImage0AppearFrame_s, 0x14);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mAfterImage1AppearFrame_s, 0x18);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mAppearFrame_s, 0x1c);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mCurrentFrame_d, 0x28);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mIsCloseMove_d, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mMoveDstPos_d, 0x34);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mAfterImage0Pos_d, 0x38);
        BOTW_CHECK_OFFSET(PriestBossFastWarpMove, mAfterImage1Pos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(PriestBossFastWarpMove, 0x40);

} // namespace uking::action
