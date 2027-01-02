// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/Actor/resResourceAttCheck.h"
#include "botw/abi.h"
#include "botw/types.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace ksys::res {

class AttClient {
  public:
    static constexpr s32 kNumAttTypes = 8;
    static constexpr s32 kNumActionTypes = 42;
    static constexpr s32 kNumPriorityTypes = 8;
    static constexpr u32 kActionCodeNone = 0x01800000u;
    static constexpr u32 kActionCodeDummy = 0x01800029u;
    static constexpr s32 kPriorityTypeObj = 3;

    bool parse_(u8* data, u32 size, void* heap);

    BOTW_PAD(0x000, 0x020);
    gptr<const void> mVtable;
    BOTW_PAD(0x024, 0x21c);
    be<s32> mAttType;
    be<u32> mActionCode;
    be<s32> mPriorityType;
    sead::FixedSafeString<32> mPriorityTypeStr;
    agl::utl::IParameterObj mAttClientParamsObj;
    agl::utl::Parameter<sead::FixedSafeString<32>> mAttTypeParam;
    agl::utl::Parameter<sead::FixedSafeString<32>> mActionTypeParam;
    agl::utl::Parameter<sead::FixedSafeString<32>> mPriorityTypeParam;
    sead::Buffer<gptr<AttCheck>> mChecks;
};
BOTW_CHECK_OFFSET(AttClient, mVtable, 0x020);
BOTW_CHECK_OFFSET(AttClient, mAttType, 0x240);
BOTW_CHECK_OFFSET(AttClient, mActionCode, 0x244);
BOTW_CHECK_OFFSET(AttClient, mPriorityType, 0x248);
BOTW_CHECK_OFFSET(AttClient, mPriorityTypeStr, 0x24c);
BOTW_CHECK_OFFSET(AttClient, mAttClientParamsObj, 0x278);
BOTW_CHECK_OFFSET(AttClient, mAttTypeParam, 0x294);
BOTW_CHECK_OFFSET(AttClient, mActionTypeParam, 0x2cc);
BOTW_CHECK_OFFSET(AttClient, mPriorityTypeParam, 0x304);
BOTW_CHECK_OFFSET(AttClient, mChecks, 0x33c);
BOTW_CHECK_SIZE(AttClient, 0x344);

} // namespace ksys::res
