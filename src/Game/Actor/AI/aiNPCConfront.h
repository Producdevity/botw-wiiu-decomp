// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCConfront : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mCounterGuardCount_s{};
    gptr<const be<f32>> mReleaseDistance_s{};
    gptr<const be<f32>> mReleaseTime_s{};
    gptr<const be<f32>> mCounterRate_s{};
    gptr<const be<f32>> mDirectTurnAngle_s{};
    gptr<be<s32>> mTerrorLevel_d{};
    gptr<be<bool>> mIsTimeOver_d{};
    gptr<be<bool>> mIsSitting_d{};
    gptr<be<bool>> mIsNeedUnEquipWeapon_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTerrorEmitter_d{};
    u8 mField4c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCConfront, mCounterGuardCount_s, 0x20);
        BOTW_CHECK_OFFSET(NPCConfront, mReleaseDistance_s, 0x24);
        BOTW_CHECK_OFFSET(NPCConfront, mReleaseTime_s, 0x28);
        BOTW_CHECK_OFFSET(NPCConfront, mCounterRate_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCConfront, mDirectTurnAngle_s, 0x30);
        BOTW_CHECK_OFFSET(NPCConfront, mTerrorLevel_d, 0x34);
        BOTW_CHECK_OFFSET(NPCConfront, mIsTimeOver_d, 0x38);
        BOTW_CHECK_OFFSET(NPCConfront, mIsSitting_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCConfront, mIsNeedUnEquipWeapon_d, 0x40);
        BOTW_CHECK_OFFSET(NPCConfront, mTargetPos_d, 0x44);
        BOTW_CHECK_OFFSET(NPCConfront, mTerrorEmitter_d, 0x48);
        BOTW_CHECK_OFFSET(NPCConfront, mField4c, 0x4c);
    }
};
BOTW_CHECK_SIZE(NPCConfront, 0x50);

} // namespace uking::ai
