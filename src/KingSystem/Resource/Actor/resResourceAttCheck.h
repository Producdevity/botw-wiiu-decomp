// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterList.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

class AttClient;

class AttCheck {
  public:
    struct CreateArg {
        gptr<const void> res_list;
        gptr<sead::Heap> heap;
        gptr<AttClient> client;
    };
    BOTW_CHECK_SIZE(CreateArg, 0x0c);

    gptr<AttClient> mClient;
    be<s32> mType;
    agl::utl::IParameterObj mObj;
    agl::utl::IParameterList mList;
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(AttCheck, mObj, 0x08);
BOTW_CHECK_OFFSET(AttCheck, mList, 0x24);
BOTW_CHECK_SIZE(AttCheck, 0x4c);

class AttCheckEachOtherArea : public AttCheck {
  public:
    static constexpr u32 kCopyMatrix34 = 0x03c6fe5cu;

    bool parse(const CreateArg& arg);
    void calcMtx(const void* actor, void* out_mtx) const;
    f32 calcMaxRange(const void* actor, const be<f32>* scale) const;

    agl::utl::Parameter<bool> mForceEditModelArea;
    agl::utl::Parameter<f32> mRadius;
    agl::utl::Parameter<f32> mTop;
    agl::utl::Parameter<f32> mBottom;
    agl::utl::Parameter<bool> mForceEditMargin;
    agl::utl::Parameter<f32> mMarginRadius;
    agl::utl::Parameter<f32> mMarginTop;
    agl::utl::Parameter<f32> mMarginBottom;
    agl::utl::Parameter<f32> mFixedRadius;
    agl::utl::Parameter<f32> mFixedTop;
    agl::utl::Parameter<f32> mFixedBottom;
    agl::utl::Parameter<f32> mOffsetTop;
    agl::utl::Parameter<f32> mOffsetBottom;
};
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mForceEditModelArea, 0x4c);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mRadius, 0x5c);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mTop, 0x6c);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mBottom, 0x7c);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mForceEditMargin, 0x8c);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mMarginRadius, 0x9c);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mMarginTop, 0xac);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mMarginBottom, 0xbc);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mFixedRadius, 0xcc);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mFixedTop, 0xdc);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mFixedBottom, 0xec);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mOffsetTop, 0xfc);
BOTW_CHECK_OFFSET(AttCheckEachOtherArea, mOffsetBottom, 0x10c);
BOTW_CHECK_SIZE(AttCheckEachOtherArea, 0x11c);

} // namespace ksys::res
