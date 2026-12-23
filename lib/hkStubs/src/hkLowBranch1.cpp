#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

constexpr u32 kTlsGetAddr = 0x04005288u;
constexpr u32 kHkMemoryRouterPtrAddr = 0x105baf54u;
constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 guestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) { return static_cast<s16>(readU16(ptr)); }

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    const u32 addr = readU32(ptr);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    u8* val = nullptr;
    std::memcpy(&val, ptr, sizeof(val));
    return val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, val != nullptr ? botw::host_to_guest(val) : 0u);
#else
    std::memcpy(ptr, &val, sizeof(val));
#endif
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline u8* alignBlockPtr(u8* base, u32 offset, u32 align,
                                          u32* outRawAddr = nullptr) {
#if BOTW_GUEST_LAYOUT
    const u32 rawAddr = botw::host_to_guest(base);
    if (outRawAddr != nullptr) {
        *outRawAddr = rawAddr;
    }
    const u32 alignedAddr = (rawAddr + offset + align - 1u) & ~(align - 1u);
    return botw::guest_to_host<u8>(alignedAddr);
#else
    const uintptr_t rawAddr = reinterpret_cast<uintptr_t>(base);
    if (outRawAddr != nullptr) {
        *outRawAddr = static_cast<u32>(rawAddr);
    }
    const uintptr_t mask = static_cast<uintptr_t>(align - 1u);
    const uintptr_t alignedAddr = (rawAddr + static_cast<uintptr_t>(offset) + mask) & ~mask;
    return reinterpret_cast<u8*>(alignedAddr);
#endif
}

[[maybe_unused]] inline u32 ptrDiffBytes(const u8* end, const u8* start) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(end) - botw::host_to_guest(start);
#else
    return static_cast<u32>(end - start);
#endif
}

struct KeyValuePair {
    be<u32> value;
    gptr<u8> ptr;
};

[[maybe_unused]] inline u8* allocFromTlsHeap(u32 tlsObjPtr, u32 size) {
    const u32 heap = readGuestU32(tlsObjPtr + 0x2cu);
    const u32 allocFn = readGuestU32(readGuestU32(heap) + 0x14u);
    return callPtr(allocFn, guestPtr(heap), size);
}

[[maybe_unused]] inline u8* lookupOrCreateTypeNode(u8* cache, u8* target, u8* keyType,
                                                   u8* fallbackType) {
    botw::GuestLocal<gptr<u8>> found;
    if (callU32(0x03e72c8cu, cache + 0x08u, keyType, found.ptr()) == 0u) {
        return *found.ptr();
    }

    botw::GuestLocal<be<u32>> unusedOut(0u);
    u8* created =
        callPtr(0x04200aa0u, keyType, fallbackType, cache + 0x08u, 0u, 0u, unusedOut.ptr());
    const u32 count = readU32(cache + 0x24u);
    if (count == (readU32(cache + 0x28u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, cache + 0x20u, 4u);
    }
    const u32 writeIdx = readU32(cache + 0x24u);
    writePtr(readPtr(cache + 0x20u) + writeIdx * 4u, created);
    writeU32(cache + 0x24u, writeIdx + 1u);
    callVoid(0x041d17f8u, target + 0x0cu, created, cache + 0x14u, 1u);
    return created;
}

[[maybe_unused]] inline void initDefaultTransformState(u8* buf) {
    for (u32 off = 0u; off <= 0x30u; off += 4u) {
        const u32 val =
            (off == 0x08u || off == 0x14u || off == 0x20u || off == 0x2cu) ? 0x80000000u : 0u;
        writeU32(buf + off, val);
    }
}

[[maybe_unused]] inline u8* resolveAndAllocMemberAccessor(u8* owner, u32 keyVal, u8* memberPtr) {
    if (keyVal == 0u || memberPtr == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<KeyValuePair> pair;
    pair->value = keyVal;
    pair->ptr = memberPtr;

    const u32 lookupFn = readGuestU32(readU32(owner) + 0x5cu);
    const u32 memberName = callU32(0x03f787e0u, memberPtr);
    u8* found = callPtr(lookupFn, owner, memberName);
    if (found != nullptr) {
        pair->ptr = readPtr(found + 0x0cu);
    } else {
        botw::GuestLocal<std::array<u8, 12>> streamHdr;
        botw::GuestLocal<std::array<u8, 512>> streamBuf;
        callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
        const u32 errName = callU32(0x03f787e0u, static_cast<u8*>(pair->ptr));
        u32 stream = callU32(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x10415924u));
        stream = callU32(0x03f94b94u, stream, static_cast<u32>(pair->value));
        stream = callU32(0x03f94c18u, stream, guestPtr(0x10415938u));
        stream = callU32(0x03f94c18u, stream, errName);
        callVoid(0x03f94c18u, stream, guestPtr(0x10415944u));
        callVoid(0x03f7be8cu, 0x1800473au, streamBuf.ptr()->data(), guestPtr(0x1041597cu), 0x326u);
        callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
        pair->value = 0u;
        pair->ptr = nullptr;
    }

    const u32 tls = callU32(kTlsGetAddr, kHkTlsKeyAddr);
    u8* accessor = allocFromTlsHeap(readGuestU32(tls), 0x1cu);
    if (accessor != nullptr) {
        writeU32(accessor + 0x04u, 0xffff0000u);
        writeU32(accessor + 0x08u, 0u);
        writeU32(accessor + 0x00u, 0x10415b8cu);
        callVoid(0x0428b8a0u, accessor + 0x0cu, pair.ptr());
        writePtr(accessor + 0x14u, owner);
        accessor[0x18] = 0u;
    }
    return accessor;
}

[[maybe_unused]] inline u8* allocLifoBlockImpl(u8* allocator, u32 alignedSize) {
    const s32 chunkSize = readS32(allocator + 0x08u);
#if BOTW_GUEST_LAYOUT
    const u32 cursorAddr = readU32(allocator + 0x0cu);
    const u32 newCursorAddr = cursorAddr + alignedSize;
    const u32 endAddr = readU32(allocator + 0x10u);
    if (static_cast<s32>(alignedSize) <= chunkSize && newCursorAddr <= endAddr) {
        writeU32(allocator + 0x0cu, newCursorAddr);
        return guestPtr(cursorAddr);
    }
#else
    u8* cursor = readPtr(allocator + 0x0cu);
    u8* endPtr = readPtr(allocator + 0x10u);
    if (static_cast<s32>(alignedSize) <= chunkSize &&
        reinterpret_cast<uintptr_t>(cursor) + alignedSize <= reinterpret_cast<uintptr_t>(endPtr)) {
        writePtr(allocator + 0x0cu, cursor + alignedSize);
        return cursor;
    }
#endif

    u8* impl = readPtr(allocator + 0x04u);
    if (chunkSize < static_cast<s32>(alignedSize)) {
        writeU32(impl + 0x18u, readU32(impl + 0x18u) + 1u);
        u8* largeAlloc = readPtr(allocator + 0x20u);
        return callPtr(readGuestU32(readU32(largeAlloc) + 0x14u), largeAlloc, alignedSize);
    }

    u8* block = readPtr(allocator + 0x18u);
    if (block == nullptr) {
        if (readS32(impl + 0x10u) < 2) {
            u8* router = readPtr(allocator + 0x24u);
            block =
                callPtr(readGuestU32(readU32(router) + 0x14u), router, static_cast<u32>(chunkSize));
        } else {
            writeU32(impl + 0x18u, readU32(impl + 0x18u) + 1u);
            u8* blockAlloc = readPtr(allocator + 0x1cu);
            block = callPtr(readGuestU32(readU32(blockAlloc) + 0x14u), blockAlloc,
                            static_cast<u32>(chunkSize));
        }
    } else {
        writeU32(allocator + 0x18u, 0u);
    }

    impl = readPtr(allocator + 0x04u);
    const u32 blockCount = readU32(impl + 0x10u);
    if (blockCount != 0u) {
        if (readU32(impl + 0x04u) == (readU32(impl + 0x08u) & 0x3fffffffu)) {
            callVoid(0x03f76650u, readPtr(allocator + 0x24u), impl, 0x0cu);
        }
        const u32 recordIdx = readU32(impl + 0x04u);
        writeU32(impl + 0x04u, recordIdx + 1u);
        u8* record = readPtr(impl + 0x00u) + recordIdx * 0x0cu;
        writePtr(record + 0x04u, block);
#if BOTW_GUEST_LAYOUT
        writeU32(record + 0x00u, readU32(allocator + 0x0cu));
#else
        writePtr(record + 0x00u, readPtr(allocator + 0x0cu));
#endif
        writeU32(record + 0x08u, readU32(impl + 0x10u) - 1u);
        writePtr(allocator + 0x14u, block);
    }

    impl = readPtr(allocator + 0x04u);
#if BOTW_GUEST_LAYOUT
    const u32 blockAddr = guestAddr(block);
    writeU32(allocator + 0x0cu, blockAddr + alignedSize);
    writeU32(allocator + 0x10u, blockAddr + static_cast<u32>(chunkSize));
#else
    writePtr(allocator + 0x0cu, block + alignedSize);
    writePtr(allocator + 0x10u, block + static_cast<u32>(chunkSize));
#endif
    const u32 curBlockIdx = readU32(impl + 0x10u);
    if (curBlockIdx == (readU32(impl + 0x14u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, readPtr(allocator + 0x24u), impl + 0x0cu, 4u);
    }
    const u32 writeBlockIdx = readU32(impl + 0x10u);
    writePtr(readPtr(impl + 0x0cu) + writeBlockIdx * 4u, block);
    writeU32(impl + 0x10u, writeBlockIdx + 1u);
    return block;
}

[[maybe_unused]] inline void prepareDispatchTempArray(u32 elemCount, u32 tlsObjAddr, u8* arrBuf,
                                                      u32* outCapFlags, u32* outSavedCursor) {
    if (elemCount == 0u) {
        writeU32(arrBuf + 0x00u, 0u);
        writeU32(arrBuf + 0x04u, 0u);
        *outCapFlags = 0x80000000u;
        *outSavedCursor = 0u;
        return;
    }

    u8* lifo = guestPtr(readGuestU32(tlsObjAddr));
    const u32 alignedBytes = (elemCount * 8u + 0x7fu) & 0xffffff80u;
    const u32 cursorAddr = readU32(lifo + 0x0cu);
    const u32 newCursorAddr = cursorAddr + alignedBytes;

    u32 bufAddr = cursorAddr;
    if (readS32(lifo + 0x08u) < static_cast<s32>(alignedBytes) ||
        readU32(lifo + 0x10u) < newCursorAddr) {
        bufAddr = callU32(0x03f8aca4u, lifo, alignedBytes);
    } else {
        writeU32(lifo + 0x0cu, newCursorAddr);
    }

    *outCapFlags = elemCount | 0x80000000u;
    *outSavedCursor = bufAddr;
    writeU32(arrBuf + 0x00u, bufAddr);
    writeU32(arrBuf + 0x04u, 0u);
}

[[maybe_unused]] inline void releaseDispatchTempArray(u32 elemCount, u32 tlsObjAddr, u8* arrBuf,
                                                      u32 capFlags, u32 savedCursor) {
    u8* lifo = guestPtr(readGuestU32(tlsObjAddr));
    const u32 alignedBytes = (elemCount * 8u + 0x7fu) & 0xffffff80u;
    const u32 curDataAddr = readU32(arrBuf + 0x00u);
    const u32 curCursorAddr = readU32(lifo + 0x0cu);

    if (readS32(lifo + 0x08u) < static_cast<s32>(alignedBytes) ||
        savedCursor + alignedBytes != curCursorAddr || readU32(lifo + 0x14u) == savedCursor) {
        callVoid(0x03f8b108u, lifo, guestPtr(savedCursor), alignedBytes);
    } else {
        writeU32(lifo + 0x0cu, savedCursor);
    }

    if ((capFlags & 0x80000000u) == 0u) {
        const u32 freeFn = readGuestU32(readGuestU32(kHkMemoryRouterPtrAddr) + 0x2cu);
        callVoid(freeFn, kHkMemoryRouterPtrAddr, guestPtr(curDataAddr), capFlags << 3u);
    }
}

[[maybe_unused]] inline void readPackedTriEdge(const u8* ptr, u8** outTri, u32* outEdgeIdx) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = readU32(ptr);
    *outTri = guestPtr(raw & 0xfffffffcu);
    *outEdgeIdx = raw & 3u;
#else
    uintptr_t raw = 0;
    std::memcpy(&raw, ptr, sizeof(raw));
    *outTri = reinterpret_cast<u8*>(raw & ~static_cast<uintptr_t>(3u));
    *outEdgeIdx = static_cast<u32>(raw & static_cast<uintptr_t>(3u));
#endif
}

[[maybe_unused]] inline void writePackedTriEdge(u8* ptr, u8* tri, u32 edgeIdx) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, guestAddr(tri) + edgeIdx);
#else
    const uintptr_t encoded = reinterpret_cast<uintptr_t>(tri) + static_cast<uintptr_t>(edgeIdx);
    std::memcpy(ptr, &encoded, sizeof(encoded));
#endif
}

} // namespace

namespace hk {

bool resolveAndDispatchReflectedCall(u8* ctx, u8* cursor, u8* callParam2, u8* callParam3,
                                     u8* outBuf) {
    botw::GuestLocal<std::array<u8, 20>> localCursor;
    u8* cache = readPtr(ctx + 0x0cu);
    u8* resolvedArg3 = callParam3;

    if (cache == nullptr) {
        callVoid(0x0428e198u, localCursor.ptr()->data());
        cache = readPtr(ctx + 0x0cu);
    } else {
        u8* target = readPtr(ctx + 0x08u);
        resolvedArg3 = lookupOrCreateTypeNode(cache, target, callParam3, guestPtr(0x105d16d0u));
        callVoid(0x0428e198u, localCursor.ptr()->data());
        cache = readPtr(ctx + 0x0cu);
    }

    if (cache != nullptr) {
        const u32 typeName = callU32(0x03f787e0u, resolvedArg3);
        if (callU32(0x03f99f4cu, typeName, guestPtr(0x104166a4u)) == 0u) {
            u8* target = readPtr(ctx + 0x08u);
            resolvedArg3 =
                lookupOrCreateTypeNode(cache, target, guestPtr(0x105d16d0u), guestPtr(0x105d16d0u));
            target = readPtr(ctx + 0x08u);
            cache = readPtr(ctx + 0x0cu);
            u8* resolvedArg2 =
                lookupOrCreateTypeNode(cache, target, callParam2, guestPtr(0x105d16d0u));

            u8* cursorObj = callPtr(readGuestU32(readU32(cursor) + 0x54u), cursor);
            callVoid(0x0428e2a0u, localCursor.ptr()->data(), cursorObj, 0u);

            botw::GuestLocal<std::array<u8, 52>> nestedOut;
            initDefaultTransformState(nestedOut.ptr()->data());

            u8* dispatchTarget = readPtr(ctx + 0x08u);
            callVoid(readGuestU32(readU32(dispatchTarget) + 0x2cu), dispatchTarget, resolvedArg2,
                     callParam3, cursor, resolvedArg3, nestedOut.ptr()->data());
            cursor = localCursor.ptr()->data();
            callVoid(0x041fe9ccu, nestedOut.ptr()->data(), 2u);
        }
    }

    u8* finalTarget = readPtr(ctx + 0x08u);
    callVoid(readGuestU32(readU32(finalTarget) + 0x2cu), finalTarget, callParam2, callParam3,
             cursor, resolvedArg3, outBuf);
    const u32 res = callU32(readGuestU32(readU32(cursor) + 0x2cu), cursor);
    return ((res >> 24u) & 0xffu) == 0u;
}

void stepMediaDecoderState(u8* decoder) {
    u8* state = readPtr(decoder + 0x184u);
    const u32 phase = readU32(state + 0x14u);

    if (phase == 0u) {
        callVoid(0x03c74d98u, decoder);
        callVoid(0x03c74e4cu, decoder);
        if (readU32(decoder + 0xd0u) == 0u) {
            callVoid(readU32(readPtr(decoder + 0x198u)), decoder);
            callVoid(readU32(readPtr(decoder + 0x19cu)), decoder);
            callVoid(readU32(readPtr(decoder + 0x18cu)), decoder, 0u);
        }
        callVoid(readU32(readPtr(decoder + 0x1a0u)), decoder);
        callVoid(readU32(readPtr(decoder + 0x1a4u)), decoder, readU32(decoder + 0xd8u));
        const u32 modeArg = (readS32(state + 0x1cu) > 1) ? 3u : 0u;
        callVoid(readU32(readPtr(decoder + 0x190u)), decoder, modeArg);
        callVoid(readU32(readPtr(decoder + 0x188u)), decoder, 0u);

        const u32 total = readU32(state + 0x1cu);
        const u32 cur = readU32(state + 0x18u);
        writeU32(state + 0x0cu, (readU32(decoder + 0xd8u) == 0u) ? 1u : 0u);
        writeU32(state + 0x10u, (cur == total - 1u) ? 1u : 0u);
        u8* observer = readPtr(decoder + 0x08u);
        if (observer != nullptr) {
            writeU32(observer + 0x10u, total);
            writeU32(observer + 0x0cu, cur);
        }
        return;
    }

    if (phase == 1u) {
        callVoid(0x03c74d98u, decoder);
        callVoid(0x03c74e4cu, decoder);
        if (readU32(decoder + 0x168u) != 0u || readU32(decoder + 0x170u) == 0u) {
            callVoid(readU32(readPtr(decoder + 0x1a4u)), decoder, 1u);
            callVoid(readU32(readPtr(decoder + 0x190u)), decoder, 2u);
            const u32 total = readU32(state + 0x1cu);
            const u32 cur = readU32(state + 0x18u);
            writeU32(state + 0x0cu, 0u);
            writeU32(state + 0x10u, (cur == total - 1u) ? 1u : 0u);
            u8* observer = readPtr(decoder + 0x08u);
            if (observer != nullptr) {
                writeU32(observer + 0x10u, total);
                writeU32(observer + 0x0cu, cur);
            }
            return;
        }
        writeU32(state + 0x14u, 2u);
        writeU32(state + 0x18u, readU32(state + 0x18u) + 1u);
    }

    if (phase == 1u || phase == 2u) {
        if (readU32(decoder + 0xd8u) == 0u) {
            callVoid(0x03c74d98u, decoder);
            callVoid(0x03c74e4cu, decoder);
        }
        callVoid(readU32(readPtr(decoder + 0x1a4u)), decoder, 0u);
        callVoid(readU32(readPtr(decoder + 0x190u)), decoder, 2u);
        u8* subHandlers = readPtr(decoder + 0x194u);
        if (readU32(state + 0x20u) == 0u) {
            callVoid(readU32(subHandlers + 0x04u), decoder);
        }
        callVoid(readU32(subHandlers + 0x08u), decoder);
        writeU32(state + 0x0cu, 0u);
    } else {
        u8* errTbl = readPtr(decoder + 0x00u);
        writeU32(errTbl + 0x14u, 0x31u);
        callVoid(readU32(errTbl + 0x00u), decoder);
    }

    const u32 total = readU32(state + 0x1cu);
    const u32 cur = readU32(state + 0x18u);
    writeU32(state + 0x10u, (cur == total - 1u) ? 1u : 0u);
    u8* observer = readPtr(decoder + 0x08u);
    if (observer != nullptr) {
        writeU32(observer + 0x10u, total);
        writeU32(observer + 0x0cu, cur);
    }
}

bool validateSkeletonBlendCounts(u8* target, u8* source) {
    const u32 checkRes = callU32(0x03cefbdcu);
    bool ok = ((checkRes >> 24u) & 0xffu) != 0u;
    if (!ok) {
        return false;
    }

    u32 targetFloatCount = readU32(target + 0x18u);
    const u32 expectedFloatCount = static_cast<u32>(readS32(target + 0x3cu) / 3);
    if (targetFloatCount != expectedFloatCount) {
        botw::GuestLocal<std::array<u8, 12>> streamHdr;
        botw::GuestLocal<std::array<u8, 516>> streamBuf;
        callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
        callVoid(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x10422674u));
        callVoid(0x03f7be8cu, 0xabba7aaau, streamBuf.ptr()->data(), guestPtr(0x104226c0u), 0x1du);
        callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
        return false;
    }

    const u32 srcTrackCount = readU32(source + 0x18u);
    if (srcTrackCount != 0u) {
        if (srcTrackCount != readU32(target + 0x38u)) {
            botw::GuestLocal<std::array<u8, 12>> streamHdr;
            botw::GuestLocal<std::array<u8, 516>> streamBuf;
            callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
            callVoid(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x104226e0u));
            callVoid(0x03f7be8cu, 0xabba7aaau, streamBuf.ptr()->data(), guestPtr(0x104226c0u),
                     0x26u);
            callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
            return false;
        }
        if (source[0x21] != 0u) {
            botw::GuestLocal<std::array<u8, 12>> streamHdr;
            botw::GuestLocal<std::array<u8, 516>> streamBuf;
            callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
            callVoid(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x10422714u));
            callVoid(0x03f7be8cu, 0xabba7aaau, streamBuf.ptr()->data(), guestPtr(0x104226c0u),
                     0x2bu);
            callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
            return false;
        }
    }

    const u32 srcBones = readU32(source + 0x0cu);
    if (srcBones != readU32(target + 0x14u)) {
        botw::GuestLocal<std::array<u8, 12>> streamHdr;
        botw::GuestLocal<std::array<u8, 516>> streamBuf;
        callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
        u32 stream = callU32(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x10422750u));
        stream = callU32(0x03f94d34u, stream, srcBones);
        stream = callU32(0x03f94c18u, stream, guestPtr(0x10422770u));
        stream = callU32(0x03f94d34u, stream, readU32(target + 0x14u));
        callVoid(0x03f94c18u, stream, guestPtr(0x10422780u));
        callVoid(0x03f7be8cu, 0xabba7aaau, streamBuf.ptr()->data(), guestPtr(0x104226c0u), 0x34u);
        callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
        targetFloatCount = readU32(target + 0x18u);
        ok = false;
    }

    if (targetFloatCount != 0u) {
        const u32 srcFloats = readU32(source + 0x1cu);
        if (srcFloats != targetFloatCount) {
            botw::GuestLocal<std::array<u8, 12>> streamHdr;
            botw::GuestLocal<std::array<u8, 516>> streamBuf;
            callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
            u32 stream = callU32(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x1042278cu));
            stream = callU32(0x03f94d34u, stream, srcFloats);
            stream = callU32(0x03f94c18u, stream, guestPtr(0x10422770u));
            stream = callU32(0x03f94d34u, stream, readU32(target + 0x18u));
            callVoid(0x03f94c18u, stream, guestPtr(0x104227acu));
            callVoid(0x03f7be8cu, 0xabba7aaau, streamBuf.ptr()->data(), guestPtr(0x104226c0u),
                     0x3eu);
            callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
            ok = false;
        }
    }

    return ok;
}

u8* allocLifoBlockAlignedOut(u8* allocator, u8* inOutSize) {
    const u32 alignedSize = (readU32(inOutSize) + 15u) & 0xfffffff0u;
    writeU32(inOutSize, alignedSize);
    return allocLifoBlockImpl(allocator, alignedSize);
}

u32 advanceBatchCursorFiveModes(u8* unused0, u8* unused1, u8* src, u8* dst) {
    (void)unused0;
    (void)unused1;

    std::array<u8, 0x80> copyBuf{};
    std::memcpy(copyBuf.data(), src, copyBuf.size());
    std::memcpy(dst, copyBuf.data(), copyBuf.size());

    struct BatchFieldLayout {
        u32 stepOff;
        u32 ptrOff;
        u32 remOff;
        u32 stride;
    };
    static constexpr std::array<BatchFieldLayout, 5> kLayouts{{
        {0x34u, 0x38u, 0x3cu, 0x30u},
        {0x24u, 0x28u, 0x2cu, 0x20u},
        {0x28u, 0x2cu, 0x30u, 0x10u},
        {0x30u, 0x34u, 0x38u, 0x40u},
        {0x20u, 0x24u, 0x28u, 0x30u},
    }};

    const u8 mode = src[0];
    if (mode >= kLayouts.size()) {
        return 0u;
    }

    const BatchFieldLayout& layout = kLayouts[mode];
    const s32 step = readS32(src + layout.stepOff);
    const s32 rem = readS32(src + layout.remOff);
    if (step >= rem) {
        return 0u;
    }

    writeU32(dst + layout.remOff, static_cast<u32>(step));
    writeU32(src + layout.remOff, static_cast<u32>(rem - step));
    writeU32(src + layout.ptrOff,
             readU32(src + layout.ptrOff) + static_cast<u32>(step) * layout.stride);
    return 1u;
}

u8* flipTriangleEdge(u8* unused, u8* edgeRef) {
    (void)unused;

    u8* triA = readPtr(edgeRef + 0x00u);
    const s32 edgeIdxA = readS32(edgeRef + 0x04u);

    u8* triB = nullptr;
    u32 edgeIdxB = 0u;
    readPackedTriEdge(triA + edgeIdxA * 4 + 0x14u, &triB, &edgeIdxB);

    const s32 nextEdgeIdxA = (edgeIdxA == 2) ? 0 : (edgeIdxA + 1);
    u8* triNextA = nullptr;
    u32 edgeNextA = 0u;
    readPackedTriEdge(triA + nextEdgeIdxA * 4 + 0x14u, &triNextA, &edgeNextA);

    const s32 prevEdgeIdxA = (edgeIdxA == 0) ? 2 : (edgeIdxA - 1);
    u8* triPrevA = nullptr;
    u32 edgePrevA = 0u;
    readPackedTriEdge(triA + prevEdgeIdxA * 4 + 0x14u, &triPrevA, &edgePrevA);

    const u32 nextEdgeIdxB = (edgeIdxB == 2u) ? 0u : (edgeIdxB + 1u);
    u8* triNextB = nullptr;
    u32 edgeNextB = 0u;
    readPackedTriEdge(triB + nextEdgeIdxB * 4u + 0x14u, &triNextB, &edgeNextB);

    const u32 prevEdgeIdxB = (edgeIdxB == 0u) ? 2u : (edgeIdxB - 1u);
    u8* triPrevB = nullptr;
    u32 edgePrevB = 0u;
    readPackedTriEdge(triB + prevEdgeIdxB * 4u + 0x14u, &triPrevB, &edgePrevB);

    u8* vertA = readPtr(triA + edgeIdxA * 4 + 0x08u);
    u8* vertB = readPtr(triB + edgeIdxB * 4u + 0x08u);
    u8* vertOppA = readPtr(triA + prevEdgeIdxA * 4 + 0x08u);
    u8* vertOppB = readPtr(triB + prevEdgeIdxB * 4u + 0x08u);

    writeU32(vertA + 0x10u, readU32(vertA + 0x10u) - 1u);
    writeU32(vertB + 0x10u, readU32(vertB + 0x10u) - 1u);
    writeU32(vertOppA + 0x10u, readU32(vertOppA + 0x10u) + 1u);
    writeU32(vertOppB + 0x10u, readU32(vertOppB + 0x10u) + 1u);

    writePtr(triA + 0x08u, vertOppB);
    writePtr(triA + 0x0cu, vertOppA);
    writePtr(triA + 0x10u, vertA);

    writePtr(triB + 0x08u, vertOppA);
    writePtr(triB + 0x0cu, vertOppB);
    writePtr(triB + 0x10u, vertB);

    writePtr(triA + 0x14u, triB);
    writePtr(triB + 0x14u, triA);

    writePackedTriEdge(triA + 0x18u, triPrevA, edgePrevA);
    if (triPrevA != nullptr) {
        writePackedTriEdge(triPrevA + edgePrevA * 4u + 0x14u, triA, 1u);
    }

    writePackedTriEdge(triA + 0x1cu, triNextB, edgeNextB);
    if (triNextB != nullptr) {
        writePackedTriEdge(triNextB + edgeNextB * 4u + 0x14u, triA, 2u);
    }

    writePackedTriEdge(triB + 0x18u, triPrevB, edgePrevB);
    if (triPrevB != nullptr) {
        writePackedTriEdge(triPrevB + edgePrevB * 4u + 0x14u, triB, 1u);
    }

    writePackedTriEdge(triB + 0x1cu, triNextA, edgeNextA);
    if (triNextA != nullptr) {
        writePackedTriEdge(triNextA + edgeNextA * 4u + 0x14u, triB, 2u);
    }

    return triA;
}

u8* createElementAccessor(u8* container, s32 index) {
    u8* elemPtr = readPtr(container + 0x10u) + index * readS32(container + 0x18u);
    u8* owner = readPtr(container + 0x0cu);
    const u64 pair64 = callU64(0x03fa0e14u, readU32(container + 0x1cu), readU32(container + 0x24u),
                               readU32(owner + 0x0cu), readU32(owner + 0x08u), elemPtr);
    const u32 keyVal = static_cast<u32>(pair64 >> 32u);
    u8* memberPtr = guestPtr(static_cast<u32>(pair64));
    return resolveAndAllocMemberAccessor(owner, keyVal, memberPtr);
}

u32 queryMediaTrackInfo(u8* demuxer, u32 trackId, u8* outInfo) {
    u8* movieCtx = readPtr(readPtr(demuxer + 0x34u));
    u8* track = callPtr(0x03ca3050u, trackId, movieCtx);

    botw::GuestLocal<std::array<be<u32>, 5>> videoCodecs;
    (*videoCodecs)[0] = 0x6d703476u;
    (*videoCodecs)[1] = 0x73323633u;
    (*videoCodecs)[2] = 0x61766331u;
    (*videoCodecs)[3] = 0x6a706567u;
    (*videoCodecs)[4] = 0u;

    botw::GuestLocal<std::array<be<u32>, 4>> audioCodecs;
    (*audioCodecs)[0] = 0x6d703461u;
    (*audioCodecs)[1] = 0x73616d72u;
    (*audioCodecs)[2] = 0x756c6177u;
    (*audioCodecs)[3] = 0u;

    botw::GuestLocal<std::array<be<u32>, 2>> textCodecs;
    (*textCodecs)[0] = 0x74783367u;
    (*textCodecs)[1] = 0u;

    if (outInfo == nullptr) {
        return 0xff676984u;
    }
    if (track == nullptr) {
        return 0xff67698bu;
    }

    writeU32(outInfo + 0x0cu, 0u);
    writeU32(outInfo + 0x08u, 0u);
    writeU32(outInfo + 0x00u, readU32(track + 0x388u));
    writeU32(outInfo + 0x04u, readU32(track + 0x2e8u));

    const u32 handlerType = readU32(track + 0x33cu);
    if (handlerType == 0x76696465u) {
        callVoid(0x03c95cd8u, demuxer, 1u, track, videoCodecs.ptr()->data(), outInfo);
    } else if (handlerType == 0x736f756eu) {
        callVoid(0x03c95cd8u, demuxer, 2u, track, audioCodecs.ptr()->data(), outInfo);
    } else if (handlerType == 0x74657874u) {
        callVoid(0x03c95cd8u, demuxer, 3u, track, textCodecs.ptr()->data(), outInfo);
    } else {
        writeU32(outInfo + 0x14u, 0u);
        writeU32(outInfo + 0x10u, 4u);
    }
    writeU32(outInfo + 0x18u, 0u);

    if ((guestAddr(track) + 0x248u) != 0u) {
        writeU32(outInfo + 0x18u, (readU32(track + 0x280u) != 0u) ? 1u : 0u);
    }

    u32 hasExtra = 0u;
    if (readU32(movieCtx + 0x5cu) != 0u) {
        hasExtra = (callU32(0x03ca3188u, readU32(outInfo + 0x10u), movieCtx) != 0u) ? 1u : 0u;
    }
    writeU32(outInfo + 0x1cu, hasExtra);

    writeU32(outInfo + 0x20u, 0u);
    if ((guestAddr(track) + 0x128u) != 0u) {
        writeU32(outInfo + 0x20u, readU32(track + 0x17cu));
    }
    return 0u;
}

void initCollisionFilterObject(u8* filter) {
    if (filter == nullptr) {
        return;
    }

    (void)callU32(kTlsGetAddr, kHkTlsKeyAddr);

    writeU32(filter + 0x00u, 0x103fe8a4u);
    writeU32(filter + 0x0cu, 0x104022b0u);
    writeU32(filter + 0x10u, 0x104022d8u);
    writeU32(filter + 0x14u, 0x104022f0u);
    writeU32(filter + 0x00u, 0x10402238u);
    writeU32(filter + 0x08u, 0x10402298u);
    if ((guestAddr(filter) + 0x20u) == 0u) {
        callVoid(0x0308e578u, 4u);
    }

    writeU32(filter + 0x00u, 0x1040c0b4u);
    writeU32(filter + 0x0cu, 0x1040c12cu);
    writeU32(filter + 0x14u, 0x1040c16cu);
    writeU32(filter + 0x10u, 0x1040c154u);
    writeU32(filter + 0x08u, 0x1040c114u);

    if ((guestAddr(filter) + 0x30u) != 0u) {
        writeU32(filter + 0x34u, 0u);
        writeU32(filter + 0x38u, 0xffffffffu);
        writeU32(filter + 0x30u, 0u);
    }

    writeU32(filter + 0x00u, 0x1040b7d8u);
    writeU32(filter + 0x08u, 0x1040b858u);
    writeU32(filter + 0x10u, 0x1040b898u);
    writeU32(filter + 0x0cu, 0x1040b870u);
    writeU32(filter + 0x14u, 0x1040b8b0u);
    writeU32(filter + 0x40u, 0x1040b8c8u);
}

BOTW_EXPORT(0x041fe43c, &resolveAndDispatchReflectedCall);
BOTW_EXPORT(0x03c75074, &stepMediaDecoderState);
BOTW_EXPORT(0x042368d0, &validateSkeletonBlendCounts);
BOTW_EXPORT(0x03f8c24c, &allocLifoBlockAlignedOut);
BOTW_EXPORT(0x042f4fc0, &advanceBatchCursorFiveModes);
BOTW_EXPORT(0x03fdebd8, &flipTriangleEdge);
BOTW_EXPORT(0x041f8e7c, &createElementAccessor);
BOTW_EXPORT(0x03c95e64, &queryMediaTrackInfo);
BOTW_EXPORT(0x04310fdc, &initCollisionFilterObject);

} // namespace hk
