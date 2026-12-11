// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SeqTwoWeakPointOnFirstDo : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u32> mPad20{};
    gptr<const be<u8>> mIsEndChangeable_s{};
    gptr<const be<u8>> mIsNotChangeable_s{};
    be<u32> mPad2c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqTwoWeakPointOnFirstDo, mIsEndChangeable_s, 0x24);
        BOTW_CHECK_OFFSET(SeqTwoWeakPointOnFirstDo, mIsNotChangeable_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SeqTwoWeakPointOnFirstDo, 0x30);

} // namespace uking::ai
