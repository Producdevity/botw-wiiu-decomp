// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectWeaponThrow : public GParamListObject {
  public:
    GParamListObjectWeaponThrow();

    agl::utl::Parameter<f32> mThrowSpeed;
    agl::utl::Parameter<f32> mThrowRotSpeed;
    agl::utl::Parameter<f32> mThrowDist;
    agl::utl::Parameter<sead::Vector3f> mThrowRigidBodyBaseAxis;
};
BOTW_CHECK_SIZE(GParamListObjectWeaponThrow, 0x68);

inline GParamListObjectWeaponThrow::GParamListObjectWeaponThrow() {
    auto* const obj = &mObj;

    mThrowSpeed.init(1.0f, "ThrowSpeed", "", obj);
    mThrowRotSpeed.init(50.0f, "ThrowRotSpeed", "", obj);
    mThrowDist.init(5.0f, "ThrowDist", "", obj);
    mThrowRigidBodyBaseAxis.init({0.0f, 0.0f, 1.0f}, "ThrowRigidBodyBaseAxis", "", obj);
}

} // namespace ksys::res
