// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Map/mapObject.h"
#include "botw/abi.h"

namespace sead {
class Heap;
}

namespace ksys::map {

struct RailBasePoint {
    BOTW_PAD(0x00, 0x58);
};
BOTW_CHECK_SIZE(RailBasePoint, 0x58);

struct RailPoint {
    BOTW_PAD(0x00, 0x60);
};
BOTW_CHECK_SIZE(RailPoint, 0x60);

class Rail {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    static constexpr u32 kRailInitBase = 0x0314d7b4u;
    static constexpr u32 kRailBasePointCtor = 0x0314e8dcu;
    static constexpr u32 kRailPointCtor = 0x0314ec70u;
    static constexpr u32 kVtableAddr = 0x10286ac8u;

    static Rail* construct(Rail* self);
    void init(const void* mubin_iter, sead::Heap* heap);
    bool parse(MubinIter* iter);
    RailBasePoint* allocBasePoint(sead::Heap* heap);
    RailPoint* allocPoint(sead::Heap* heap);

    be<u32> mFlags;
    be<u32> mHashId;
    gptr<const char> mUniqueName;
    be<s32> mPointCount;
    gptr<gptr<void>> mPoints;
    BOTW_PAD(0x14, 0x08);
    gptr<const void> mVtable;
};
BOTW_CHECK_SIZE(Rail, 0x20);
BOTW_CHECK_OFFSET(Rail, mFlags, 0x00);
BOTW_CHECK_OFFSET(Rail, mHashId, 0x04);
BOTW_CHECK_OFFSET(Rail, mUniqueName, 0x08);
BOTW_CHECK_OFFSET(Rail, mPointCount, 0x0c);
BOTW_CHECK_OFFSET(Rail, mPoints, 0x10);
BOTW_CHECK_OFFSET(Rail, mVtable, 0x1c);

class RailRoute : public Rail {
  public:
    static constexpr u32 kRailCtor = 0x0314eb84u;
    static constexpr u32 kVtableAddr = 0x10286b08u;

    static RailRoute* construct(RailRoute* self);
    bool parse(MubinIter* iter);

    gptr<const char> mRouteId;
};
BOTW_CHECK_SIZE(RailRoute, 0x24);
BOTW_CHECK_OFFSET(RailRoute, mRouteId, 0x20);

} // namespace ksys::map
