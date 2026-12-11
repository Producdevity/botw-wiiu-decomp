// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class StalGiantEnemyRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct PartEntry {
        BOTW_PAD(0x00, 0xa8);
        u8 mLink[0x60]{};
    };
    BOTW_CHECK_SIZE(PartEntry, 0x108);
    BOTW_CHECK_OFFSET(PartEntry, mLink, 0xa8);

    BOTW_PAD(0x20, 0x224);
    PartEntry mParts[3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mParts, 0x244); }
};

} // namespace uking::ai
