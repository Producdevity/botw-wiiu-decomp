// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NpcTebaFly : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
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
    }
};
BOTW_CHECK_SIZE(NpcTebaFly, 0x40);

} // namespace uking::action
