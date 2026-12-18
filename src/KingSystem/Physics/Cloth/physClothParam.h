// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "container/seadBuffer.h"
#include "utility/aglParameterList.h"

namespace ksys::phys {

static constexpr u32 kClothParamBoolVtable = 0x10321424u;
static constexpr u32 kClothParamS32Vtable = 0x103214b4u;
static constexpr u32 kClothParamF32Vtable = 0x10321544u;
static constexpr u32 kClothParamVec3Vtable = 0x103215d4u;
static constexpr u32 kClothParamStrVtable = 0x10321664u;

struct PhysParameterObj : public agl::utl::IParameterObj {
    PhysParameterObj() {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(agl::utl::kIParameterObjCtor, this);
#endif
    }
};
BOTW_CHECK_SIZE(PhysParameterObj, 0x1c);

struct ClothSubWindParam : public PhysParameterObj {
    ClothSubWindParam();

    agl::utl::Parameter<sead::Vector3f> sub_wind_direction;
    agl::utl::Parameter<f32> sub_wind_frequency;
    agl::utl::Parameter<f32> sub_wind_speed;
};
BOTW_CHECK_SIZE(ClothSubWindParam, 0x54);

struct ClothParam : public PhysParameterObj {
    ClothParam();

    agl::utl::Parameter<f32> wind_drag;
    agl::utl::Parameter<f32> wind_frequency;
    agl::utl::Parameter<f32> wind_min_speed;
    agl::utl::Parameter<f32> wind_max_speed;
    agl::utl::Parameter<f32> sub_wind_factor_main;
    agl::utl::Parameter<f32> sub_wind_factor_add;
    agl::utl::Parameter<bool> wind_enable;
    agl::utl::Parameter<bool> writeback_to_local;
    agl::utl::Parameter<sead::SafeString> name;
    agl::utl::Parameter<sead::SafeString> base_bone;
};
BOTW_CHECK_SIZE(ClothParam, 0xc4);

struct ClothHeaderParam : public PhysParameterObj {
    ClothHeaderParam();

    agl::utl::Parameter<sead::SafeString> cloth_setup_file_path;
    agl::utl::Parameter<s32> cloth_num;
    sead::FixedSafeString<64> cloth_setup_file_path_str;
};
BOTW_CHECK_SIZE(ClothHeaderParam, 0x8c);

struct ClothSetParam : public agl::utl::IParameterList {
    ClothSetParam();

    ClothHeaderParam header;
    ClothSubWindParam sub_wind;
    sead::Buffer<ClothParam> params;
};
BOTW_CHECK_SIZE(ClothSetParam, 0x10c);

} // namespace ksys::phys
