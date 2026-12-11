// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DeadlyBlowWeaponRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x94);
    gptr<void> mEffect0{};
    gptr<void> mEffect1{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DeadlyBlowWeaponRoot, mEffect0, 0xb4);
        BOTW_CHECK_OFFSET(DeadlyBlowWeaponRoot, mEffect1, 0xb8);
    }
};
BOTW_CHECK_SIZE(DeadlyBlowWeaponRoot, 0xbc);

} // namespace uking::ai
