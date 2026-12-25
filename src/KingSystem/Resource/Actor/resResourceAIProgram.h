// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "container/seadBuffer.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace ksys::res {

class AIProgram {
  public:
    static constexpr u32 kFindSInstParam = 0x03774d3cu;

    using ParamBuffer = sead::Buffer<gptr<agl::utl::ParameterBase>>;

    struct Definition {
        BOTW_PAD(0x00, 0x24);
        gptr<const char> mClassName;
        gptr<const char> mName;
        ParamBuffer mSInstParams;
        BOTW_PAD(0x34, 0x1c);
    };
    BOTW_CHECK_SIZE(Definition, 0x50);
    BOTW_CHECK_OFFSET(Definition, mSInstParams, 0x2c);

    struct AIActionDef : Definition {
        gptr<const char> mGroupName;
        sead::Buffer<be<u16>> mChildIndices;
        sead::Buffer<u8> mBehaviorIndices;
        be<u16> mTriggerAction;
        be<u16> mDynamicParamChild;
    };
    BOTW_CHECK_SIZE(AIActionDef, 0x68);

    struct BehaviorDef : Definition {
        be<s16> mCalcTiming;
        be<s16> mNoStop;
    };
    BOTW_CHECK_SIZE(BehaviorDef, 0x54);

    const sead::Buffer<AIActionDef>& getActionsOrAIs(act::ai::ActionType type) const;
    const sead::Buffer<BehaviorDef>& getBehaviors() const { return mBehaviors; }
    const sead::Buffer<u8>& getDemoBehaviorIndices() const { return mDemoBehaviorIndices; }

    const AIActionDef& getAction(act::ai::ActionType type, s32 index) const;

    agl::utl::ParameterBase* findSInstParam(const ParamBuffer& params,
                                            const sead::SafeString& param_name) const {
        return botw::abi::call<agl::utl::ParameterBase*>(kFindSInstParam, this, &params,
                                                         &param_name);
    }

    bool getSInstParam(gptr<const char>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(sead::SafeString* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const be<s32>>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const be<f32>>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const sead::Vector3f>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const be<bool>>* value, const Definition& def,
                       const sead::SafeString& param_name) const;

  private:
    template <typename T>
    bool getSInstParamImpl(gptr<const T>* value, const Definition& def,
                           const sead::SafeString& param_name, agl::utl::ParameterType type,
                           const T* default_value) const;

  public:
    BOTW_PAD(0x000, 0x24c);
    sead::Buffer<AIActionDef> mAIs;
    sead::Buffer<AIActionDef> mActions;
    sead::Buffer<BehaviorDef> mBehaviors;
    BOTW_PAD(0x264, 0xa0);
    sead::Buffer<u8> mDemoBehaviorIndices;
};
BOTW_CHECK_OFFSET(AIProgram, mAIs, 0x24c);
BOTW_CHECK_OFFSET(AIProgram, mActions, 0x254);
BOTW_CHECK_OFFSET(AIProgram, mBehaviors, 0x25c);
BOTW_CHECK_OFFSET(AIProgram, mDemoBehaviorIndices, 0x304);

} // namespace ksys::res
