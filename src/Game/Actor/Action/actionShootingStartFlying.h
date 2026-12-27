// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShootingStartFlying : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mInitialVelocityMax_s{};
    gptr<const be<f32>> mInitialVelocityMin_s{};
    gptr<const be<f32>> mInitialAngleRange_s{};
    gptr<const be<f32>> mLookSuccessRate_s{};
    gptr<const be<f32>> mMaxWaterDepth_s{};
    gptr<const be<f32>> mGravity_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShootingStartFlying, mInitialVelocityMax_s, 0x10);
        BOTW_CHECK_OFFSET(ShootingStartFlying, mInitialVelocityMin_s, 0x14);
        BOTW_CHECK_OFFSET(ShootingStartFlying, mInitialAngleRange_s, 0x18);
        BOTW_CHECK_OFFSET(ShootingStartFlying, mLookSuccessRate_s, 0x1c);
        BOTW_CHECK_OFFSET(ShootingStartFlying, mMaxWaterDepth_s, 0x20);
        BOTW_CHECK_OFFSET(ShootingStartFlying, mGravity_s, 0x24);
    }
};
BOTW_CHECK_SIZE(ShootingStartFlying, 0x28);

} // namespace uking::action
