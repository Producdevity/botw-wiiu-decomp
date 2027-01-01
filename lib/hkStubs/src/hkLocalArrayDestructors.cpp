// Verified against Wii U v208.
#include "hkMemory.h"

#include <new>

namespace {

struct HkLocalArrayHeader {
    hk::HkArrayBase array;
    gptr<u8> localMemory;
    be<s32> initialCapacity;
};
BOTW_CHECK_SIZE(HkLocalArrayHeader, 0x14);
BOTW_CHECK_OFFSET(HkLocalArrayHeader, localMemory, 0x0c);
BOTW_CHECK_OFFSET(HkLocalArrayHeader, initialCapacity, 0x10);

struct HkLocalBuffer {
    gptr<u8> data;
    be<s32> size;
};
BOTW_CHECK_SIZE(HkLocalBuffer, 0x08);
BOTW_CHECK_OFFSET(HkLocalBuffer, size, 0x04);

[[maybe_unused]] constexpr u32 localBytes(s32 count, u32 stride) {
    return (static_cast<u32>(count) * stride + 127u) & ~127u;
}

#if BOTW_GUEST_LAYOUT
using hk::threadRouter;

u8* allocateLocal(hk::LifoAllocator& stack, u32 size) {
    const u32 cursor = stack.current.raw();
    const u32 next = cursor + size;
    if (static_cast<s32>(size) > stack.slabSize || next > stack.end.raw())
        return stack.allocateSlow(static_cast<s32>(size));
    stack.current = gptr<u8>::from_raw(next);
    return botw::guest_to_host<u8>(cursor);
}

void freeLocal(hk::LifoAllocator& stack, gptr<u8> data, u32 size) {
    if (static_cast<s32>(size) <= stack.slabSize && data.raw() + size == stack.current.raw() &&
        data != stack.firstNonLifoEnd) {
        stack.current = data;
    } else {
        stack.freeSlow(data, static_cast<s32>(size));
    }
}
#endif

template <u32 Stride>
[[maybe_unused]] HkLocalArrayHeader* constructHkLocalArray(HkLocalArrayHeader* self, s32 count) {
#if BOTW_GUEST_LAYOUT
    auto* router = threadRouter();
    if (!self)
        self = reinterpret_cast<HkLocalArrayHeader*>(
            (*router)->heap->blockAlloc(sizeof(HkLocalArrayHeader)));
#else
    if (!self)
        self = new (std::nothrow) HkLocalArrayHeader;
#endif
    if (!self)
        return nullptr;

    self->array.mSize = 0;
    self->array.mCapacityAndFlags = 0x80000000u;
    self->array.mData = nullptr;
    self->initialCapacity = count;

    u8* data = nullptr;
    if (count != 0) {
        const u32 bytes = localBytes(count, Stride);
#if BOTW_GUEST_LAYOUT
        data = allocateLocal((*router)->stack, bytes);
#else
        data = static_cast<u8*>(::operator new(bytes, std::align_val_t{128}, std::nothrow));
#endif
    }
    self->localMemory = data;
    self->array.mData = data;
#if BOTW_GUEST_LAYOUT
    self->array.mCapacityAndFlags = static_cast<u32>(count) | 0x80000000u;
#else
    self->array.mCapacityAndFlags = data ? (static_cast<u32>(count) | 0x80000000u) : 0x80000000u;
#endif
    return self;
}

template <u32 Stride, u32 ObjectSize = sizeof(HkLocalArrayHeader)>
[[maybe_unused]] void destroyHkLocalArray(HkLocalArrayHeader* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    auto* router = ObjectSize == 24u ? threadRouter() : nullptr;
    if (self->array.mData.raw() == self->localMemory.raw())
        self->array.mSize = 0;
    if constexpr (ObjectSize != 24u)
        router = threadRouter();
    freeLocal((*router)->stack, self->localMemory, localBytes(self->initialCapacity, Stride));
#else
    ::operator delete(self->localMemory, std::align_val_t{128});
    if ((self->array.mCapacityAndFlags & 0x80000000u) == 0u)
        hk::arrayAllocator()->blockFree(static_cast<u8*>(self->array.mData), 0);
#endif
    self->array.clearAndFree(Stride, true);
    if (flags & 1u) {
#if BOTW_GUEST_LAYOUT
        (*router)->heap->blockFree(reinterpret_cast<u8*>(self), ObjectSize);
#else
        delete self;
#endif
    }
}

template <u32 Stride> [[maybe_unused]] void destroyHkLocalBuffer(HkLocalBuffer* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    auto* router = threadRouter();
    freeLocal((*router)->stack, self->data, localBytes(self->size, Stride));
    if (flags & 1u)
        (*router)->heap->blockFree(reinterpret_cast<u8*>(self), sizeof(HkLocalBuffer));
#else
    ::operator delete(self->data, std::align_val_t{128});
    if (flags & 1u)
        delete self;
#endif
}

} // namespace

BOTW_EXPORT(0x03d0f3ac, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x03d1168c, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x03d1bd60, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x03d62b6c, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x03e633e4, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03e969f8, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03eb0200, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x03ecf34c, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f04fcc, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x03f2193c, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f22224, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x03f22798, &destroyHkLocalArray<32u>);
BOTW_EXPORT(0x03f228dc, &destroyHkLocalArray<32u>);
BOTW_EXPORT(0x03f22a80, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f2a4b8, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x03f2ea6c, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f3eee4, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f62e60, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x04029874, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x04260690, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x042607d4, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x0426ac94, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x0426af1c, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03d0f4f0, &destroyHkLocalArray<32u>);
BOTW_EXPORT(0x040deff0, &destroyHkLocalArray<8u>);
BOTW_EXPORT(0x040df138, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x041bcf44, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x0422dedc, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x0422f748, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x042328ac, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x042380e0, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x04239350, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x04260918, &destroyHkLocalArray<8u>);
BOTW_EXPORT(0x03e2e9d8, &destroyHkLocalArray<64u>);
BOTW_EXPORT(0x03e3b7ac, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03fcd8e4, &destroyHkLocalArray<16u>);
BOTW_EXPORT(0x041506e4, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03e345fc, &destroyHkLocalBuffer<16u>);
BOTW_EXPORT(0x03e346cc, &destroyHkLocalBuffer<16u>);
BOTW_EXPORT(0x03e3479c, &destroyHkLocalBuffer<32u>);
BOTW_EXPORT(0x03e56d00, &destroyHkLocalBuffer<16u>);
BOTW_EXPORT(0x03e96ccc, &destroyHkLocalArray<1u>);
BOTW_EXPORT(0x03ea9e6c, &destroyHkLocalArray<4u, 24u>);
BOTW_EXPORT(0x03ecf51c, &destroyHkLocalArray<1u>);
BOTW_EXPORT(0x03eef440, &destroyHkLocalArray<4u, 24u>);
BOTW_EXPORT(0x03f220d8, &destroyHkLocalArray<48u>);
BOTW_EXPORT(0x03f22e40, &destroyHkLocalArray<12u>);
BOTW_EXPORT(0x03f2a36c, &destroyHkLocalArray<48u>);
BOTW_EXPORT(0x03f3f0e0, &destroyHkLocalArray<4u, 24u>);
BOTW_EXPORT(0x03f744bc, &destroyHkLocalBuffer<96u>);
BOTW_EXPORT(0x03fcd53c, &destroyHkLocalArray<32u>);
BOTW_EXPORT(0x0407385c, &destroyHkLocalBuffer<8u>);
BOTW_EXPORT(0x0407392c, &destroyHkLocalBuffer<4u>);
BOTW_EXPORT(0x040739fc, &destroyHkLocalBuffer<32u>);
BOTW_EXPORT(0x040b8818, &destroyHkLocalBuffer<4u>);
BOTW_EXPORT(0x040ba17c, &destroyHkLocalBuffer<1u>);
BOTW_EXPORT(0x040ba3cc, &destroyHkLocalBuffer<4u>);
BOTW_EXPORT(0x040c7118, &destroyHkLocalBuffer<4u>);
BOTW_EXPORT(0x040c721c, &destroyHkLocalBuffer<48u>);
BOTW_EXPORT(0x040d7fa0, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x040d8518, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x040d99c0, &destroyHkLocalBuffer<1u>);
BOTW_EXPORT(0x040fa5c0, &destroyHkLocalArray<48u>);
BOTW_EXPORT(0x0410cb48, &destroyHkLocalBuffer<12288u>);
BOTW_EXPORT(0x04123d28, &destroyHkLocalArray<144u>);
BOTW_EXPORT(0x04123e78, &destroyHkLocalBuffer<16u>);
BOTW_EXPORT(0x04123f48, &destroyHkLocalArray<48u>);
BOTW_EXPORT(0x04137ea4, &destroyHkLocalArray<48u>);
BOTW_EXPORT(0x041515ec, &destroyHkLocalArray<8u>);
BOTW_EXPORT(0x04260cc8, &destroyHkLocalArray<1u>);
BOTW_EXPORT(0x03f22654, &constructHkLocalArray<32u>);
BOTW_EXPORT(0x03f62d1c, &constructHkLocalArray<4u>);
BOTW_EXPORT(0x03fcadc0, &constructHkLocalArray<32u>);
BOTW_EXPORT(0x03fcd688, &constructHkLocalArray<16u>);
BOTW_EXPORT(0x04260a60, &constructHkLocalArray<1u>);
BOTW_EXPORT(0x0426add8, &constructHkLocalArray<2u>);
