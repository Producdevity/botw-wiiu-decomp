// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FreeMoveToTargetInWataer : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x88]{};
    gptr<const be<f32>> mAllowMoveWaterDepth_s{};
    gptr<const be<f32>> mForceTurnLimitSpeedStream_s{};
    gptr<const be<bool>> mIsForceTurnAgainstStream_s{};
    gptr<const be<bool>> mForceUseFrontDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreeMoveToTargetInWataer, mAllowMoveWaterDepth_s, 0x98);
        BOTW_CHECK_OFFSET(FreeMoveToTargetInWataer, mForceTurnLimitSpeedStream_s, 0x9c);
        BOTW_CHECK_OFFSET(FreeMoveToTargetInWataer, mIsForceTurnAgainstStream_s, 0xa0);
        BOTW_CHECK_OFFSET(FreeMoveToTargetInWataer, mForceUseFrontDir_s, 0xa4);
    }
};
BOTW_CHECK_SIZE(FreeMoveToTargetInWataer, 0xa8);

} // namespace uking::action
