// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterChaseBulletFall : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mEndTimer_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mSetVelocity_s{};
    gptr<const be<f32>> mSetVelocityFromWeapon_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mEndTimer_s, 0x10);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mInWaterDepth_s, 0x14);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mSetVelocity_s, 0x18);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletFall, mSetVelocityFromWeapon_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(RemainsWaterChaseBulletFall, 0x20);

} // namespace uking::action
