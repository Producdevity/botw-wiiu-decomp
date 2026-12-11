// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LastBossSwordWhirlSlash : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<be<bool>> mIsNoCharge_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossSwordWhirlSlash, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(LastBossSwordWhirlSlash, mIsNoCharge_d, 0x24);
    }
};
BOTW_CHECK_SIZE(LastBossSwordWhirlSlash, 0x28);

} // namespace uking::ai
