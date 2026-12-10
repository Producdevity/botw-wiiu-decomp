// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterBulletAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mSignASFrame_s{};
    gptr<const be<f32>> mMaxRotSpd_s{};
    gptr<const be<f32>> mMinRotSpd_s{};
    gptr<const be<f32>> mEndTimer_s{};
    gptr<const be<bool>> mIgnroeWater_s{};
    gptr<const be<bool>> mIgnoreGravity_s{};
    gptr<const be<bool>> mUseParentRevDirRot_s{};
    sead::SafeString mSignASName_s{};
    be<u8> mSignPlayed{};
    BOTW_PAD(0x35, 0x03);
    be<f32> mRemainTime{};
    be<f32> mTotalTime{};
    be<f32> mElapsedTime{};
    be<u8> mPrevIgnoreGravity{};
    BOTW_PAD(0x45, 0x03);
    be<f32> mPrevGravityScale{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mSignASFrame_s, 0x10);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mMaxRotSpd_s, 0x14);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mMinRotSpd_s, 0x18);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mEndTimer_s, 0x1c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mIgnroeWater_s, 0x20);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mIgnoreGravity_s, 0x24);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mUseParentRevDirRot_s, 0x28);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mSignASName_s, 0x2c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mSignPlayed, 0x34);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mRemainTime, 0x38);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mTotalTime, 0x3c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mElapsedTime, 0x40);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mPrevIgnoreGravity, 0x44);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mPrevGravityScale, 0x48);
    }
};
BOTW_CHECK_SIZE(RemainsWaterBulletAction, 0x4c);

} // namespace uking::action
