// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyNoticeActiveEnemy : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    be<f32> mTimer{};
    be<u32> mMinTime{};
    be<u32> mMaxTime{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mTargetActor_d, 0x24);
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mTimer, 0x28);
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mMinTime, 0x2c);
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mMaxTime, 0x30);
    }
};
BOTW_CHECK_SIZE(EnemyNoticeActiveEnemy, 0x34);

} // namespace uking::ai
