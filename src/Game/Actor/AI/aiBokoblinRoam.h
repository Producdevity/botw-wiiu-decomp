// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BokoblinRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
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
    be<f32> mSpAttackTimer{};
    be<s32> mSpAttackMin{};
    be<s32> mSpAttackMax{};
    be<f32> mMoveTimer0{};
    be<f32> mMoveTimer1{};
    be<f32> mMoveTimer2{};
    be<f32> mFreeTimer0{};
    be<f32> mFreeTimer1{};
    be<f32> mFreeTimer2{};
    be<u8> mFlag84{};
    be<u8> mFlag85{};
    BOTW_PAD(0x86, 0x02);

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
        BOTW_CHECK_OFFSET(BokoblinRoam, mSpAttackTimer, 0x60);
        BOTW_CHECK_OFFSET(BokoblinRoam, mSpAttackMin, 0x64);
        BOTW_CHECK_OFFSET(BokoblinRoam, mSpAttackMax, 0x68);
        BOTW_CHECK_OFFSET(BokoblinRoam, mMoveTimer0, 0x6c);
        BOTW_CHECK_OFFSET(BokoblinRoam, mMoveTimer1, 0x70);
        BOTW_CHECK_OFFSET(BokoblinRoam, mMoveTimer2, 0x74);
        BOTW_CHECK_OFFSET(BokoblinRoam, mFreeTimer0, 0x78);
        BOTW_CHECK_OFFSET(BokoblinRoam, mFreeTimer1, 0x7c);
        BOTW_CHECK_OFFSET(BokoblinRoam, mFreeTimer2, 0x80);
        BOTW_CHECK_OFFSET(BokoblinRoam, mFlag84, 0x84);
        BOTW_CHECK_OFFSET(BokoblinRoam, mFlag85, 0x85);
    }
};
BOTW_CHECK_SIZE(BokoblinRoam, 0x88);

} // namespace uking::ai
