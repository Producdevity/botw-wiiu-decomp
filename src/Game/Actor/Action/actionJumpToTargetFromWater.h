// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class JumpToTargetFromWater : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x60);
    gptr<const be<f32>> mFloatCycleTime_s{};
    gptr<const be<f32>> mFloatDepth_s{};
    gptr<const be<f32>> mFloatRadius_s{};
    sead::SafeString mPreJumpAS_s{};
    sead::SafeString mJumpAS_s{};
    sead::SafeString mLandAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(JumpToTargetFromWater, mFloatCycleTime_s, 0x70);
        BOTW_CHECK_OFFSET(JumpToTargetFromWater, mFloatDepth_s, 0x74);
        BOTW_CHECK_OFFSET(JumpToTargetFromWater, mFloatRadius_s, 0x78);
        BOTW_CHECK_OFFSET(JumpToTargetFromWater, mPreJumpAS_s, 0x7c);
        BOTW_CHECK_OFFSET(JumpToTargetFromWater, mJumpAS_s, 0x84);
        BOTW_CHECK_OFFSET(JumpToTargetFromWater, mLandAS_s, 0x8c);
    }
};
BOTW_CHECK_SIZE(JumpToTargetFromWater, 0x94);

} // namespace uking::action
