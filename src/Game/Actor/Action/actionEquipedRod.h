// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipedRod : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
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
    be<f32> mMagicRange{};
    be<f32> mField40{};
    be<f32> mField44{};
    be<f32> mField48{};
    be<f32> mField4c{};
    be<f32> mField50{};
    be<f32> mField54{};
    be<u32> mField58{};
    be<u8> mFlag5c{};
    be<u8> mFlag5d{};
    BOTW_PAD(0x5e, 0x02);
    be<u32> mField60{};
    be<u32> mField64{};
    be<u32> mField68{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipedRod, mMagicCreateYOffset_s, 0x20);
        BOTW_CHECK_OFFSET(EquipedRod, mIsAxisYTop_s, 0x24);
        BOTW_CHECK_OFFSET(EquipedRod, mMagicShootVelOffset_s, 0x28);
        BOTW_CHECK_OFFSET(EquipedRod, mIsCreateWeaponPosOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(EquipedRod, mCreatePosOffset_s, 0x30);
        BOTW_CHECK_OFFSET(EquipedRod, mAxisYAngle_s, 0x34);
        BOTW_CHECK_OFFSET(EquipedRod, mMagicCreateUnit_a, 0x38);
        BOTW_CHECK_OFFSET(EquipedRod, mMagicRange, 0x3c);
        BOTW_CHECK_OFFSET(EquipedRod, mField60, 0x60);
        BOTW_CHECK_OFFSET(EquipedRod, mField64, 0x64);
        BOTW_CHECK_OFFSET(EquipedRod, mField68, 0x68);
    }
};
BOTW_CHECK_SIZE(EquipedRod, 0x6c);

} // namespace uking::action
