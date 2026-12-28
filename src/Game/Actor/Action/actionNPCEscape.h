// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCEscape : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<s32>> mWallHitTime_s{};
    gptr<const be<s32>> mStopTime_s{};
    gptr<const be<f32>> mMaxDistance_s{};
    gptr<const be<f32>> mMinDistance_s{};
    gptr<const be<f32>> mAngularRange_s{};
    gptr<const be<f32>> mVerticalEscapeSpeed_s{};
    gptr<const be<bool>> mIsTurnToTargetPos_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    sead::Vector3f mStartPos{};
    u8 mPad5c[0x0c]{};
    gptr<void> mNpcActor{};
    be<f32> mTimerCurrent{};
    be<f32> mTimerDuration{};
    be<f32> mTimerRate{};
    gptr<const be<f32>> mTerritoryArea_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCEscape, mWallHitTime_s, 0x24);
        BOTW_CHECK_OFFSET(NPCEscape, mStopTime_s, 0x28);
        BOTW_CHECK_OFFSET(NPCEscape, mMaxDistance_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCEscape, mMinDistance_s, 0x30);
        BOTW_CHECK_OFFSET(NPCEscape, mAngularRange_s, 0x34);
        BOTW_CHECK_OFFSET(NPCEscape, mVerticalEscapeSpeed_s, 0x38);
        BOTW_CHECK_OFFSET(NPCEscape, mIsTurnToTargetPos_s, 0x3c);
        BOTW_CHECK_OFFSET(NPCEscape, mASName_s, 0x40);
        BOTW_CHECK_OFFSET(NPCEscape, mTargetPos_d, 0x48);
        BOTW_CHECK_OFFSET(NPCEscape, mTargetVel_d, 0x4c);
        BOTW_CHECK_OFFSET(NPCEscape, mStartPos, 0x50);
        BOTW_CHECK_OFFSET(NPCEscape, mNpcActor, 0x68);
        BOTW_CHECK_OFFSET(NPCEscape, mTimerCurrent, 0x6c);
        BOTW_CHECK_OFFSET(NPCEscape, mTimerDuration, 0x70);
        BOTW_CHECK_OFFSET(NPCEscape, mTimerRate, 0x74);
        BOTW_CHECK_OFFSET(NPCEscape, mTerritoryArea_m, 0x78);
    }
};
BOTW_CHECK_SIZE(NPCEscape, 0x7c);

} // namespace uking::action
