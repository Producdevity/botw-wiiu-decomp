// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/Ragdoll/physRagdollControllerKeyList.h"

namespace ksys::phys {

namespace {

template <typename T, u32 VtableAddr> T* constructRagdollKeyObj(T* self) {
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

RagdollControllerKey::RagdollControllerKey()
    : key("", "key", "", "", this, kParamStrVtable),
      hierarchy_gain(0.0f, "hierarchy_gain", "", "", this, kParamF32Vtable),
      velocity_damping(0.0f, "velocity_damping", "", "", this, kParamF32Vtable),
      acceleration_gain(0.0f, "acceleration_gain", "", "", this, kParamF32Vtable),
      velocity_gain(0.0f, "velocity_gain", "", "", this, kParamF32Vtable),
      position_gain(0.0f, "position_gain", "", "", this, kParamF32Vtable),
      position_max_linear_velocity(0.0f, "position_max_linear_velocity", "", "", this,
                                   kParamF32Vtable),
      position_max_angular_velocity(0.0f, "position_max_angular_velocity", "", "", this,
                                    kParamF32Vtable),
      snap_gain(0.0f, "snap_gain", "", "", this, kParamF32Vtable),
      snap_max_linear_velocity(0.0f, "snap_max_linear_velocity", "", "", this, kParamF32Vtable),
      snap_max_angular_velocity(0.0f, "snap_max_angular_velocity", "", "", this, kParamF32Vtable),
      snap_max_linear_distance(0.0f, "snap_max_linear_distance", "", "", this, kParamF32Vtable),
      snap_max_angular_distance(0.0f, "snap_max_angular_distance", "", "", this, kParamF32Vtable) {
#if BOTW_GUEST_LAYOUT
    key.mValue.mStringTop = botw::guest_to_host<sead::SafeString>(0x10549fecu)->mStringTop;
#endif
}

BOTW_EXPORT(0x038d3fdc,
            &constructRagdollKeyObj<RagdollControllerKey, RagdollControllerKey::kObjVtable>);

} // namespace ksys::phys
