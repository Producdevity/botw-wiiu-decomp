// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetAttackAttitudeTgtSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0xc);
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetAttackAttitudeTgtSelect, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(TargetAttackAttitudeTgtSelect, 0x30);

} // namespace uking::ai
