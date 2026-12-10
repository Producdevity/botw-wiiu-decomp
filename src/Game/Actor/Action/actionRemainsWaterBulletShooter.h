// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterBulletShooter : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mBulletType_s{};
    gptr<const be<s32>> mReloadCounter_s{};
    gptr<const be<f32>> mOffsetAngle_s{};
    gptr<const be<bool>> mUseRandRot_s{};
    gptr<const sead::Vector3f> mIgniteRotate_s{};
    gptr<const sead::Vector3f> mBaseShootParam_s{};
    gptr<const sead::Vector3f> mOffsetYParam_s{};
    gptr<void> mRemainsWaterBattleInfo_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mBulletType_s, 0x10);
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mReloadCounter_s, 0x14);
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mOffsetAngle_s, 0x18);
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mUseRandRot_s, 0x1c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mIgniteRotate_s, 0x20);
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mBaseShootParam_s, 0x24);
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mOffsetYParam_s, 0x28);
        BOTW_CHECK_OFFSET(RemainsWaterBulletShooter, mRemainsWaterBattleInfo_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(RemainsWaterBulletShooter, 0x30);

} // namespace uking::action
