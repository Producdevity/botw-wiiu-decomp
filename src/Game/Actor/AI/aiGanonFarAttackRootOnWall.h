// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GanonFarAttackRootOnWall : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mPillarMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mViewPos_d{};
    BOTW_PAD(0x2c, 0x8);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonFarAttackRootOnWall, mPillarMax_s, 0x20);
        BOTW_CHECK_OFFSET(GanonFarAttackRootOnWall, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(GanonFarAttackRootOnWall, mViewPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(GanonFarAttackRootOnWall, 0x34);

} // namespace uking::ai
