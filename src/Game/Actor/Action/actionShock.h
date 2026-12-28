// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Shock : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mKnockBackTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mHitImpactForce_s{};
    gptr<const be<f32>> mVelReduce_s{};
    gptr<const be<f32>> mWeaponDropSpeedXZ_s{};
    gptr<const be<f32>> mWeaponDropSpeedY_s{};
    gptr<const be<s32>> mASSlot_s{};
    sead::SafeString mASName_s{};
    be<f32> mKnockBackTimer{};
    be<f32> mTimer38{};
    be<f32> mField3c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Shock, mKnockBackTime_s, 0x10);
        BOTW_CHECK_OFFSET(Shock, mWeaponIdx_s, 0x14);
        BOTW_CHECK_OFFSET(Shock, mHitImpactForce_s, 0x18);
        BOTW_CHECK_OFFSET(Shock, mVelReduce_s, 0x1c);
        BOTW_CHECK_OFFSET(Shock, mWeaponDropSpeedXZ_s, 0x20);
        BOTW_CHECK_OFFSET(Shock, mWeaponDropSpeedY_s, 0x24);
        BOTW_CHECK_OFFSET(Shock, mASSlot_s, 0x28);
        BOTW_CHECK_OFFSET(Shock, mASName_s, 0x2c);
        BOTW_CHECK_OFFSET(Shock, mKnockBackTimer, 0x34);
        BOTW_CHECK_OFFSET(Shock, mTimer38, 0x38);
        BOTW_CHECK_OFFSET(Shock, mField3c, 0x3c);
    }
};
BOTW_CHECK_SIZE(Shock, 0x40);

} // namespace uking::action
