// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossFastWarpAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x10);
    gptr<const be<u8>> mFlagPtr30{};
    BOTW_PAD(0x34, 0x84);
    be<u8> mFlagB8{};
    u8 mPadB9[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossFastWarpAttack, mFlagPtr30, 0x30);
        BOTW_CHECK_OFFSET(PriestBossFastWarpAttack, mFlagB8, 0xb8);
    }
};
BOTW_CHECK_SIZE(PriestBossFastWarpAttack, 0xbc);

} // namespace uking::ai
