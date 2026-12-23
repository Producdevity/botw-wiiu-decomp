#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsSaveInitAddr = 0x04004c58u;
[[maybe_unused]] constexpr u32 kCafeOsFsAddClientAddr = 0x04004e78u;
[[maybe_unused]] constexpr u32 kCafeOsFsInitAddr = 0x04004ed0u;
[[maybe_unused]] constexpr u32 kCafeOsFsSetStateChangeNotificationAddr = 0x04004f20u;
[[maybe_unused]] constexpr u32 kCafeOsGetShutdownReasonAddr = 0x04005090u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU64(u8* p, u64 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u64>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) { writeU32(p, guestAddrOf(val)); }

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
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

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

struct [[maybe_unused]] GuestSafeStringBox {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
    botw::be<u32> extra;
};

template <size_t N> struct [[maybe_unused]] GuestBufferedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
    botw::be<u32> bufferSize;
    std::array<u8, N> buf;
};

template <size_t N>
[[maybe_unused]] inline void
initBufferedSafeString(botw::GuestLocal<GuestBufferedSafeString<N>>& str, u32 customVtable) {
#if BOTW_GUEST_LAYOUT
    str->cstr = botw::host_to_guest(str->buf.data());
#else
    str->cstr = 0u;
#endif
    str->vtable = kBufferedSafeStringVtblAddr;
    str->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, str.ptr());
    const u8 emptyCh = readGuestU8(0x10263a00u);
    writeU8(guestPtr(static_cast<u32>(str->cstr)), emptyCh);
    str->vtable = customVtable;
}

[[maybe_unused]] inline void assignGuestSafeString(u32 srcCstr) {
    botw::GuestLocal<GuestSafeStringBox> dst;
    botw::GuestLocal<GuestSafeString> src;
    dst->cstr = 0x10263a00u;
    dst->vtable = kSafeStringVtblAddr;
    dst->extra = 0u;
    src->cstr = srcCstr;
    src->vtable = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, dst.ptr(), src.ptr());
}

[[maybe_unused]] inline s32 ppcDivW(s32 a, s32 b) {
    if (b == 0) {
        return (a < 0) ? -1 : 0;
    }
    if (a == std::numeric_limits<s32>::min() && b == -1) {
        return -1;
    }
    return a / b;
}

[[maybe_unused]] inline s32 ppcRemW(s32 a, s32 b) {
    const s32 q = ppcDivW(a, b);
    return static_cast<s32>(static_cast<u32>(a) - static_cast<u32>(q) * static_cast<u32>(b));
}

[[maybe_unused]] inline u8* resolveLayoutSlotEntry(u8* mgr, u32 idx) {
    u8* entry = readPtr(mgr + 0x98u);
    if (idx < readU32(mgr + 0x94u)) {
        entry += idx * 0x34u;
    }
    return entry;
}

[[maybe_unused]] inline void applyShopLayoutStateImpl(u8* self, u32 slotOffset) {
    u8* mgrA = readPtr(self + 0x394u);
    writeU32(self + 0x83cu, readU32(self + 0x83cu) | 0x80u);
    callVoid(0x037114d0u, mgrA, 1u);
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgrA, 1u), self + 0x1440u, 3u, 1u);
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgrA, 1u), self + slotOffset, 0u, 1u);
    callVoid(0x03717e4cu, resolveLayoutSlotEntry(mgrA, 1u), 0u);

    u8* mgrB = readPtr(self + 0x394u);
    callVoid(0x037114d0u, mgrB, 2u);
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgrB, 2u), self + 0x1440u, 3u, 1u);
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgrB, 2u), self + 0x1448u, 0u, 1u);
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgrB, 2u), self + slotOffset, 3u, 1u);
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgrB, 2u), self + 0x1508u, 3u, 1u);
    callVoid(0x03717e4cu, resolveLayoutSlotEntry(mgrB, 2u), 0u);
}

[[maybe_unused]] inline void releaseSaveHeapHandle(u8* self, u32 handleOffset, u32 guardOffset,
                                                   u32 flagOffset) {
    if (readU8(self + flagOffset) != 0u) {
        u8* handle = readPtr(self + handleOffset);
        if (handle != nullptr) {
            writeU32(self + handleOffset, 0u);
            callVoid(0x0308e808u, self + guardOffset);
            writeS32(handle + 0x08u, readS32(handle + 0x08u) - 1);
        }
        writeU8(self + flagOffset, 0u);
    }
    u8* handle = readPtr(self + handleOffset);
    if (handle != nullptr) {
        writeU32(self + handleOffset, 0u);
        callVoid(0x0308e808u, self + guardOffset);
        writeS32(handle + 0x08u, readS32(handle + 0x08u) - 1);
    }
}

[[maybe_unused]] inline void bindSaveHeapHandle(u8* self, u8* targetHandle, u32 handleOffset,
                                                u32 guardOffset, u32 flagOffset) {
    writePtr(self + handleOffset, targetHandle);
    callVoid(0x0308e7e8u, targetHandle, self + guardOffset);
    writeS32(targetHandle + 0x08u, readS32(targetHandle + 0x08u) + 1);
    writeU8(self + flagOffset, 1u);
}

[[maybe_unused]] inline f32 clampDesaturatedChannel(f32 val, f32 minVal, f32 maxVal) {
    if (val < minVal) {
        return minVal;
    }
    if (val > maxVal) {
        return maxVal;
    }
    return val;
}

[[maybe_unused]] inline f32 desaturateChannel(f32 channel, f32 lum, f32 sat, f32 minVal,
                                              f32 maxVal) {
    const f32 diff = static_cast<f32>(static_cast<f64>(channel) - static_cast<f64>(lum));
    const f32 adjusted = static_cast<f32>(
        std::fma(static_cast<f64>(diff), static_cast<f64>(sat), static_cast<f64>(lum)));
    return clampDesaturatedChannel(adjusted, minVal, maxVal);
}

} // namespace

namespace uking::ui {

u32 getInventoryTabEntry_02ebee54(u8* self, s32 tab, s32 index) {
    if (tab == 0) {
        return callU32(0x02ebb4d8u, self, 0u, index);
    }
    if (tab == 1) {
        const s32 split = callS32(0x02e17774u, 0u);
        if (index < split) {
            return callU32(0x02ebb4d8u, self, 1u, index);
        }
        return callU32(0x02ebb4d8u, self, 2u, index - split);
    }
    if (tab == 2) {
        return callU32(0x02ebb4d8u, self, 3u, index);
    }
    if (tab == 3) {
        return callU32(0x02ebb4d8u, self, 4u, index);
    }
    if (tab == 4) {
        return callU32(0x02ebb4d8u, self, 7u, index);
    }
    if (tab == 5) {
        return callU32(0x02ebb4d8u, self, 8u, index);
    }
    if (tab == 6) {
        return callU32(0x02ebb4d8u, self, 9u, index);
    }
    return 0u;
}

u8* initUiControlBase_02c5d7dc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x58u, 0x101c7da8u);

    u8* blockA = (guestAddrOf(self) + 0x04u != 0u) ? (self + 0x04u) : callPtr(0x0308e578u, 0x48u);
    if (blockA != nullptr) {
        u8* blockB = blockA;
        if (blockB == nullptr) {
            blockB = callPtr(0x0308e578u, 0x18u);
        }
        if (blockB != nullptr) {
            u8* blockC = blockB;
            if (blockC == nullptr) {
                blockC = callPtr(0x0308e578u, 0x0cu);
            }
            if (blockC != nullptr) {
                writePtr(blockC + 0x04u, blockC);
                writeU32(blockC + 0x08u, 0u);
                writePtr(blockC + 0x00u, blockC);
            }
            writeU32(blockB + 0x10u, 0u);
            writeU32(blockB + 0x0cu, 0u);
            writeU32(blockB + 0x14u, 0u);
        }
        writeU32(blockA + 0x30u, 0u);
        writePtr(blockA + 0x0cu, blockA + 0x18u);
        writePtr(blockA + 0x18u, blockA + 0x30u);
        writeU32(blockA + 0x14u, 2u);
        writePtr(blockA + 0x10u, blockA + 0x18u);
    }

    writeU32(self + 0x4cu, 0x101c7c88u);
    callVoid(0x0420cbd8u, self + 0x50u, 2u, 4u, 0x02c5e328u);

    assignGuestSafeString(0x101c7d00u);
    assignGuestSafeString(0x101c7d0cu);
    assignGuestSafeString(0x101c7d20u);
    return self;
}

void applyShopLayoutStateA_02d4aa38(u8* self) { applyShopLayoutStateImpl(self, 0x14a4u); }

void applyShopLayoutStateB_02d4abbc(u8* self) { applyShopLayoutStateImpl(self, 0x1450u); }

void gridIndexToCoords_02e7c9c4(u8* self, u8* grid, s32 index, u8* outX, u8* outY) {
    const u32 major = readU32(self + 0x98u);
    const u32 minor = readU32(self + 0x9cu);
    const s32 cols = readS32(grid + 0x234u);
    const s32 rows = readS32(grid + 0x238u);

    if (major == 0u) {
        if (minor == 1u) {
            writeS32(outX, ppcRemW(index, cols));
            writeS32(outY, ppcDivW(index, cols));
        } else if (minor == 3u) {
            writeS32(outX, ppcDivW(index, rows));
            writeS32(outY, ppcRemW(index, rows));
        }
    } else if (major == 1u) {
        if (minor == 0u) {
            writeS32(outX, (cols - ppcRemW(index, cols)) - 1);
            writeS32(outY, ppcDivW(index, cols));
        } else if (minor == 3u) {
            writeS32(outX, (cols - 1) - ppcDivW(index, rows));
            writeS32(outY, ppcRemW(index, rows));
        }
    } else if (major < 3u) {
        if (minor == 1u) {
            writeS32(outX, ppcRemW(index, cols));
            writeS32(outY, (rows - 1) - ppcDivW(index, cols));
        } else if (minor == 2u) {
            writeS32(outX, ppcDivW(index, rows));
            writeS32(outY, (rows - ppcRemW(index, rows)) - 1);
        }
    } else if (major == 3u) {
        if (minor == 0u) {
            writeS32(outX, (cols - ppcRemW(index, cols)) - 1);
            writeS32(outY, (rows - 1) - ppcDivW(index, cols));
        } else if (minor == 2u) {
            writeS32(outX, (cols - 1) - ppcDivW(index, rows));
            writeS32(outY, (rows - ppcRemW(index, rows)) - 1);
        }
    }
}

void syncMoviePlayerState_02f56edc(u8* self) {
    const s32 active = callS32(0x02e88214u, readGuestPtr(0x10469878u));
    u8* const player = readPtr(self + 0x92b4u);
    if (active == 0) {
        if (player != nullptr && readU32(player + 0x0cu) == readU32(self + 0x92b8u) &&
            readU32(player + 0x0cu) == readU32(self + 0x92b8u)) {
            u8* const ctx = readPtr(player + 0x10u);
            callVoid(0x03b9f470u, ctx, guestPtr(0x1022e59cu), readU32(readPtr(player + 0x14u)));
            callVoid(0x03ba12a8u, ctx, readPtr(self + 0x92b4u), guestPtr(0x1022e59cu),
                     readU32(readPtr(readPtr(self + 0x92b4u) + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(self + 0x92b4u), 0xffffffffu);
        }
        return;
    }

    if (player == nullptr || readU32(player + 0x0cu) != readU32(self + 0x92b8u)) {
        u8* owner = readPtr(self + 0x8cu);
        if (owner != nullptr) {
            owner -= 4;
        }
        u8* const host = readPtr(owner + 0x08u);
        if (host == nullptr) {
            writeU32(self + 0x92b4u, 0u);
            writeU32(self + 0x92b8u, 0u);
            return;
        }
        const u64 pair = callU64(0x03b91130u, host, guestPtr(0x1022e978u));
        writeU64(self + 0x92b4u, pair);
    }
}

void updateAmiiboState_030030f0(u8* self) {
    const u32 reqState = readGuestU32(0x1054498cu);
    bool enabled = false;
    if (reqState == 1u) {
        writeU8(self + 0x1ba1u, 0u);
    } else if (reqState == 2u) {
        enabled = true;
        writeU8(self + 0x1ba1u, 1u);
    } else {
        enabled = (readU8(self + 0x1ba1u) != 0u);
    }

    if (!enabled) {
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10544e90u));
        return;
    }

    const u32 mode = readGuestU32(0x10544988u);
    const u32 defaultVal = readGuestU32(0x1024df08u);
    if (mode == 0u) {
        callVoid(0x03002f9cu, self, 1u, 1u);
    } else if (mode == 1u) {
        botw::GuestLocal<GuestSafeString> str;
        str->cstr = 0x1024df44u;
        str->vtable = kSafeStringVtblAddr;
        callVoid(0x030b0cb8u, self + 0x1c34u, str.ptr());
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10545190u));
    } else if (mode < 3u) {
        writeU32(self + 0x1c3cu, readGuestU32(0x1024df08u));
        writeU32(self + 0x1c40u, defaultVal);
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10544f50u));
    } else if (mode == 3u) {
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10544fb0u));
    } else {
        callVoid(0x03002f9cu, self, 1u, 1u);
    }
}

void bindPauseSystemHeap_02e3c99c(u8* self, s32 resetFlag) {
    u8* const mgr = readGuestPtr(0x1046d5b0u);
    if (mgr != nullptr) {
        releaseSaveHeapHandle(self, 0x1b54u, 0x1b48u, 0x1b70u);
        u8* const heapHandle = mgr + 0x754u;
        bindSaveHeapHandle(self, heapHandle, 0x1b54u, 0x1b48u, 0x1b70u);

        releaseSaveHeapHandle(self, 0x1b90u, 0x1b84u, 0x1bacu);
        bindSaveHeapHandle(self, heapHandle, 0x1b90u, 0x1b84u, 0x1bacu);

        callVoid(0x03202390u, mgr);
        writeU16(self + 0x1970u, static_cast<u16>(readU16(self + 0x1970u) & 0xfffeu));
    }
    if (resetFlag != 0) {
        callVoid(0x02e3c940u, self);
    }
}

u8* initSaveSystemClient_03098928(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1828u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* const listNode =
        (guestAddrOf(self) + 0x10u != 0u) ? (self + 0x10u) : callPtr(0x0308e578u, 0x0cu);
    if (listNode != nullptr) {
        u8* node = listNode;
        if (node == nullptr) {
            node = callPtr(0x0308e578u, 0x0cu);
        }
        if (node != nullptr) {
            writePtr(node + 0x04u, node);
            writeU32(node + 0x08u, 0u);
            writePtr(node + 0x00u, node);
        }
    }

    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x1cu, 0u);

    u8* const mgr = readGuestPtr(0x1046c8b0u);
    if (mgr != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, mgr, self);
        callVoid(kCafeOsFsInitAddr);
        callVoid(kCafeOsFsAddClientAddr, self + 0x24u, 0u);

        botw::GuestLocal<std::array<u8, 0x0cu>> notifyStorage;
        u8* const notifyBuf = notifyStorage.ptr()->data();
        writeU32(notifyBuf + 0x00u, 0x03098780u);
        writeU32(notifyBuf + 0x04u, 0u);
        writeU32(notifyBuf + 0x08u, 0u);
        callVoid(kCafeOsFsSetStateChangeNotificationAddr, self + 0x24u, notifyBuf);
        callVoid(kCafeOsSaveInitAddr);

        writeU8(self + 0x17a4u, 0u);
        writeU8(self + 0x1724u, 0u);
        writeU32(self + 0x1824u, 0u);

        u8* const mem = callPtr(0x0308e5a0u, 0x58u, heap, 4u);
        u8* const sub = (mem != nullptr) ? callPtr(0x03099524u, mem, heap) : nullptr;
        writePtr(self + 0x20u, sub);
        callVoid(0x03098784u, self, sub, guestPtr(0x10549fecu));
        writeU32(self + 0x1cu, readU32(self + 0x20u));
    }
    return self;
}

void destroySaveSlot_030bbd6c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x1027ac94u);
    writeU32(self + 0x18u, 0x1027abb4u);

    u8* const mgr = readGuestPtr(0x1046c920u);
    if (mgr != nullptr) {
        if (readPtr(mgr + 0x5cu) != self) {
            u8* const lock = mgr + 0x20u;
            callVoid(0x030bb668u, lock);
            if (readS32(self + 0x6cu) != 0) {
                writeU32(self + 0x6cu, 0u);
                callVoid(0x0308e808u, self + 0x60u);
                writeS32(mgr + 0x1cu, readS32(mgr + 0x1cu) - 1);
            }
            callVoid(0x030bb69cu, lock);

            const s32 kind = readS32(self + 0x84u);
            if (kind == 1) {
                callVoid(0x030bcad8u, self, 0u);
            } else if (kind == 2 || kind == 3) {
                callVoid(0x030bbd1cu, self);
            }
            callVoid(0x0308e6d0u, readPtr(self + 0x8cu));
            callVoid(0x0308e6d4u, readPtr(self + 0x90u));
        }
        callVoid(0x030deb88u, self + 0x1cu);
    }
    callVoid(0x030debc8u, self + 0x1cu, 2u);
    callVoid(0x030a5ab4u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void gridCoordsToIndex_02e7c118(u8* self, u8* grid, s32 x, s32 y, u8* outIndex) {
    const u32 major = readU32(self + 0x98u);
    const u32 minor = readU32(self + 0x9cu);
    const s32 cols = readS32(grid + 0x234u);
    const s32 rows = readS32(grid + 0x238u);

    if (major == 0u) {
        if (minor == 1u) {
            writeS32(outIndex, y * cols + x);
        } else if (minor == 3u) {
            writeS32(outIndex, x * rows + y);
        }
    } else if (major == 1u) {
        if (minor == 0u) {
            writeS32(outIndex, y * cols + (cols - x) - 1);
        } else if (minor == 3u) {
            writeS32(outIndex, ((cols - x) - 1) * rows + y);
        }
    } else if (major < 3u) {
        if (minor == 1u) {
            writeS32(outIndex, ((rows - y) - 1) * cols + x);
        } else if (minor == 2u) {
            writeS32(outIndex, x * rows + (rows - y) - 1);
        }
    } else if (major == 3u) {
        if (minor == 0u) {
            writeS32(outIndex, ((rows - y) - 1) * cols + (cols - x) - 1);
        } else if (minor == 2u) {
            writeS32(outIndex, ((cols - x) - 1) * rows + (rows - y) - 1);
        }
    }
}

void queryInventoryCounts_02fe2744(u8* self, u8* outWeapons, u8* outBows, u8* outShields) {
    botw::GuestLocal<botw::be<s32>> weaponCount;
    botw::GuestLocal<botw::be<s32>> bowCount;
    botw::GuestLocal<botw::be<s32>> shieldCount;
    botw::GuestLocal<botw::be<u32>> flags;
    *weaponCount = 0;
    *bowCount = 0;
    *shieldCount = 0;
    callVoid(0x02fe258cu, guestPtr(0x10549fecu), weaponCount.ptr(), bowCount.ptr(),
             shieldCount.ptr());

    *flags = 0u;
    callVoid(0x030867fcu, flags.ptr(), guestPtr(0x10549fecu));

    const u32 flagBits = static_cast<u32>(*flags);
    s32 w = static_cast<s32>(*weaponCount);
    const s32 b = static_cast<s32>(*bowCount);
    s32 s = static_cast<s32>(*shieldCount);

    if (((flagBits >> 2u) & 1u) != 0u && w < 1) {
        w = 1;
    }
    if (s > 0 && ((flagBits >> 4u) & 1u) == 0u) {
        const s32 maxShields = callS32(0x03087614u, 0x10u);
        if (maxShields < s) {
            s = maxShields;
        }
    }

    const s32 bonusType = readS32(self + 0x1d48u);
    const s32 bonusVal = readS32(self + 0x1d4cu);
    s32 outW = w;
    s32 outB = b;
    s32 outS = s;
    if (bonusType == 0) {
        outW += bonusVal;
    } else if (bonusType == 1) {
        outB += bonusVal;
    } else if (bonusType == 3) {
        outS += bonusVal;
    }
    writeS32(outWeapons, outW);
    writeS32(outBows, outB);
    writeS32(outShields, outS);
}

u32 canOpenUiScreen_02e34e28(u8* self, u8* screenIdPtr, u32 mode) {
    const s32 screenId = readS32(screenIdPtr);
    if (callS32(kCafeOsGetShutdownReasonAddr) == 0) {
        if (readU8(self + 0x1bu) != 0u || (screenId != 6 && callS32(0x02c34550u) != 0) ||
            (mode != 0u && callS32(0x02e34de0u) == 0)) {
            return 0u;
        }
    }
    if (screenId == 7) {
        botw::GuestLocal<botw::be<u32>> argA;
        botw::GuestLocal<botw::be<u32>> argB;
        *argA = 2u;
        *argB = 2u;
        callVoid(0x02de355cu, readGuestPtr(0x104640d8u), argA.ptr(), (mode ^ 1u) & 0xffu,
                 argB.ptr());
    }
    botw::GuestLocal<botw::be<s32>> localScreenId;
    *localScreenId = screenId;
    return callU32(0x02e34d34u, guestPtr(0x105296b4u), localScreenId.ptr(), mode);
}

u32 hasCategoryEquipped_02ea95a8(u8* self, s32 category) {
    if (category == 0) {
        return callU32(0x02ea3f34u, self, 0u);
    }
    if (category == 1) {
        if (callS32(0x02ea3f34u, self, 1u) != 0) {
            return 1u;
        }
        return (callS32(0x02ea3f34u, self, 2u) != 0) ? 1u : 0u;
    }
    if (category == 2) {
        if (callS32(0x02ea3f34u, self, 2u) != 0) {
            return 1u;
        }
        if (callS32(0x02ea3f34u, self, 3u) != 0) {
            return 1u;
        }
        return (callS32(0x02ea3f34u, self, 4u) != 0) ? 1u : 0u;
    }
    return 0u;
}

void updateMapMarkerFocus_02efd3f4(u8* self) {
    u8* const overlay = readGuestPtr(0x1047b420u);
    if ((overlay == nullptr || readU8(overlay + 0x10u) == 0u ||
         callS32(0x02e90d74u, readGuestPtr(0x104698f8u)) == 0) &&
        readU8(self + 0x85eeu) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> posStorage;
        u8* const posBuf = posStorage.ptr()->data();
        const u32 defaultCoord = readGuestU32(0x10221664u);
        writeU32(posBuf + 0x00u, defaultCoord);
        writeU32(posBuf + 0x04u, defaultCoord);
        writeU32(posBuf + 0x08u, defaultCoord);

        const u32 mapMode = readU32(readGuestPtr(0x1046bdd8u) + 0x40818u);
        if (mapMode == 5u || mapMode == 6u) {
            callVoid(0x02ea48f4u, readGuestPtr(0x104698f8u), posBuf);
        } else if (mapMode == 7u || mapMode < 5u) {
            u8* const marker = callPtr(0x02e99c24u, readU32(self + 0x478u));
            writeU32(posBuf + 0x00u, readU32(marker + 0x00u));
            writeU32(posBuf + 0x04u, readU32(marker + 0x04u));
            writeU32(posBuf + 0x08u, readU32(marker + 0x08u));
        }
        callVoid(0x02efd368u, readGuestF32(0x1052de94u), readGuestF32(0x1052de98u), self, posBuf);
    }
}

void toggleProHudMode_02fa08ec(u8* self) {
    if (readS32(self + 0x1c24u) == 3) {
        u8* const uiMgr = readGuestPtr(0x1046ce34u);
        const bool wasPro = (uiMgr != nullptr) && ((readU32(uiMgr + 0x18u) & 1u) != 0u);

        u8* const pauseMgr = readGuestPtr(0x1046fefcu);
        if (pauseMgr != nullptr && callPtr(0x034de244u, pauseMgr) != nullptr) {
            u8* const target = callPtr(0x034de244u, pauseMgr);
            writeU32(target + 0x0cu, 0u);
            writeU32(target + 0x10u, 0u);
        }

        u8* const uiMgrAfter = readGuestPtr(0x1046ce34u);
        if (uiMgrAfter != nullptr) {
            const u32 curFlags = readU32(uiMgrAfter + 0x18u);
            writeU32(uiMgrAfter + 0x18u, wasPro ? (curFlags & ~1u) : (curFlags | 1u));
        }

        u8* const uiMgrNotify = readGuestPtr(0x1046ce34u);
        if (uiMgrNotify != nullptr) {
            callVoid(0x03169be0u, uiMgrNotify);
        }

        callVoid(0x02e3fa0cu, readGuestPtr(0x10467c80u));
        callVoid(0x03616fbcu, 1u);
    }
    callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x105413f8u));
}

s32 comparePorchItems_02ec08d0(u8* itemA, u8* itemB, u32 sortMode) {
    const s32 catA = readS32(itemA + 0x0cu);
    const s32 catB = readS32(itemB + 0x0cu);
    if (catA < catB) {
        return -1;
    }
    if (catA > catB) {
        return 1;
    }

    const s32 subA = callS32(0x02ec0844u, itemA, sortMode);
    const s32 subB = callS32(0x02ec0844u, itemB, sortMode);
    if (subB < subA) {
        return -1;
    }
    if (subB > subA) {
        return 1;
    }

    const s32 prioA =
        callS32(0x02eb7e24u, (readS32(itemA + 0x08u) < 4) ? readU32(itemA + 0x6cu) : 0u);
    const s32 prioB =
        callS32(0x02eb7e24u, (readS32(itemB + 0x08u) < 4) ? readU32(itemB + 0x6cu) : 0u);
    if (prioA > prioB) {
        return 1;
    }
    if (prioA < prioB) {
        return -1;
    }
    return callS32(0x02ec08acu, itemA, itemB);
}

u8* getEffectiveSaveHandle_030a88f4(u8* self) {
    u8* parent = readPtr(self + 0x24u);
    if (parent == nullptr) {
        return readPtr(self + 0x20u);
    }

    u8* selfLock = nullptr;
    if ((readU16(self + 0x90u) & 1u) != 0u) {
        selfLock = self + 0x54u;
        callVoid(0x030bb668u, selfLock);
        parent = readPtr(self + 0x24u);
    }
    if ((readU16(parent + 0x90u) & 1u) != 0u) {
        callVoid(0x030bb668u, parent + 0x54u);
    }

    u8* result = nullptr;
    if (readS32(self + 0x50u) == 1) {
        if (readU32(self + 0x98u) == callU32(0x030a84e8u, self)) {
            result = callPtr(0x030a87bcu, self);
        } else {
            result = readPtr(self + 0x20u);
        }
    } else {
        if (readU32(self + 0x94u) == callU32(0x030a84d0u, self)) {
            result = callPtr(0x030a8854u, self);
        } else {
            result = readPtr(self + 0x20u);
        }
    }

    if ((readU16(parent + 0x90u) & 1u) != 0u) {
        callVoid(0x030bb69cu, parent + 0x54u);
    }
    if (selfLock != nullptr) {
        callVoid(0x030bb69cu, selfLock);
    }
    return result;
}

u8* initMiniGameTimer_02f350ac(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 400u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1022a4d0u);
    u8* blockA = (guestAddrOf(self) + 0x04u != 0u) ? (self + 0x04u) : callPtr(0x0308e578u, 0x24u);
    if (blockA != nullptr) {
        u8* blockB = blockA;
        if (blockB == nullptr) {
            blockB = callPtr(0x0308e578u, 0x14u);
        }
        if (blockB != nullptr) {
            u8* blockC = blockB;
            if (blockC == nullptr) {
                blockC = callPtr(0x0308e578u, 0x0cu);
            }
            if (blockC != nullptr) {
                writeU32(blockC + 0x04u, 0u);
                writeU32(blockC + 0x00u, 0u);
                writeU32(blockC + 0x08u, 0u);
            }
            writeU32(blockB + 0x10u, 0u);
            writeU32(blockB + 0x0cu, 0u);
        }
        writeU32(blockA + 0x18u, 0u);
        writePtr(blockA + 0x10u, blockA + 0x14u);
        writePtr(blockA + 0x0cu, blockA + 0x14u);
        writePtr(blockA + 0x14u, blockA + 0x18u);
        callVoid(0x0308ea24u, blockA, 2u, blockA + 0x1cu);
    }

    writeU32(self + 0x28u, 0x0du);
    callVoid(0x02f34eccu, self + 0x2cu);
    callVoid(0x02f34eccu, self + 0xdcu);
    writeU32(self + 0x18cu, 0u);
    return self;
}

u8* initUiScreenState_02de5d80(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x29cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02e38674u, self);
    writeU32(self + 0x248u, 0x101ee728u);

    u8* blockA = (guestAddrOf(self) + 0x24cu != 0u) ? (self + 0x24cu) : callPtr(0x0308e578u, 0x30u);
    if (blockA != nullptr) {
        u8* blockB = blockA;
        if (blockB == nullptr) {
            blockB = callPtr(0x0308e578u, 0x2cu);
        }
        if (blockB != nullptr) {
            writeU32(blockB + 0x00u, 0u);
            writeU32(blockB + 0x28u, 0x101ee6b8u);
            writeU32(blockB + 0x04u, 0u);
            callVoid(0x04211384u, blockB + 0x08u, 0x20u);
        }
        writeU32(blockA + 0x2cu, 0u);
        writeU32(blockA + 0x28u, 0x101ee6c8u);
    }

    writeU32(self + 0x280u, 0u);
    writeU32(self + 0x284u, 0u);
    writeU32(self + 0x27cu, 0u);
    if (guestAddrOf(self) + 0x288u == 0u) {
        callPtr(0x0308e578u, 8u);
    }
    if (guestAddrOf(self) + 0x290u == 0u) {
        callPtr(0x0308e578u, 8u);
    }
    writeU8(self + 0x299u, 0u);
    writeU8(self + 0x298u, 0u);
    return self;
}

u8* initSaveWorkSlot_0306c4e8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU8(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU8(self + 0x11u, 0u);

    u8* const nodeA =
        (guestAddrOf(self) + 0x18u != 0u) ? (self + 0x18u) : callPtr(0x0308e578u, 0x10u);
    if (nodeA != nullptr) {
        u8* const nodeB = (nodeA != nullptr) ? nodeA : callPtr(0x0308e578u, 0x10u);
        if (nodeB != nullptr) {
            writePtr(nodeB + 0x04u, self);
            writeU32(nodeB + 0x00u, 0x1025c5acu);
            writeU32(nodeB + 0x08u, 0x0000ffffu);
            writeU32(nodeB + 0x0cu, 0x0306c61cu);
        }
        writeU32(nodeA + 0x00u, 0x1025c5c4u);
    }

    u8* const tail =
        (guestAddrOf(self) + 0x28u != 0u) ? (self + 0x28u) : callPtr(0x0308e578u, 0x04u);
    if (tail != nullptr) {
        writeU32(tail, 0u);
    }
    return self;
}

BOTW_EXPORT(0x02ebee54, &uking::ui::getInventoryTabEntry_02ebee54);
BOTW_EXPORT(0x02c5d7dc, &uking::ui::initUiControlBase_02c5d7dc);
BOTW_EXPORT(0x02d4aa38, &uking::ui::applyShopLayoutStateA_02d4aa38);
BOTW_EXPORT(0x02d4abbc, &uking::ui::applyShopLayoutStateB_02d4abbc);
BOTW_EXPORT(0x02e7c9c4, &uking::ui::gridIndexToCoords_02e7c9c4);
BOTW_EXPORT(0x02f56edc, &uking::ui::syncMoviePlayerState_02f56edc);
BOTW_EXPORT(0x030030f0, &uking::ui::updateAmiiboState_030030f0);
BOTW_EXPORT(0x02e3c99c, &uking::ui::bindPauseSystemHeap_02e3c99c);
BOTW_EXPORT(0x03098928, &uking::ui::initSaveSystemClient_03098928);
BOTW_EXPORT(0x030bbd6c, &uking::ui::destroySaveSlot_030bbd6c);
BOTW_EXPORT(0x02e7c118, &uking::ui::gridCoordsToIndex_02e7c118);
BOTW_EXPORT(0x02fe2744, &uking::ui::queryInventoryCounts_02fe2744);
BOTW_EXPORT(0x02e34e28, &uking::ui::canOpenUiScreen_02e34e28);
BOTW_EXPORT(0x02ea95a8, &uking::ui::hasCategoryEquipped_02ea95a8);
BOTW_EXPORT(0x02efd3f4, &uking::ui::updateMapMarkerFocus_02efd3f4);
BOTW_EXPORT(0x02fa08ec, &uking::ui::toggleProHudMode_02fa08ec);
BOTW_EXPORT(0x02ec08d0, &uking::ui::comparePorchItems_02ec08d0);
BOTW_EXPORT(0x030a88f4, &uking::ui::getEffectiveSaveHandle_030a88f4);
BOTW_EXPORT(0x02f350ac, &uking::ui::initMiniGameTimer_02f350ac);
BOTW_EXPORT(0x02de5d80, &uking::ui::initUiScreenState_02de5d80);
BOTW_EXPORT(0x0306c4e8, &uking::ui::initSaveWorkSlot_0306c4e8);

} // namespace uking::ui
