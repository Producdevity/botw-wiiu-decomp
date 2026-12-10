// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Event/evtResourceFlowchart.h"

#include "botw/abi.h"
#include "botw/globals.h"

namespace ksys::evt {

namespace {

struct ByamlIterStorage {
    BOTW_PAD(0x00, 0x08);
};

struct LoadRequestStorage {
    BOTW_PAD(0x00, 0x08);
    sead::SafeString mRequester;
    BOTW_PAD(0x10, 0x06);
    be<u8> mFlag16;
    BOTW_PAD(0x17, 0x25);
    gptr<res::Handle> mPackHandle;
    BOTW_PAD(0x40, 0x10);
};
BOTW_CHECK_OFFSET(LoadRequestStorage, mRequester, 0x08);
BOTW_CHECK_OFFSET(LoadRequestStorage, mFlag16, 0x16);
BOTW_CHECK_OFFSET(LoadRequestStorage, mPackHandle, 0x3c);

} // namespace

void ResourceFlowchart::loadEventFlow(sead::Heap* heap, res::Handle* pack_handle) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlIterCtor = 0x0396bd98u;
    constexpr u32 kInfoDataInstance = 0x1046d388u;
    constexpr u32 kInfoDataGetEntry = 0x031c786cu;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
    constexpr u32 kByamlTryGetStringByKey = 0x0396c384u;
    constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
    constexpr u32 kHandleCtor = 0x037e5ec0u;
    constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    constexpr u32 kRequestLoad = 0x037e63a4u;

    botw::GuestLocal<ByamlIterStorage> event_info;
    botw::abi::call<void>(kByamlIterCtor, event_info.ptr());
    botw::GuestLocal<ByamlIterStorage> subfiles;
    botw::abi::call<void>(kByamlIterCtor, subfiles.ptr());

    s32 num_flowcharts = 1;
    auto* info_data = botw::guest_to_host<gptr<void>>(kInfoDataInstance)->get();
    if (botw::abi::call<u32>(kInfoDataGetEntry, info_data, event_info.ptr(), &mName,
                             &mEntryPoint) != 0 &&
        botw::abi::call<u32>(kByamlTryGetIterByKey, event_info.ptr(), subfiles.ptr(),
                             botw::guest_to_host<const char>(0x10294d60u)) != 0) {
        num_flowcharts = botw::abi::call<s32>(kByamlGetSize, subfiles.ptr()) + 1;
    }

    if (num_flowcharts > 0) {
        sead::Heap* alloc_heap = heap;
        if (!alloc_heap) {
            auto* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
            alloc_heap = botw::abi::call<sead::Heap*>(kGetCurrentHeap, heap_mgr);
        }
        const u32 vtbl_addr = static_cast<u32>(
            *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(alloc_heap) + 0x0c));
        const u32 try_alloc_fn =
            static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl_addr + 0x34u));
        auto* buf = botw::abi::call<Res*>(
            try_alloc_fn, alloc_heap,
            static_cast<u32>(num_flowcharts) * static_cast<u32>(sizeof(Res)), 4u);
        if (buf) {
            for (s32 i = 0; i < num_flowcharts; ++i) {
                Res* elem = buf + i;
                if (elem)
                    botw::abi::call<void>(kHandleCtor, elem);
            }
            mFlowcharts.mBuffer = buf;
            mFlowcharts.mSize = num_flowcharts;
        }
    }

    botw::GuestLocal<LoadRequestStorage> request;
    botw::abi::call<void>(kLoadRequestCtor, request.ptr());
    botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x10294d84u));
    botw::abi::call<void>(kSafeStringAssign, &request->mRequester, requester.ptr());
    request->mFlag16 = 1;
    request->mPackHandle = pack_handle;

    botw::GuestLocal<sead::FixedSafeString<128>> path(sead::SafeString::NoInitTag{});
    path->mStringTop = path->mBuffer;
    path->mVtable = gptr<const void>::from_raw(0x10263950u);
    path->mBufferSize = 128;
    botw::abi::call<void>(kBufferedSafeStringInit, path.ptr());
    path->mBuffer[0] = '\0';
    path->mVtable = gptr<const void>::from_raw(0x102949dcu);

    mFlowcharts.mBuffer.get()->loaded = 0;
    const u32 assure_fn =
        static_cast<u32>(*botw::guest_to_host<const be<u32>>(mName.mVtable.raw() + 0x1cu));
    botw::abi::call<void>(assure_fn, &mName);
    botw::abi::call<s32>(kBufferedSafeStringFormat, path.ptr(),
                         botw::guest_to_host<const char>(0x10294d70u), mName.mStringTop.get());
    botw::abi::call<void>(kRequestLoad, mFlowcharts.mBuffer.get(), path.ptr(), request.ptr(), 0u);

    for (s32 i = 1; i < num_flowcharts; ++i) {
        botw::GuestLocal<ByamlIterStorage> file_entry;
        botw::abi::call<void>(kByamlIterCtor, file_entry.ptr());
        botw::abi::call<u32>(kByamlTryGetIterByIndex, subfiles.ptr(), file_entry.ptr(), i - 1);

        botw::GuestLocal<gptr<const char>> file_name;
        botw::abi::call<u32>(kByamlTryGetStringByKey, file_entry.ptr(), file_name.ptr(),
                             botw::guest_to_host<const char>(0x10294d68u));

        Res* base = mFlowcharts.mBuffer.get();
        const u32 idx = static_cast<u32>(i);
        Res* elem = idx < static_cast<u32>(mFlowcharts.mSize) ? base + idx : base;
        elem->loaded = 0;

        botw::abi::call<s32>(kBufferedSafeStringFormat, path.ptr(),
                             botw::guest_to_host<const char>(0x10294d98u), file_name->get());

        base = mFlowcharts.mBuffer.get();
        elem = idx < static_cast<u32>(mFlowcharts.mSize) ? base + idx : base;
        botw::abi::call<void>(kRequestLoad, elem, path.ptr(), request.ptr(), 0u);
    }

    botw::abi::call<void>(kLoadRequestDtor, request.ptr(), 0u);
#else
    (void)heap;
    (void)pack_handle;
#endif
}

BOTW_EXPORT(0x031efb0c, &ResourceFlowchart::loadEventFlow);

} // namespace ksys::evt
