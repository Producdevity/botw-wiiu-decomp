// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WarpTagRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mField20{};
    be<f32> mField24{};
    BOTW_PAD(0x28, 0x14);
    sead::Vector3f mSavedPos{};
    BOTW_PAD(0x48, 0x4);
    u8 mField4c{};
    u8 mField4d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpTagRoot, mField20, 0x20);
        BOTW_CHECK_OFFSET(WarpTagRoot, mField24, 0x24);
        BOTW_CHECK_OFFSET(WarpTagRoot, mSavedPos, 0x3c);
        BOTW_CHECK_OFFSET(WarpTagRoot, mField4c, 0x4c);
        BOTW_CHECK_OFFSET(WarpTagRoot, mField4d, 0x4d);
    }
};

} // namespace uking::ai
