// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossReflectArrowRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x1f4);
    gptr<be<bool>> mIsReflectAmongChild_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mIsReflectAmongChild_d, 0x214);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mTargetActor_d, 0x218);
    }
};
BOTW_CHECK_SIZE(SiteBossReflectArrowRoot, 0x21c);

} // namespace uking::ai
