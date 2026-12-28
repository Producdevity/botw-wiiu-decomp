// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossWarpToSafePos : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x04);
    gptr<const be<f32>> mOffsetY_s{};
    gptr<const be<f32>> mOffsetZ_s{};
    gptr<be<bool>> mIsWarp_a{};
    gptr<sead::Vector3f> mTargetPos_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossWarpToSafePos, mOffsetY_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossWarpToSafePos, mOffsetZ_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossWarpToSafePos, mIsWarp_a, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossWarpToSafePos, mTargetPos_a, 0x30);
    }
};
BOTW_CHECK_SIZE(PriestBossWarpToSafePos, 0x34);

} // namespace uking::ai
