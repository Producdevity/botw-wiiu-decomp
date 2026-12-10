// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::map {

struct MubinIter {
    static constexpr u32 kTryGetParamFloatByKey = 0x03420d1cu;
    static constexpr u32 kTryGetParamBoolByKey = 0x03420e1cu;
    static constexpr u32 kTryGetParamStringByKey = 0x03420f1cu;
    static constexpr u32 kTryGetParamUIntByKey = 0x03420c1cu;

    gptr<const u8> mData;
    gptr<const u8> mRootNode;
};
BOTW_CHECK_SIZE(MubinIter, 0x08);

class Object {
  public:
    f32 getTraverseDist(const be<u32>* actor_flags, bool double_extra, u32 unused,
                        bool skip_extra) const;

    BOTW_PAD(0x00, 0x06);
    be<u16> mFlags6;
    BOTW_PAD(0x08, 0x14);
    MubinIter mMubinIter;
    BOTW_PAD(0x24, 0x20);
    be<f32> mTraverseDist;
};
BOTW_CHECK_OFFSET(Object, mFlags6, 0x06);
BOTW_CHECK_OFFSET(Object, mMubinIter, 0x1c);
BOTW_CHECK_OFFSET(Object, mTraverseDist, 0x44);

} // namespace ksys::map
