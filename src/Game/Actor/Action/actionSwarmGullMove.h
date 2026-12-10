// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmGullMove : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mASName_s{};
    gptr<const be<s32>> mSubUnitNum_m{};
    gptr<const be<f32>> mCreateMaxRadius_m{};
    gptr<const be<f32>> mCreateMinRadius_m{};
    gptr<const be<f32>> mCreateHeightRange_m{};
    gptr<const be<f32>> mRoundMaxRadius_m{};
    gptr<const be<f32>> mRoundMinRadius_m{};
    gptr<const be<f32>> mCrySoundIntervalMin_m{};
    gptr<const be<f32>> mCrySoundIntervalMax_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmGullMove, mASName_s, 0x10);
        BOTW_CHECK_OFFSET(SwarmGullMove, mSubUnitNum_m, 0x18);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCreateMaxRadius_m, 0x1c);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCreateMinRadius_m, 0x20);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCreateHeightRange_m, 0x24);
        BOTW_CHECK_OFFSET(SwarmGullMove, mRoundMaxRadius_m, 0x28);
        BOTW_CHECK_OFFSET(SwarmGullMove, mRoundMinRadius_m, 0x2c);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCrySoundIntervalMin_m, 0x30);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCrySoundIntervalMax_m, 0x34);
    }
};
BOTW_CHECK_SIZE(SwarmGullMove, 0x38);

} // namespace uking::action
