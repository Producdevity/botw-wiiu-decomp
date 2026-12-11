// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace ksys::res {

class ActorCapture {
  public:
    struct CameraInfo : public agl::utl::IParameterObj {
        agl::utl::Parameter<sead::Vector3f> position;
        agl::utl::Parameter<sead::Vector3f> direction;
        agl::utl::Parameter<f32> fov;
        agl::utl::Parameter<f32> tilt;
    };
    BOTW_CHECK_SIZE(CameraInfo, 0x6c);
    BOTW_CHECK_OFFSET(CameraInfo, position, 0x1c);
    BOTW_CHECK_OFFSET(CameraInfo, direction, 0x34);
    BOTW_CHECK_OFFSET(CameraInfo, fov, 0x4c);
    BOTW_CHECK_OFFSET(CameraInfo, tilt, 0x5c);

    struct ActorInfo : public agl::utl::IParameterObj {
        agl::utl::Parameter<sead::Vector3f> position;
        agl::utl::Parameter<sead::Vector3f> rotation;
        agl::utl::Parameter<sead::FixedSafeString<32>> as_name;
        agl::utl::Parameter<bool> apply_skel_anim;
        agl::utl::Parameter<f32> frame;
        agl::utl::Parameter<bool> bounding_adjustment;
        agl::utl::Parameter<bool> force_idle;
        agl::utl::Parameter<bool> disable_cloth;
    };
    BOTW_CHECK_SIZE(ActorInfo, 0xd4);
    BOTW_CHECK_OFFSET(ActorInfo, position, 0x1c);
    BOTW_CHECK_OFFSET(ActorInfo, rotation, 0x34);
    BOTW_CHECK_OFFSET(ActorInfo, as_name, 0x4c);
    BOTW_CHECK_OFFSET(ActorInfo, apply_skel_anim, 0x84);
    BOTW_CHECK_OFFSET(ActorInfo, frame, 0x94);
    BOTW_CHECK_OFFSET(ActorInfo, bounding_adjustment, 0xa4);
    BOTW_CHECK_OFFSET(ActorInfo, force_idle, 0xb4);
    BOTW_CHECK_OFFSET(ActorInfo, disable_cloth, 0xc4);

    struct LightInfo : public agl::utl::IParameterObj {
        agl::utl::Parameter<sead::Vector3f> direction;
    };
    BOTW_CHECK_SIZE(LightInfo, 0x34);
    BOTW_CHECK_OFFSET(LightInfo, direction, 0x1c);

    static ActorCapture* construct(ActorCapture* self);

    BOTW_PAD(0x00, 0x20);
    gptr<const void> mParamIOVtable;
    BOTW_PAD(0x24, 0x168);
    gptr<const void> mParamIOBaseVtable;
    be<s32> mParamIOIndex;
    sead::FixedSafeString<128> mParamIOName;
    u8 mResourceBase[0x18];
    gptr<const void> mResourceVtable;
    BOTW_PAD(0x23c, 0x04);
    CameraInfo mCameraInfoObj;
    ActorInfo mActorInfoObj;
    LightInfo mLightInfoObj;
};
BOTW_CHECK_SIZE(ActorCapture, 0x3b4);
BOTW_CHECK_OFFSET(ActorCapture, mParamIOVtable, 0x20);
BOTW_CHECK_OFFSET(ActorCapture, mParamIOBaseVtable, 0x18c);
BOTW_CHECK_OFFSET(ActorCapture, mParamIOName, 0x194);
BOTW_CHECK_OFFSET(ActorCapture, mResourceBase, 0x220);
BOTW_CHECK_OFFSET(ActorCapture, mCameraInfoObj, 0x240);
BOTW_CHECK_OFFSET(ActorCapture, mActorInfoObj, 0x2ac);
BOTW_CHECK_OFFSET(ActorCapture, mLightInfoObj, 0x380);

} // namespace ksys::res
