// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Event/evtOrderParam.h"

#include "botw/abi.h"
#include "botw/globals.h"

namespace ksys::evt {

bool OrderParam::initialize(s32 entry_count) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    constexpr u32 kUninitialize = 0x031d07d0u;
    constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    constexpr u32 kHeapMgrInstance = 0x1046c8b0u;

    botw::GuestLocal<sead::FixedSafeString<256>> error_message(sead::SafeString::NoInitTag{});
    error_message->mStringTop = error_message->mBuffer;
    error_message->mVtable = gptr<const void>::from_raw(0x10263950u);
    error_message->mBufferSize = 256;
    botw::abi::call<void>(kBufferedSafeStringInit, error_message.ptr());
    error_message->mBuffer[0] = '\0';
    error_message->mVtable = gptr<const void>::from_raw(0x10291914u);
    botw::abi::call<s32>(kBufferedSafeStringFormat, error_message.ptr(),
                         botw::guest_to_host<const char>(0x10291974u),
                         botw::guest_to_host<const char>(0x1029195cu), entry_count);

    botw::abi::call<void>(kUninitialize, this);

    if (entry_count == 0)
        return true;

    sead::Heap* heap = mHeap.get();
    if (!heap)
        return false;
    if (entry_count <= 0)
        return false;

    if (!heap) {
        auto* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        heap = botw::abi::call<sead::Heap*>(kGetCurrentHeap, heap_mgr);
    }

    const u32 vtbl_addr = static_cast<u32>(
        *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(heap) + 0x0c));
    const u32 try_alloc_fn =
        static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl_addr + 0x34u));
    auto* buf = botw::abi::call<OrderParamEntry*>(
        try_alloc_fn, heap,
        static_cast<u32>(entry_count) * static_cast<u32>(sizeof(OrderParamEntry)), 4u);
    if (!buf)
        return false;

    mEntries.mSize = entry_count;
    mEntries.mBuffer = buf;

    for (u32 i = 0; i < static_cast<u32>(entry_count); ++i) {
        OrderParamEntry* base = mEntries.mBuffer.get();
        OrderParamEntry* entry = i < static_cast<u32>(mEntries.mSize) ? base + i : base;
        entry->clear();
    }

    mEntryCount = 0;
    mInitialized = 1;
    return true;
#else
    (void)entry_count;
    return false;
#endif
}

const OrderParamEntry* OrderParam::getParam(s32 index) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;

    botw::GuestLocal<sead::FixedSafeString<256>> error_message(sead::SafeString::NoInitTag{});
    error_message->mStringTop = error_message->mBuffer;
    error_message->mVtable = gptr<const void>::from_raw(0x10263950u);
    error_message->mBufferSize = 256;
    botw::abi::call<void>(kBufferedSafeStringInit, error_message.ptr());
    error_message->mBuffer[0] = '\0';
    error_message->mVtable = gptr<const void>::from_raw(0x10291914u);
    botw::abi::call<s32>(kBufferedSafeStringFormat, error_message.ptr(),
                         botw::guest_to_host<const char>(0x102919acu),
                         botw::guest_to_host<const char>(0x10291994u), index);

    const s32 size = static_cast<s32>(mEntries.mSize);
    if (size <= 0 || static_cast<u32>(size) <= static_cast<u32>(index))
        return nullptr;

    const u32 base = mEntries.mBuffer.raw();
    const u32 addr =
        static_cast<u32>(index) < static_cast<u32>(size)
            ? base + static_cast<u32>(index) * static_cast<u32>(sizeof(OrderParamEntry))
            : base;
    return botw::guest_to_host<const OrderParamEntry>(addr);
#else
    (void)index;
    return nullptr;
#endif
}

BOTW_EXPORT(0x031d09fc, &OrderParam::initialize);
BOTW_EXPORT(0x031d0b90, &OrderParam::getParam);

} // namespace ksys::evt
