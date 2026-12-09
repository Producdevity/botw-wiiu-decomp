// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectHorseObject : public GParamListObject {
  public:
    GParamListObjectHorseObject();

    agl::utl::Parameter<bool> mHideHorseMane;
    agl::utl::Parameter<bool> mIsHorseClothDisable;
};

inline GParamListObjectHorseObject::GParamListObjectHorseObject() {
    auto* const obj = &mObj;

    mHideHorseMane.init(false, "HideHorseMane", "", obj);
    mIsHorseClothDisable.init(false, "IsHorseClothDisable", "", obj);
}

} // namespace ksys::res
