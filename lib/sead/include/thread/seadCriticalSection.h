// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {

class CriticalSection {
  public:
    static constexpr u32 kLock = 0x030bb668u;
    static constexpr u32 kUnlock = 0x030bb69cu;

    void lock() { botw::abi::call<void>(kLock, this); }
    void unlock() { botw::abi::call<void>(kUnlock, this); }

  protected:
    // IDisposer followed by an OSMutex.
    u8 mStorage[0x3c];
};
BOTW_CHECK_SIZE(CriticalSection, 0x3c);

} // namespace sead
