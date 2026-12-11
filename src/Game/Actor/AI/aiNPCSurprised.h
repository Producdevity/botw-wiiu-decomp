// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NPCSurprised : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<u32>> mFlags20{};
    u8 mPad24[4]{};
    gptr<void> mTargetLink28{};
    u8 mPad2c[4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCSurprised, mFlags20, 0x20);
        BOTW_CHECK_OFFSET(NPCSurprised, mTargetLink28, 0x28);
    }
};
BOTW_CHECK_SIZE(NPCSurprised, 0x30);

} // namespace uking::ai
