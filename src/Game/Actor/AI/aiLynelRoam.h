// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelRoam : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mFreeIntervalMin_s{};
    gptr<const be<s32>> mFreeIntervalMax_s{};
    gptr<const be<s32>> mFreePer_s{};
    gptr<const be<s32>> mMoveIntervalMin_s{};
    gptr<const be<s32>> mMoveIntervalMax_s{};
    gptr<const be<s32>> mNoMoveTime_s{};
    gptr<const be<s32>> mNoSpAttackMoveTime_s{};
    gptr<const be<s32>> mSpAttackServiceTime_s{};
    gptr<const be<s32>> mRepathTime_s{};
    gptr<const be<f32>> mTerritory_s{};
    gptr<const be<f32>> mTargetDistMin_s{};
    gptr<const be<f32>> mTargetDistMax_s{};
    gptr<const be<f32>> mSpAttackServiceDist_s{};
    gptr<const be<f32>> mSpAttackServiceAngle_s{};
    gptr<sead::Vector3f> mCentralPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelRoam, mFreeIntervalMin_s, 0x20);
        BOTW_CHECK_OFFSET(LynelRoam, mFreeIntervalMax_s, 0x24);
        BOTW_CHECK_OFFSET(LynelRoam, mFreePer_s, 0x28);
        BOTW_CHECK_OFFSET(LynelRoam, mMoveIntervalMin_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelRoam, mMoveIntervalMax_s, 0x30);
        BOTW_CHECK_OFFSET(LynelRoam, mNoMoveTime_s, 0x34);
        BOTW_CHECK_OFFSET(LynelRoam, mNoSpAttackMoveTime_s, 0x38);
        BOTW_CHECK_OFFSET(LynelRoam, mSpAttackServiceTime_s, 0x3c);
        BOTW_CHECK_OFFSET(LynelRoam, mRepathTime_s, 0x40);
        BOTW_CHECK_OFFSET(LynelRoam, mTerritory_s, 0x44);
        BOTW_CHECK_OFFSET(LynelRoam, mTargetDistMin_s, 0x48);
        BOTW_CHECK_OFFSET(LynelRoam, mTargetDistMax_s, 0x4c);
        BOTW_CHECK_OFFSET(LynelRoam, mSpAttackServiceDist_s, 0x50);
        BOTW_CHECK_OFFSET(LynelRoam, mSpAttackServiceAngle_s, 0x54);
        BOTW_CHECK_OFFSET(LynelRoam, mCentralPos_d, 0x58);
    }
};
BOTW_CHECK_SIZE(LynelRoam, 0x5c);

} // namespace uking::ai
