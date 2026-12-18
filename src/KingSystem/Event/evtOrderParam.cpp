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

OrderParamEntry* OrderParam::tryAlloc(s32 type, u32 size, const sead::SafeString& name) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    constexpr u32 kAllocEntry = 0x031d0db8u;
    constexpr u32 kOperatorNewHeapNothrow = 0x0308e5c8u;
    constexpr u32 kOperatorNewArrayHeapNothrow = 0x0308e5e0u;
    constexpr u32 kMemMove = 0x04004fd0u;
    constexpr u32 kActorLinkCtor = 0x0378dca0u;
    constexpr u32 kCalcHash = 0x031d0c68u;

    const auto calc_len = [](const char* str) -> s32 {
        constexpr s32 kMaxLen = 0x80000;
        s32 len = 0;
        while (str[len] != '\0') {
            ++len;
            if (len > kMaxLen)
                return 0;
        }
        return len;
    };

    botw::GuestLocal<sead::FixedSafeString<256>> error_message(sead::SafeString::NoInitTag{});
    error_message->mStringTop = error_message->mBuffer;
    error_message->mVtable = gptr<const void>::from_raw(0x10263950u);
    error_message->mBufferSize = 256;
    botw::abi::call<void>(kBufferedSafeStringInit, error_message.ptr());
    error_message->mBuffer[0] = '\0';
    error_message->mVtable = gptr<const void>::from_raw(0x10291914u);
    name.callAssureTermination();
    botw::abi::call<s32>(kBufferedSafeStringFormat, error_message.ptr(),
                         botw::guest_to_host<const char>(0x102919d0u),
                         botw::guest_to_host<const char>(0x102919f8u), type, size, name.cstr());

    auto* entry = botw::abi::call<OrderParamEntry*>(kAllocEntry, this);
    if (!entry)
        return nullptr;

    sead::Heap* heap = mHeap.get();
    if (!heap)
        return nullptr;

    botw::GuestLocal<u8> nothrow_tag(0);
    auto* entry_name = botw::abi::call<sead::FixedSafeString<32>*>(kOperatorNewHeapNothrow, 44u,
                                                                   heap, nothrow_tag.ptr());
    if (entry_name) {
        entry_name->mStringTop = entry_name->mBuffer;
        entry_name->mVtable = gptr<const void>::from_raw(0x10263950u);
        entry_name->mBufferSize = 32;
        botw::abi::call<void>(kBufferedSafeStringInit, entry_name);
        entry_name->mVtable = gptr<const void>::from_raw(0x10291814u);

        const u32 dst_raw = entry_name->mStringTop.raw();
        name.callAssureTermination();
        const u32 src_raw = name.mStringTop.raw();
        if (dst_raw != src_raw) {
            name.callAssureTermination();
            s32 len = calc_len(name.cstr());
            const s32 buf_size = entry_name->mBufferSize;
            if (len >= buf_size)
                len = buf_size - 1;
            botw::abi::call<void>(kMemMove, dst_raw, src_raw, len, 0);
            *botw::guest_to_host<char>(dst_raw + static_cast<u32>(len)) = '\0';
        }
        entry_name->mVtable = gptr<const void>::from_raw(0x10291844u);
        entry->name = entry_name;
    } else {
        entry->name = nullptr;
    }

    switch (static_cast<u32>(type)) {
    case 1u: {
        auto* val = botw::abi::call<be<s32>*>(kOperatorNewHeapNothrow, 4u, heap, nothrow_tag.ptr());
        if (val)
            *val = 0;
        entry->data = val;
        entry->size = 4u;
        break;
    }
    case 2u: {
        auto* val = botw::abi::call<be<f32>*>(kOperatorNewHeapNothrow, 4u, heap, nothrow_tag.ptr());
        if (val)
            *val = *botw::guest_to_host<const be<f32>>(0x102919ccu);
        entry->data = val;
        entry->size = 4u;
        break;
    }
    case 3u: {
        auto* str = botw::abi::call<sead::FixedSafeString<64>*>(kOperatorNewHeapNothrow, 76u, heap,
                                                                nothrow_tag.ptr());
        if (str) {
            str->mStringTop = str->mBuffer;
            str->mVtable = gptr<const void>::from_raw(0x10263950u);
            str->mBufferSize = 64;
            botw::abi::call<void>(kBufferedSafeStringInit, str);
            str->mVtable = gptr<const void>::from_raw(0x1029187cu);
            *botw::guest_to_host<char>(str->mStringTop.raw()) = '\0';
            str->mVtable = gptr<const void>::from_raw(0x102918acu);
        }
        entry->size = 76u;
        entry->data = str;
        break;
    }
    case 4u: {
        auto* val = botw::abi::call<u8*>(kOperatorNewHeapNothrow, 1u, heap, nothrow_tag.ptr());
        if (val)
            *val = 0;
        entry->data = val;
        entry->size = 1u;
        break;
    }
    case 5u: {
        void* val = botw::abi::call<void*>(kOperatorNewHeapNothrow, 12u, heap, nothrow_tag.ptr());
        if (val)
            botw::abi::call<void>(kActorLinkCtor, val);
        entry->data = val;
        entry->size = 12u;
        break;
    }
    case 6u: {
        void* val =
            botw::abi::call<void*>(kOperatorNewArrayHeapNothrow, size, heap, nothrow_tag.ptr());
        entry->data = val;
        entry->size = size;
        break;
    }
    default:
        break;
    }

    sead::SafeString* cur_name = entry->name.get();
    if (entry->data.get() != nullptr) {
        const u32 h = botw::abi::call<u32>(kCalcHash, cur_name);
        entry->type = static_cast<OrderParamType>(static_cast<u16>(type));
        entry->hash = h;
        return entry;
    }

    if (cur_name) {
        const u32 vtbl = cur_name->mVtable.raw();
        const u32 dtor = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x0cu));
        botw::abi::call<void>(dtor, cur_name, 3);
    }
    entry->clear();
    return nullptr;
#else
    (void)type;
    (void)size;
    (void)name;
    return nullptr;
#endif
}

BOTW_EXPORT(0x031d09fc, &OrderParam::initialize);
BOTW_EXPORT(0x031d0b90, &OrderParam::getParam);
BOTW_EXPORT(0x031d0e20, &OrderParam::tryAlloc);

} // namespace ksys::evt
