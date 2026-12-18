// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
}

namespace ksys {

class AIClassDef {
  public:
    struct Entry {
        be<u32> hash;
        u8 iter[0x08];
    };
    BOTW_CHECK_SIZE(Entry, 0x0c);

    struct Data {
        bool load(sead::Heap* heap);

        u8 mIters[4][0x08];
        sead::Buffer<Entry> mEntries[4];
        be<s32> mKeyIndices[4];
        be<s32> mField50;
        u8 mRootIter[0x08];
    };
    BOTW_CHECK_SIZE(Data, 0x5c);
    BOTW_CHECK_OFFSET(Data, mEntries, 0x20);
    BOTW_CHECK_OFFSET(Data, mKeyIndices, 0x40);
    BOTW_CHECK_OFFSET(Data, mField50, 0x50);
    BOTW_CHECK_OFFSET(Data, mRootIter, 0x54);

    void init(const sead::SafeString& file_name, sead::Heap* heap);
    bool isSystemQuery(const sead::SafeString& name) const;

    BOTW_PAD(0x00, 0x10);
    gptr<Data> mData;
    u8 mResHandle[0x30];
};
BOTW_CHECK_OFFSET(AIClassDef, mData, 0x10);
BOTW_CHECK_OFFSET(AIClassDef, mResHandle, 0x14);

void AIClassDef::init(const sead::SafeString& file_name, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    constexpr u32 kAssureTerm = 0x030b0fbcu;
    constexpr u32 kFormat = 0x030b0e10u;
    constexpr u32 kResHandleLoad = 0x037e6210u;
    constexpr u32 kDataDtor = 0x037b9e64u;
    constexpr u32 kOperatorDelete = 0x0308e6d0u;
    constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    constexpr u32 kVecCtor = 0x0420cbd8u;
    constexpr u32 kByamlIterCtorData = 0x0396bdd8u;
    constexpr u32 kDataLoad = 0x037b9f70u;

    struct LoadRequest {
        BOTW_PAD(0x00, 0x08);
        sead::SafeString mRequester;
        BOTW_PAD(0x10, 0x06);
        be<u8> mFlag16;
        BOTW_PAD(0x17, 0x39);
    };
    BOTW_CHECK_SIZE(LoadRequest, 0x50);

    botw::GuestLocal<LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x1031b874u));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    req->mFlag16 = 1u;

    botw::GuestLocal<sead::FixedSafeString<128>> path(sead::SafeString::NoInitTag{});
    path->mStringTop = path->mBuffer;
    path->mBufferSize = 128;
    path->mVtable = botw::guest_to_host<const void>(0x10263950u);
    botw::abi::call<void>(kAssureTerm, path.ptr());
    const u8 null_char = *botw::guest_to_host<const u8>(0x10263a00u);
    *botw::guest_to_host<u8>(path->mStringTop.raw()) = null_char;
    path->mVtable = botw::guest_to_host<const void>(0x1031b7acu);

    file_name.callAssureTermination();
    botw::abi::call<void>(kFormat, path.ptr(), botw::guest_to_host<const char>(0x1031b880u),
                          file_name.mStringTop.get());

    void* res = botw::abi::call<void*>(kResHandleLoad, mResHandle, path.ptr(), req.ptr(), 0u);
    auto* guard = botw::guest_to_host<be<u32>>(0x10485eecu);
    auto* typeinfo = botw::guest_to_host<be<u32>>(0x104868ecu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = 0x1031b7e4u;
    }
    if (res) {
        const u32 vtbl = *botw::guest_to_host<const be<u32>>(botw::host_to_guest(res));
        const u32 check_fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x0cu);
        if (!botw::abi::call<bool>(check_fn, res, typeinfo))
            res = nullptr;
    }

    if (mData) {
        botw::abi::call<void>(kDataDtor, mData.get());
        botw::abi::call<void>(kOperatorDelete, mData.get());
        mData = nullptr;
    }

    auto* data = botw::abi::call<Data*>(kOperatorNewHeap, static_cast<u32>(sizeof(Data)), heap, 4u);
    if (data) {
        const u32 raw_data =
            static_cast<u32>(*botw::guest_to_host<const be<u32>>(botw::host_to_guest(res) + 4u));
        botw::abi::call<void>(kVecCtor, data, 4u, 8u, 0x0396bd98u);
        botw::abi::call<void>(kVecCtor, reinterpret_cast<u8*>(data) + 0x20, 4u, 8u, 0x037bbbecu);
        data->mField50 = -1;
        botw::abi::call<void>(kByamlIterCtorData, data->mRootIter, raw_data);
        mData = data;
        botw::abi::call<void>(kDataLoad, data, heap);
    } else {
        mData = nullptr;
        botw::abi::call<void>(kDataLoad, nullptr, heap);
    }

    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
#else
    (void)file_name;
    (void)heap;
#endif
}

bool AIClassDef::isSystemQuery(const sead::SafeString& name) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kCalcStringHash = 0x030c5d30u;
    constexpr u32 kCompareEntry = 0x037ba4ecu;
    constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;

    botw::GuestLocal<u8> result(0u);
    name.callAssureTermination();
    botw::GuestLocal<be<u32>> hash(botw::abi::call<u32>(kCalcStringHash, name.mStringTop.get()));

    Data* data = mData.get();
    if (!data)
        return *result != 0u;

    const s32 count = static_cast<s32>(data->mEntries[3].mSize);
    if (count == 0)
        return *result != 0u;

    s32 lo = 0;
    s32 hi = count - 1;
    s32 found = -1;
    bool matched = false;
    while (lo < hi) {
        const s32 mid = static_cast<s32>(static_cast<u32>(lo) + static_cast<u32>(hi)) / 2;
        const u32 entry_addr = data->mEntries[3].mBuffer.raw() +
                               static_cast<u32>(mid) * static_cast<u32>(sizeof(Entry));
        const s32 cmp =
            botw::abi::call<s32>(kCompareEntry, botw::guest_to_host<void>(entry_addr), hash.ptr());
        if (cmp < 0) {
            lo = mid + 1;
        } else if (cmp > 0) {
            hi = mid;
        } else {
            found = mid;
            matched = true;
            break;
        }
    }

    if (!matched) {
        const u32 entry_addr = data->mEntries[3].mBuffer.raw() +
                               static_cast<u32>(lo) * static_cast<u32>(sizeof(Entry));
        if (botw::abi::call<s32>(kCompareEntry, botw::guest_to_host<void>(entry_addr),
                                 hash.ptr()) == 0) {
            found = lo;
        }
    }

    if (found >= 0) {
        const u32 base = data->mEntries[3].mBuffer.raw();
        const u32 addr = static_cast<u32>(found) < static_cast<u32>(data->mEntries[3].mSize)
                             ? base + static_cast<u32>(found) * static_cast<u32>(sizeof(Entry))
                             : base;
        auto* entry = botw::guest_to_host<Entry>(addr);
        botw::abi::call<u32>(kByamlTryGetBoolByKey, entry->iter, result.ptr(),
                             botw::guest_to_host<const char>(0x1031b890u));
    }

    return *result != 0u;
#else
    (void)name;
    return false;
#endif
}

bool AIClassDef::Data::load(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlGetKeyIndex = 0x0396bff0u;
    constexpr u32 kByamlIsValid = 0x0396bf60u;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kByamlIterCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterAndKeyName = 0x0396ca28u;
    constexpr u32 kCalcStringHash = 0x030c5d30u;
    constexpr u32 kSortEntries = 0x037bbc58u;
    constexpr u32 kSortCompareFn = 0x037bbc2cu;

    const auto* iter_names = botw::guest_to_host<const sead::Buffer<gptr<const char>>>(0x105802e4u);
    for (u32 i = 0; i < 4u; ++i) {
        const char* key = (*iter_names)[i];
        botw::abi::call<bool>(kByamlTryGetIterByKey, mRootIter, mIters[i], key);
    }

    const auto* key_names = botw::guest_to_host<const sead::Buffer<gptr<const char>>>(0x105802d4u);
    for (u32 i = 0; i < 4u; ++i) {
        const char* key = (*key_names)[i];
        mKeyIndices[i] = botw::abi::call<s32>(kByamlGetKeyIndex, mRootIter, key);
    }

    mField50 = botw::abi::call<s32>(kByamlGetKeyIndex, mRootIter,
                                    botw::guest_to_host<const char>(0x1031b86cu));

    {
        const u32 heap_vtbl =
            *botw::guest_to_host<const be<u32>>(botw::host_to_guest(heap) + 0x0cu);
        const u32 free_sz_fn = *botw::guest_to_host<const be<u32>>(heap_vtbl + 0x7cu);
        botw::abi::call<void>(free_sz_fn, heap);
    }

    for (u32 i = 0; i < 4u; ++i) {
        if (!botw::abi::call<bool>(kByamlIsValid, mIters[i]))
            continue;
        const s32 count = botw::abi::call<s32>(kByamlGetSize, mIters[i]);
        if (count <= 0)
            continue;

        const u32 heap_vtbl =
            *botw::guest_to_host<const be<u32>>(botw::host_to_guest(heap) + 0x0cu);
        const u32 alloc_fn = *botw::guest_to_host<const be<u32>>(heap_vtbl + 0x34u);
        auto* buf = botw::abi::call<Entry*>(
            alloc_fn, heap, static_cast<u32>(count) * static_cast<u32>(sizeof(Entry)), 4);
        if (buf) {
            for (s32 j = 0; j < count; ++j)
                botw::abi::call<void>(kByamlIterCtor, buf[j].iter);
            mEntries[i].mBuffer = buf;
            mEntries[i].mSize = count;
        }
        if (!mEntries[i].mBuffer)
            continue;

        for (s32 j = 0; j < count; ++j) {
            auto& entry = mEntries[i][static_cast<u32>(j)];
            entry.hash = 0u;
            botw::GuestLocal<gptr<const char>> key_name(nullptr);
            if (botw::abi::call<bool>(kByamlTryGetIterAndKeyName, mIters[i], entry.iter,
                                      key_name.ptr(), j)) {
                mEntries[i][static_cast<u32>(j)].hash =
                    botw::abi::call<u32>(kCalcStringHash, key_name->get());
            }
        }

        botw::abi::call<void>(kSortEntries, &mEntries[i], kSortCompareFn, 0, count - 1);
    }
    return true;
#else
    (void)heap;
    return true;
#endif
}

BOTW_EXPORT(0x037b9f70, &AIClassDef::Data::load);
BOTW_EXPORT(0x037ba2e8, &AIClassDef::init);
BOTW_EXPORT(0x037ba510, &AIClassDef::isSystemQuery);

} // namespace ksys
