// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "container/seadListImpl.h"

namespace sead {

class Heap;

// Registers itself in a heap, so that it gets destroyed together with the heap.
class IDisposer {
  public:
    enum class HeapNullOption : u32 {
        AlwaysUseSpecifiedHeap = 0,
        FindContainHeap = 1,
        DoNotAppendDisposerIfNoHeapSpecified = 2,
        UseSpecifiedOrCurrentHeap = 3,
    };

    IDisposer();
    // option decides which heap is used if heap is null.
    IDisposer(Heap* heap, HeapNullOption option);
    ~IDisposer();
    IDisposer(const IDisposer&) = delete;
    IDisposer& operator=(const IDisposer&) = delete;

    // Each field sits in its own anonymous union so that constructing the object never writes to
    // guest memory by itself: the constructors initialize these fields.
    union {
        gptr<Heap> mDisposerHeap;
    };
    union {
        ListNode mListNode;
    };
#if BOTW_GUEST_LAYOUT
    union {
        gptr<const void> mDisposerVtable;
    };
#endif

  private:
    // Null if no heap is found.
    Heap* findHeap_(HeapNullOption option) const;
};
BOTW_CHECK_SIZE(IDisposer, 0x10);

} // namespace sead
