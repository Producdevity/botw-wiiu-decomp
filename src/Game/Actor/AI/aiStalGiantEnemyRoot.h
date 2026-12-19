// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class StalGiantEnemyRoot : public ksys::act::ai::Ai {
  public:
    static StalGiantEnemyRoot* construct(StalGiantEnemyRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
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

    BOTW_PAD(0x20, 0x1f4);
    u8 mFlag214{};
    BOTW_PAD(0x215, 0x2f);
    PartEntry mParts[3]{};
    u8 mSub55C[0x8]{};
    u8 mSub564[0x8]{};
    u8 mSub56C[0x8]{};
    u8 mSub574[0x8]{};
    u8 mSub57C[0x8]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mFlag214, 0x214);
        BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mParts, 0x244);
        BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mSub55C, 0x55c);
        BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mSub564, 0x564);
        BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mSub56C, 0x56c);
        BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mSub574, 0x574);
        BOTW_CHECK_OFFSET(StalGiantEnemyRoot, mSub57C, 0x57c);
    }
};

} // namespace uking::ai
