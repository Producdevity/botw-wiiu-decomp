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
    static constexpr u32 kMutexLock = 0x030bc4e8u;
    static constexpr u32 kMutexUnlock = 0x030bc56cu;
    static constexpr u32 kAllocDynamicMapIndex = 0x031480a0u;
    static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    static constexpr u32 kHandleRequestLoad = 0x037e63a4u;
    static constexpr u32 kOSBlockMove = 0x04004fd0u;
    static constexpr u32 kAocManagerPtr = 0x1046cd60u;
    static constexpr u32 kGetFileDeviceForDynamicMap = 0x031662f0u;
    static constexpr u32 kGetFileDeviceForStaticCompound = 0x031666e8u;

    bool loadDynamicMap();
    bool loadStaticCompound(s32 idx, bool is_field, bool flag);

    BOTW_PAD(0x00, 0x04);
    sead::FixedSafeString<128> mFileName;
    sead::FixedSafeString<128> mMapName;
    BOTW_PAD(0x11c, 0x04);
    HkscRes mRes[4];
    BOTW_PAD(0x1f0, 0x30);
    res::Handle mDynamicRes;
    be<s32> mDynamicMapIndex;
    BOTW_PAD(0x254, 0x4c);
    gptr<u8> mDynamicPool;
    gptr<PlacementMgr> mMgr;
    BOTW_PAD(0x2a8, 0x10);
    u8 mCs[0x3c];
};
BOTW_CHECK_OFFSET(PlacementMap, mFileName, 0x04);
BOTW_CHECK_OFFSET(PlacementMap, mMapName, 0x90);
BOTW_CHECK_OFFSET(PlacementMap, mRes, 0x120);
BOTW_CHECK_OFFSET(PlacementMap, mDynamicRes, 0x220);
BOTW_CHECK_OFFSET(PlacementMap, mDynamicMapIndex, 0x250);
BOTW_CHECK_OFFSET(PlacementMap, mDynamicPool, 0x2a0);
BOTW_CHECK_OFFSET(PlacementMap, mMgr, 0x2a4);
BOTW_CHECK_OFFSET(PlacementMap, mCs, 0x2b8);

} // namespace ksys::map
