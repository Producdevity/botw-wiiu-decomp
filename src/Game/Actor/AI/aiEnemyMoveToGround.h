// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyMoveToGround : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct Timer {
        gptr<ksys::act::Actor> actor{};
        be<f32> cur{};
        be<f32> prev{};
        be<f32> step{};
    };
    BOTW_CHECK_SIZE(Timer, 0x10);

    gptr<const be<s32>> mRetryTime_s{};
    gptr<const be<f32>> mAreaThreshold_s{};
    gptr<const be<f32>> mSearchRadius_s{};
    be<u32> mState{};
    Timer mRetryTimer{};
    sead::Vector3f mTargetPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mRetryTime_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mAreaThreshold_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mSearchRadius_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mState, 0x2c);
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mRetryTimer, 0x30);
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mTargetPos, 0x40);
    }
};
BOTW_CHECK_SIZE(EnemyMoveToGround, 0x4c);

} // namespace uking::ai
