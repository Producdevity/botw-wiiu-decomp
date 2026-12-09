// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TargetDistanceSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFailed() const;
    bool isFinished() const;

  protected:
    gptr<const be<f32>> mBoundaryDistance_s{};
    gptr<const be<f32>> mOverlapDistance_s{};
    gptr<const be<bool>> mIsUpdateTarget_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetDistanceSelect, mBoundaryDistance_s, 0x20);
        BOTW_CHECK_OFFSET(TargetDistanceSelect, mOverlapDistance_s, 0x24);
        BOTW_CHECK_OFFSET(TargetDistanceSelect, mIsUpdateTarget_s, 0x28);
        BOTW_CHECK_OFFSET(TargetDistanceSelect, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(TargetDistanceSelect, 0x30);

} // namespace uking::ai
