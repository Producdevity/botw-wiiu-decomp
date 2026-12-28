// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"

namespace ksys::res {

struct RagdollParamList : public agl::utl::IParameterList {
    explicit RagdollParamList(u32 vtbl) : agl::utl::IParameterList(NoInitTag{}) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(agl::utl::kIParameterListCtor, this);
        mVtable = gptr<const void>::from_raw(vtbl);
#else
        (void)vtbl;
#endif
    }
};
BOTW_CHECK_SIZE(RagdollParamList, 0x24);

struct RagdollParamObj : public agl::utl::IParameterObj {
    explicit RagdollParamObj(u32 vtbl) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(agl::utl::kIParameterObjCtor, this);
        mVtable = gptr<const void>::from_raw(vtbl);
#else
        (void)vtbl;
#endif
    }
};
BOTW_CHECK_SIZE(RagdollParamObj, 0x1c);

class RagdollConfigList : public ParamIOResource {
  public:
    static constexpr u32 kListVtable = 0x1033df10u;
    static constexpr u32 kObjVtable = 0x1033dec8u;
    static constexpr u32 kBodyObjVtable = 0x1033dfc8u;
    static constexpr u32 kParamF32Vtable = 0x1033dda8u;
    static constexpr u32 kParamSafeStrVtable = 0x1033de38u;

    struct ImpulseParam {
        agl::utl::Parameter<sead::SafeString> file_name;
        agl::utl::ParameterObj obj;
        gptr<void> config;
    };
    BOTW_CHECK_SIZE(ImpulseParam, 0x34);
    BOTW_CHECK_OFFSET(ImpulseParam, obj, 0x14);
    BOTW_CHECK_OFFSET(ImpulseParam, config, 0x30);

    struct BodyParam : agl::utl::IParameterObj {
        agl::utl::Parameter<sead::SafeString> rigid_name;
        agl::utl::Parameter<f32> friction_scale;
        agl::utl::Parameter<f32> buoyancy_scale;
    };
    BOTW_CHECK_SIZE(BodyParam, 0x50);
    BOTW_CHECK_OFFSET(BodyParam, rigid_name, 0x1c);
    BOTW_CHECK_OFFSET(BodyParam, friction_scale, 0x30);
    BOTW_CHECK_OFFSET(BodyParam, buoyancy_scale, 0x40);

    RagdollConfigList();

    bool parse_(u8* data, u32 size, void* heap);

    RagdollParamList mImpulseParamList;
    sead::Buffer<ImpulseParam> mImpulseParams;
    RagdollParamObj mCommonData;
    agl::utl::Parameter<f32> mUpperLimitHeight;
    agl::utl::Parameter<f32> mLowerLimitHeight;
    RagdollParamList mBodyParamList;
    sead::Buffer<BodyParam> mBodyParams;
};
BOTW_CHECK_SIZE(RagdollConfigList, 0x2d4);
BOTW_CHECK_OFFSET(RagdollConfigList, mImpulseParamList, 0x240);
BOTW_CHECK_OFFSET(RagdollConfigList, mImpulseParams, 0x264);
BOTW_CHECK_OFFSET(RagdollConfigList, mCommonData, 0x26c);
BOTW_CHECK_OFFSET(RagdollConfigList, mBodyParamList, 0x2a8);
BOTW_CHECK_OFFSET(RagdollConfigList, mBodyParams, 0x2cc);

} // namespace ksys::res
