// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WarpSafeTagRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mField20{};
    be<f32> mField24{};
    BOTW_PAD(0x28, 0x14);
    u8 mFlag3c{};
    u8 mFlag3d{};
    u8 mFlag3e{};
    u8 mPad3f{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mField20, 0x20);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mField24, 0x24);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mFlag3c, 0x3c);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mFlag3d, 0x3d);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mFlag3e, 0x3e);
    }
};
BOTW_CHECK_SIZE(WarpSafeTagRoot, 0x40);

} // namespace uking::ai
