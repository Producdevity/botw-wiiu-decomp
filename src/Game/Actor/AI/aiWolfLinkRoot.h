// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WolfLinkRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x70);
    gptr<ksys::act::Actor> mWolfActor{};
    gptr<void> mWolfParamObj{};
    u8 mField98{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkRoot, mWolfActor, 0x90);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mWolfParamObj, 0x94);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mField98, 0x98);
    }
};

} // namespace uking::ai
