// Verified against Wii U v208.
#pragma once

#include "hkDestructorBase.h"

namespace hk {

#if BOTW_GUEST_LAYOUT
struct AllocatorVtable {
    BOTW_PAD(0x0, 0x14);
    be<u32> blockAlloc;
    BOTW_PAD(0x18, 4);
    be<u32> blockFree;
    BOTW_PAD(0x20, 4);
    be<u32> bufAlloc;
    BOTW_PAD(0x28, 12);
    be<u32> bufRealloc;
};
BOTW_CHECK_SIZE(AllocatorVtable, 0x38);
BOTW_CHECK_OFFSET(AllocatorVtable, blockAlloc, 0x14);
BOTW_CHECK_OFFSET(AllocatorVtable, blockFree, 0x1c);
BOTW_CHECK_OFFSET(AllocatorVtable, bufAlloc, 0x24);
BOTW_CHECK_OFFSET(AllocatorVtable, bufRealloc, 0x34);

struct MemoryAllocator {
    gptr<const AllocatorVtable> vtable;

    u8* blockAlloc(s32 size) { return botw::abi::call<u8*>(vtable->blockAlloc, this, size); }

    void blockFree(u8* ptr, s32 size) { botw::abi::call<void>(vtable->blockFree, this, ptr, size); }

    void* bufAlloc(be<s32>* size) { return botw::abi::call<void*>(vtable->bufAlloc, this, size); }

    void* bufRealloc(void* data, u32 oldSize, be<s32>* newSize) {
        return botw::abi::call<void*>(vtable->bufRealloc, this, data, oldSize, newSize);
    }
};
BOTW_CHECK_SIZE(MemoryAllocator, 4);
#else
struct MemoryAllocator {
    virtual u8* blockAlloc(s32 size) = 0;
    virtual void blockFree(u8* ptr, s32 size) = 0;
    virtual void* bufAlloc(s32* size) = 0;
    virtual void* bufRealloc(void* data, u32 oldSize, s32* newSize) = 0;
};
#endif

enum class AllocationResult : u32 { Success, Failure };

MemoryAllocator* arrayAllocator();
AllocationResult reserve(MemoryAllocator* heap, HkArrayBase* array, s32 count, s32 stride);
void reserveMore(MemoryAllocator* heap, HkArrayBase* array, s32 stride);

struct LifoStorage;

struct LifoAllocator {
    gptr<const void> vtable;
    gptr<LifoStorage> storage;
    be<s32> slabSize;
    gptr<u8> current;
    gptr<u8> end;
    gptr<u8> firstNonLifoEnd;
    gptr<u8> cachedSlab;
    gptr<MemoryAllocator> slabAllocator;
    gptr<MemoryAllocator> largeAllocator;
    gptr<MemoryAllocator> internalAllocator;

    u8* allocateSlow(s32 size);
    void freeSlow(u8* ptr, s32 size);
    void rewind(u8* ptr);
    void freeRange(u8* ptr, u8* limit);
};
BOTW_CHECK_SIZE(LifoAllocator, 0x28);
BOTW_CHECK_OFFSET(LifoAllocator, storage, 0x04);
BOTW_CHECK_OFFSET(LifoAllocator, slabSize, 0x08);
BOTW_CHECK_OFFSET(LifoAllocator, current, 0x0c);
BOTW_CHECK_OFFSET(LifoAllocator, end, 0x10);
BOTW_CHECK_OFFSET(LifoAllocator, firstNonLifoEnd, 0x14);
BOTW_CHECK_OFFSET(LifoAllocator, cachedSlab, 0x18);
BOTW_CHECK_OFFSET(LifoAllocator, slabAllocator, 0x1c);
BOTW_CHECK_OFFSET(LifoAllocator, largeAllocator, 0x20);
BOTW_CHECK_OFFSET(LifoAllocator, internalAllocator, 0x24);

#if BOTW_GUEST_LAYOUT
struct MemoryRouter {
    LifoAllocator stack;
    BOTW_PAD(0x28, 4);
    gptr<MemoryAllocator> heap;
};
BOTW_CHECK_SIZE(MemoryRouter, 0x30);
BOTW_CHECK_OFFSET(MemoryRouter, heap, 0x2c);

inline gptr<MemoryRouter>* threadRouter() {
    return botw::abi::call<gptr<MemoryRouter>*>(kTlsGetAddr, kTlsKeyAddr);
}
#endif

void* allocateObject(s32 bytes);
gptr<const char>* finishString(gptr<const char>* self, const be<u32>* finishing);

} // namespace hk
