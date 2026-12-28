// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossSlowWarpMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAfterImage0AppearFrame_s{};
    gptr<const be<f32>> mAfterImage1AppearFrame_s{};
    gptr<const be<f32>> mAppearFrame_s{};
    gptr<const be<bool>> mTurnFirst_s{};
    gptr<be<f32>> mCurrentFrame_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveDstPos_d{};
    gptr<sead::Vector3f> mAfterImage0Pos_d{};
    gptr<sead::Vector3f> mAfterImage1Pos_d{};
    std::array<sead::Vector3f, 3> mPositions{};
    be<s32> mStage{};
    u8 mFlag6C{};
    BOTW_PAD(0x6d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mAfterImage0AppearFrame_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mAfterImage1AppearFrame_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mAppearFrame_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mTurnFirst_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mCurrentFrame_d, 0x30);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mMoveDstPos_d, 0x38);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mAfterImage0Pos_d, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mAfterImage1Pos_d, 0x40);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mPositions, 0x44);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mStage, 0x68);
        BOTW_CHECK_OFFSET(PriestBossSlowWarpMove, mFlag6C, 0x6c);
    }
};
BOTW_CHECK_SIZE(PriestBossSlowWarpMove, 0x70);

} // namespace uking::ai
