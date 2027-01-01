#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

/// Log of labels and times for profiling. Each thread has its own.
class hkMonitorStream {
  public:
    /// Commands are strings whose first character is the type: T starts a timer, and E ends it.
    /// @param command  Guest address of the string.
    void add(u32 command) {
#if BOTW_GUEST_LAYOUT
        if (!isEnabled())
            return;
        Entry* entry = mEnd;
        entry->mCommand = command;
        entry->mTime = botw::abi::read_time_base();
        mEnd = entry + 1;
#else
        (void)command;
#endif
    }

    static hkMonitorStream* getInstance() {
#if BOTW_GUEST_LAYOUT
        constexpr u32 cTlsGetAddr = 0x04005288u;
        constexpr u32 cTlsIndexAddr = 0x1045cc1cu;
        return *botw::abi::call<gptr<hkMonitorStream>*>(cTlsGetAddr, cTlsIndexAddr);
#else
        return nullptr;
#endif
    }

    struct Entry {
        be<u32> mCommand;
        be<u32> mTime;
        be<u32> mUnused;
    };
    BOTW_CHECK_SIZE(Entry, 0x0c);

#if BOTW_GUEST_LAYOUT
    bool isEnabled() const { return mEnd.raw() < mCapacityEnd.raw(); }
#endif

    gptr<Entry> mStart;
    gptr<Entry> mEnd;
    gptr<Entry> mCapacity;
    gptr<Entry> mCapacityEnd;
};
