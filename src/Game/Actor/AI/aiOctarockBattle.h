// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OctarockBattle : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad0[0x3c]{};
    be<u32> mBaseTimer{};
    u8 mFlag60{};
    u8 mStatePad1[0x03]{};
    sead::Vector3f mTargetOffset{};
    gptr<const be<f32>> mActorDisplayRadius_s{};
    gptr<const be<f32>> mAttackDistMin_s{};
    gptr<const be<bool>> mIsAttackOnlyOutScreen_s{};
    gptr<const be<bool>> mIsHideMode_s{};
    gptr<const u8> mIsFirstAttackIntervalZero_s{};
    gptr<const be<bool>> mIsLostAttack_s{};
    sead::SafeString mShootActorKey_s{};
    sead::SafeString mVacuumPartsKey_s{};
    be<u32> mSavedTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockBattle, mBaseTimer, 0x5c);
        BOTW_CHECK_OFFSET(OctarockBattle, mFlag60, 0x60);
        BOTW_CHECK_OFFSET(OctarockBattle, mTargetOffset, 0x64);
        BOTW_CHECK_OFFSET(OctarockBattle, mActorDisplayRadius_s, 0x70);
        BOTW_CHECK_OFFSET(OctarockBattle, mAttackDistMin_s, 0x74);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsAttackOnlyOutScreen_s, 0x78);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsHideMode_s, 0x7c);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsFirstAttackIntervalZero_s, 0x80);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsLostAttack_s, 0x84);
        BOTW_CHECK_OFFSET(OctarockBattle, mShootActorKey_s, 0x88);
        BOTW_CHECK_OFFSET(OctarockBattle, mVacuumPartsKey_s, 0x90);
        BOTW_CHECK_OFFSET(OctarockBattle, mSavedTimer, 0x98);
    }
};
BOTW_CHECK_SIZE(OctarockBattle, 0x9c);

} // namespace uking::ai
