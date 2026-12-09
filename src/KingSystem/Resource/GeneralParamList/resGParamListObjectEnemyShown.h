// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectEnemyShown : public GParamListObject {
  public:
    GParamListObjectEnemyShown();

    agl::utl::Parameter<bool> mIsHappy;
    agl::utl::Parameter<bool> mIsCasebyCase;
    agl::utl::Parameter<bool> mIsSit;
    agl::utl::Parameter<bool> mIsNoise;
};
BOTW_CHECK_SIZE(GParamListObjectEnemyShown, 0x60);

inline GParamListObjectEnemyShown::GParamListObjectEnemyShown() {
    auto* const obj = &mObj;

    mIsHappy.init(false, "IsHappy", "", obj);
    mIsCasebyCase.init(false, "IsCasebyCase", "", obj);
    mIsSit.init(false, "IsSit", "", obj);
    mIsNoise.init(false, "IsNoise", "", obj);
}

} // namespace ksys::res
