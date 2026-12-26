// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHkMemoryRouterPtrAddr = 0x105baf54u;
constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;
constexpr u32 kHkTlsGetAddr = 0x04005288u;
constexpr u32 kHkLifoSlowFreeAddr = 0x03f8b108u;
#endif

struct HkLocalArrayHeader {
    gptr<void> mData;
    be<s32> mSize;
    be<u32> mCapacityAndFlags;
    gptr<void> mLocalMemory;
    be<s32> mInitialCapacity;
};
BOTW_CHECK_SIZE(HkLocalArrayHeader, 0x14);

struct HkArrayHeader {
    gptr<void> mData;
    be<s32> mSize;
    be<u32> mCapacityAndFlags;
};
BOTW_CHECK_SIZE(HkArrayHeader, 0x0c);

// Per-thread stack allocator behind hkLocalArray.
struct HkLifoAllocator {
    BOTW_PAD(0x0, 0x8);
    be<s32> mSlabSize;
    be<u32> mCurrent;
    BOTW_PAD(0x10, 0x4);
    be<u32> mFirstNonLifoEnd;
};
BOTW_CHECK_SIZE(HkLifoAllocator, 0x18);

template <u32 Shift>
[[maybe_unused]] void destroyHkLocalArray(HkLocalArrayHeader* self, u32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    const u32 local_mem = self->mLocalMemory.raw();
    if (self->mData.raw() == local_mem)
        self->mSize = 0;

    const u32 tls = botw::abi::call<u32>(kHkTlsGetAddr, kHkTlsKeyAddr);
    auto* const stack = botw::guest_to_host<HkLifoAllocator>(*botw::guest_to_host<be<u32>>(tls));
    const u32 local_size = static_cast<u32>(self->mInitialCapacity) << Shift;
    const u32 rounded = (local_size + 127u) & ~127u;
    const u32 aligned = (rounded + 15u) & ~15u;
    // The most recent block is popped directly, anything else takes the slow path.
    if (static_cast<s32>(rounded) <= stack->mSlabSize && local_mem + aligned == stack->mCurrent &&
        local_mem != stack->mFirstNonLifoEnd) {
        stack->mCurrent = local_mem;
    } else {
        botw::abi::call<void>(kHkLifoSlowFreeAddr, stack, local_mem, aligned);
    }

    const u32 cap = self->mCapacityAndFlags;
    self->mSize = 0;
    if ((cap & 0x80000000u) == 0u) {
        const u32 vtbl = *botw::guest_to_host<be<u32>>(kHkMemoryRouterPtrAddr);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
        botw::abi::call<void>(free_fn, kHkMemoryRouterPtrAddr, self->mData.raw(),
                              (cap & 0x3fffffffu) << Shift);
    }
#endif

    self->mData = nullptr;
    self->mCapacityAndFlags = 0x80000000u;

    if ((flags & 1u) != 0u) {
#if BOTW_GUEST_LAYOUT
        const u32 tls_obj = *botw::guest_to_host<be<u32>>(tls);
        const u32 heap = *botw::guest_to_host<be<u32>>(tls_obj + 0x2cu);
        const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(heap);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x1cu);
        botw::abi::call<void>(free_fn, heap, self, 20u);
#endif
    }
}

} // namespace

BOTW_EXPORT(0x03d0f3ac, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x03d1168c, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03d1bd60, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03d62b6c, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x03e633e4, &destroyHkLocalArray<1u>);
BOTW_EXPORT(0x03e969f8, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03eb0200, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03ecf34c, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03f04fcc, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f2193c, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03f22224, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f22798, &destroyHkLocalArray<5u>);
BOTW_EXPORT(0x03f228dc, &destroyHkLocalArray<5u>);
BOTW_EXPORT(0x03f22a80, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03f2a4b8, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x03f2ea6c, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03f3eee4, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03f62e60, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x04029874, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x04260690, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x042607d4, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x0426ac94, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x0426af1c, &destroyHkLocalArray<1u>);
BOTW_EXPORT(0x03d0f4f0, &destroyHkLocalArray<5u>);
BOTW_EXPORT(0x040deff0, &destroyHkLocalArray<3u>);
BOTW_EXPORT(0x040df138, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x041bcf44, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x0422dedc, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x0422f748, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x042328ac, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x042380e0, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x04239350, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x04260918, &destroyHkLocalArray<3u>);
BOTW_EXPORT(0x03e2e9d8, &destroyHkLocalArray<6u>);
BOTW_EXPORT(0x03e3b7ac, &destroyHkLocalArray<2u>);
BOTW_EXPORT(0x03fcd8e4, &destroyHkLocalArray<4u>);
BOTW_EXPORT(0x041506e4, &destroyHkLocalArray<1u>);
