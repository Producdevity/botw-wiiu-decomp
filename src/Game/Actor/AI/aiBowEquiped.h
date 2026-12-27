// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BowEquiped : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mArrowLink[0x8]{};
    be<u8> mField28{};
    be<u8> mField29{};
    BOTW_PAD(0x2a, 0x02);
    u8 mBowHandle[0xc]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowEquiped, mArrowLink, 0x20);
        BOTW_CHECK_OFFSET(BowEquiped, mField28, 0x28);
        BOTW_CHECK_OFFSET(BowEquiped, mField29, 0x29);
        BOTW_CHECK_OFFSET(BowEquiped, mBowHandle, 0x2c);
    }
};
BOTW_CHECK_SIZE(BowEquiped, 0x38);

} // namespace uking::ai
