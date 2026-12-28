// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsWaterBulletController : public ksys::act::ai::Ai {
  public:
    static RemainsWaterBulletController* construct(RemainsWaterBulletController* self,
                                                   const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x10]{};
    gptr<const be<f32>> mInsideAreaRadius_s{};
    gptr<const be<f32>> mFirstBulletTimer_s{};
    gptr<const be<f32>> mSecondBulletTimer_s{};
    gptr<const be<f32>> mNextBulletTimerSuccess_s{};
    gptr<const be<f32>> mNextBulletTimerFail_s{};
    sead::SafeString mChaseBulletNum_s{};
    sead::SafeString mExplodeBulletNum_s{};
    sead::SafeString mChaseBulletActorName_s{};
    sead::SafeString mExplodeBulletActorName_s{};
    gptr<const sead::Vector3f> mInsideAreaCenter_s{};
    gptr<const sead::Vector3f> mInsideAreaWidth_s{};
    gptr<void> mRemainsWaterBattleInfo_a{};
    be<s32> mChaseBulletCounts[4]{};
    be<s32> mExplodeBulletCounts[4]{};
    BOTW_PAD(0x90, 0x194);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mInsideAreaRadius_s, 0x30);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mFirstBulletTimer_s, 0x34);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mSecondBulletTimer_s, 0x38);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mNextBulletTimerSuccess_s, 0x3c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mNextBulletTimerFail_s, 0x40);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mChaseBulletNum_s, 0x44);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mExplodeBulletNum_s, 0x4c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mChaseBulletActorName_s, 0x54);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mExplodeBulletActorName_s, 0x5c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mInsideAreaCenter_s, 0x64);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mInsideAreaWidth_s, 0x68);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mRemainsWaterBattleInfo_a, 0x6c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mChaseBulletCounts, 0x70);
        BOTW_CHECK_OFFSET(RemainsWaterBulletController, mExplodeBulletCounts, 0x80);
    }
};
BOTW_CHECK_SIZE(RemainsWaterBulletController, 0x224);

} // namespace uking::ai
