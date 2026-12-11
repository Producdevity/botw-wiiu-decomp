// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossNormalQuickRecover : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x4);
    gptr<be<bool>> mIsFromRagdoll_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossNormalQuickRecover, mIsFromRagdoll_d, 0x24);
    }
};
BOTW_CHECK_SIZE(PriestBossNormalQuickRecover, 0x28);

} // namespace uking::ai
