// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BarrelBomb : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x60);
    gptr<const u8> mIsDisableGravity_s{};
    u8 mGravityDisabled{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BarrelBomb, mIsDisableGravity_s, 0x80);
        BOTW_CHECK_OFFSET(BarrelBomb, mGravityDisabled, 0x84);
    }
};
BOTW_CHECK_SIZE(BarrelBomb, 0x88);

} // namespace uking::ai
