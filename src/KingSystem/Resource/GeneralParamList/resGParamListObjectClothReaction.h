// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectClothReaction : public GParamListObject {
  public:
    GParamListObjectClothReaction();

    agl::utl::Parameter<sead::SafeString> mAtkCollidableName;
    agl::utl::Parameter<sead::SafeString> mAtkCollidableBoneName;
    agl::utl::Parameter<f32> mAtkCollidableSpeed;
    agl::utl::Parameter<f32> mAtkCollidableActiveTime;
    agl::utl::Parameter<sead::Vector3f> mAtkCollidableResetPos;
    agl::utl::Parameter<sead::SafeString> mGroundCollidableName;
    agl::utl::Parameter<sead::SafeString> mGroundCollidableBoneName;
    agl::utl::Parameter<f32> mGroundCollidableOffset;
    agl::utl::Parameter<bool> mUseGroundCollidableResetPos;
    agl::utl::Parameter<sead::Vector3f> mGroundCollidableResetPos;
    agl::utl::Parameter<f32> mGroundCollidableMoveSpeed;
    agl::utl::Parameter<sead::SafeString> mWallCollidableName;
    agl::utl::Parameter<sead::SafeString> mWallCollidableBoneName;
    agl::utl::Parameter<f32> mWallCollidableOffset;
    agl::utl::Parameter<sead::SafeString> mPlayerCollidableName;
    agl::utl::Parameter<sead::SafeString> mPlayerCollidableBoneName;
};
BOTW_CHECK_SIZE(GParamListObjectClothReaction, 0x150);

inline GParamListObjectClothReaction::GParamListObjectClothReaction() {
    auto* const obj = &mObj;

    mAtkCollidableName.init("Collidable_Attack", "AtkCollidableName", "", obj);
    mAtkCollidableBoneName.init("Attack", "AtkCollidableBoneName", "", obj);
    mAtkCollidableSpeed.init(6.0f, "AtkCollidableSpeed", "", obj);
    mAtkCollidableActiveTime.init(0.5f, "AtkCollidableActiveTime", "", obj);
    mAtkCollidableResetPos.init({0.0f, 0.0f, 2.0f}, "AtkCollidableResetPos", "", obj);
    mGroundCollidableName.init("Collidable_Ground_1", "GroundCollidableName", "", obj);
    mGroundCollidableBoneName.init("Ground_1", "GroundCollidableBoneName", "", obj);
    mGroundCollidableOffset.init(0.05f, "GroundCollidableOffset", "", obj);
    mUseGroundCollidableResetPos.init(false, "UseGroundCollidableResetPos", "", obj);
    mGroundCollidableResetPos.init({0.0f, -1.0f, 0.0f}, "GroundCollidableResetPos", "", obj);
    mGroundCollidableMoveSpeed.init(300.0f, "GroundCollidableMoveSpeed", "", obj);
    mWallCollidableName.init("", "WallCollidableName", "", obj);
    mWallCollidableBoneName.init("", "WallCollidableBoneName", "", obj);
    mWallCollidableOffset.init(0.05f, "WallCollidableOffset", "", obj);
    mPlayerCollidableName.init("", "PlayerCollidableName", "", obj);
    mPlayerCollidableBoneName.init("", "PlayerCollidableBoneName", "", obj);
}

} // namespace ksys::res
