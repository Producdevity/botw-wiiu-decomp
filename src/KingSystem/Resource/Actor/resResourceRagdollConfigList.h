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
    static constexpr u32 kParamF32Vtable = 0x1033dda8u;

    RagdollConfigList();

    RagdollParamList mImpulseParamList;
    sead::Buffer<u8> mImpulseParams;
    RagdollParamObj mCommonData;
    agl::utl::Parameter<f32> mUpperLimitHeight;
    agl::utl::Parameter<f32> mLowerLimitHeight;
    RagdollParamList mBodyParamList;
    sead::Buffer<u8> mBodyParams;
};
BOTW_CHECK_SIZE(RagdollConfigList, 0x2d4);

} // namespace ksys::res
