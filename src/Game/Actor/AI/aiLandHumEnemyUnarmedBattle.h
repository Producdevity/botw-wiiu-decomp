// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LandHumEnemyUnarmedBattle : public ksys::act::ai::Ai {
  public:
    static LandHumEnemyUnarmedBattle* construct(LandHumEnemyUnarmedBattle* self,
                                                const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ListNode {
        gptr<ListNode> mPrev{};
        gptr<ListNode> mNext{};
    };
    BOTW_CHECK_SIZE(ListNode, 0x8);

    struct NodePool {
        ListNode mHead{};
        be<s32> mCount{};
        gptr<void> mFreeHead{};
    };
    BOTW_CHECK_SIZE(NodePool, 0x10);

    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mEquipItemSearchIdx_s{};
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<f32>> mSearchWeaponDist_s{};
    gptr<const be<f32>> mSearchBaseWeaponDist_s{};
    gptr<const be<f32>> mSearchObjectDist_s{};
    gptr<const be<f32>> mSearchWeaponTargetDist_s{};
    gptr<const be<f32>> mSearchBowTargetDist_s{};
    gptr<const be<f32>> mGrabCheckRadius_s{};
    gptr<const be<f32>> mItemChaseableSpd_s{};
    gptr<const sead::Vector3f> mAttOffset_s{};
    gptr<const be<bool>> mCanGrabHeavy_s{};
    gptr<const be<s32>> mRepathTime_s{};
    gptr<const be<f32>> mExplosivesAvoidDist_s{};
    gptr<const be<f32>> mExplosivesAvoidSpeed_s{};
    gptr<const be<f32>> mExplosivesAvoidAng_s{};
    gptr<const be<f32>> mLostVMin_s{};
    gptr<const be<f32>> mLostVMax_s{};
    gptr<const be<f32>> mLostRange_s{};
    gptr<const be<f32>> mOnCoHitAllowGrabAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mSub8C[0x0c]{};
    u8 mSub98[0x28]{};
    NodePool mPoolC0{};
    BOTW_PAD(0xd0, 0x564);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mEquipItemSearchIdx_s, 0x3c);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mLostTimer_s, 0x40);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mSearchWeaponDist_s, 0x44);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mSearchBaseWeaponDist_s, 0x48);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mSearchObjectDist_s, 0x4c);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mSearchWeaponTargetDist_s, 0x50);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mSearchBowTargetDist_s, 0x54);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mGrabCheckRadius_s, 0x58);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mItemChaseableSpd_s, 0x5c);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mAttOffset_s, 0x60);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mCanGrabHeavy_s, 0x64);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mRepathTime_s, 0x68);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mExplosivesAvoidDist_s, 0x6c);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mExplosivesAvoidSpeed_s, 0x70);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mExplosivesAvoidAng_s, 0x74);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mLostVMin_s, 0x78);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mLostVMax_s, 0x7c);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mLostRange_s, 0x80);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mOnCoHitAllowGrabAngle_s, 0x84);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mTargetPos_d, 0x88);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mSub8C, 0x8c);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mSub98, 0x98);
        BOTW_CHECK_OFFSET(LandHumEnemyUnarmedBattle, mPoolC0, 0xc0);
    }
};
BOTW_CHECK_SIZE(LandHumEnemyUnarmedBattle, 0x634);

} // namespace uking::ai
