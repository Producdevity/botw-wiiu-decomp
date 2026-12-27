// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossEyeBeamStandAim : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mBorderDist_s{};
    gptr<const be<f32>> mBorderHeight_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mAimTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossEyeBeamStandAim, mBorderDist_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamStandAim, mBorderHeight_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamStandAim, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(PriestBossEyeBeamStandAim, mAimTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(PriestBossEyeBeamStandAim, 0x30);

} // namespace uking::ai
