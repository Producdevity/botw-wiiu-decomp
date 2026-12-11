// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RestreintTired : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mCentralPos_d{};
    gptr<be<bool>> mIsTryingReturnRestreint_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RestreintTired, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(RestreintTired, mCentralPos_d, 0x24);
        BOTW_CHECK_OFFSET(RestreintTired, mIsTryingReturnRestreint_a, 0x28);
    }
};
BOTW_CHECK_SIZE(RestreintTired, 0x2c);

} // namespace uking::ai
