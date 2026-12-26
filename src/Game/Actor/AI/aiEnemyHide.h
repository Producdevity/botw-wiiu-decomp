// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include "math/seadVector.h"
#include "container/seadObjList.h"

namespace uking::ai {

class EnemyHide : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::ObjList<sead::Vector3f> mHidePoints{};
    u8 mPad34[0x148]{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mTurnStartAng_s{};
    gptr<const be<s32>> mRepathTime_s{};
    gptr<gptr<void>> mNavMeshRequest{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyHide, mHidePoints, 0x20);
        BOTW_CHECK_OFFSET(EnemyHide, mNavMeshRequest, 0x188);
        BOTW_CHECK_OFFSET(EnemyHide, mTargetPos_d, 0x17c);
        BOTW_CHECK_OFFSET(EnemyHide, mTurnStartAng_s, 0x180);
        BOTW_CHECK_OFFSET(EnemyHide, mRepathTime_s, 0x184);
    }
};
BOTW_CHECK_SIZE(EnemyHide, 0x18c);

} // namespace uking::ai
