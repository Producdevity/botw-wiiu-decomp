// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyNoticeActiveEnemy : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x08);
    be<f32> mTimer{};
    be<u32> mMinTime{};
    be<u32> mMaxTime{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mTimer, 0x28);
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mMinTime, 0x2c);
        BOTW_CHECK_OFFSET(EnemyNoticeActiveEnemy, mMaxTime, 0x30);
    }
};
BOTW_CHECK_SIZE(EnemyNoticeActiveEnemy, 0x34);

} // namespace uking::ai
