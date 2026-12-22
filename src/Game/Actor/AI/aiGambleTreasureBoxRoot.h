// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GambleTreasureBoxRoot : public ksys::act::ai::Ai {
  public:
    static GambleTreasureBoxRoot* construct(GambleTreasureBoxRoot* self, const InitArg* arg);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x4]{};
    be<u32> mItemParam{};
    u8 mSub28[0x1c]{};
    be<u8> mIsWaiting{};
    u8 mPad45[3]{};
    be<u32> mSubVptr48{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GambleTreasureBoxRoot, mItemParam, 0x24);
        BOTW_CHECK_OFFSET(GambleTreasureBoxRoot, mSub28, 0x28);
        BOTW_CHECK_OFFSET(GambleTreasureBoxRoot, mIsWaiting, 0x44);
        BOTW_CHECK_OFFSET(GambleTreasureBoxRoot, mSubVptr48, 0x48);
    }
};
BOTW_CHECK_SIZE(GambleTreasureBoxRoot, 0x4c);

} // namespace uking::ai
