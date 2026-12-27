// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossLswordTornadoRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mCenterPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    BOTW_PAD(0x2c, 0x38);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoRoot, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoRoot, mCenterPos_d, 0x24);
        BOTW_CHECK_OFFSET(SiteBossLswordTornadoRoot, mTargetActor_d, 0x28);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordTornadoRoot, 0x64);

} // namespace uking::ai
