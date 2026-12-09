// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BokoblinRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mFreeIntervalMin_s{};
    gptr<const be<s32>> mFreeIntervalMax_s{};
    gptr<const be<s32>> mFreePer_s{};
    gptr<const be<s32>> mMoveIntervalMin_s{};
    gptr<const be<s32>> mMoveIntervalMax_s{};
    gptr<const be<s32>> mNoMoveTime_s{};
    gptr<const be<s32>> mNoSpAttackMoveTime_s{};
    gptr<const be<s32>> mSpAttackServiceTime_s{};
    gptr<const be<f32>> mTerritory_s{};
    gptr<const be<f32>> mTargetDistMin_s{};
    gptr<const be<f32>> mTargetDistMax_s{};
    gptr<const be<f32>> mSpAttackServiceDist_s{};
    gptr<const be<f32>> mSpAttackServiceAngle_s{};
    gptr<sead::Vector3f> mCentralPos_d{};
    gptr<const be<f32>> mTurnCheckDist_s{};
    gptr<const be<f32>> mTurnCheckHeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BokoblinRoam, mFreeIntervalMin_s, 0x20);
        BOTW_CHECK_OFFSET(BokoblinRoam, mFreeIntervalMax_s, 0x24);
        BOTW_CHECK_OFFSET(BokoblinRoam, mFreePer_s, 0x28);
        BOTW_CHECK_OFFSET(BokoblinRoam, mMoveIntervalMin_s, 0x2c);
        BOTW_CHECK_OFFSET(BokoblinRoam, mMoveIntervalMax_s, 0x30);
        BOTW_CHECK_OFFSET(BokoblinRoam, mNoMoveTime_s, 0x34);
        BOTW_CHECK_OFFSET(BokoblinRoam, mNoSpAttackMoveTime_s, 0x38);
        BOTW_CHECK_OFFSET(BokoblinRoam, mSpAttackServiceTime_s, 0x3c);
        BOTW_CHECK_OFFSET(BokoblinRoam, mTerritory_s, 0x40);
        BOTW_CHECK_OFFSET(BokoblinRoam, mTargetDistMin_s, 0x44);
        BOTW_CHECK_OFFSET(BokoblinRoam, mTargetDistMax_s, 0x48);
        BOTW_CHECK_OFFSET(BokoblinRoam, mSpAttackServiceDist_s, 0x4c);
        BOTW_CHECK_OFFSET(BokoblinRoam, mSpAttackServiceAngle_s, 0x50);
        BOTW_CHECK_OFFSET(BokoblinRoam, mCentralPos_d, 0x54);
        BOTW_CHECK_OFFSET(BokoblinRoam, mTurnCheckDist_s, 0x58);
        BOTW_CHECK_OFFSET(BokoblinRoam, mTurnCheckHeight_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(BokoblinRoam, 0x60);

} // namespace uking::ai
