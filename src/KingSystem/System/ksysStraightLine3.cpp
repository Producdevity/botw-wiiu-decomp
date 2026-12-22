#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = *botw::guest_to_host<be<u32>>(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

} // namespace

namespace ksys {

void formatMapGridCoord037c6998(u8* outSafeString, const u8* posPtr) {
    u8* mgr = readGuestPtr(readGuestU32(0x1046cab0u) + 8u);
    const u32 mgrVtbl = readU32(mgr);
    const u32 mode = callU32(readGuestU32(mgrVtbl + 0x0cu), mgr);

    s32 gridX = 5;
    s32 gridZ = 4;
    if (mode == 0u) {
        const s32 posX = static_cast<s32>(readF32(posPtr));
        const s32 posZ = static_cast<s32>(readF32(posPtr + 8u));
        gridX = (posX + 5000) / 1000;
        gridZ = (posZ + 4000) / 1000;
    }

    botw::GuestLocal<std::array<u8, 44>> prefixStr{};
    initFixedSafeString(prefixStr->data(), 0x20u, 0x1031be54u);

    botw::GuestLocal<std::array<u8, 76>> coordStr{};
    initFixedSafeString(coordStr->data(), 0x40u, 0x1031bd0cu);

    callVoid(readGuestU32(readU32(mgr) + 0x14u), mgr, prefixStr.ptr());
    if (callU32(readGuestU32(readU32(mgr) + 0x24u), mgr, coordStr.ptr(), gridX, gridZ) != 0u) {
        callVoid(readGuestU32(readU32(prefixStr->data() + 4u) + 0x1cu), prefixStr.ptr());
        u8* prefixCstr = readPtr(prefixStr->data());
        callVoid(readGuestU32(readU32(coordStr->data() + 4u) + 0x1cu), coordStr.ptr());
        u8* coordCstr = readPtr(coordStr->data());
        callVoid(0x030b0e10u, outSafeString, guestPtr(0x1031c0c4u), prefixCstr, coordCstr);
    }
}

void registerShaderParamSlots036b5b8c(u8* owner, u8* paramA, u8* paramB) {
    for (u32 slotIdx = 0xeu; slotIdx <= 0x17u; ++slotIdx) {
        u8* mgr = readGuestPtr(readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu);
        const u32 slotVtbl = readU32(mgr + 0x19c0u);
        const u32 slotVal = callU32(readGuestU32(slotVtbl + 0x1cu), mgr + 0x19bcu, slotIdx);
        callVoid(0x03999c0cu, owner + 0x1134u, paramB, slotVal, paramA);
    }
}

void resetAndLoadArchive037ec7dc(u8* owner) {
    callVoid(0x037ec580u, owner);
    for (const u32 slot : {5u, 4u, 3u}) {
        callVoid(0x03627c5cu, readPtr(readPtr(owner + 0xe4u) + 300u), slot);
    }

    if (callU32(0x037d8324u, readPtr(owner + 0x104u)) == 0u) {
        callVoid(0x037fbff0u);
        return;
    }

    writeU32(owner + 700u, 0xffffffffu);
    writeU32(owner + 0x2c0u, 0u);

    for (const u32 slot : {0u, 1u, 2u, 3u, 6u}) {
        callVoid(0x03628170u, readPtr(readPtr(owner + 0xecu) + 300u), slot);
    }
    for (const u32 slot : {0u, 1u, 2u, 3u, 6u}) {
        callVoid(0x03627ddcu, readPtr(readPtr(owner + 0xecu) + 300u), slot);
    }

    const u32 archiveParam = callU32(0x037ec7b0u, owner);
    callVoid(0x037ec680u, owner, archiveParam);

    botw::GuestLocal<std::array<u8, 0xc0>> loadArg{};
    writeU32(loadArg->data() + 0x1cu, 0x10263a00u);
    writeU32(loadArg->data() + 0x20u, 0x10263910u);
    writeU32(loadArg->data() + 0x24u, 0x1031f7ccu);
    initFixedSafeString(loadArg->data() + 0x34u, 0x80u, 0x1031f704u);

    botw::GuestLocal<std::array<u8, 80>> queryBuf{};
    callVoid(0x037e5bfcu, queryBuf.ptr());

    (*loadArg)[0x02] = 7u;
    writeU32(loadArg->data() + 0x04u, readU32(owner + 0xe8u));
    writeU32(loadArg->data() + 0x0cu, toGuestAddr(owner + 0x24cu));
    (*loadArg)[0x01] = 0u;
    (*loadArg)[0x00] = 1u;
    writeU32(loadArg->data() + 0x10u, 0u);

    botw::GuestLocal<GuestSafeString> pathStr;
    pathStr->cstr = 0x1031fbd4u;
    pathStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, loadArg->data() + 0x1cu, pathStr.ptr());

    callVoid(0x037d8690u, readPtr(owner + 0x104u), loadArg.ptr());
    callVoid(0x037e5be8u, queryBuf.ptr(), 0u);
}

u32 initOverlayArenaWork034ed6d4(u8* owner, const u8* callbackPtr, u8* heap) {
    callVoid(0x04004da0u, 1u, 0x034ecce8u, owner, 0u);
    callVoid(0x04004da0u, 0u, 0x034ecd0cu, owner, 0u);
    writeU32(owner + 0x54u, readU32(callbackPtr));

    u8* threadMem = callPtr(0x0308e5a0u, 0x130u, heap, 4u);
    u8* threadObj = nullptr;
    if (threadMem != nullptr) {
        botw::GuestLocal<GuestSafeString> threadName;
        threadName->cstr = 0x102cf964u;
        threadName->vtbl = 0x10263910u;
        const u32 priority = callU32(0x030bcb98u, 0x11u);
        threadObj = callPtr(0x037d6ef4u, threadMem, threadName.ptr(), heap, priority, 0u,
                            0x7fffffffu, 0xa000u, 0x20u);
    }
    writePtr(owner + 0x60u, threadObj);

    botw::GuestLocal<std::array<u8, 16>> threadArg{};
    writeU16(threadArg->data() + 0x00u, 1u);
    writeU32(threadArg->data() + 0x04u, 0u);
    writePtr(threadArg->data() + 0x08u, heap);
    writeU32(threadArg->data() + 0x0cu, 0u);
    callVoid(0x037d70b8u, threadObj, threadArg.ptr());

    botw::GuestLocal<std::array<u8, 8>> msgBuf{};
    writeU32(msgBuf->data() + 0x00u, 1u);
    writeU32(msgBuf->data() + 0x04u, 0u);
    callVoid(0x030bc058u, readPtr(owner + 0x60u), msgBuf.ptr());

    u8* curThread = readPtr(owner + 0x60u);
    callVoid(readGuestU32(readU32(curThread + 0x0cu) + 0x34u), curThread);

    writeU16(owner + 0x70u, 0u);
    writePtr(owner + 0x6cu, owner);
    writeU16(owner + 0x72u, 0xffffu);
    writeU32(owner + 0x74u, 0x034ee8dcu);

    u8* subMem = callPtr(0x0308e5a0u, 0x74u, heap, 4u);
    u8* subObj = (subMem != nullptr) ? callPtr(0x037d7f88u, subMem, heap) : nullptr;
    writePtr(owner + 100u, subObj);

    botw::GuestLocal<std::array<u8, 8>> tempObj{};
    callVoid(0x037d7f24u, tempObj.ptr());
    callVoid(0x037d82c8u, readPtr(owner + 100u), tempObj.ptr());
    callVoid(0x037d7f6cu, tempObj.ptr(), 2u);

    botw::GuestLocal<std::array<u8, 8>> linkArg{};
    writePtr(linkArg->data() + 0x00u, owner + 0x58u);
    writeU32(linkArg->data() + 0x04u, readU32(owner + 0x54u));
    callVoid(0x038e8718u, owner + 0x78u, linkArg.ptr());

    u8* heapParent = callPtr(0x030a6124u, 4u);
    botw::GuestLocal<GuestSafeString> heapName;
    heapName->cstr = 0x102cf950u;
    heapName->vtbl = 0x10263910u;
    u8* expHeap = callPtr(0x030a5fa0u, heapParent + 0x1d80u, heapName.ptr(), heap, 4u, 1u, 1u);
    writePtr(owner + 0x30u, expHeap);

    callVoid(0x034ed5e4u, owner, readGuestU32(0x10549798u));
    callVoid(0x037fbff0u);
    callVoid(0x038e9e94u, owner + 0x58u);
    callVoid(0x037fbff0u);

    u8* callbackObj = readPtr(owner + 0x54u);
    if (callbackObj != nullptr) {
        callVoid(0x037fbff0u);
        callVoid(readGuestU32(readU32(callbackObj) + 0x14u), callbackObj);
        callVoid(0x037fbff0u);
    }
    return 1u;
}

BOTW_EXPORT(0x037c6998, &formatMapGridCoord037c6998);
BOTW_EXPORT(0x036b5b8c, &registerShaderParamSlots036b5b8c);
BOTW_EXPORT(0x037ec7dc, &resetAndLoadArchive037ec7dc);
BOTW_EXPORT(0x034ed6d4, &initOverlayArenaWork034ed6d4);

} // namespace ksys
