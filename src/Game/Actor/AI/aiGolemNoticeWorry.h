// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GolemNoticeWorry : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mTurnStartAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemNoticeWorry, mTurnStartAngle_s, 0x20);
        BOTW_CHECK_OFFSET(GolemNoticeWorry, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(GolemNoticeWorry, mTargetActor_d, 0x28);
    }
};
BOTW_CHECK_SIZE(GolemNoticeWorry, 0x2c);

} // namespace uking::ai
