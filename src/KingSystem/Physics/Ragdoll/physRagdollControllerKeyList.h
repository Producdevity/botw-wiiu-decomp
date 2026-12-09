// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "utility/aglParameter.h"

namespace ksys::phys {

struct RagdollControllerKeyParamObj : public agl::utl::IParameterObj {
    RagdollControllerKeyParamObj() {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(agl::utl::kIParameterObjCtor, this);
#endif
    }
};
BOTW_CHECK_SIZE(RagdollControllerKeyParamObj, 0x1c);

struct RagdollControllerKey : public RagdollControllerKeyParamObj {
    static constexpr u32 kObjVtable = 0x10332cc8u;
    static constexpr u32 kParamF32Vtable = 0x10332ba8u;
    static constexpr u32 kParamStrVtable = 0x10332c38u;

    RagdollControllerKey();

    agl::utl::Parameter<sead::SafeString> key;
    agl::utl::Parameter<f32> hierarchy_gain;
    agl::utl::Parameter<f32> velocity_damping;
    agl::utl::Parameter<f32> acceleration_gain;
    agl::utl::Parameter<f32> velocity_gain;
    agl::utl::Parameter<f32> position_gain;
    agl::utl::Parameter<f32> position_max_linear_velocity;
    agl::utl::Parameter<f32> position_max_angular_velocity;
    agl::utl::Parameter<f32> snap_gain;
    agl::utl::Parameter<f32> snap_max_linear_velocity;
    agl::utl::Parameter<f32> snap_max_angular_velocity;
    agl::utl::Parameter<f32> snap_max_linear_distance;
    agl::utl::Parameter<f32> snap_max_angular_distance;
};
BOTW_CHECK_SIZE(RagdollControllerKey, 0xf0);

} // namespace ksys::phys
