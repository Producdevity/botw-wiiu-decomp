// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SeqOctarockWigReaction : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    be<u32> mPad20{};
    gptr<const be<u8>> mIsEndChangeable_s{};
    gptr<const be<u8>> mIsNotChangeable_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqOctarockWigReaction, mIsEndChangeable_s, 0x24);
        BOTW_CHECK_OFFSET(SeqOctarockWigReaction, mIsNotChangeable_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SeqOctarockWigReaction, 0x2c);

} // namespace uking::ai
