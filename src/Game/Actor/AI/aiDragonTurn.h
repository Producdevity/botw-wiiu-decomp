// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DragonTurn : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mAvoidStartDistance_s{};
    gptr<sead::Vector3f> mTargetVec_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x30, 0x30);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonTurn, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(DragonTurn, mAvoidStartDistance_s, 0x24);
        BOTW_CHECK_OFFSET(DragonTurn, mTargetVec_d, 0x28);
        BOTW_CHECK_OFFSET(DragonTurn, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(DragonTurn, 0x60);

} // namespace uking::ai
