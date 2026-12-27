// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LandHumEnemyThrowWeapon : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mThrowWeaponNearDist_s{};
    gptr<const be<s32>> mWaitTimeMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mThrowTimer[0x0c]{};
    be<u8> mFlag3c{};
    BOTW_PAD(0x3d, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandHumEnemyThrowWeapon, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(LandHumEnemyThrowWeapon, mThrowWeaponNearDist_s, 0x24);
        BOTW_CHECK_OFFSET(LandHumEnemyThrowWeapon, mWaitTimeMax_s, 0x28);
        BOTW_CHECK_OFFSET(LandHumEnemyThrowWeapon, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(LandHumEnemyThrowWeapon, mThrowTimer, 0x30);
    }
};
BOTW_CHECK_SIZE(LandHumEnemyThrowWeapon, 0x40);

} // namespace uking::ai
