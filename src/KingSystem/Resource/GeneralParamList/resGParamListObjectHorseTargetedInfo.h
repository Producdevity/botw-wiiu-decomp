// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectHorseTargetedInfo : public GParamListObject {
  public:
    GParamListObjectHorseTargetedInfo() {
        auto* const obj = &mObj;

        mHorseMoveRadius.init(-1.0f, "HorseMoveRadius", "", obj);
        mHorseAvoidOffset.init(-1.0f, "HorseAvoidOffset", "", obj);
        mIsCircularMoveAlways.init(false, "IsCircularMoveAlways", "", obj);
    }

    agl::utl::Parameter<f32> mHorseMoveRadius;
    agl::utl::Parameter<f32> mHorseAvoidOffset;
    agl::utl::Parameter<bool> mIsCircularMoveAlways;
};
BOTW_CHECK_SIZE(GParamListObjectHorseTargetedInfo, 0x50);

} // namespace ksys::res
