// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemySittingTogether : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsNextActionReserved_a{};
    gptr<sead::Vector3f> mTargetPos24{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemySittingTogether, mIsNextActionReserved_a, 0x20);
        BOTW_CHECK_OFFSET(EnemySittingTogether, mTargetPos24, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemySittingTogether, 0x28);

} // namespace uking::ai
