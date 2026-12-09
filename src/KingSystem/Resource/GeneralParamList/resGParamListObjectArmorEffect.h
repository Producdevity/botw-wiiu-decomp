// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectArmorEffect : public GParamListObject {
  public:
    GParamListObjectArmorEffect();

    agl::utl::Parameter<sead::SafeString> mEffectType;
    agl::utl::Parameter<s32> mEffectLevel;
    agl::utl::Parameter<bool> mAncientPowUp;
    agl::utl::Parameter<bool> mEnableClimbWaterfall;
    agl::utl::Parameter<bool> mEnableSpinAttack;
};
BOTW_CHECK_SIZE(GParamListObjectArmorEffect, 0x74);

inline GParamListObjectArmorEffect::GParamListObjectArmorEffect() {
    auto* const obj = &mObj;

    mEffectType.init("None", "EffectType", "", obj);
    mEffectLevel.init(0, "EffectLevel", "", obj);
    mAncientPowUp.init(false, "AncientPowUp", "", obj);
    mEnableClimbWaterfall.init(false, "EnableClimbWaterfall", "", obj);
    mEnableSpinAttack.init(false, "EnableSpinAttack", "", obj);
}

} // namespace ksys::res
