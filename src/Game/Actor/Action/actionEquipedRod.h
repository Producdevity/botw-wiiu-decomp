// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipedRod : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x10]{};
    gptr<const be<f32>> mMagicCreateYOffset_s{};
    gptr<const be<bool>> mIsAxisYTop_s{};
    gptr<const sead::Vector3f> mMagicShootVelOffset_s{};
    gptr<const be<bool>> mIsCreateWeaponPosOffset_s{};
    gptr<const sead::Vector3f> mCreatePosOffset_s{};
    gptr<const be<f32>> mAxisYAngle_s{};
    gptr<void> mMagicCreateUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipedRod, mMagicCreateYOffset_s, 0x20);
        BOTW_CHECK_OFFSET(EquipedRod, mIsAxisYTop_s, 0x24);
        BOTW_CHECK_OFFSET(EquipedRod, mMagicShootVelOffset_s, 0x28);
        BOTW_CHECK_OFFSET(EquipedRod, mIsCreateWeaponPosOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(EquipedRod, mCreatePosOffset_s, 0x30);
        BOTW_CHECK_OFFSET(EquipedRod, mAxisYAngle_s, 0x34);
        BOTW_CHECK_OFFSET(EquipedRod, mMagicCreateUnit_a, 0x38);
    }
};
BOTW_CHECK_SIZE(EquipedRod, 0x3c);

} // namespace uking::action
