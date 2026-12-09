// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "KingSystem/Physics/Cloth/physClothParam.h"
#include "utility/aglParameterIO.h"

namespace ksys::phys {

static constexpr u32 kSupportBoneParamS32Vtable = 0x10340158u;
static constexpr u32 kSupportBoneParamVec3Vtable = 0x103401e8u;
static constexpr u32 kSupportBoneParamQuatVtable = 0x10340278u;

struct SupportBoneBaseBone : public PhysParameterObj {
    SupportBoneBaseBone();

    agl::utl::Parameter<s32> bone;
    agl::utl::Parameter<sead::Vector3f> aim;
    agl::utl::Parameter<sead::Vector3f> up;
    agl::utl::Parameter<s32> space;
    agl::utl::Parameter<sead::Quatf> base_rotate;
    agl::utl::Parameter<sead::Vector3f> base_translate;
    BOTW_PAD(0xa0, 0x1c);
};
BOTW_CHECK_SIZE(SupportBoneBaseBone, 0xbc);

struct SupportBoneEntry : public SupportBoneBaseBone {
    SupportBoneEntry();

    agl::utl::Parameter<s32> bendH;
    agl::utl::Parameter<s32> bendV;
    agl::utl::Parameter<s32> roll;
    agl::utl::Parameter<s32> translateX;
    agl::utl::Parameter<s32> translateY;
    agl::utl::Parameter<s32> translateZ;
};
BOTW_CHECK_SIZE(SupportBoneEntry, 0x11c);

} // namespace ksys::phys
