// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShootingStarBrightTower : public ksys::act::ai::Action {
  public:
    static ShootingStarBrightTower* construct(ShootingStarBrightTower* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<f32>> mDisappearDistance_s{};
    gptr<sead::Vector3f> mHitGroundAngle_d{};
    BOTW_PAD(0x18, 0x68);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShootingStarBrightTower, mDisappearDistance_s, 0x10);
        BOTW_CHECK_OFFSET(ShootingStarBrightTower, mHitGroundAngle_d, 0x14);
    }
};
BOTW_CHECK_SIZE(ShootingStarBrightTower, 0x80);

} // namespace uking::action
