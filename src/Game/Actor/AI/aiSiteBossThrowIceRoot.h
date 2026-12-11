// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossThrowIceRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mIgnitionNum_s{};
    sead::SafeString mThrowActorName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mIgnitionNum_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mThrowActorName_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossThrowIceRoot, mTargetActor_d, 0x30);
    }
};
BOTW_CHECK_SIZE(SiteBossThrowIceRoot, 0x34);

} // namespace uking::ai
