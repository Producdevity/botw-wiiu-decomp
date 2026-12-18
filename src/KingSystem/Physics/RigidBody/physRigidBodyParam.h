// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "utility/aglParameter.h"

namespace ksys::phys {

struct RigidBodyParamObj : public agl::utl::IParameterObj {
    RigidBodyParamObj() {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(agl::utl::kIParameterObjCtor, this);
#endif
    }
};
BOTW_CHECK_SIZE(RigidBodyParamObj, 0x1c);

struct RigidBodyParamInfo : public RigidBodyParamObj {
    static constexpr u32 kObjVtable = 0x102cae8cu;
    static constexpr u32 kParamBoolVtable = 0x102ca574u;
    static constexpr u32 kParamS32Vtable = 0x102ca604u;
    static constexpr u32 kParamU32Vtable = 0x102ca694u;
    static constexpr u32 kParamF32Vtable = 0x102ca724u;
    static constexpr u32 kParamVec3Vtable = 0x102ca7b4u;
    static constexpr u32 kParamStrVtable = 0x102ca844u;

    RigidBodyParamInfo();
    void postRead_();

    agl::utl::Parameter<sead::SafeString> rigid_body_name;
    agl::utl::Parameter<f32> mass;
    agl::utl::Parameter<f32> volume;
    agl::utl::Parameter<bool> toi;
    agl::utl::Parameter<bool> mEnableAutoAddWorld;
    agl::utl::Parameter<sead::SafeString> navmesh;
    agl::utl::Parameter<sead::SafeString> navmesh_sub_material;
    agl::utl::Parameter<sead::Vector3f> inertia;
    agl::utl::Parameter<sead::Vector3f> center_of_mass;
    agl::utl::Parameter<sead::Vector3f> bounding_center;
    agl::utl::Parameter<sead::Vector3f> bounding_extents;
    agl::utl::Parameter<sead::SafeString> contact_point_info;
    agl::utl::Parameter<sead::SafeString> collision_info;
    agl::utl::Parameter<f32> max_linear_velocity;
    agl::utl::Parameter<f32> linear_damping;
    agl::utl::Parameter<f32> max_angular_velocity_rad;
    agl::utl::Parameter<f32> angular_damping;
    agl::utl::Parameter<f32> max_impulse;
    agl::utl::Parameter<f32> col_impulse_scale;
    agl::utl::Parameter<bool> ignore_normal_for_impulse;
    agl::utl::Parameter<bool> always_character_mass_scaling;
    agl::utl::Parameter<f32> friction_scale;
    agl::utl::Parameter<f32> restitution_scale;
    agl::utl::Parameter<f32> water_buoyancy_scale;
    agl::utl::Parameter<f32> water_flow_effective_rate;
    agl::utl::Parameter<f32> magne_mass_scaling_factor;
    agl::utl::Parameter<sead::SafeString> motion_type;
    agl::utl::Parameter<sead::SafeString> layer;
    agl::utl::Parameter<sead::SafeString> groundhit;
    agl::utl::Parameter<bool> use_ground_hit_type_mask;
    agl::utl::Parameter<sead::SafeString> ground_hit_type_mask;
    agl::utl::Parameter<sead::SafeString> receiver_type;
    agl::utl::Parameter<bool> no_hit_ground;
    agl::utl::Parameter<bool> no_hit_water;
    agl::utl::Parameter<bool> no_char_standing_on;
    agl::utl::Parameter<u32> contact_mask;
    agl::utl::Parameter<sead::SafeString> link_matrix;
    agl::utl::Parameter<sead::SafeString> link_entity_set;
    agl::utl::Parameter<sead::SafeString> link_entity_body;
    agl::utl::Parameter<bool> use_entity_shape;
    agl::utl::Parameter<s32> shape_num;
    be<s32> navmesh_val;
    be<s32> navmesh_sub_material_val;
    be<u32> ground_hit_mask;
};
BOTW_CHECK_SIZE(RigidBodyParamInfo, 0x30c);

} // namespace ksys::phys
