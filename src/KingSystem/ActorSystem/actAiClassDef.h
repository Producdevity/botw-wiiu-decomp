// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace ksys {

enum class AIDefType : s32 {
    AI = 0,
    Action = 1,
    Behavior = 2,
    Query = 3,
};

enum class AIDefInstParamKind : s32 {
    Static = 0,
    Dynamic = 1,
    MapUnit = 2,
    AITree = 3,
};

struct AIDef {
    static constexpr u32 kNumParametersMax = 64;

    union Value {
        Value() : raw{} {}

        u8 raw[12];
        gptr<const char> str;
        be<s32> i;
        be<f32> f;
        sead::Vector3f vec3;
        be<bool> b;
        be<u32> u;
        gptr<void> ptr;
    };

    gptr<const char> param_names[kNumParametersMax];
    // act::ai::AIDefParamType
    u8 param_types[kNumParametersMax];
    be<s32> num_params;
    be<s32> calc_timing;
    be<bool> no_stop;
    be<bool> trigger_action;
    be<bool> dynamic_param_child;
    u8 _14b;
    Value param_values[kNumParametersMax];
};
BOTW_CHECK_SIZE(AIDef, 0x44c);
BOTW_CHECK_OFFSET(AIDef, num_params, 0x140);
BOTW_CHECK_OFFSET(AIDef, param_values, 0x14c);

struct AIDefSet {
    static constexpr u32 kNumChildrenMax = 256;

    gptr<const char> children[kNumChildrenMax];
    be<s32> num_children;
    AIDef dynamic_params;
    AIDef map_unit_params;
    AIDef ai_tree_params;
};
BOTW_CHECK_SIZE(AIDefSet, 0x10e8);
BOTW_CHECK_OFFSET(AIDefSet, dynamic_params, 0x404);

class AIClassDef {
  public:
    static constexpr u32 kInstancePtr = 0x1047c2ccu;
    static constexpr u32 kGetDef = 0x037bb544u;

    static AIClassDef* instance() { return botw::global_at<gptr<AIClassDef>, kInstancePtr>(); }

    void getDef(const sead::SafeString& class_name, AIDefSet* set, AIDefType class_type) const {
        botw::abi::call<void>(kGetDef, this, &class_name, set, class_type);
    }
};

} // namespace ksys
