// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCEscape : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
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
    u8 mPad_1[0x28]{};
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
        BOTW_CHECK_OFFSET(NPCEscape, mTerritoryArea_m, 0x78);
    }
};
BOTW_CHECK_SIZE(NPCEscape, 0x7c);

} // namespace uking::action
