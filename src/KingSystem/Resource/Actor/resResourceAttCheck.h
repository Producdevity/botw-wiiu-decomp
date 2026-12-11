// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "math/seadVector.h"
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

    struct Matrix34f {
        be<f32> m[3][4];
    };
    BOTW_CHECK_SIZE(Matrix34f, 0x30);

    struct CheckContext {
        BOTW_PAD(0x00, 0x30);
        be<f32> mRadiusBias;
        BOTW_PAD(0x34, 0x02);
        be<u8> mForcePass;
    };
    BOTW_CHECK_OFFSET(CheckContext, mRadiusBias, 0x30);
    BOTW_CHECK_OFFSET(CheckContext, mForcePass, 0x36);

    bool parse(const CreateArg& arg);
    void calcMtx(const void* actor, void* out_mtx) const;
    f32 getRadius(const void* actor) const;
    f32 getTop(const void* actor) const;
    f32 getBottom(const void* actor) const;
    f32 calcHeightDiff(const Matrix34f* mtx, const sead::Vector3f* target_pos,
                       const be<f32>* scale) const;
    void calcModelTopBottom(const void* actor, be<f32>* out_top, be<f32>* out_bottom) const;
    bool check(const void* actor, const void* target_actor, const Matrix34f* mtx,
               const be<f32>* scale, const CheckContext* ctx, s32 use_margin) const;
    f32 calcTop(const void* actor, s32 use_margin, f32 scale) const;
    f32 calcBottom(const void* actor, s32 use_margin, f32 scale) const;
    f32 calcRadius(const void* actor, s32 use_margin, f32 scale, f32 bias) const;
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

class AttCheckAngle : public AttCheck {
  public:
    bool parse(const CreateArg& arg);
    bool check(const void* actor, const void* target_actor,
               const AttCheckEachOtherArea::Matrix34f* mtx) const;

    BOTW_PAD(0x4c, 0x54);
    agl::utl::ParameterBase mAngleParam;
    be<f32> mAngleRad;
};
BOTW_CHECK_OFFSET(AttCheckAngle, mAngleParam, 0xa0);
BOTW_CHECK_OFFSET(AttCheckAngle, mAngleRad, 0xac);

} // namespace ksys::res
