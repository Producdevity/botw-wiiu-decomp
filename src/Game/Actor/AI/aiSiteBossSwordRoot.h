// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossSwordRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x4);
    gptr<const be<s32>> mField24{};
    BOTW_PAD(0x28, 0x1c);
    gptr<const be<bool>> mField44{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordRoot, mField24, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordRoot, mField44, 0x44);
    }
};

} // namespace uking::ai
