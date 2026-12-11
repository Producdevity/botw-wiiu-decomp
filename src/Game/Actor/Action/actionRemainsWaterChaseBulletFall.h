// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterChaseBulletFall : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isFinished();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mEndTimer_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mSetVelocity_s{};
    gptr<const be<f32>> mSetVelocityFromWeapon_s{};
    be<f32> mRemainTime{};
    be<f32> mTotalTime{};
    be<f32> mElapsedTime{};
    be<u8> mPrevWaterFlag{};
    BOTW_PAD(0x2d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mEndTimer_s, 0x10);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mInWaterDepth_s, 0x14);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mSetVelocity_s, 0x18);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mSetVelocityFromWeapon_s, 0x1c);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mRemainTime, 0x20);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mTotalTime, 0x24);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mElapsedTime, 0x28);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mPrevWaterFlag, 0x2c);
    }
};
BOTW_CHECK_SIZE(RemainsWaterChaseBulletFall, 0x30);

} // namespace uking::action
