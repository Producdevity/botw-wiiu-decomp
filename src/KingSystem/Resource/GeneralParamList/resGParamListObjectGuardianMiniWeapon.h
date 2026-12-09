// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectGuardianMiniWeapon : public GParamListObject {
  public:
    GParamListObjectGuardianMiniWeapon();

    agl::utl::Parameter<sead::SafeString> mBindMyNodeName;
    agl::utl::Parameter<sead::SafeString> mVisibleMatNameR;
    agl::utl::Parameter<sead::SafeString> mVisibleMatNameL;
    agl::utl::Parameter<sead::SafeString> mVisibleMatNameB;
    agl::utl::Parameter<sead::SafeString> mVisibleOffMatName;
};
BOTW_CHECK_SIZE(GParamListObjectGuardianMiniWeapon, 0x84);

inline GParamListObjectGuardianMiniWeapon::GParamListObjectGuardianMiniWeapon() {
    auto* const obj = &mObj;

    mBindMyNodeName.init("", "BindMyNodeName", "", obj);
    mVisibleMatNameR.init("", "VisibleMatNameR", "", obj);
    mVisibleMatNameL.init("", "VisibleMatNameL", "", obj);
    mVisibleMatNameB.init("", "VisibleMatNameB", "", obj);
    mVisibleOffMatName.init("Mt_Arm", "VisibleOffMatName", "", obj);
}

} // namespace ksys::res
