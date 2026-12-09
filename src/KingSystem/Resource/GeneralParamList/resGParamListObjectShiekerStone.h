// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectShiekerStone : public GParamListObject {
  public:
    GParamListObjectShiekerStone();

    agl::utl::Parameter<sead::SafeString> mNodeNameWithWaist;
    agl::utl::Parameter<sead::Vector3f> mTransOffsetWithWaist;
    agl::utl::Parameter<sead::Vector3f> mRotOffsetWithWaist;
    agl::utl::Parameter<sead::SafeString> mNodeNameWithHand;
    agl::utl::Parameter<sead::Vector3f> mTransOffsetWithHand;
    agl::utl::Parameter<sead::Vector3f> mRotOffsetWithHand;
};
BOTW_CHECK_SIZE(GParamListObjectShiekerStone, 0xa8);

inline GParamListObjectShiekerStone::GParamListObjectShiekerStone() {
    auto* const obj = &mObj;

    mNodeNameWithWaist.init("Pod_C", "NodeNameWithWaist", "", obj);
    mTransOffsetWithWaist.init({0.125f, 0.0f, -0.017f}, "TransOffsetWithWaist", "", obj);
    mRotOffsetWithWaist.init({2.0f, 184.0f, -3.0f}, "RotOffsetWithWaist", "", obj);
    mNodeNameWithHand.init("Weapon_L", "NodeNameWithHand", "", obj);
    mTransOffsetWithHand.init({0.0f, 0.0f, 0.0f}, "TransOffsetWithHand", "", obj);
    mRotOffsetWithHand.init({180.0f, 180.0f, 0.0f}, "RotOffsetWithHand", "", obj);
}

} // namespace ksys::res
