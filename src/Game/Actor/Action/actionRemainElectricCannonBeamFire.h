// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainElectricCannonBeamFire : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtkDamage_s{};
    gptr<const be<s32>> mMinDamage_s{};
    gptr<be<bool>> mIsProtected_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mSafePos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainElectricCannonBeamFire, mAtkDamage_s, 0x10);
        BOTW_CHECK_OFFSET(RemainElectricCannonBeamFire, mMinDamage_s, 0x14);
        BOTW_CHECK_OFFSET(RemainElectricCannonBeamFire, mIsProtected_d, 0x18);
        BOTW_CHECK_OFFSET(RemainElectricCannonBeamFire, mTargetPos_d, 0x1c);
        BOTW_CHECK_OFFSET(RemainElectricCannonBeamFire, mSafePos_d, 0x20);
    }
};
BOTW_CHECK_SIZE(RemainElectricCannonBeamFire, 0x24);

} // namespace uking::action
