// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include <array>
#include "container/seadObjList.h"

namespace uking::ai {

class EnemyEscapeMove : public ksys::act::ai::Ai {
  public:
    static EnemyEscapeMove* construct(EnemyEscapeMove* self, const InitArg* arg);
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mBehindCheckDist_s{};
    u8 mPad28[0xc]{};
    sead::ObjList<std::array<be<u32>, 4>> mEscapePoints{};
    u8 mPad48[0x964]{};
    be<s32> mEscapePointIdx{};
    be<f32> mWaitTimer{};
    be<f32> mWaitTime{};
    be<f32> mWaitTimerStep{};
    u8 mPad9bc[0xc]{};
    u8 mIsPathFound{};
    u8 mPad9c9[0x3]{};
    gptr<gptr<void>> mNavMeshRequest{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mBehindCheckDist_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mEscapePoints, 0x34);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mEscapePointIdx, 0x9ac);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mWaitTimer, 0x9b0);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mWaitTime, 0x9b4);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mWaitTimerStep, 0x9b8);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mIsPathFound, 0x9c8);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mNavMeshRequest, 0x9cc);
    }
};
BOTW_CHECK_SIZE(EnemyEscapeMove, 0x9d0);

} // namespace uking::ai
