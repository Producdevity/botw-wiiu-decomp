// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DefRandomMoveAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mRadiusLimit_s{};
    gptr<const be<f32>> mMaxMoveSpeed_s{};
    gptr<const be<f32>> mMinMoveSpeed_s{};
    gptr<const be<f32>> mMaxMoveDistance_s{};
    gptr<const be<f32>> mMinMoveDistance_s{};
    gptr<const be<f32>> mMaxMoveAngle_s{};
    gptr<const be<bool>> mIsUseBasepos_s{};
    gptr<sead::Vector3f> mBasePos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mRadiusLimit_s, 0x24);
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mMaxMoveSpeed_s, 0x28);
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mMinMoveSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mMaxMoveDistance_s, 0x30);
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mMinMoveDistance_s, 0x34);
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mMaxMoveAngle_s, 0x38);
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mIsUseBasepos_s, 0x3c);
        BOTW_CHECK_OFFSET(DefRandomMoveAction, mBasePos_d, 0x40);
    }
};
BOTW_CHECK_SIZE(DefRandomMoveAction, 0x44);

} // namespace uking::action
