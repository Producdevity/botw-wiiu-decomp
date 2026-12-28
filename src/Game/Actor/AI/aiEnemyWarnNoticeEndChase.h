// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyWarnNoticeEndChase : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool isFinished() const;
    bool isFailed() const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x2c);
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    BOTW_PAD(0x50, 0x10);
    be<f32> mTimer60{};
    be<s32> mTimerMin64{};
    be<s32> mTimerMax68{};
    BOTW_PAD(0x6c, 0x64);
    sead::Vector3f mTargetPos{};
    be<f32> mTimerDC{};
    u8 mTargetActive{};
    u8 mPadE1[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyWarnNoticeEndChase, mTargetActor_d, 0x4c);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeEndChase, mTimer60, 0x60);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeEndChase, mTimerMin64, 0x64);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeEndChase, mTimerMax68, 0x68);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeEndChase, mTargetPos, 0xd0);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeEndChase, mTimerDC, 0xdc);
        BOTW_CHECK_OFFSET(EnemyWarnNoticeEndChase, mTargetActive, 0xe0);
    }
};
BOTW_CHECK_SIZE(EnemyWarnNoticeEndChase, 0xe4);

} // namespace uking::ai
