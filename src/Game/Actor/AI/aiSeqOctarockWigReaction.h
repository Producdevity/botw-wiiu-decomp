// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SeqOctarockWigReaction : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(SeqOctarockWigReaction, 0x2c);

} // namespace uking::ai
