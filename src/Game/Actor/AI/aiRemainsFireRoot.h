// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RemainsFireRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool reenter_(ksys::act::ai::ActionBase* other);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x14);
    be<f32> mField34{};
    be<f32> mField38{};
    be<f32> mField3c{};
    be<u32> mField40{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireRoot, mField34, 0x34);
        BOTW_CHECK_OFFSET(RemainsFireRoot, mField38, 0x38);
        BOTW_CHECK_OFFSET(RemainsFireRoot, mField3c, 0x3c);
        BOTW_CHECK_OFFSET(RemainsFireRoot, mField40, 0x40);
    }
};
BOTW_CHECK_SIZE(RemainsFireRoot, 0x44);

} // namespace uking::ai
