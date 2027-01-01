// Verified against Wii U v208.
#include "hkMemory.h"

#include "botw/globals.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace hk {

MemoryAllocator* arrayAllocator() {
#if BOTW_GUEST_LAYOUT
    return botw::global_ptr_at<MemoryAllocator, kMemoryRouterPtrAddr>();
#else
    class NativeAllocator final : public MemoryAllocator {
        u8* blockAlloc(s32 size) override { return static_cast<u8*>(std::malloc(size)); }
        void blockFree(u8* ptr, s32) override { std::free(ptr); }
        void* bufAlloc(s32* size) override { return std::malloc(*size); }
        void* bufRealloc(void* ptr, u32, s32* size) override { return std::realloc(ptr, *size); }
    };
    static NativeAllocator allocator;
    return &allocator;
#endif
}

void moveMemory(void* dst, const void* src, u32 size) {
    if (dst == src)
        return;
#if BOTW_GUEST_LAYOUT
    constexpr u32 kOSBlockMove = 0x04004fd0u;
    botw::abi::tail_call<void>(kOSBlockMove, dst, src, size, 0u);
#else
    std::memmove(dst, src, size);
#endif
}

static s32 capacity(const HkArrayBase& array) {
    return static_cast<s32>(array.mCapacityAndFlags & 0x3fffffffu);
}

static u32 elementCount(s32 bytes, s32 stride) {
    // Match Espresso integer division for zero and overflow.
    if (stride == 0)
        return bytes < 0 ? 0xffffffffu : 0u;
    if (bytes == std::numeric_limits<s32>::min() && stride == -1)
        return 0xffffffffu;
    return static_cast<u32>(bytes / stride);
}

static AllocationResult resizeBuffer(MemoryAllocator* heap, HkArrayBase* array, u32 count,
                                     s32 stride, bool checkAllocation) {
    const auto elementSize = static_cast<u32>(stride);
    botw::GuestLocal<be<s32>> bytes(static_cast<s32>(count * elementSize));
    void* data;
    if (array->mCapacityAndFlags & 0x80000000u) {
        data = heap->bufAlloc(bytes.ptr());
        if (data || !checkAllocation) {
            const u32 copySize = static_cast<u32>(array->mSize) * elementSize;
            const void* src = array->mData;
#if BOTW_GUEST_LAYOUT
            constexpr u32 kMemcpy = 0x04005298u;
            botw::abi::call<void>(kMemcpy, data, src, copySize);
#else
            if (data && copySize)
                std::memcpy(data, src, copySize);
#endif
        }
    } else {
        const u32 oldSize = static_cast<u32>(capacity(*array)) * elementSize;
        data = heap->bufRealloc(array->mData, oldSize, bytes.ptr());
    }

    array->mData = data;
    if (!data && checkAllocation) {
        array->mCapacityAndFlags = 0;
        return AllocationResult::Failure;
    }
    array->mCapacityAndFlags = elementCount(*bytes, stride);
    return AllocationResult::Success;
}

AllocationResult reserve(MemoryAllocator* heap, HkArrayBase* array, s32 count, s32 stride) {
    return resizeBuffer(heap, array, static_cast<u32>(count), stride, true);
}

void reserveMore(MemoryAllocator* heap, HkArrayBase* array, s32 stride) {
    const u32 size = array->mSize;
    resizeBuffer(heap, array, size == 0 ? 1u : size * 2u, stride, false);
}

struct FreeRange {
    gptr<u8> begin;
    gptr<u8> end;
    be<s32> slab;
};
BOTW_CHECK_SIZE(FreeRange, 0x0c);
BOTW_CHECK_OFFSET(FreeRange, end, 0x04);
BOTW_CHECK_OFFSET(FreeRange, slab, 0x08);

struct LifoStorage {
    HkArrayBase freeRanges;
    HkArrayBase slabs;
    be<u32> externalBlocks;
};
BOTW_CHECK_SIZE(LifoStorage, 0x1c);
BOTW_CHECK_OFFSET(LifoStorage, slabs, 0x0c);
BOTW_CHECK_OFFSET(LifoStorage, externalBlocks, 0x18);

static auto address(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return reinterpret_cast<std::uintptr_t>(ptr);
#endif
}

template <typename T> T* offset(void* base, u32 bytes) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<T>(address(base) + bytes);
#else
    return reinterpret_cast<T*>(address(base) + bytes);
#endif
}

template <typename T> T* element(HkArrayBase& array, s32 index) {
    return offset<T>(array.mData, static_cast<u32>(index) * static_cast<u32>(sizeof(T)));
}

void insertWord(HkArrayBase* array, s32 index, const be<u32>* value) {
    const auto size = static_cast<u32>(array->mSize);
    const auto count = static_cast<s32>(size + 1u);
    const s32 limit = capacity(*array);
    if (count > limit)
        reserve(arrayAllocator(), array, std::max(count, 2 * limit), sizeof(u32));

    auto* entry = element<be<u32>>(*array, index);
    const u32 bytes = (size - static_cast<u32>(index)) * sizeof(u32);
    moveMemory(offset<be<u32>>(entry, sizeof(u32)), entry, bytes);
    *element<be<u32>>(*array, index) = *value;
    array->mSize = count;
}

template <typename T> T* append(HkArrayBase& array, MemoryAllocator* heap) {
    if (array.mSize == capacity(array))
        reserveMore(heap, &array, sizeof(T));
    return element<T>(array, array.mSize++);
}

u8* LifoAllocator::allocateSlow(s32 size) {
    if (size > slabSize) {
        ++storage->externalBlocks;
        return largeAllocator->blockAlloc(size);
    }

    u8* slab = cachedSlab;
    if (slab) {
        cachedSlab = nullptr;
    } else if (storage->slabs.mSize < 2) {
        slab = internalAllocator->blockAlloc(slabSize);
    } else {
        ++storage->externalBlocks;
        slab = slabAllocator->blockAlloc(slabSize);
    }

    // A gap between slabs lets a later free rewind across their boundary.
    if (storage->slabs.mSize != 0) {
        auto* range = append<FreeRange>(storage->freeRanges, internalAllocator);
        range->end = slab;
        range->begin = current;
        range->slab = storage->slabs.mSize - 1;
        firstNonLifoEnd = slab;
    }
    current = offset<u8>(slab, size);
    end = offset<u8>(slab, slabSize);
    *append<gptr<u8>>(storage->slabs, internalAllocator) = slab;
    return slab;
}

void LifoAllocator::rewind(u8* ptr) {
    current = ptr;
    auto& ranges = storage->freeRanges;
    while (ranges.mSize > 0) {
        auto* range = element<FreeRange>(ranges, ranges.mSize - 1);
        if (range->end != gptr<u8>(ptr))
            break;
        ptr = range->begin;
        --ranges.mSize;
    }

    auto& slabs = storage->slabs;
    while (slabs.mSize > 1) {
        u8* last = *element<gptr<u8>>(slabs, slabs.mSize - 1);
        if (ptr != last && address(ptr) - address(last) <= static_cast<u32>(slabSize))
            break;
        if (cachedSlab) {
            slabAllocator->blockFree(cachedSlab, slabSize);
            --storage->externalBlocks;
        }
        cachedSlab = last;
        --slabs.mSize;
    }
    current = ptr;
    end = slabs.mSize == 0 ? nullptr
                           : offset<u8>(*element<gptr<u8>>(slabs, slabs.mSize - 1), slabSize);
}

void LifoAllocator::freeRange(u8* ptr, u8* limit) {
    auto& slabs = storage->slabs;
    s32 slabIndex = -1;
    for (s32 i = slabs.mSize; i > 0; --i) {
        const auto start = address(*element<gptr<u8>>(slabs, i - 1));
        if (address(ptr) - start < static_cast<u32>(slabSize)) {
            slabIndex = i - 1;
            break;
        }
    }

    auto& ranges = storage->freeRanges;
    s32 index = std::max<s32>(0, ranges.mSize);
    while (index > 0) {
        auto* range = element<FreeRange>(ranges, index - 1);
        if (range->slab < slabIndex)
            break;
        if (range->slab == slabIndex) {
            if (gptr<u8>(ptr) == range->end) {
                range->end = limit;
                return;
            }
            if (gptr<u8>(limit) == range->begin) {
                range->begin = ptr;
                return;
            }
            if (address(ptr) > address(range->begin))
                break;
        }
        --index;
    }
    const s32 count = static_cast<s32>(static_cast<u32>(ranges.mSize) + 1u);
    if (count > capacity(ranges))
        reserve(internalAllocator, &ranges, std::max(count, 2 * capacity(ranges)),
                sizeof(FreeRange));
    auto* range = element<FreeRange>(ranges, index);
    moveMemory(offset<FreeRange>(range, sizeof(FreeRange)), range,
               static_cast<u32>(ranges.mSize - index) * sizeof(FreeRange));
    ranges.mSize = count;
    range->begin = ptr;
    range->slab = slabIndex;
    range->end = limit;
}

void LifoAllocator::freeSlow(u8* ptr, s32 size) {
    if (!ptr)
        return;
    if (size > slabSize) {
        --storage->externalBlocks;
        largeAllocator->blockFree(ptr, size);
        return;
    }
    auto* limit = offset<u8>(ptr, (static_cast<u32>(size) + 15u) & ~15u);
    if (gptr<u8>(limit) == current)
        rewind(ptr);
    else
        freeRange(ptr, limit);

    auto& ranges = storage->freeRanges;
    firstNonLifoEnd =
        ranges.mSize == 0 ? nullptr : element<FreeRange>(ranges, ranges.mSize - 1)->end;
}

} // namespace hk

BOTW_EXPORT(0x03f7657c, &hk::reserve);
BOTW_EXPORT(0x03f76650, &hk::reserveMore);
BOTW_EXPORT(0x03f91d48, &hk::moveMemory);
BOTW_EXPORT(0x040d8b34, &hk::insertWord);
BOTW_EXPORT(0x03f8aca4, &hk::LifoAllocator::allocateSlow);
BOTW_EXPORT(0x03f8b108, &hk::LifoAllocator::freeSlow);
