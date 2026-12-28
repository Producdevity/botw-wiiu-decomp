// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkNoHitGroundCrawl : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mEndRadius_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mSpeed{};
    be<f32> mTargetSpeed{};
    be<f32> mRate{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkNoHitGroundCrawl, mMaxSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(ForkNoHitGroundCrawl, mEndRadius_s, 0x14);
        BOTW_CHECK_OFFSET(ForkNoHitGroundCrawl, mTargetPos_d, 0x18);
        BOTW_CHECK_OFFSET(ForkNoHitGroundCrawl, mSpeed, 0x1c);
        BOTW_CHECK_OFFSET(ForkNoHitGroundCrawl, mTargetSpeed, 0x20);
        BOTW_CHECK_OFFSET(ForkNoHitGroundCrawl, mRate, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkNoHitGroundCrawl, 0x28);

} // namespace uking::action
