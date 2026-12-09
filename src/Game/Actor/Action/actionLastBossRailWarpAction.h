// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossRailWarpAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mWarpTime_s{};
    gptr<const be<f32>> mYOffset_s{};
    gptr<const be<bool>> mIsUpdateHomePos_s{};
    gptr<const be<bool>> mIsTurnToPlayer_s{};
    gptr<be<s32>> mRailIndex_d{};
    gptr<be<bool>> mIsPartsActorTgOn_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mWarpTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mYOffset_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mIsUpdateHomePos_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mIsTurnToPlayer_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mRailIndex_d, 0x20);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mIsPartsActorTgOn_d, 0x24);
        BOTW_CHECK_OFFSET(LastBossRailWarpAction, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(LastBossRailWarpAction, 0x2c);

} // namespace uking::action
