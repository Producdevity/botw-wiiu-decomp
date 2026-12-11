// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GanonNormalRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mEntry0[0x8]{};
    u8 mEntry1[0x8]{};
    u8 mEntry2[0x8]{};
    u8 mEntry3[0x8]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonNormalRoot, mEntry0, 0x20);
        BOTW_CHECK_OFFSET(GanonNormalRoot, mEntry1, 0x28);
        BOTW_CHECK_OFFSET(GanonNormalRoot, mEntry2, 0x30);
        BOTW_CHECK_OFFSET(GanonNormalRoot, mEntry3, 0x38);
    }
};
BOTW_CHECK_SIZE(GanonNormalRoot, 0x40);

} // namespace uking::ai
