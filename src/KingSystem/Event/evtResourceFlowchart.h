// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/types.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
}

namespace ksys::evt {

class ResourceFlowchart {
  public:
    struct Res {
        BOTW_PAD(0x00, 0x38);
        be<u8> loaded;
        BOTW_PAD(0x39, 0x03);
    };
    BOTW_CHECK_SIZE(Res, 0x3c);

    void loadEventFlow(sead::Heap* heap, res::Handle* pack_handle);

    sead::Buffer<Res> mFlowcharts;
    sead::Buffer<Res> mMissingFlowcharts;
    be<u8> mLoadFailed;
    BOTW_PAD(0x11, 0x03);
    sead::FixedSafeString<64> mName;
    sead::FixedSafeString<128> mEntryPoint;
};
BOTW_CHECK_OFFSET(ResourceFlowchart, mFlowcharts, 0x00);
BOTW_CHECK_OFFSET(ResourceFlowchart, mMissingFlowcharts, 0x08);
BOTW_CHECK_OFFSET(ResourceFlowchart, mLoadFailed, 0x10);
BOTW_CHECK_OFFSET(ResourceFlowchart, mName, 0x14);
BOTW_CHECK_OFFSET(ResourceFlowchart, mEntryPoint, 0x60);

} // namespace ksys::evt
