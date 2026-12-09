// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DefEscapeFreeMoveAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mRunAwaySpeed_s{};
    gptr<const be<f32>> mRunAwayAngleSpeed_s{};
    gptr<const be<f32>> mRunAwayDistanceMax_s{};
    gptr<const be<f32>> mRunAwayDistanceMin_s{};
    gptr<const be<f32>> mRunAwayHeightOffset_s{};
    gptr<const be<f32>> mAllowRandAngleVertical_s{};
    gptr<const be<f32>> mAllowRandAngleHorizontal_s{};
    gptr<const be<bool>> mInWater_s{};
    gptr<const be<bool>> mIsSnake_s{};
    sead::SafeString mASKeyName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwaySpeed_s, 0x10);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayAngleSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayDistanceMax_s, 0x18);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayDistanceMin_s, 0x1c);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayHeightOffset_s, 0x20);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mAllowRandAngleVertical_s, 0x24);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mAllowRandAngleHorizontal_s, 0x28);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mInWater_s, 0x2c);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mIsSnake_s, 0x30);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mASKeyName_s, 0x34);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mTargetPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(DefEscapeFreeMoveAction, 0x40);

} // namespace uking::action
