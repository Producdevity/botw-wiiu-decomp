// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EarthReleaseAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<f32>> mEnlargeTime_s{};
    gptr<const be<f32>> mRange_s{};
    gptr<const be<f32>> mScale_s{};
    gptr<const be<bool>> mUseAfterAction_s{};
    sead::SafeString mEarthReleaseActorName_s{};
    sead::SafeString mEarthReleasePartsName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EarthReleaseAttack, mAttackPower_s, 0x20);
        BOTW_CHECK_OFFSET(EarthReleaseAttack, mEnlargeTime_s, 0x24);
        BOTW_CHECK_OFFSET(EarthReleaseAttack, mRange_s, 0x28);
        BOTW_CHECK_OFFSET(EarthReleaseAttack, mScale_s, 0x2c);
        BOTW_CHECK_OFFSET(EarthReleaseAttack, mUseAfterAction_s, 0x30);
        BOTW_CHECK_OFFSET(EarthReleaseAttack, mEarthReleaseActorName_s, 0x34);
        BOTW_CHECK_OFFSET(EarthReleaseAttack, mEarthReleasePartsName_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(EarthReleaseAttack, 0x44);

} // namespace uking::ai
