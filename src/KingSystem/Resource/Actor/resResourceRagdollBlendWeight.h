// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"

namespace ksys::res {

class RagdollBlendWeight : public ParamIOResource {
  public:
    struct InputWeight {
        agl::utl::Parameter<sead::SafeString> rigid_name;
        agl::utl::Parameter<f32> blend_rate;
        agl::utl::ParameterObj obj;
    };
    BOTW_CHECK_SIZE(InputWeight, 0x40);
    BOTW_CHECK_OFFSET(InputWeight, blend_rate, 0x14);
    BOTW_CHECK_OFFSET(InputWeight, obj, 0x24);

    struct State {
        agl::utl::ParameterList list;
        agl::utl::Parameter<sead::SafeString> state_key;
        agl::utl::Parameter<sead::SafeString> system_key;
        agl::utl::ParameterObj setting_obj;
        agl::utl::ParameterList input_weight_list;
        sead::Buffer<InputWeight> input_weights;
    };
    BOTW_CHECK_SIZE(State, 0x94);
    BOTW_CHECK_OFFSET(State, state_key, 0x24);
    BOTW_CHECK_OFFSET(State, system_key, 0x38);
    BOTW_CHECK_OFFSET(State, setting_obj, 0x4c);
    BOTW_CHECK_OFFSET(State, input_weight_list, 0x68);
    BOTW_CHECK_OFFSET(State, input_weights, 0x8c);

    bool parse_(u8* data, u32 size, void* heap);

    sead::Buffer<State> mStates;
};
BOTW_CHECK_SIZE(RagdollBlendWeight, 0x248);
BOTW_CHECK_OFFSET(RagdollBlendWeight, mStates, 0x240);

} // namespace ksys::res
