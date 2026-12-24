#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kCafeOsBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
#else
    (void)ptr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *ptr = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, guestAddrOf(val)); }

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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline void copySafeStringBody(u8* dstPtr, s32 dstCap, u8* srcSafeStr,
                                                u8* srcPtr) {
    vcallAt<void>(srcSafeStr, 0x04u, 0x1cu);
    const u8 nul = readGuestU8(kNullCharAddr);
    const u8* scan = readPtr(srcSafeStr + 0x00u);
    s32 len = 0;
    if (readU8(scan) != nul) {
        do {
            ++len;
            ++scan;
            if (0x80000 < len) {
                len = 0;
                break;
            }
        } while (readU8(scan) != nul);
    }
    if (dstCap <= len) {
        len = dstCap - 1;
    }
    callVoid(kCafeOsBlockMoveAddr, dstPtr, srcPtr, static_cast<u32>(len), 0u);
    writeU8(dstPtr + len, nul);
}

[[maybe_unused]] inline void copyBufferedSafeString(u8* dstSafeStr, u8* srcSafeStr) {
    u8* const dstPtr = readPtr(dstSafeStr + 0x00u);
    vcallAt<void>(srcSafeStr, 0x04u, 0x1cu);
    u8* const srcPtr = readPtr(srcSafeStr + 0x00u);
    if (dstPtr != srcPtr) {
        copySafeStringBody(dstPtr, readS32(dstSafeStr + 0x08u), srcSafeStr, srcPtr);
    }
}

[[maybe_unused]] inline void initBufferedSafeString(u8* buf, u32 cap, u32 finalVtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(buf + 0x08u, cap);
    callVoid(0x030b0fbcu, buf);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(buf + 0x04u, finalVtblAddr);
}

[[maybe_unused]] inline u8* resolveActorLinkHandle(u8* outHandle, const u8* link3Words,
                                                   u32 rttiStrAddr, u8** outLock) {
    writeU8(outHandle + 0x00u, 0u);
    writeU32(outHandle + 0x04u, 0u);
    writeU8(outHandle + 0x08u, 0u);
    *outLock = nullptr;

    if (readS32(link3Words + 0x04u) == -1) {
        return callPtr(0x031f9dc0u, outHandle, nullptr);
    }

    *outLock = callPtr(0x0378d87cu, readU32(link3Words + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readU32(link3Words + 0x00u), readU32(link3Words + 0x04u),
                        readU8(link3Words + 0x08u));
    u8* res = nullptr;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiStrAddr);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        res = callPtr(0x031f9dc0u, outHandle, actor);
    }
    return res;
}

[[maybe_unused]] inline void copyMat34Words(u8* dst, const u8* src) {
    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(dst + i * 4u, readU32(src + i * 4u));
    }
}

[[maybe_unused]] inline void initUiScreenRttiRoot() {
    if (readGuestU32(0x104866e8u) == 0u) {
        writeGuestU32(0x104866e8u, 1u);
        if (readGuestU32(0x104866d8u) == 0u) {
            writeGuestU32(0x104866d8u, 1u);
            if (readGuestU32(0x104866c0u) == 0u) {
                writeGuestU32(0x104866c0u, 1u);
                writeGuestU32(0x10491724u, 0u);
            }
            writeGuestU32(0x1049171cu, 0x10491720u);
            writeGuestU32(0x10491720u, 0x10491724u);
        } else {
            writeGuestU32(0x1049171cu, 0x10491720u);
        }
    }
}

[[maybe_unused]] inline bool derivesFromRtti(u8* rtti, u32 targetRttiAddr) {
    u8* const target = guestPtr(targetRttiAddr);
    while (rtti != nullptr) {
        if (rtti == target) {
            return true;
        }
        rtti = readPtr(rtti + 0x00u);
    }
    return false;
}

} // namespace

namespace uking::ui {

void initUiStaticStringsAndTable_02f1e944() {
    writeGuestU32(0x1052f220u, 0u);
    writeGuestU32(0x1052f264u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f270u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f268u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f23cu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f25cu, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f258u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f250u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f298u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f24cu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f254u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f260u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f228u, readGuestU32(0x1022619cu));
    writeGuestU32(0x1052f234u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f26cu, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f238u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2a4u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2a8u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f240u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f244u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2acu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2b0u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f248u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f224u, readGuestU32(0x10226198u));
    writeGuestU32(0x1052f280u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f290u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f28cu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f288u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f294u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f29cu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f22cu, 0x008004efu);
    writeGuestU32(0x1052f274u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2b4u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f284u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f27cu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f278u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2a0u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2b8u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2bcu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2c0u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2c4u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2c8u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2ccu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2d0u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f300u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f334u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f344u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f328u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2e0u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2dcu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2d8u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2d4u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f338u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f33cu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f314u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f324u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f32cu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f318u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f31cu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f320u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f340u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f354u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2f8u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f348u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f358u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2f0u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f2e4u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f34cu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2e8u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f310u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f304u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f35cu, readGuestU32(0x10226154u));
    writeGuestU8(0x1052f230u, 0u);
    writeGuestU32(0x1052f2f4u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f308u, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f2ecu, readGuestU32(0x10226158u));
    writeGuestU32(0x1052f218u, 2u);
    writeGuestU32(0x1052f21cu, 0x1052f47cu);
    writeGuestU32(0x1052f360u, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f2fcu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f36cu, readGuestU32(0x1022619cu));
    writeGuestU32(0x1052f47cu, 0x102261acu);
    writeGuestU32(0x1052f480u, kSafeStringVtblAddr);
    writeGuestU32(0x1052f484u, 0x102261a4u);
    writeGuestU32(0x1052f214u, kSafeStringVtblAddr);
    writeGuestU8(0x1052f231u, 0xfeu);
    writeGuestU32(0x1052f330u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f368u, readGuestU32(0x1022619cu));
    writeGuestU32(0x1052f210u, 0x102261b4u);
    writeGuestU32(0x1052f364u, readGuestU32(0x1022619cu));

    botw::GuestLocal<std::array<u8, 0x08>> tempStrBuf;
    u8* const tempStr = tempStrBuf.ptr()->data();
    writeU32(tempStr + 0x00u, 0x102261c4u);
    writeU32(tempStr + 0x04u, kSafeStringVtblAddr);

    writeGuestU32(0x1052f350u, readGuestU32(0x102261a0u));
    writeGuestU32(0x1052f30cu, readGuestU32(0x10226154u));
    writeGuestU32(0x1052f488u, kSafeStringVtblAddr);
    writeGuestU32(0x1052f370u, 0x1052f37cu);
    writeGuestU32(0x1052f374u, kBufferedSafeStringVtblAddr);
    writeGuestU32(0x1052f378u, 0x100u);

    u8* const globalBufStr = guestPtr(0x1052f370u);
    callVoid(0x030b0fbcu, globalBufStr);
    writeGuestU32(0x1052f374u, 0x10225eccu);
    copyBufferedSafeString(globalBufStr, tempStr);
    writeGuestU32(0x1052f374u, 0x10225efcu);
    callVoid(0x0420ce6cu, guestPtr(0x10469bbcu));
}

void updateCompletionRateText_02ed5608(u8* self) {
    if (callS32(0x02e18f14u, 0u) == 0 || callS32(0x02ea48dcu, readGuestPtr(0x104698f8u)) == 0) {
        callVoid(0x02ed55e0u, readPtr(self + 0x0cu), 0u);
        return;
    }

    s32 completed = 2;
    u8* const aocMgr = readGuestPtr(0x1046cd60u);
    if (aocMgr != nullptr && (readU32(aocMgr + 0x78u) >> 8) > 2u && callS32(0x02e17834u, 0u) != 0) {
        completed = 3;
    }

    const u32 fnCount = readGuestU32(0x1052d3ccu);
    if (0 < static_cast<s32>(fnCount)) {
        u8* const fnTable = readGuestPtr(0x1052d3d0u);
        for (u32 i = 0u; static_cast<s32>(i) < static_cast<s32>(fnCount); ++i) {
            u8* const slot = (i < fnCount) ? (fnTable + i * 4u) : fnTable;
            if (callS32(readU32(slot), 0u) != 0) {
                ++completed;
            }
        }
    }

    botw::GuestLocal<std::array<u8, 0x40>> stack;
    u8* const base = stack.ptr()->data();
    u8* const countOut = base + 0x00u;
    u8* const totalOut = base + 0x04u;
    u8* const keyStr = base + 0x08u;
    u8* const textBuf = base + 0x10u;

    u8* const gdtMgr = readGuestPtr(0x1046d5b0u);
    if (callS32(0x0320fadcu, readPtr(readPtr(gdtMgr + 0x710u)), countOut, guestPtr(0x1052d3c4u),
                readU8(gdtMgr + 0x714u), 1u) != 0) {
        completed += readS32(countOut);
    }

    u8* const mapMgr = readGuestPtr(0x104698f8u);
    const s32 discovered = readS32(mapMgr + 0x50cu);

    s32 totalBase = 2;
    if (aocMgr != nullptr && (readU32(aocMgr + 0x78u) >> 8) > 2u) {
        totalBase = 3;
    }
    u32 total = static_cast<u32>(totalBase) + readGuestU32(0x1052d3ccu);
    if (callS32(0x0321072cu, readPtr(readPtr(gdtMgr + 0x70cu)), totalOut, guestPtr(0x1052d3c4u)) !=
        0) {
        total += readU32(totalOut);
    }
    total += readU32(mapMgr + 0x508u);

    f32 percent = readGuestF32(0x1021de10u);
    if (0 < static_cast<s32>(total)) {
        percent = static_cast<f32>((completed + discovered) * 100) /
                  static_cast<f32>(static_cast<s32>(total));
    }
    const f32 frac =
        (percent - static_cast<f32>(static_cast<s32>(percent))) * readGuestF32(0x1021de20u);

    const u32 unitStr = callU32(0x0308405cu, 0u);
    callVoid(0x02ed5c00u, textBuf, guestPtr(0x1021de30u), static_cast<s32>(percent), unitStr,
             static_cast<s32>(frac));

    writeU32(keyStr + 0x00u, 0x1021de24u);
    writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03082e18u, readPtr(self + 0x0cu), keyStr, textBuf);
    callVoid(0x02ed55e0u, readPtr(self + 0x0cu), 1u);
}

void registerUiMsgParamTypes_02f618b4(u8* self, u8* registry) {
    (void)self;
    botw::GuestLocal<std::array<u8, 0x18>> stack;
    u8* const base = stack.ptr()->data();
    u8* const enumLabels = base + 0x00u;
    u8* const tempStr = base + 0x10u;

    writeU32(enumLabels + 0x00u, 0x1022f9e4u);
    writeU32(enumLabels + 0x04u, 0x1022f9f0u);
    writeU32(enumLabels + 0x08u, 0x1022f9d4u);
    writeU32(enumLabels + 0x0cu, 0x1022f9dcu);

    if (readGuestU32(0x10533f14u) == 0u) {
        writeGuestU32(0x10533f14u, 1u);
        callVoid(0x03b94e7cu, guestPtr(0x105334a0u), guestPtr(0x1022f9fcu), 0u);
        writeGuestU32(0x105334f4u, 0x1022f5e0u);
        callVoid(0x0420cbd8u, guestPtr(0x10533504u), 4u, 8u, 0x02f6ea3cu);
        callVoid(0x03b9505cu, guestPtr(0x105334a0u), 4u, guestPtr(0x10533504u));
        callVoid(0x03b94c94u, guestPtr(0x105334a0u), 4u, enumLabels);
        callVoid(0x0420ce6cu, guestPtr(0x1046a22cu));
    }

    if (readGuestU32(0x10533f18u) == 0u) {
        writeGuestU32(0x10533f18u, 1u);
        writeGuestU32(0x10533524u, 0x10533530u);
        writeGuestU32(0x10533528u, kBufferedSafeStringVtblAddr);
        writeGuestU32(0x1053352cu, 0x40u);
        writeGuestU32(0x10533578u, 0x1022f550u);
        callVoid(0x030b0fbcu, guestPtr(0x10533524u));
        writeGuestU32(0x10533528u, 0x1022f390u);

        writeU32(tempStr + 0x00u, 0x1022fa0cu);
        writeU32(tempStr + 0x04u, kSafeStringVtblAddr);
        copyBufferedSafeString(guestPtr(0x10533524u), tempStr);

        writeGuestU32(0x10533574u, 0u);
        writeGuestU32(0x10533528u, 0x1022f3c0u);
        writeGuestU32(0x1053357cu, 1u);
        writeGuestU32(0x10533570u, 1u);
        writeGuestU32(0x10533578u, 0x1022f560u);
        writeGuestU32(0x10533580u, 3u);
        callVoid(0x0420ce6cu, guestPtr(0x1046a238u));
    }

    callVoid(0x03b9fc28u, registry, 2u, guestPtr(0x105334a0u));
    callVoid(0x03b9fc28u, registry, 3u, guestPtr(0x10533524u));
}

u32 computeActorBoneOffsetMtx_02b049bc(u8* self, u8* outActor) {
    if (callS32(0x0378da88u, self + 0x48u) == 0) {
        u8* const node = callPtr(0x03125cfcu, self, outActor);
        if (node == nullptr) {
            return 0u;
        }
        botw::GuestLocal<std::array<u8, 0x30>> mtxBuf;
        u8* const mtx = mtxBuf.ptr()->data();
        callVoid(0x03c6fe90u, node + 0x34u, self + 0x18u, mtx);
        callVoid(0x03c6fe5cu, mtx, outActor + 0x1f8u);
        callVoid(0x037b4ddcu, outActor);
        if (readU8(self + 0x0cu) != 0u) {
            callVoid(0x0339dfccu, outActor, mtx);
        }
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x40>> stack;
    u8* const handle = stack.ptr()->data();
    u8* const mtx = stack.ptr()->data() + 0x0cu;

    u8* lock = nullptr;
    resolveActorLinkHandle(handle, self + 0x48u, 0x101aa1acu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    s32 ok = 0;
    if (readU8(readPtr(self + 0x54u)) == readGuestU8(kNullCharAddr)) {
        ok = callS32(0x030e5178u, handle, mtx);
    } else {
        ok = callS32(0x030e525cu, handle, mtx, self + 0x54u);
    }

    if (ok == 0) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    callVoid(0x03c6fe90u, mtx, self + 0x18u, mtx);
    callVoid(0x03c6fe5cu, mtx, outActor + 0x1f8u);
    callVoid(0x037b4ddcu, outActor);
    if (readU8(self + 0x0cu) != 0u) {
        callVoid(0x0339dfccu, outActor, mtx);
    }
    callVoid(0x031f9d70u, handle, 2u);
    return 1u;
}

void updatePlayerMountFlags_02d01e78(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0>> stack;
    u8* const base = stack.ptr()->data();
    u8* const keyA = base + 0x00u;
    u8* const keyB = base + 0x08u;
    u8* const keyC = base + 0x10u;
    u8* const keyD = base + 0x18u;
    u8* const keyE = base + 0x20u;
    u8* const vecBuf = base + 0x28u;

    callVoid(0x0420cbd8u, vecBuf, 0x20u, 0x34u, 0x02d02e8cu);
    u8* const player = readPtr(self + 0x00u);
    writeU32(vecBuf + 0x680u, 0u);

    s32 cond = 0;
    if (((readU32(player + 0x8dcu) >> 7) & 1u) != 0u ||
        ((readU32(player + 0x8e4u) >> 19) & 1u) != 0u ||
        readGuestF32(0x101deb50u) < readF32(player + 0x260u)) {
        writeU32(keyC + 0x00u, 0x101deb80u);
        writeU32(keyC + 0x04u, kSafeStringVtblAddr);
        callVoid(0x030ec860u, vecBuf, 0u, keyC, 0xffffffffu);
        cond = vcallAt<s32>(readPtr(self + 0x00u), 0xe8u, 0x614u);
    } else {
        writeU32(keyB + 0x00u, 0x101deb80u);
        writeU32(keyB + 0x04u, kSafeStringVtblAddr);
        callVoid(0x030ec860u, vecBuf, 1u, keyB, 0xffffffffu);
        cond = vcallAt<s32>(readPtr(self + 0x00u), 0xe8u, 0x614u);
    }

    u8 state = 0u;
    if (cond == 0) {
        writeU32(keyE + 0x00u, 0x101deb64u);
        writeU32(keyE + 0x04u, kSafeStringVtblAddr);
        callVoid(0x030ec860u, vecBuf, 0u, keyE, 0xffffffffu);
        state = readU8(readPtr(self + 0x00u) + 0x16e8u);
    } else {
        writeU32(keyD + 0x00u, 0x101deb64u);
        writeU32(keyD + 0x04u, kSafeStringVtblAddr);
        callVoid(0x030ec860u, vecBuf, 1u, keyD, 0xffffffffu);
        state = readU8(readPtr(self + 0x00u) + 0x16e8u);
    }

    writeU32(keyA + 0x00u, 0x101deb54u);
    writeU32(keyA + 0x04u, kSafeStringVtblAddr);
    callVoid(0x030ec860u, vecBuf, state == 10u ? 1u : 0u, keyA, 0xffffffffu);
    callVoid(0x02d01e74u, self, guestPtr(0x101deb74u), vecBuf);

    u8* const curPlayer = readPtr(self + 0x00u);
    callVoid(kCafeOsBlockSetAddr, curPlayer + 0x8dcu, 0u, 0x10u);

    u8* const p2 = readPtr(self + 0x00u);
    writeU32(p2 + 0x8dcu, readU32(p2 + 0x8dcu) | 0x80u);
    u8* const p3 = readPtr(self + 0x00u);
    writeU32(p3 + 0x8dcu, readU32(p3 + 0x8dcu) | 0x10u);
    u8* const p4 = readPtr(self + 0x00u);
    writeU32(p4 + 0x8e0u, readU32(p4 + 0x8e0u) | 0x200u);
    u8* const p5 = readPtr(self + 0x00u);
    writeU32(p5 + 0x8e4u, readU32(p5 + 0x8e4u) | 0x10u);
    u8* const p6 = readPtr(self + 0x00u);
    writeU32(p6 + 0x8e4u, readU32(p6 + 0x8e4u) | 0x80u);

    callVoid(0x0420cd64u, vecBuf, 0x20u, 0x34u, 0x02d02f28u, 0u, 0u);
}

void bindDyeShopLayoutPanes_02f08b00(u8* self, u8* param) {
    u8* const layout = readPtr(self + 0x0cu);
    writePtr(self + 0xa4u, callPtr(0x03a2fe80u, layout, guestPtr(0x10222674u), 0u));
    writePtr(self + 0xa8u, callPtr(0x03a2fe80u, readPtr(self + 0x0cu), guestPtr(0x10222638u), 0u));
    writePtr(self + 0xacu, callPtr(0x03a2fe80u, readPtr(self + 0x0cu), guestPtr(0x10222630u), 0u));

    u8* const paneA = callPtr(0x03a307b8u, readPtr(self + 0x0cu), guestPtr(0x10222668u));
    callVoid(0x02f0ba9cu, self + 0xb8u, paneA);

    u8* const paneB = callPtr(0x03a307b8u, readPtr(self + 0x0cu), guestPtr(0x10222648u));
    callVoid(0x02f0a5d0u, self + 0xd4u, paneB, param);

    u8* const rootPane = readPtr(readPtr(self + 0x0cu) + 0x0cu);
    u8* const foundPane = vcallAt<u8*>(rootPane, 0x08u, 0x5cu, guestPtr(0x10222684u), 1u);

    if (readGuestU32(0x10491e74u) == 0u) {
        writeGuestU32(0x10491e74u, 1u);
        if (readGuestU32(0x10486668u) == 0u) {
            writeGuestU32(0x10486668u, 1u);
            writeGuestU32(0x10491704u, 0u);
        }
        writeGuestU32(0x10491e78u, 0x10491704u);
    }

    bool matched = false;
    if (foundPane != nullptr) {
        u8* const rtti = vcallAt<u8*>(foundPane, 0x08u, 0x14u);
        matched = derivesFromRtti(rtti, 0x10491e78u);
    }

    if (matched) {
        writePtr(self + 0xd8u, foundPane);
    } else {
        writeU32(self + 0xd8u, 0u);
    }

    u8* const paneC = callPtr(0x03a307b8u, readPtr(self + 0x0cu), guestPtr(0x10222658u));
    writePtr(self + 0xf0u, paneC);
    if (paneC != nullptr) {
        writePtr(self + 0xf4u, callPtr(0x03a2fe80u, paneC, guestPtr(0x10222640u), 0u));
    }

    u8* const paneD = callPtr(0x03a307b8u, readPtr(self + 0x0cu), guestPtr(0x10222690u));
    callVoid(0x02f2ded8u, self + 0xf8u, paneD);
}

u32 checkActorLinkMatchingTag_02b88f80(u8* self, u8* linkNode) {
    if (readGuestU32(0x104865b4u) == 0u) {
        writeGuestU32(0x104865b4u, 1u);
        writeGuestU32(0x10486c48u, 0x101b1278u);
    }
    if (linkNode == nullptr || vcallAt<s32>(linkNode, 0x00u, 0x0cu, guestPtr(0x10486c48u)) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    u8* lock = nullptr;
    resolveActorLinkHandle(handle, linkNode + 0x04u, 0x101b1268u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    const u32 info = callU32(0x02d3c760u, handle);
    if (callS32(0x0378da58u, info, readU32(self + 0x14u)) == 0) {
        const u32 res = callU32(0x02b883ccu, self, linkNode);
        callVoid(0x031f9d70u, handle, 2u);
        return res;
    }

    callVoid(0x031f9d70u, handle, 2u);
    return 0u;
}

u8* allocAlignedFromHeapBlock_030a708c(u8* self, u32 size, u32 align) {
    u8* block = callPtr(0x030a6fb4u, self, size, align, readU8(self + 0x94u));
    if (block == nullptr) {
        return nullptr;
    }

    const u32 listOff = readU32(self + 0xa4u);
    u8* const listHead = self + 0x98u;
    u8* const prevNode = readPtr(block + listOff + 0x04u);
    u8* prevBlock = nullptr;
    if (prevNode != listHead) {
        prevBlock = guestPtr(guestAddrOf(prevNode) - listOff);
    }

    const u32 hdrPad = readU16(block + 0x0au);
    const u32 payloadAddr = guestAddrOf(block) + hdrPad + 0x10u;
    const u32 alignGap = (((payloadAddr + align) - 1u) & ~(align - 1u)) - payloadAddr;
    const u32 remSize = readU32(block + 0x0cu) - (size + alignGap);

    if (alignGap < 0x10000u) {
        writeU16(block + 0x0au, static_cast<u16>(alignGap));
        if ((alignGap & 0xffffu) != 0u) {
            writeU32(block + (alignGap & 0xffffu) + 0x0cu, guestAddrOf(block) + 1u);
        }
        writeU32(block + 0x0cu, size);
        callVoid(0x0308e808u, block + listOff);
        writeS32(listHead + 0x08u, readS32(listHead + 0x08u) - 1);
        callVoid(0x030a6e0cu, self, block);
    } else {
        writeU16(block + 0x0au, 0u);
        u8* const splitBlock = block + alignGap;
        writeU32(block + 0x0cu, alignGap - 0x10u);
        if (splitBlock == nullptr) {
            writeGuestU8(0x0000000au, 0u);
        } else {
            writeU16(splitBlock + 0x08u, 0u);
            writeU32(splitBlock + 0x00u, 0u);
            writeU32(splitBlock + 0x04u, 0u);
            writeU16(splitBlock + 0x0au, 0u);
            writeU32(splitBlock + 0x0cu, 0u);
            writeU16(splitBlock + 0x0au, 0u);
        }
        writeU32(splitBlock + 0x0cu, size);
        callVoid(0x030a6e0cu, self, splitBlock);
        block = splitBlock;
    }

    if (remSize < 0x11u) {
        if (remSize != 0u) {
            writeU32(block + 0x0cu, size + remSize);
        }
    } else {
        u8* const freeBlock = block + size + readU16(block + 0x0au) + 0x10u;
        u32 freeNodeAddr = 0u;
        if (freeBlock == nullptr) {
            writeGuestU32(0x0000000cu, remSize - 0x10u);
            writeGuestU16(0x00000008u, 0xffffu);
            freeNodeAddr = readU32(listHead + 0x0cu);
        } else {
            writeU16(freeBlock + 0x0au, 0u);
            writeU32(freeBlock + 0x00u, 0u);
            writeU32(freeBlock + 0x04u, 0u);
            writeU32(freeBlock + 0x0cu, remSize - 0x10u);
            writeU16(freeBlock + 0x08u, 0xffffu);
            freeNodeAddr = guestAddrOf(freeBlock) + readU32(listHead + 0x0cu);
        }
        if (prevBlock == nullptr) {
            callVoid(0x0308e7e8u, listHead, guestPtr(freeNodeAddr));
        } else {
            callVoid(0x0308e7e8u, guestPtr(guestAddrOf(prevBlock) + readU32(listHead + 0x0cu)),
                     guestPtr(freeNodeAddr));
        }
        writeS32(listHead + 0x08u, readS32(listHead + 0x08u) + 1);
    }

    return block;
}

void initGlobalUiDefaults_030eaff8() {
    writeGuestU32(0x1054ae70u, 0u);
    writeGuestU32(0x1054ae74u, readGuestU32(0x1027d7c8u));
    writeGuestU32(0x1054aea0u, readGuestU32(0x1027d7d0u));
    writeGuestU32(0x1054ae7cu, 0x008004efu);
    writeGuestU32(0x1054ae98u, readGuestU32(0x1027d7d0u));
    writeGuestU32(0x1054ae78u, readGuestU32(0x1027d7ccu));
    writeGuestU32(0x1054ae9cu, readGuestU32(0x1027d7d0u));
    callVoid(0x0378dca0u, guestPtr(0x1054aea4u));
    callVoid(0x0420ce6cu, guestPtr(0x1046ca08u));

    writeGuestU32(0x1054ae88u, 0u);
    writeGuestU32(0x1054ae80u, 0xffffffffu);
    writeGuestU32(0x1054ae8cu, 0u);
    writeGuestU32(0x1054ae84u, 0xffffffffu);
    callVoid(0x0420ce6cu, guestPtr(0x1046ca14u));

    botw::GuestLocal<std::array<u8, 0x08>> tempStrBuf;
    u8* const tempStr = tempStrBuf.ptr()->data();
    writeU32(tempStr + 0x00u, 0x1027d7d4u);
    writeU32(tempStr + 0x04u, kSafeStringVtblAddr);

    writeGuestU32(0x1054aeb0u, 0x1054aebcu);
    writeGuestU32(0x1054aeb4u, kBufferedSafeStringVtblAddr);
    writeGuestU32(0x1054aeb8u, 0x20u);

    u8* const globalBufStr = guestPtr(0x1054aeb0u);
    callVoid(0x030b0fbcu, globalBufStr);
    writeGuestU32(0x1054aeb4u, 0x1027d738u);
    copyBufferedSafeString(globalBufStr, tempStr);
    writeGuestU32(0x1054aeb4u, 0x1027d768u);
    callVoid(0x0420ce6cu, guestPtr(0x1046ca20u));

    writeGuestU32(0x1054aedcu, 0u);
    callVoid(0x0420ce6cu, guestPtr(0x1046ca2cu));

    writeGuestU32(0x1054ae90u, 0x1027d7d4u);
    writeGuestU32(0x1054ae94u, kSafeStringVtblAddr);
}

void populateShopArmorSlots_02fea064(u8* self, u8* shopData) {
    const u8 nul = readGuestU8(kNullCharAddr);
    s32 emptyCount = 5;

    if (shopData != nullptr) {
        botw::GuestLocal<std::array<u8, 0x100>> stack;
        u8* const base = stack.ptr()->data();
        u8* const keyStr = base + 0x00u;
        u8* const catStr = base + 0x08u;
        u8* const labelOut = base + 0x10u;
        u8* const bufStr = base + 0x18u;
        u8* const opt = base + 0xa8u;

        for (u32 i = 0u; i < 5u; ++i) {
            u8* slotName = nullptr;
            if (i < readU32(shopData + 0x78u)) {
                slotName = readPtr(readPtr(shopData + 0x80u) + i * 4u);
            }
            if (readU8(readPtr(slotName + 0x00u)) != nul) {
                initBufferedSafeString(bufStr, 0x80u, 0x1024a32cu);
                callVoid(0x03084370u, slotName, bufStr, 0xffffffffu);

                callVoid(0x037e5bfcu, opt);
                writeU32(catStr + 0x00u, 0x1024a4d4u);
                writeU32(catStr + 0x04u, kSafeStringVtblAddr);
                callVoid(0x030b0cb8u, opt + 0x08u, catStr);

                callVoid(0x037e63a4u, readPtr(self + 0x1bb0u + i * 4u), bufStr, opt, 0u);
                writeU8(self + 0x1ba8u + i, 1u);

                callVoid(0x03a38bf4u, labelOut);
                callVoid(0x030833c0u, slotName, labelOut);

                writeU32(keyStr + 0x00u, 0x1024a4c8u);
                writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
                callVoid(0x03082d88u, readPtr(self + 0x1b6cu + i * 4u), keyStr, labelOut);

                --emptyCount;
                callVoid(0x037e5be8u, opt, 0u);
            }
        }

        if (emptyCount < 5) {
            vcallAt<void>(readPtr(self + 0x1b68u), 0x14u, 0xbcu, static_cast<f32>(emptyCount));
        }
    }

    vcallAt<void>(self, 0x0cu, 0x2cu, 1u);
}

void selectPauseOptionEntry_02fd4848(u8* self, u32 optionIdx) {
    botw::GuestLocal<std::array<u8, 0x1c>> stack;
    u8* const base = stack.ptr()->data();
    u8* const keyStr = base + 0x00u;
    u8* const msgStr = base + 0x08u;

    callVoid(0x03a38bf4u, msgStr);
    writeU32(keyStr + 0x00u, 0x1024607cu);
    writeU32(keyStr + 0x04u, kSafeStringVtblAddr);

    u8* labelArr = readGuestPtr(0x10542e24u);
    if (optionIdx < readGuestU32(0x10542e20u)) {
        labelArr += optionIdx * 0x10u;
    }
    callVoid(0x03082c70u, keyStr, labelArr, msgStr);

    writeU32(keyStr + 0x00u, 0x1024609cu);
    writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03082d88u, readPtr(self + 0x18u), keyStr, msgStr);

    if (callS32(0x02fd4820u, optionIdx) == 0) {
        if (readPtr(self + 0x1b68u) != nullptr) {
            vcallAt<void>(readPtr(self + 0x1b68u), 0x14u, 0xccu);
        }
    } else {
        callVoid(0x03076d7cu);
        if (readPtr(self + 0x1b68u) != nullptr) {
            vcallAt<void>(readPtr(self + 0x1b68u), 0x14u, 0xd4u);
        }
    }

    callVoid(0x03060c60u, self + 0x1bb8u);
    if (optionIdx == 0u) {
        callVoid(0x02e18fb4u, 1u, 0u);
    } else if (optionIdx == 1u) {
        callVoid(0x02e18fa4u, 1u, 0u);
        callVoid(0x02e18fd4u, 1u, 0u);
    } else if (optionIdx == 3u) {
        callVoid(0x02e18ff4u, 1u, 0u);
    } else if (optionIdx == 0x0du) {
        callVoid(0x02e18fe4u, 1u, 0u);
    }
}

void advanceCreditsScrollAnim_0303b7ac(u8* self) {
    u8* const anim = readPtr(self + 0x1ba8u);
    if (readF32(anim + 0x2cu) != readGuestF32(0x102578f0u)) {
        return;
    }

    const u32 endFrame = callU32(0x03c457dcu, anim);
    if (readF32(anim + 0x0cu) != static_cast<f32>(endFrame)) {
        vcallAt<void>(self, 0x0cu, 0x34u, 0xffffffffu);
        return;
    }

    callVoid(0x03605d1cu);
    u8* const targetObj = callPtr(0x03a28768u, readPtr(self + 0x1cu), 0x60u);
    if (readGuestU32(0x10492160u) == 0u) {
        writeGuestU32(0x10492160u, 1u);
        initUiScreenRttiRoot();
        writeGuestU32(0x10492164u, 0x1049171cu);
    }
    if (targetObj != nullptr) {
        u8* const rtti = vcallAt<u8*>(targetObj, 0x10u, 0x14u);
        if (derivesFromRtti(rtti, 0x10492164u)) {
            callVoid(0x03a265b4u, targetObj, 0u);
        }
    }
}

void refreshPauseMenuStatus_02fdc3d8(u8* self) {
    writeU32(self + 0x84u, 0u);
    u8* const slot = callPtr(0x02fd9dc0u, self, readGuestPtr(readGuestU32(0x1054340cu)));
    if (slot != nullptr) {
        u8* const info = callPtr(0x02fd9e4cu, slot);
        if (info != nullptr) {
            u8* const icon = callPtr(0x03a3faccu, self, info);
            callVoid(0x03a40334u, self, icon);
        }
        callVoid(0x02fdc328u, slot);
    }

    if (callS32(0x031a8facu) == 2) {
        callVoid(0x02fda640u, self, 4u);
    } else {
        callVoid(0x02fda610u, self, 4u);
    }

    if (callS32(0x030724fcu) == 0) {
        callVoid(0x02fda640u, self, 10u);
    } else {
        callVoid(0x02fda610u, self, 10u);
    }

    u8* const statusBuf = readPtr(self + 0x1bf0u);
    if (statusBuf != nullptr) {
        writeU8(statusBuf + 0x00u, static_cast<u8>(callU32(0x02e176e4u, 0u)));
        writeU8(statusBuf + 0x01u, static_cast<u8>(callU32(0x02e177b4u, 0u)));
        writeU8(statusBuf + 0x02u, static_cast<u8>(callU32(0x02e17794u, 0u)));
        writeU8(statusBuf + 0x03u, static_cast<u8>(callU32(0x02e199a4u, 0u)));
        writeU8(statusBuf + 0x04u, static_cast<u8>(callU32(0x02e19054u, 0u)));
        writeU8(statusBuf + 0x05u, static_cast<u8>(callU32(0x02e1acecu, 0u)));
        writeU8(statusBuf + 0x06u, static_cast<u8>(callU32(0x02e1a230u, 0u)));
        writeU32(statusBuf + 0x08u, callU32(0x02e1acccu, 0u));
        writeU32(statusBuf + 0x0cu, callU32(0x02e19ab4u, 0u));
        writeU8(statusBuf + 0x10u, static_cast<u8>(callU32(0x02e16498u, 0u)));
        writeU32(statusBuf + 0x14u, callU32(0x02e1ad0cu, 0u));
        writeU32(statusBuf + 0x18u, callU32(0x02e1ae0cu, 0u));
    }

    u32 count = readU32(self + 0x1bd4u);
    for (u32 i = 0u; static_cast<s32>(i) < static_cast<s32>(count); ++i) {
        if (i < count) {
            u8* const entry = readPtr(readPtr(self + 0x1bdcu) + i * 4u);
            if (entry != nullptr) {
                callVoid(0x02fdc350u, entry);
                count = readU32(self + 0x1bd4u);
            }
        }
    }
}

void setColorSwatchLabel_02f0b1f8(u8* self, u32 colorIdx, s32 altLabel) {
    botw::GuestLocal<std::array<u8, 0x60>> stack;
    u8* const base = stack.ptr()->data();
    u8* const keyStr = base + 0x00u;
    u8* const labelStr = base + 0x08u;
    u8* const lookupStr = base + 0x34u;

    initBufferedSafeString(labelStr, 0x20u, 0x10222fb0u);
    callVoid(0x030b0e10u, labelStr, guestPtr(0x10223018u), colorIdx);

    initBufferedSafeString(lookupStr, 0x20u, 0x10222fb0u);
    if (callS32(0x0307e8f0u, colorIdx, lookupStr) != 0) {
        copyBufferedSafeString(labelStr, lookupStr);
    }

    if (altLabel == 0) {
        writeU32(keyStr + 0x00u, 0x10223028u);
        writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
        callVoid(0x03082e18u, readPtr(self + 0x00u), keyStr, labelStr);
    } else {
        writeU32(keyStr + 0x00u, 0x1022301cu);
        writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
        callVoid(0x03082e18u, readPtr(self + 0x00u), keyStr, labelStr);
    }
}

u32 formatActorItemDisplayName_0306d77c(u8* actorName, u8* outBuf, u8* flags) {
    botw::GuestLocal<std::array<u8, 0x148>> stack;
    u8* const base = stack.ptr()->data();
    u8* const nameBuf = base + 0x00u;
    u8* const ctx = base + 0x4cu;

    writeU32(ctx + 0x00u, 0xffffffffu);
    callVoid(0x0420cbd8u, ctx + 0x04u, 3u, 0x50u, 0x0306ec04u);
    writeU32(ctx + 0xf4u, 0u);
    callVoid(0x0306cedcu, ctx, actorName, outBuf, flags);

    initBufferedSafeString(nameBuf, 0x40u, 0x1025c614u);
    if (callS32(0x0306cda4u, nameBuf, actorName) == 0) {
        u8* const resolvedStr = callPtr(0x030e0578u, actorName);
        copyBufferedSafeString(nameBuf, resolvedStr);
    }

    const u32 result = callU32(0x0306d72cu, nameBuf, ctx);
    callVoid(0x0420cd64u, ctx + 0x04u, 3u, 0x50u, 0x0306ed1cu, 0u, 0u);
    return result;
}

void recordEnemyKillOrDamage_02dc8be8(u8* self, u8* actor) {
    u8* const info = callPtr(0x031d20b4u, actor);
    const u32 flags = readU32(actor + 0x27cu);
    if (readS32(info + 0x118u) == 500) {
        if ((flags & 0x400000u) != 0u) {
            writeU8(self + 0x1au, 1u);
            writeS32(self + 0x20u, readS32(self + 0x20u) + 1);
            return;
        }
        if ((flags & 0x800000u) != 0u) {
            writeU8(self + 0x1au, 1u);
            writeS32(self + 0x1cu, readS32(self + 0x1cu) + 1);
        }
        return;
    }

    const u32 nextIdx = readU32(self + 0x38u) + 1u;
    if (static_cast<s32>(nextIdx) > 8) {
        writeU32(self + 0x38u, nextIdx);
        return;
    }

    const s32 alive = callS32(0x031d20c0u, actor);
    const u32 clamped = (nextIdx < 9u) ? nextIdx : 0u;
    const u8 flagA =
        ((flags & 0x400000u) != 0u || ((flags & 0x800000u) == 0u && alive == 0)) ? 1u : 0u;
    writeU8(self + 0x24u + clamped, flagA);

    const u8 flagB = (callS32(0x031d20c0u, actor) == 0) ? 1u : 0u;
    writeU8(self + 0x2du + clamped, flagB);
    writeU32(self + 0x38u, nextIdx);
    writeU8(self + 0x1au, 1u);
}

u32 pollMapCursorStateChange_02f32d9c(u8* self) {
    u32 changed = 0u;
    u8* const worldMgr = readGuestPtr(0x1047be88u);
    u8* subMgr = nullptr;
    if (3u < readU32(worldMgr + 0x45cu)) {
        subMgr = readPtr(readPtr(worldMgr + 0x464u) + 0x0cu);
    }

    const s32 curArea = callS32(0x036723a0u, worldMgr);
    const u8 curFlagA = static_cast<u8>(callU32(0x0366b8ccu, subMgr));
    const u8 curFlagB = static_cast<u8>(callU32(0x03666048u, subMgr));

    const u8 prevFlagB = readU8(self + 0xd6u);
    const s32 prevArea = readS32(self + 0xccu);
    writeU8(self + 0xd6u, curFlagB);
    writeU8(self + 0xd5u, readU8(self + 0xd4u));
    writeS32(self + 0xccu, curArea);
    writeS32(self + 0xd0u, prevArea);
    writeU8(self + 0xd4u, curFlagA);
    writeU8(self + 0xd7u, prevFlagB);

    if (curArea != prevArea || readU8(self + 0xd4u) != readU8(self + 0xd5u)) {
        changed = 1u;
    }
    if (readU8(self + 0xd6u) == readU8(self + 0xd7u)) {
        return changed;
    }

    const f32 minDelta = readGuestF32(0x10229db0u);
    const f32 maxDelta = readGuestF32(0x10229db4u);
    const f32 refA = readGuestF32(0x10229da8u);
    const f32 refB = readGuestF32(0x10229dacu);

    for (u32 i = 0u; static_cast<s32>(i) < 5; ++i) {
        const u32 clamped = (i < 5u) ? i : 0u;
        u8* const anim = readPtr(self + 0xb8u + clamped * 4u);
        if (anim != nullptr) {
            const f32 frame = readF32(anim + 0x0cu);
            if ((minDelta <= frame - refA && frame - refA <= maxDelta) ||
                (minDelta <= frame - refB && frame - refB <= maxDelta)) {
                return 1u;
            }
        }
    }
    return changed;
}

u32 getSelectedWeaponTypeId_02d72240(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);

    const u32 slotIdx = callU32(0x02da588cu);
    u8* const slots = vcallAt<u8*>(self, 0xe8u, 0x314u);
    u8* const slot = (slotIdx < 6u) ? (slots + slotIdx * 0x10u) : slots;
    if (callS32(0x0378da88u, slot) != 0) {
        u8* lock = nullptr;
        resolveActorLinkHandle(handle, slot, 0x101e4e08u, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }

    if (readU32(handle + 0x04u) == 0u) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    const u32 res = callU32(0x024b4490u, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return res;
}

void refreshShopTabItems_02fee910(u8* self, s32 openPopup) {
    if (readU8(self + 0x1b88u) == 0u) {
        return;
    }

    writeU8(self + 0x1b88u, 0u);
    writeU32(self + 0x1b74u, readU32(readPtr(self + 0x1b68u) + 0x37edcu));
    callVoid(0x02fedd94u, self);

    if (callS32(0x02ebca10u, readPtr(self + 0x1b68u)) > 0) {
        callVoid(0x02ebccb8u, readPtr(self + 0x1b68u));
        callVoid(0x0308a370u);
        for (s32 delta = -1; delta <= 1; ++delta) {
            const s32 itemIdx = readS32(self + 0x1b8cu) + delta;
            const s32 baseChar = static_cast<s8>(readU8(self + 0x1dc8u));
            const s32 charArg = static_cast<s32>(static_cast<s8>(baseChar + delta));
            const u32 slotVal = callU32(0x02fede9cu, self, charArg, itemIdx) & 0xffu;
            if (callS32(0x02fedca4u, self, itemIdx) != 0) {
                callVoid(0x02fee028u, self, slotVal);
            }
        }
        callVoid(0x0308a37cu);
    }

    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* slotPtr = readPtr(mgr + 0x18u);
    if (0x2fu < readU32(mgr + 0x14u)) {
        slotPtr += 0x2fu * 4u;
    }
    u8* const screen = readPtr(slotPtr);
    if (readGuestU32(0x1049175cu) == 0u) {
        writeGuestU32(0x1049175cu, 1u);
        writeGuestU32(0x10491760u, 0x1024ac64u);
    }
    if (screen != nullptr && vcallAt<s32>(screen, 0x0cu, 0x14u, guestPtr(0x10491760u)) != 0) {
        callVoid(0x02fe3560u, screen);
        if (openPopup != 0) {
            callVoid(0x02fe3ea4u, screen, readU32(self + 0x1db8u), 1u);
        }
    }

    if (readGuestU32(0x10467bfcu) != 0u) {
        callVoid(0x02e320d8u, readGuestPtr(0x10467bfcu), 0u);
    }
}

void setBonusLabelText_02ed0f24(u8* self, u32 bonusIdx) {
    if (readPtr(self + 0x00u) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x60>> stack;
    u8* const base = stack.ptr()->data();
    u8* const keyStr = base + 0x00u;
    u8* const labelStr = base + 0x08u;
    u8* const lookupStr = base + 0x34u;

    initBufferedSafeString(labelStr, 0x20u, 0x1021d020u);
    callVoid(0x030b0e10u, labelStr, guestPtr(0x1021d088u), bonusIdx);

    initBufferedSafeString(lookupStr, 0x20u, 0x1021d020u);
    if (callS32(0x0307e8f0u, bonusIdx, lookupStr) != 0) {
        copyBufferedSafeString(labelStr, lookupStr);
    }

    writeU32(keyStr + 0x00u, 0x1021d08cu);
    writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03082e18u, readPtr(self + 0x00u), keyStr, labelStr);
}

u32 waitSaveSlotStorageReady_02e46550(u8* self, u32 reqSpaceA, u32 reqSpaceB, u8* outErr) {
    (void)self;
    if (readGuestU32(0x10529d88u) == 0u) {
        writeGuestU32(0x10529d88u, 1u);
        const u64 scaled = readGuestU64(0x1054ab18u) * 10ull;
        const u64 ticks = callU64(0x04211df0u, static_cast<u32>(scaled >> 32),
                                  static_cast<u32>(scaled & 0xffffffffu), 0u, 1000u);
        writeGuestU64(0x10529d80u, ticks);
    }

    botw::GuestLocal<std::array<u8, 0x08>> waitTicks;
    while (callS32(0x02e40300u, readGuestPtr(0x10467c80u)) == 0) {
        if (callS32(0x030bca1cu, readGuestPtr(0x1046c920u)) != 0) {
            callVoid(0x02e3f128u, readGuestPtr(0x10467c80u));
        }
        writeU32(waitTicks.ptr()->data() + 0x00u, readGuestU32(0x10529d80u));
        writeU32(waitTicks.ptr()->data() + 0x04u, readGuestU32(0x10529d84u));
        callVoid(0x030bc01cu, waitTicks.ptr()->data());
    }

    u8* const saveSys = readGuestPtr(0x1046d618u);
    if (readS32(saveSys + 0x24u) == 0 && (readU8(saveSys + 0xaecu) & 8u) != 0u) {
        if (readU32(saveSys + 0xae4u) < reqSpaceA) {
            if (outErr != nullptr) {
                writeU32(outErr, 0x19u);
            }
        } else {
            if (readU32(saveSys + 0xae8u) <= reqSpaceB) {
                return 1u;
            }
            if (outErr != nullptr) {
                writeU32(outErr, 0x1au);
            }
        }
    } else if (outErr != nullptr) {
        writeU32(outErr, 0x18u);
    }
    return 0u;
}

void resetMapScreenState_02f35f90(u8* self) {
    u8* activeNode = nullptr;
    callVoid(0x030bb668u, self + 0xc0u);
    if (guestAddrOf(self) + 0xfcu != 0u) {
        const s32 count = readS32(self + 0x100u);
        u8* freeHead = readPtr(self + 0x10cu);
        u8* const slots = readPtr(self + 0x108u);
        for (s32 i = 0; i < count; ++i) {
            u8* const node = readPtr(slots + static_cast<u32>(i) * 4u);
            writePtr(node + 0x00u, freeHead);
            writePtr(self + 0x10cu, node);
            freeHead = node;
        }
        writeU32(self + 0x100u, 0u);
        activeNode = readPtr(self + 0x288u);
        writeU32(self + 0x124u, 0x0du);
    }
    callVoid(0x030bb69cu, self + 0xc0u);

    if (activeNode != nullptr && callS32(0x036295e4u, activeNode) != 0) {
        callVoid(0x0362951cu, activeNode);
    }
    if (readPtr(self + 0x10u) != nullptr) {
        callVoid(0x03c49050u, readPtr(readPtr(self + 0x10u) + 0x0cu), self + 0x14u);
    }
    if (readPtr(self + 0xbcu) != nullptr) {
        vcallAt<void>(readPtr(self + 0xbcu), 0x14u, 0xbcu, readGuestF32(0x1022a3ecu));
    }
    writeU8(self + 0x08u, 0u);

    if (readPtr(self + 0x0cu) != nullptr) {
        u8* const subObj = callPtr(0x037e61a8u, readPtr(self + 0x0cu));
        if (subObj != nullptr) {
            if (readGuestU32(0x104866b4u) == 0u) {
                writeGuestU32(0x104866b4u, 1u);
                writeGuestU32(0x10491fc4u, 0x1022a2c0u);
            }
            if (vcallAt<s32>(subObj, 0x00u, 0x0cu, guestPtr(0x10491fc4u)) != 0) {
                callVoid(0x02f37e64u, subObj);
            }
        }
        callVoid(0x037e5f68u, readPtr(self + 0x0cu));
    }
}

u32 isInputActionAvailable_0307b430(s32 actionId) {
    if (static_cast<u32>(actionId + 1) >= 10u) {
        return 0u;
    }

    const u64 info = callU64(0x0307a22cu, actionId);
    const u32 keyId = static_cast<u32>(info >> 32);
    const s32 kind = static_cast<s32>(static_cast<u32>(info));
    if (kind != 1) {
        const u32 tableCount = readGuestU32(0x10548f58u);
        u8* const tableBase = readGuestPtr(0x10548f5cu);
        if (actionId == 6) {
            u8* const entry = (keyId < tableCount) ? (tableBase + keyId * 0x10u) : tableBase;
            u32 ready = 0u;
            if (callS32(0x02e1cc84u, entry, 0u) != 0 &&
                (readU32(readGuestPtr(0x1046cd60u) + 0x78u) >> 8) > 2u) {
                ready = 1u;
            }
            return ready;
        }
        u8* const entry = (keyId < tableCount) ? (tableBase + keyId * 0x10u) : tableBase;
        return callU32(0x02e1cc84u, entry, 0u);
    }

    u8* const extraBegin = readGuestPtr(0x10548f64u);
    u8* const extraEnd = extraBegin + readGuestU32(0x10548f60u) * 0x18u;
    for (u8* entry = extraBegin; entry != extraEnd; entry += 0x18u) {
        if (readU32(entry + 0x00u) == keyId) {
            return callU32(0x02e1cc84u, entry + 0x08u, 0u);
        }
    }
    return 0u;
}

void bindEquipSlotPanes_02f1b218(u8* self, u8* heap) {
    writePtr(self + 0xa4u, callPtr(0x03a2fe80u, readPtr(self + 0x0cu), guestPtr(0x10225608u), 0u));
    writePtr(self + 0xa8u, callPtr(0x03a2fe80u, readPtr(self + 0x0cu), guestPtr(0x10225610u), 0u));
    callVoid(0x0308eaccu, self + 0xacu, 3u, heap, 4u);

    botw::GuestLocal<std::array<u8, 0x30>> nameBuf;
    u8* const nameStr = nameBuf.ptr()->data();
    initBufferedSafeString(nameStr, 0x20u, 0x10225518u);

    for (u32 i = 0u; i < 3u; ++i) {
        callVoid(0x030b0e10u, nameStr, guestPtr(0x10225600u), i + 1u);
        vcallAt<void>(nameStr, 0x04u, 0x1cu);
        u8* const pane = callPtr(0x03a2fe80u, readPtr(self + 0x0cu), readPtr(nameStr + 0x00u), 1u);
        callVoid(0x0308ec60u, self + 0xacu, i, pane);
        if (i < readU32(self + 0xacu)) {
            u8* const slotPane = readPtr(readPtr(self + 0xb4u) + i * 4u);
            if (slotPane != nullptr) {
                vcallAt<void>(slotPane, 0x14u, 0xccu);
            }
        }
    }

    u8* const basePane = callPtr(0x03a307b8u, readPtr(self + 0x0cu), guestPtr(0x10225618u));
    callVoid(0x02ecfbf0u, self + 0xb8u, basePane);
}

u32 resetGameSceneState_02c2983c(u8* self) {
    writeU32(self + 0x264u, 0x10512794u);
    callVoid(0x02c29704u, self);

    botw::GuestLocal<std::array<u8, 0x10>> stack;
    u8* const base = stack.ptr()->data();
    writeU32(base + 0x00u, 1u);
    writeU32(base + 0x04u, 2u);
    callVoid(0x02de355cu, readGuestPtr(0x104640d8u), base + 0x00u, 0u, base + 0x04u);

    writeU32(base + 0x08u, 3u);
    writeU32(base + 0x0cu, 2u);
    callVoid(0x02de355cu, readGuestPtr(0x104640d8u), base + 0x08u, 0u, base + 0x0cu);

    if (callS32(0x02dbef38u, readGuestPtr(0x10464064u)) != 0 &&
        vcallAt<s32>(readPtr(self + 0x204u), 0x04u, 0x24u) == 3) {
        callVoid(0x032516acu, readGuestPtr(0x1046d618u));
        callVoid(0x02e403c0u, readGuestPtr(0x10467c80u));
    }

    u8* const soundMgr = readGuestPtr(0x10463804u);
    if (soundMgr != nullptr && vcallAt<s32>(readPtr(self + 0x204u), 0x04u, 0x24u) == 3) {
        for (s32 i = 0; i < 4; ++i) {
            callVoid(0x02a3a72cu, soundMgr, 0u, i);
        }
    }

    if (readU8(self + 0x555u) != 0u) {
        callVoid(0x02ec00f4u, readGuestPtr(0x10469978u));
    }
    writeU8(self + 0x556u, 0u);
    writeU8(self + 0x555u, 0u);

    if (readGuestU8(0x10463e6cu) == 0u && readU8(self + 0x6f1u) == 0u) {
        callVoid(0x02c29744u);
    }
    return 1u;
}

} // namespace uking::ui

BOTW_EXPORT(0x02f1e944, &uking::ui::initUiStaticStringsAndTable_02f1e944);
BOTW_EXPORT(0x02ed5608, &uking::ui::updateCompletionRateText_02ed5608);
BOTW_EXPORT(0x02f618b4, &uking::ui::registerUiMsgParamTypes_02f618b4);
BOTW_EXPORT(0x02b049bc, &uking::ui::computeActorBoneOffsetMtx_02b049bc);
BOTW_EXPORT(0x02d01e78, &uking::ui::updatePlayerMountFlags_02d01e78);
BOTW_EXPORT(0x02f08b00, &uking::ui::bindDyeShopLayoutPanes_02f08b00);
BOTW_EXPORT(0x02b88f80, &uking::ui::checkActorLinkMatchingTag_02b88f80);
BOTW_EXPORT(0x030a708c, &uking::ui::allocAlignedFromHeapBlock_030a708c);
BOTW_EXPORT(0x030eaff8, &uking::ui::initGlobalUiDefaults_030eaff8);
BOTW_EXPORT(0x02fea064, &uking::ui::populateShopArmorSlots_02fea064);
BOTW_EXPORT(0x02fd4848, &uking::ui::selectPauseOptionEntry_02fd4848);
BOTW_EXPORT(0x0303b7ac, &uking::ui::advanceCreditsScrollAnim_0303b7ac);
BOTW_EXPORT(0x02fdc3d8, &uking::ui::refreshPauseMenuStatus_02fdc3d8);
BOTW_EXPORT(0x02f0b1f8, &uking::ui::setColorSwatchLabel_02f0b1f8);
BOTW_EXPORT(0x0306d77c, &uking::ui::formatActorItemDisplayName_0306d77c);
BOTW_EXPORT(0x02dc8be8, &uking::ui::recordEnemyKillOrDamage_02dc8be8);
BOTW_EXPORT(0x02f32d9c, &uking::ui::pollMapCursorStateChange_02f32d9c);
BOTW_EXPORT(0x02d72240, &uking::ui::getSelectedWeaponTypeId_02d72240);
BOTW_EXPORT(0x02fee910, &uking::ui::refreshShopTabItems_02fee910);
BOTW_EXPORT(0x02ed0f24, &uking::ui::setBonusLabelText_02ed0f24);
BOTW_EXPORT(0x02e46550, &uking::ui::waitSaveSlotStorageReady_02e46550);
BOTW_EXPORT(0x02f35f90, &uking::ui::resetMapScreenState_02f35f90);
BOTW_EXPORT(0x0307b430, &uking::ui::isInputActionAvailable_0307b430);
BOTW_EXPORT(0x02f1b218, &uking::ui::bindEquipSlotPanes_02f1b218);
BOTW_EXPORT(0x02c2983c, &uking::ui::resetGameSceneState_02c2983c);
