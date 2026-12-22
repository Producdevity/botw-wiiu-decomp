// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ForestGiantRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x138]{};
    gptr<gptr<void>> mSubobjectSlot{};
    u8 mSubobject[4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantRoot, mSubobjectSlot, 0x158);
        BOTW_CHECK_OFFSET(ForestGiantRoot, mSubobject, 0x15c);
    }
};
BOTW_CHECK_SIZE(ForestGiantRoot, 0x160);

} // namespace uking::ai
