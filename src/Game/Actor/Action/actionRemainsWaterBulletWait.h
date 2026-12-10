// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterBulletWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<f32>> mMaxChaseAngle_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mChaseRate_s{};
    gptr<const be<f32>> mRemainsWaterBulletAngle_m{};
    gptr<const sead::Vector3f> mRemainsWaterBulletOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterBulletWait, mMaxChaseAngle_s, 0x4c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletWait, mMaxSpeed_s, 0x50);
        BOTW_CHECK_OFFSET(RemainsWaterBulletWait, mChaseRate_s, 0x54);
        BOTW_CHECK_OFFSET(RemainsWaterBulletWait, mRemainsWaterBulletAngle_m, 0x58);
        BOTW_CHECK_OFFSET(RemainsWaterBulletWait, mRemainsWaterBulletOffset_m, 0x5c);
    }
};
BOTW_CHECK_SIZE(RemainsWaterBulletWait, 0x60);

} // namespace uking::action
