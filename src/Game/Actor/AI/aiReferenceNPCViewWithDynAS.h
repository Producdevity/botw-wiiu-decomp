// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ReferenceNPCViewWithDynAS : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mTurnStartAngle_s{};
    gptr<const be<bool>> mCheckOnce_s{};
    sead::SafeString mDynASKey_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReferenceNPCViewWithDynAS, mTurnStartAngle_s, 0x20);
        BOTW_CHECK_OFFSET(ReferenceNPCViewWithDynAS, mCheckOnce_s, 0x24);
        BOTW_CHECK_OFFSET(ReferenceNPCViewWithDynAS, mDynASKey_d, 0x28);
    }
};
BOTW_CHECK_SIZE(ReferenceNPCViewWithDynAS, 0x30);

} // namespace uking::ai
