// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterExplodeBulletMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mCloseRadius_s{};
    gptr<const be<f32>> mChaseAngleMulRate_s{};
    gptr<const be<f32>> mFarRadius_s{};
    gptr<const be<f32>> mChaseRotSpdRate_s{};
    gptr<const be<f32>> mChaseSpdRate_s{};
    gptr<const be<f32>> mRemainsWaterBulletAngle_m{};
    gptr<const sead::Vector3f> mRemainsWaterBulletOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mMaxSpeed_s, 0x4c);
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mCloseRadius_s, 0x50);
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mChaseAngleMulRate_s, 0x54);
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mFarRadius_s, 0x58);
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mChaseRotSpdRate_s, 0x5c);
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mChaseSpdRate_s, 0x60);
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mRemainsWaterBulletAngle_m, 0x64);
        BOTW_CHECK_OFFSET(RemainsWaterExplodeBulletMove, mRemainsWaterBulletOffset_m, 0x68);
    }
};
BOTW_CHECK_SIZE(RemainsWaterExplodeBulletMove, 0x6c);

} // namespace uking::action
