// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/types.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
}

namespace ksys::evt {

enum class OrderParamType : u16 {
    Invalid = 0,
    Int = 1,
    Float = 2,
    String = 3,
    Bool = 4,
    Actor = 5,
    Array = 6,
};

struct OrderParamEntry {
    void clear() {
        type = OrderParamType::Invalid;
        name = nullptr;
        hash = 0;
        size = 0;
        data = nullptr;
    }

    be<u32> hash;
    gptr<sead::SafeString> name;
    gptr<void> data;
    be<u32> size;
    be<OrderParamType> type;
    BOTW_PAD(0x12, 0x02);
};
BOTW_CHECK_SIZE(OrderParamEntry, 0x14);

class OrderParam {
  public:
    bool initialize(s32 entry_count);
    const OrderParamEntry* getParam(s32 index) const;
    OrderParamEntry* tryAlloc(s32 type, u32 size, const sead::SafeString& name);

    gptr<sead::Heap> mHeap;
    sead::Buffer<OrderParamEntry> mEntries;
    be<u32> mEntryCount;
    be<u8> mInitialized;
    BOTW_PAD(0x11, 0x03);
};
BOTW_CHECK_OFFSET(OrderParam, mHeap, 0x00);
BOTW_CHECK_OFFSET(OrderParam, mEntries, 0x04);
BOTW_CHECK_OFFSET(OrderParam, mEntryCount, 0x0c);
BOTW_CHECK_OFFSET(OrderParam, mInitialized, 0x10);
BOTW_CHECK_SIZE(OrderParam, 0x14);

} // namespace ksys::evt
