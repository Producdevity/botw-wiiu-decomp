// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RailMoveObject : public ksys::act::ai::Ai {
  public:
    bool reenter_(ksys::act::ai::ActionBase* other);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x14);
    be<u32> mField34{};
    be<u32> mField38{};
    be<f32> mField3c{};
    be<f32> mField40{};
    be<u8> mField44{};
    u8 mPad45[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RailMoveObject, mField34, 0x34);
        BOTW_CHECK_OFFSET(RailMoveObject, mField38, 0x38);
        BOTW_CHECK_OFFSET(RailMoveObject, mField3c, 0x3c);
        BOTW_CHECK_OFFSET(RailMoveObject, mField40, 0x40);
        BOTW_CHECK_OFFSET(RailMoveObject, mField44, 0x44);
    }
};
BOTW_CHECK_SIZE(RailMoveObject, 0x48);

} // namespace uking::ai
