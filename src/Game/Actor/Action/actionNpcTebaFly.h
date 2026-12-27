// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NpcTebaFly : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTurnEnableFrame_s{};
    gptr<const be<f32>> mStartTurnDist_s{};
    gptr<const be<f32>> mTurnSpeed_s{};
    gptr<const be<f32>> mInterpolateTurnFrameForMaxSpeed_s{};
    gptr<const be<f32>> mInterpolateMoveFrameForMaxSpeed_s{};
    gptr<const be<f32>> mTurnEndRad_s{};
    gptr<const be<f32>> mMoveSpeedMin_s{};
    gptr<const be<f32>> mMoveSpeedMax_s{};
    gptr<const be<f32>> mTurnReduceSpeedRatio_s{};
    gptr<const be<f32>> mEvacuateRemainsDist_s{};
    gptr<const be<f32>> mTargetPosRatio_s{};
    gptr<const be<f32>> mPlayerApproachCannonDist_s{};
    be<u32> _40{};
    sead::Vector3f mTargetPos{};
    sead::Vector3f mTargetDir{};
    be<f32> mTurnTimer{};
    be<f32> mTurnTimerMax{};
    be<f32> mTurnTimerRate{};
    be<bool> mIsTurning{};
    be<bool> mNeedsNewTarget{};
    BOTW_PAD(0x6a, 2);
    be<f32> mTurnAngle{};
    BOTW_PAD(0x70, 8);
    be<f32> mTargetMoveSpeed{};
    be<f32> mMoveSpeed{};
    BOTW_PAD(0x80, 0x2c);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NpcTebaFly, mTurnEnableFrame_s, 0x10);
        BOTW_CHECK_OFFSET(NpcTebaFly, mStartTurnDist_s, 0x14);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTurnSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(NpcTebaFly, mInterpolateTurnFrameForMaxSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(NpcTebaFly, mInterpolateMoveFrameForMaxSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTurnEndRad_s, 0x24);
        BOTW_CHECK_OFFSET(NpcTebaFly, mMoveSpeedMin_s, 0x28);
        BOTW_CHECK_OFFSET(NpcTebaFly, mMoveSpeedMax_s, 0x2c);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTurnReduceSpeedRatio_s, 0x30);
        BOTW_CHECK_OFFSET(NpcTebaFly, mEvacuateRemainsDist_s, 0x34);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTargetPosRatio_s, 0x38);
        BOTW_CHECK_OFFSET(NpcTebaFly, mPlayerApproachCannonDist_s, 0x3c);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTargetPos, 0x44);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTargetDir, 0x50);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTurnTimer, 0x5c);
        BOTW_CHECK_OFFSET(NpcTebaFly, mIsTurning, 0x68);
        BOTW_CHECK_OFFSET(NpcTebaFly, mNeedsNewTarget, 0x69);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTurnAngle, 0x6c);
        BOTW_CHECK_OFFSET(NpcTebaFly, mTargetMoveSpeed, 0x78);
        BOTW_CHECK_OFFSET(NpcTebaFly, mMoveSpeed, 0x7c);
    }
};
BOTW_CHECK_SIZE(NpcTebaFly, 0xac);

} // namespace uking::action
