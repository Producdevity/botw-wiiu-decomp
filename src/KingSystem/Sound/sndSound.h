// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
}

namespace ksys::snd {

class SoundResource {
  public:
    static constexpr u32 kFrameHeapCreate = 0x030a8734u;
    static constexpr u32 kExpHeapCreate = 0x030a5fa0u;

    void init(sead::Heap* parent_heap, sead::Heap* debug_heap, bool use_large_heap);

    BOTW_PAD(0x00, 0x10);
    gptr<sead::Heap> mSoundHeap;
    gptr<sead::Heap> mWorkHeap;
    gptr<sead::Heap> mDebugHeap;
};
BOTW_CHECK_OFFSET(SoundResource, mSoundHeap, 0x10);
BOTW_CHECK_OFFSET(SoundResource, mWorkHeap, 0x14);
BOTW_CHECK_OFFSET(SoundResource, mDebugHeap, 0x18);

} // namespace ksys::snd
