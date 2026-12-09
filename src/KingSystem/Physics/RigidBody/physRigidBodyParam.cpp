// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/RigidBody/physRigidBodyParam.h"

#include <cstring>
#include <type_traits>

namespace ksys::phys {

namespace {

[[maybe_unused]] void destroyRigidBodySafeString(sead::SafeString* self, u32 flags) {
    if (self && (flags & 1u) != 0u)
        botw::abi::tail_call<void>(agl::utl::kOperatorDelete, self);
}

[[maybe_unused]] sead::SafeString* constructRigidBodySafeString(sead::SafeString* self,
                                                                const char* str) {
    if (!self) {
        self = botw::abi::call<sead::SafeString*>(agl::utl::kOperatorNew,
                                                  static_cast<u32>(sizeof(sead::SafeString)));
        if (!self)
            return nullptr;
    }
    self->mStringTop = str;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    return self;
}

template <typename T, u32 VtableAddr>
agl::utl::Parameter<T>* constructRigidBodyParam(agl::utl::Parameter<T>* self, const be<T>* value,
                                                const sead::SafeString* name,
                                                agl::utl::IParameterObj* obj) {
    if (!self) {
        self = botw::abi::call<agl::utl::Parameter<T>*>(
            agl::utl::kOperatorNew, static_cast<u32>(sizeof(agl::utl::Parameter<T>)));
        if (!self)
            return nullptr;
    }
    self->constructBase(VtableAddr);
    botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *empty, *empty, obj);
    if constexpr (std::is_same_v<T, bool>) {
        u8 raw{};
        std::memcpy(&raw, value, 1);
        std::memcpy(&self->mValue, &raw, 1);
    } else {
        self->mValue = static_cast<T>(*value);
    }
    return self;
}

[[maybe_unused]] agl::utl::Parameter<sead::SafeString>*
constructRigidBodyStrParam(agl::utl::Parameter<sead::SafeString>* self,
                           const sead::SafeString* value, const sead::SafeString* name,
                           agl::utl::IParameterObj* obj) {
    if (!self) {
        self = botw::abi::call<agl::utl::Parameter<sead::SafeString>*>(
            agl::utl::kOperatorNew,
            static_cast<u32>(sizeof(agl::utl::Parameter<sead::SafeString>)));
        if (!self)
            return nullptr;
    }
    self->constructBase(RigidBodyParamInfo::kParamStrVtable);
#if BOTW_GUEST_LAYOUT
    self->mValue.mStringTop = botw::guest_to_host<const char>(0x10263a00u);
    self->mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    self->mValue.mStringTop = "";
#endif
    botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *empty, *empty, obj);
    self->mValue.mStringTop = value->mStringTop;
    return self;
}

template <typename T, u32 VtableAddr> T* constructRigidBodyObj(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T();
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    return self;
}

} // namespace

RigidBodyParamInfo::RigidBodyParamInfo()
    : rigid_body_name("RigidBody", "rigid_body_name", "", "", this, kParamStrVtable),
      mass(1.0f, "mass", "", "", this, kParamF32Vtable),
      volume(0.0f, "volume", "", "", this, kParamF32Vtable),
      toi(false, "toi", "", "", this, kParamBoolVtable),
      mEnableAutoAddWorld(false, "mEnableAutoAddWorld", "", "", this, kParamBoolVtable),
      navmesh("NOT_USE", "navmesh", "", "", this, kParamStrVtable),
      navmesh_sub_material("Others", "navmesh_sub_material", "", "", this, kParamStrVtable),
      inertia(sead::Vector3f::ones(), "inertia", "", "", this, kParamVec3Vtable),
      center_of_mass(sead::Vector3f::zero(), "center_of_mass", "", "", this, kParamVec3Vtable),
      bounding_center(sead::Vector3f::zero(), "bounding_center", "", "", this, kParamVec3Vtable),
      bounding_extents(sead::Vector3f::zero(), "bounding_extents", "", "", this, kParamVec3Vtable),
      contact_point_info("", "contact_point_info", "", "", this, kParamStrVtable),
      collision_info("", "collision_info", "", "", this, kParamStrVtable),
      max_linear_velocity(200.0f, "max_linear_velocity", "", "", this, kParamF32Vtable),
      linear_damping(0.0f, "linear_damping", "", "", this, kParamF32Vtable),
      max_angular_velocity_rad(200.0f, "max_angular_velocity_rad", "", "", this, kParamF32Vtable),
      angular_damping(0.05f, "angular_damping", "", "", this, kParamF32Vtable),
      max_impulse(-1.0f, "max_impulse", "", "", this, kParamF32Vtable),
      col_impulse_scale(1.0f, "col_impulse_scale", "", "", this, kParamF32Vtable),
      ignore_normal_for_impulse(false, "ignore_normal_for_impulse", "", "", this, kParamBoolVtable),
      always_character_mass_scaling(false, "always_character_mass_scaling", "", "", this,
                                    kParamBoolVtable),
      friction_scale(1.0f, "friction_scale", "", "", this, kParamF32Vtable),
      restitution_scale(1.0f, "restitution_scale", "", "", this, kParamF32Vtable),
      water_buoyancy_scale(1.0f, "water_buoyancy_scale", "", "", this, kParamF32Vtable),
      water_flow_effective_rate(1.0f, "water_flow_effective_rate", "", "", this, kParamF32Vtable),
      magne_mass_scaling_factor(1.0f, "magne_mass_scaling_factor", "", "", this, kParamF32Vtable),
      motion_type("Fixed", "motion_type", "", "", this, kParamStrVtable),
      layer("", "layer", "", "", this, kParamStrVtable),
      groundhit("", "groundhit", "", "", this, kParamStrVtable),
      use_ground_hit_type_mask(false, "use_ground_hit_type_mask", "", "", this, kParamBoolVtable),
      ground_hit_type_mask("", "ground_hit_type_mask", "", "", this, kParamStrVtable),
      receiver_type("", "receiver_type", "", "", this, kParamStrVtable),
      no_hit_ground(false, "no_hit_ground", "", "", this, kParamBoolVtable),
      no_hit_water(false, "no_hit_water", "", "", this, kParamBoolVtable),
      no_char_standing_on(false, "no_char_standing_on", "", "", this, kParamBoolVtable),
      contact_mask(0u, "contact_mask", "", "", this, kParamU32Vtable),
      link_matrix("", "link_matrix", "", "", this, kParamStrVtable),
      link_entity_set("", "link_entity_set", "", "", this, kParamStrVtable),
      link_entity_body("", "link_entity_body", "", "", this, kParamStrVtable),
      use_entity_shape(false, "use_entity_shape", "", "", this, kParamBoolVtable),
      shape_num(0, "shape_num", "", "", this, kParamS32Vtable), navmesh_val(0),
      navmesh_sub_material_val(21), ground_hit_mask(0u) {
#if BOTW_GUEST_LAYOUT
    const char* empty_str = botw::guest_to_host<sead::SafeString>(0x10549fecu)->mStringTop;
    rigid_body_name.mValue.mStringTop = botw::guest_to_host<const char>(0x102ca9ccu);
    navmesh.mValue.mStringTop = botw::guest_to_host<const char>(0x102ca8e8u);
    navmesh_sub_material.mValue.mStringTop = botw::guest_to_host<const char>(0x102ca924u);
    contact_point_info.mValue.mStringTop = empty_str;
    collision_info.mValue.mStringTop = empty_str;
    motion_type.mValue.mStringTop = botw::guest_to_host<const char>(0x102ca904u);
    layer.mValue.mStringTop = empty_str;
    groundhit.mValue.mStringTop = empty_str;
    ground_hit_type_mask.mValue.mStringTop = empty_str;
    receiver_type.mValue.mStringTop = empty_str;
    link_matrix.mValue.mStringTop = empty_str;
    link_entity_set.mValue.mStringTop = empty_str;
    link_entity_body.mValue.mStringTop = empty_str;
#endif
}

BOTW_EXPORT(0x0349db8c, &destroyRigidBodySafeString);
BOTW_EXPORT(0x0349dba0, &constructRigidBodySafeString);
BOTW_EXPORT(0x0349dc10, &constructRigidBodyParam<bool, RigidBodyParamInfo::kParamBoolVtable>);
BOTW_EXPORT(0x0349dd04, &constructRigidBodyParam<s32, RigidBodyParamInfo::kParamS32Vtable>);
BOTW_EXPORT(0x0349ddf8, &constructRigidBodyParam<u32, RigidBodyParamInfo::kParamU32Vtable>);
BOTW_EXPORT(0x0349e144, &constructRigidBodyStrParam);
BOTW_EXPORT(0x0349ac08, &constructRigidBodyObj<RigidBodyParamInfo, RigidBodyParamInfo::kObjVtable>);

} // namespace ksys::phys
