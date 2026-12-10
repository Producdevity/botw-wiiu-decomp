// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgShootArrow : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mIsEndState_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    gptr<const be<f32>> mOffsetRangeMin_s{};
    gptr<const be<f32>> mOffsetRangeMax_s{};
    gptr<const be<f32>> mOffsetRateByDist_s{};
    gptr<const be<f32>> mOffsetRangeMinOutOfScreen_s{};
    gptr<const be<f32>> mOffsetRangeMaxOutOfScreen_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mIsEndState_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mSeqBank_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mTargetBone_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mOffsetRangeMin_s, 0x20);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mOffsetRangeMax_s, 0x24);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mOffsetRateByDist_s, 0x28);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mOffsetRangeMinOutOfScreen_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mOffsetRangeMaxOutOfScreen_s, 0x30);
        BOTW_CHECK_OFFSET(ForkASTrgShootArrow, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(ForkASTrgShootArrow, 0x38);

} // namespace uking::action
