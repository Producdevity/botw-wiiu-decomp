// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectHorseUnit : public GParamListObject {
  public:
    GParamListObjectHorseUnit();

    agl::utl::Parameter<s32> mRiddenAnimalType;
    agl::utl::Parameter<s32> mCalmDownNum;
    agl::utl::Parameter<f32> mRideonAboveASHeight;
    agl::utl::Parameter<f32> mRideonAboveASRadius;
};
BOTW_CHECK_SIZE(GParamListObjectHorseUnit, 0x60);

inline GParamListObjectHorseUnit::GParamListObjectHorseUnit() {
    auto* const obj = &mObj;

    mRiddenAnimalType.init(0, "RiddenAnimalType", "", obj);
    mCalmDownNum.init(10, "CalmDownNum", "", obj);
    mRideonAboveASHeight.init(1.0f, "RideonAboveASHeight", "", obj);
    mRideonAboveASRadius.init(1.0f, "RideonAboveASRadius", "", obj);
}

} // namespace ksys::res
