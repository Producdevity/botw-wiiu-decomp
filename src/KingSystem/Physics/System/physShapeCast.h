// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadVector.h"

namespace ksys::phys {

struct ShapeCastBodyView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ShapeCastBodyView, mFlags, 0x50);

struct ShapeCastRootCdPoint {
    BOTW_PAD(0x00, 0x30);
};
BOTW_CHECK_SIZE(ShapeCastRootCdPoint, 0x30);

struct ShapeCastAllCdPointCollector {
    BOTW_PAD(0x00, 0x10);
    gptr<ShapeCastRootCdPoint> mHits;
    be<s32> mNumHits;
};
BOTW_CHECK_OFFSET(ShapeCastAllCdPointCollector, mHits, 0x10);
BOTW_CHECK_OFFSET(ShapeCastAllCdPointCollector, mNumHits, 0x14);

struct ShapeCastFilteredCollector {
    BOTW_PAD(0x00, 0x10);
    ShapeCastRootCdPoint mHit;
};
BOTW_CHECK_OFFSET(ShapeCastFilteredCollector, mHit, 0x10);

struct ShapeCastLinearCastInput {
    be<u32> mToX;
    be<u32> mToY;
    be<u32> mToZ;
    be<u32> mToW;
    be<u32> mMaxExtraPenetration;
    be<u32> mStartPointTolerance;
};
BOTW_CHECK_SIZE(ShapeCastLinearCastInput, 0x18);

class ShapeCast {
  public:
    enum class Mode : s32 {
        Mode0 = 0,
        Mode1 = 1,
        Mode2 = 2,
    };

    static constexpr u32 kSystemInstancePtr = 0x1047c3d8u;
    static constexpr u32 kLockWorldFn = 0x037fed84u;
    static constexpr u32 kGetHavokWorldFn = 0x037fedb4u;
    static constexpr u32 kUnlockWorldFn = 0x037fef40u;
    static constexpr u32 kResetFn = 0x034d00c4u;
    static constexpr u32 kRegisterContactPointFn = 0x034d0b08u;

    bool doExecuteQuery(void* cast_collector, ShapeCastAllCdPointCollector* start_collector,
                        u32 weld_closest_points, u32 only_lock_if_needed);

    gptr<ShapeCastBodyView> mBody;
    BOTW_PAD(0x04, 0x10);
    sead::Vector3f mTo;
    BOTW_PAD(0x20, 0x10);
    u8 mHit;
    u8 mHitStart;
    u8 mHitCast;
    BOTW_PAD(0x33, 0x01);
    be<s32> mHasExecuted;
    be<s32> mMode;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_OFFSET(ShapeCast, mBody, 0x00);
BOTW_CHECK_OFFSET(ShapeCast, mTo, 0x14);
BOTW_CHECK_OFFSET(ShapeCast, mHit, 0x30);
BOTW_CHECK_OFFSET(ShapeCast, mHitStart, 0x31);
BOTW_CHECK_OFFSET(ShapeCast, mHitCast, 0x32);
BOTW_CHECK_OFFSET(ShapeCast, mHasExecuted, 0x34);
BOTW_CHECK_OFFSET(ShapeCast, mMode, 0x38);
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_OFFSET(ShapeCast, mVtable, 0x3c);
#endif

} // namespace ksys::phys
