// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Physics/System/physSystemData.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::map {

struct PlacementMgr {
    BOTW_PAD(0x00, 0x7c);
    u8 mIsShrineOrDivineBeast;
};
BOTW_CHECK_OFFSET(PlacementMgr, mIsShrineOrDivineBeast, 0x7c);

struct HkscRes {
    res::Handle mRes;
    be<s32> mStatus;
};
BOTW_CHECK_SIZE(HkscRes, 0x34);

class PlacementMap {
  public:
    static constexpr u32 kBufferedAssureTerm = 0x030b0fbcu;
    static constexpr u32 kBufferedFormat = 0x030b0e10u;
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kCriticalSectionLock = 0x030bb668u;
    static constexpr u32 kCriticalSectionUnlock = 0x030bb69cu;
    static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    static constexpr u32 kHandleRequestLoad = 0x037e63a4u;
    static constexpr u32 kAocManagerPtr = 0x1046cd60u;
    static constexpr u32 kGetFileDeviceForStaticCompound = 0x031666e8u;

    bool loadStaticCompound(s32 idx, bool is_field, bool flag);

    BOTW_PAD(0x00, 0x90);
    sead::FixedSafeString<128> mMapName;
    BOTW_PAD(0x11c, 0x04);
    HkscRes mRes[4];
    BOTW_PAD(0x1f0, 0xb4);
    gptr<PlacementMgr> mMgr;
    BOTW_PAD(0x2a8, 0x10);
    u8 mCs[0x3c];
};
BOTW_CHECK_OFFSET(PlacementMap, mMapName, 0x90);
BOTW_CHECK_OFFSET(PlacementMap, mRes, 0x120);
BOTW_CHECK_OFFSET(PlacementMap, mMgr, 0x2a4);
BOTW_CHECK_OFFSET(PlacementMap, mCs, 0x2b8);

} // namespace ksys::map
