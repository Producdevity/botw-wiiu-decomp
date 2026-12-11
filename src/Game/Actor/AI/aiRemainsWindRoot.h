// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RemainsWindRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    bool reenter_(ksys::act::ai::ActionBase* other);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x20);
    be<u8> mFlag40{};
    u8 mPad41[3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RemainsWindRoot, mFlag40, 0x40); }
};
BOTW_CHECK_SIZE(RemainsWindRoot, 0x44);

} // namespace uking::ai
