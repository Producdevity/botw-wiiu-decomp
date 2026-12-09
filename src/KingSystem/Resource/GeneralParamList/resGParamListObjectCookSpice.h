// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectCookSpice : public GParamListObject {
  public:
    GParamListObjectCookSpice();

    agl::utl::Parameter<s32> mBoostHitPointRecover;
    agl::utl::Parameter<s32> mBoostEffectiveTime;
    agl::utl::Parameter<s32> mBoostSuccessRate;
    agl::utl::Parameter<s32> mBoostMaxHeartLevel;
    agl::utl::Parameter<s32> mBoostStaminaLevel;
};
BOTW_CHECK_SIZE(GParamListObjectCookSpice, 0x70);

inline GParamListObjectCookSpice::GParamListObjectCookSpice() {
    auto* const obj = &mObj;

    mBoostHitPointRecover.init(0, "BoostHitPointRecover", "", obj);
    mBoostEffectiveTime.init(0, "BoostEffectiveTime", "", obj);
    mBoostSuccessRate.init(0, "BoostSuccessRate", "", obj);
    mBoostMaxHeartLevel.init(0, "BoostMaxHeartLevel", "", obj);
    mBoostStaminaLevel.init(0, "BoostStaminaLevel", "", obj);
}

} // namespace ksys::res
