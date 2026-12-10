// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Map/mapObject.h"
#include "botw/abi.h"

namespace sead {
class Heap;
}

namespace ksys::map {

struct RailPoint {
    BOTW_PAD(0x00, 0x60);
};
BOTW_CHECK_SIZE(RailPoint, 0x60);

class Rail {
  public:
    static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    static constexpr u32 kRailPointCtor = 0x0314ec70u;

    bool parse(MubinIter* iter);
    RailPoint* allocPoint(sead::Heap* heap);

    be<u32> mFlags;
    be<u32> mHashId;
    gptr<const char> mUniqueName;
    BOTW_PAD(0x0c, 0x14);
};
BOTW_CHECK_OFFSET(Rail, mFlags, 0x00);
BOTW_CHECK_OFFSET(Rail, mHashId, 0x04);
BOTW_CHECK_OFFSET(Rail, mUniqueName, 0x08);

class RailRoute : public Rail {
  public:
    bool parse(MubinIter* iter);

    gptr<const char> mRouteId;
};
BOTW_CHECK_OFFSET(RailRoute, mRouteId, 0x20);

} // namespace ksys::map
