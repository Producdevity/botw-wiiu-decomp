// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "container/seadBuffer.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterList.h"

namespace ksys::res {

class ASResource {
  public:
    be<u16> mTypeIndex;
    BOTW_PAD(0x02, 0x02);
    agl::utl::ParameterList mList;
    BOTW_PAD(0x28, 0x2c);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(ASResource, mTypeIndex, 0x00);
BOTW_CHECK_OFFSET(ASResource, mList, 0x04);
BOTW_CHECK_OFFSET(ASResource, mVtable, 0x54);

class AS {
  public:
    static constexpr u32 kGetFirstResource = 0x03775ee4u;

    bool parse_(u8* data, u32 size, void* parent_heap);

    BOTW_PAD(0x000, 0x020);
    gptr<const void> mVtable;
    BOTW_PAD(0x024, 0x21c);
    sead::Buffer<gptr<ASResource>> mElementResources;
    agl::utl::ParameterList mElementsList;
    agl::utl::ParameterObj mCommonParams;
    agl::utl::Parameter<f32> mRandomRateMin;
    agl::utl::Parameter<f32> mRandomRateMax;
    agl::utl::Parameter<bool> mForbidPartialDemoAS;
    agl::utl::Parameter<bool> mUseIK;
    u8 mFirstMin;
    u8 mFirstMax;
    u8 mFlagsA;
    u8 mSpecialTypeMask;
    gptr<void> mHeap;
};
BOTW_CHECK_OFFSET(AS, mVtable, 0x020);
BOTW_CHECK_OFFSET(AS, mElementResources, 0x240);
BOTW_CHECK_OFFSET(AS, mElementsList, 0x248);
BOTW_CHECK_OFFSET(AS, mCommonParams, 0x26c);
BOTW_CHECK_OFFSET(AS, mRandomRateMin, 0x288);
BOTW_CHECK_OFFSET(AS, mRandomRateMax, 0x298);
BOTW_CHECK_OFFSET(AS, mForbidPartialDemoAS, 0x2a8);
BOTW_CHECK_OFFSET(AS, mUseIK, 0x2b8);
BOTW_CHECK_OFFSET(AS, mFirstMin, 0x2c8);
BOTW_CHECK_OFFSET(AS, mFirstMax, 0x2c9);
BOTW_CHECK_OFFSET(AS, mFlagsA, 0x2ca);
BOTW_CHECK_OFFSET(AS, mSpecialTypeMask, 0x2cb);
BOTW_CHECK_OFFSET(AS, mHeap, 0x2cc);
BOTW_CHECK_SIZE(AS, 0x2d0);

} // namespace ksys::res
