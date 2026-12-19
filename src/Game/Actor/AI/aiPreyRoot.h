// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PreyRoot : public ksys::act::ai::Ai {
  public:
    static PreyRoot* construct(PreyRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAfterEscapeForceEndState_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mEscapeForceEndTime_s{};
    gptr<const be<bool>> mIsCheckFreeFall_s{};
    gptr<const be<bool>> mIsCheckStuckConsiderY_s{};
    gptr<const be<bool>> mIsUseWeakForcePushOutside_s{};
    gptr<const be<bool>> mIsEnableEscapeForceEndCheck_s{};
    gptr<be<s32>> mCreateDeadConditionType_a{};
    gptr<be<f32>> mFramesStuckOnTerrain_a{};
    gptr<be<bool>> mIsStuckOnTerrain_a{};
    gptr<be<bool>> mIsChangeableStateFreeFall_a{};
    gptr<be<bool>> mIsUseTerritory_a{};
    BOTW_PAD(0x50, 0x84);
    gptr<void> mEnemyD4{};
    sead::Vector3f mForwardD8{};
    sead::Vector3f mStartPosE4{};
    be<f32> mTimerF0{};
    be<f32> mTimerF4{};
    BOTW_PAD(0xf8, 0x4);
    be<f32> mTimerFC{};
    be<f32> mTimer100{};
    be<f32> mTimer104{};
    u8 mSub108[0x2c]{};
    be<f32> mEscapeTimer134{};
    be<f32> mEscapeTimer138{};
    be<f32> mEscapeTimer13C{};
    BOTW_PAD(0x140, 0x8);
    u8 mCanGrab{};
    u8 mPad149[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreyRoot, mAfterEscapeForceEndState_s, 0x20);
        BOTW_CHECK_OFFSET(PreyRoot, mInWaterDepth_s, 0x24);
        BOTW_CHECK_OFFSET(PreyRoot, mEscapeForceEndTime_s, 0x28);
        BOTW_CHECK_OFFSET(PreyRoot, mIsCheckFreeFall_s, 0x2c);
        BOTW_CHECK_OFFSET(PreyRoot, mIsCheckStuckConsiderY_s, 0x30);
        BOTW_CHECK_OFFSET(PreyRoot, mIsUseWeakForcePushOutside_s, 0x34);
        BOTW_CHECK_OFFSET(PreyRoot, mIsEnableEscapeForceEndCheck_s, 0x38);
        BOTW_CHECK_OFFSET(PreyRoot, mCreateDeadConditionType_a, 0x3c);
        BOTW_CHECK_OFFSET(PreyRoot, mFramesStuckOnTerrain_a, 0x40);
        BOTW_CHECK_OFFSET(PreyRoot, mIsStuckOnTerrain_a, 0x44);
        BOTW_CHECK_OFFSET(PreyRoot, mIsChangeableStateFreeFall_a, 0x48);
        BOTW_CHECK_OFFSET(PreyRoot, mIsUseTerritory_a, 0x4c);
        BOTW_CHECK_OFFSET(PreyRoot, mEnemyD4, 0xd4);
        BOTW_CHECK_OFFSET(PreyRoot, mForwardD8, 0xd8);
        BOTW_CHECK_OFFSET(PreyRoot, mStartPosE4, 0xe4);
        BOTW_CHECK_OFFSET(PreyRoot, mTimerF0, 0xf0);
        BOTW_CHECK_OFFSET(PreyRoot, mTimerF4, 0xf4);
        BOTW_CHECK_OFFSET(PreyRoot, mTimerFC, 0xfc);
        BOTW_CHECK_OFFSET(PreyRoot, mTimer100, 0x100);
        BOTW_CHECK_OFFSET(PreyRoot, mTimer104, 0x104);
        BOTW_CHECK_OFFSET(PreyRoot, mSub108, 0x108);
        BOTW_CHECK_OFFSET(PreyRoot, mEscapeTimer134, 0x134);
        BOTW_CHECK_OFFSET(PreyRoot, mEscapeTimer138, 0x138);
        BOTW_CHECK_OFFSET(PreyRoot, mEscapeTimer13C, 0x13c);
        BOTW_CHECK_OFFSET(PreyRoot, mCanGrab, 0x148);
    }
};
BOTW_CHECK_SIZE(PreyRoot, 0x14c);

} // namespace uking::ai
