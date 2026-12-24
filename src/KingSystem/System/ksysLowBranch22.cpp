#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kGhsArrayConstructAddr = 0x0420cbd8u;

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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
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

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeS8(u8* p, s8 v) { *p = static_cast<u8>(v); }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 signedWordToFloat(u32 word, f64 biasDouble) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(word ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
}

[[maybe_unused]] inline f32 unsignedWordToFloat(u32 word, f64 biasDouble) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(word);
    return static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
}

[[maybe_unused]] inline f32 ppcFsel(f32 cond, f32 nonNegVal, f32 negVal) {
    return (cond >= 0.0f) ? nonNegVal : negVal;
}

[[maybe_unused]] inline void initZeroPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initSafeString(u8* strObj, u32 strAddr) {
    writeU32(strObj + 0x00u, strAddr);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 bufSize, u32 innerVtbl,
                                                 u32 outerVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, innerVtbl);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, outerVtbl);
}

[[maybe_unused]] inline void initZeroHandle(u8* handleBuf) {
    writeU8(handleBuf + 0x00u, 0u);
    writeU32(handleBuf + 0x04u, 0u);
    writeU8(handleBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u8* getGuardedRtti(u32 guardAddr, u32 slotAddr, u32 rttiAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, rttiAddr);
    }
    return guestPtr(slotAddr);
}

[[maybe_unused]] inline void initColorParamBlock(u8* block) {
    callVoid(0x03acfe58u, block);
    writeU32(block + 0x08u, 0x102ff5d4u);
    u8* const vec = block + 0x0cu;
    const u32 cZero = readGuestU32(0x1027b338u);
    const u32 cOne = readGuestU32(0x1027b334u);
    writeU32(vec + 0x00u, cZero);
    writeU32(vec + 0x04u, cZero);
    writeU32(vec + 0x08u, cZero);
    writeU32(vec + 0x0cu, cOne);
}

[[maybe_unused]] inline f32 sampleMapChannel(const u8* self, const u8* pos, u32 shiftBits) {
    const f32 half = readGuestF32(0x102e906cu);
    const f32 zero = readGuestF32(0x102e9068u);
    const f32 one = readGuestF32(0x102e9158u);
    const f32 scale = readF32(self + 0x424u);

    f32 u = std::fmaf((readF32(pos) - readF32(self + 0x404u)) / scale, half, half);
    f32 v = std::fmaf((readF32(pos + 0x04u) - readF32(self + 0x40cu)) / scale, half, half);
    if (u < zero) {
        u += one;
    }
    if (one < u) {
        u -= one;
    }
    if (v < zero) {
        v += one;
    }
    if (one < v) {
        v -= one;
    }

    const f64 biasDouble = readGuestF64(0x102e9160u);
    const u32 dimU32 = readU32(self + 0x04u);
    const f32 dim = unsignedWordToFloat(dimU32, biasDouble);
    const f32 thresh = readGuestF32(0x102e9254u);

    const f32 fx = dim * u;
    const f32 fy = dim * v;
    const u32 ix = (fx < thresh)
                       ? static_cast<u32>(ppcFctiwz(static_cast<f64>(fx)))
                       : (static_cast<u32>(ppcFctiwz(static_cast<f64>(fx - thresh))) + 0x80000000u);
    const u32 iy = (fy < thresh)
                       ? static_cast<u32>(ppcFctiwz(static_cast<f64>(fy)))
                       : (static_cast<u32>(ppcFctiwz(static_cast<f64>(fy - thresh))) + 0x80000000u);

    botw::GuestLocal<std::array<u8, 12>> descBuf{};
    u8* const desc = descBuf.ptr()->data();
    const u32 baseOffset = readU32(self + 0x0cu);
    writeU32(desc + 0x00u, readU32(self + 0x08u));
    writeU32(desc + 0x04u, ix + iy * dimU32 + baseOffset);
    writeU32(desc + 0x08u, readU32(self + 0x10u));
    callVoid(0x03a4d724u, desc, 4u);

    const u32 pixelIdx = (ix + iy * readU32(self + 0x04u)) * 4u;
    const u32 rawWord = readU32(readPtr(self + 0x08u) + pixelIdx + readU32(self + 0x0cu));
    const u32 swapped = callU32(readGuestU32(0x102630ecu), rawWord);
    const u32 channelByte = (swapped >> shiftBits) & 0xffu;
    return unsignedWordToFloat(channelByte, biasDouble) / readGuestF32(0x102e9258u);
}

[[maybe_unused]] inline s32 countResolvedSlotsWithKey(const u8* self, u32 keyAddr) {
    s32 total = 0;
    const u8* const baseSlots = self + 0x08u;
    for (u32 idx = 0u; idx < 3u; ++idx) {
        const u8* const slot = baseSlots + idx * 0x0cu;
        if (callS32(0x0378da88u, slot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            u8* const handle = handleBuf.ptr()->data();
            initZeroHandle(handle);

            if (readS32(slot + 0x04u) == -1) {
                callVoid(0x031f9dc0u, handle, 0u);
            } else {
                u8* const lockObj = callPtr(0x0378d87cu, readU32(slot));
                u8* target = callPtr(0x0378d8dcu, readU32(slot), readU32(slot + 0x04u),
                                     readU8(slot + 0x08u));
                if (target != nullptr) {
                    u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102a22b0u);
                    if (vcallAt<s32>(target, 0xe8u, 0x0cu, rtti) == 0) {
                        target = nullptr;
                    }
                    callVoid(0x031f9dc0u, handle, target);
                }
                if (lockObj != nullptr) {
                    callVoid(0x030bb69cu, lockObj);
                }
            }
            total += callS32(0x0328c7f4u, handle, guestPtr(keyAddr));
            callVoid(0x031f9d70u, handle, 2u);
        }
    }
    return total;
}

[[maybe_unused]] inline u8* createShapeNodeCommon(u8* actor, u32 shapeDesc, u32 extra, u8* layerObj,
                                                  u32 guardAddr, u32 slotAddr, u32 resolveFnAddr,
                                                  u32 createFnAddr) {
    getGuardedRtti(guardAddr, slotAddr, 0x102ca34cu);
    u8* resolved = nullptr;
    if (actor != nullptr && vcallAt<s32>(actor, 0x00u, 0x0cu) != 0) {
        resolved = callPtr(resolveFnAddr, actor, extra);
    } else {
        resolved = callPtr(resolveFnAddr, 0u, extra);
    }
    u8* const node = callPtr(createFnAddr, resolved, 1u, shapeDesc, extra);
    writeU32(node + 0x50u, readU32(node + 0x50u) | 2u);
    const u32 flags = callU32(0x0348782cu, node);
    const u32 layerVal = (layerObj != nullptr) ? readU32(layerObj + 0x08u) : 0u;
    if ((readU32(node + 0x50u) & 1u) == 0u) {
        callVoid(0x03487248u, node, (layerVal << 16u) | (flags & 0xfc00ffffu));
    } else {
        callVoid(0x03487248u, node, (layerVal << 21u) | (flags & 0x801fffffu));
    }
    callVoid(0x03490710u, node, 0u, 0u);
    return node;
}

} // namespace

namespace ksys {

u32 resolveAndLoadSlot_03318868(u8* self, u8* outResult) {
    botw::GuestLocal<std::array<u8, 280>> stackBuf{};
    u8* const handle = stackBuf.ptr()->data();
    initZeroHandle(handle);

    writeU16(self + 0x180u, readU16(self + 0x180u) & 0xf9ffu);

    s32 found = 0;
    u32 foundSlot = 0u;
    if (readS32(self + 0x14u) == -1) {
        callVoid(0x031f9dc0u, handle, 0u);
        u8* const candidates = handle + 0x1cu;
        callVoid(kGhsArrayConstructAddr, candidates, 5u, 0x30u, 0x0331a470u);
        found = callS32(0x033184f0u, self, candidates, handle + 0x0cu);
        foundSlot = readU32(handle + 0x0cu);
    } else {
        u8* const lockObj = callPtr(0x0378d87cu, readU32(self + 0x10u));
        u8* target = callPtr(0x0378d8dcu, readU32(self + 0x10u), readU32(self + 0x14u),
                             readU8(self + 0x18u));
        if (target != nullptr) {
            getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102ae000u);
            if (vcallAt<s32>(target, 0xe8u, 0x0cu) == 0) {
                target = nullptr;
            }
            found = callS32(0x031f9dc0u, handle, target);
        }
        if (lockObj != nullptr) {
            callVoid(0x030bb69cu, lockObj);
        }
        if (found != 0 && readS32(self + 0x88u) >= 0) {
            writeU32(outResult, callU32(0x032efa60u, handle));
            const u32 cachedSlot = readU32(self + 0x88u);
            callVoid(0x031f9d70u, handle, 2u);
            return cachedSlot;
        }
        u8* const candidates = handle + 0x1cu;
        callVoid(kGhsArrayConstructAddr, candidates, 5u, 0x30u, 0x0331a470u);
        found = callS32(0x033184f0u, self, candidates, handle + 0x0cu);
        foundSlot = readU32(handle + 0x0cu);
    }

    if (found == 0) {
        if (readS32(self + 0x88u) >= 0) {
            writeU32(self + 0x88u, 0xffffffffu);
        }
        writeU16(self + 0x180u, readU16(self + 0x180u) | 0x400u);
        writeU32(outResult, 1u);
        callVoid(0x031f9d70u, handle, 2u);
        return 0xffffffffu;
    }

    u8* candidateEntry = handle + 0x1cu;
    u16 flags = readU16(self + 0x180u);
    writeU32(self + 0x88u, foundSlot);
    u8* const mgr = readGuestPtr(0x1046d5b0u);

    if ((flags & 1u) != 0u) {
        const u32 actorId = readU32(self + 0x130u);
        const u32 mgrFlags = readU32(mgr + 0x730u);
        if (((mgrFlags >> 18u) & 1u) == 0u) {
            if (((mgrFlags >> 15u) & 1u) == 1u || actorId == 0xffffffffu) {
                if ((actorId >> 24u) == readU32(mgr + 0x740u) && readU8(mgr + 0x716u) == 0u) {
                    const s32 status =
                        callS32(0x03210a70u, readPtr(readPtr(mgr + 0x70cu)), foundSlot,
                                actorId & 0x00ffffffu, readU8(mgr + 0x714u), 0u);
                    if (status != 0 && readU8(mgr + 0x715u) != 0u) {
                        callVoid(0x03210a70u, readPtr(readPtr(mgr + 0x710u)), foundSlot,
                                 actorId & 0x00ffffffu, readU8(mgr + 0x714u), 0u);
                    }
                }
            } else if (readU8(mgr + 0x716u) == 0u) {
                const s32 status = callS32(0x03210a70u, readPtr(readPtr(mgr + 0x70cu)), foundSlot,
                                           actorId, readU8(mgr + 0x714u), 0u);
                if (status != 0 && readU8(mgr + 0x715u) != 0u) {
                    callVoid(0x03210a70u, readPtr(readPtr(mgr + 0x710u)), foundSlot, actorId,
                             readU8(mgr + 0x714u), 0u);
                }
            }
            flags = readU16(self + 0x180u);
            foundSlot = readU32(handle + 0x0cu);
        }
    }

    writeU16(self + 0x180u, flags | 0x200u);
    if (foundSlot < 5u) {
        candidateEntry += foundSlot * 0x30u;
    }
    writeU32(outResult, callU32(0x0310de2cu, readGuestU32(0x1046ca84u), readU32(candidateEntry)));
    const u32 resultSlot = readU32(self + 0x88u);
    callVoid(0x031f9d70u, handle, 2u);
    return resultSlot;
}

void initDebugMonitor_0353a608(u8* heap) {
    u8* const mgr = readGuestPtr(0x1046c8f4u);
    if (mgr == nullptr) {
        return;
    }

    const u32 count = readU32(mgr + 0x2cu);
    botw::GuestLocal<std::array<u8, 24>> strPair{};
    u8* const localBase = strPair.ptr()->data();
    initSafeString(localBase + 0x00u, 0x102db5b0u);
    if (count != callU32(0x030b7cdcu, mgr, localBase + 0x00u)) {
        return;
    }

    u8* const obj = callPtr(0x0308e5a0u, 0x254u, heap, 4u);
    if (obj == nullptr) {
        initSafeString(localBase + 0x08u, 0x102db5b0u);
        callVoid(0x037fbbf4u, nullptr, localBase + 0x08u);
        return;
    }

    u8* const node = obj + 0x10u;
    if (node != nullptr) {
        writeU32(obj + 0x04u, 0u);
        writePtr(obj + 0x08u, obj);
        writeU32(obj + 0x00u, 0u);
        writeU32(obj + 0x0cu, 0u);
    }
    callVoid(0x030a594cu, node);
    writeU32(obj + 0x4cu, 0x1027a5dcu);
    writeU32(obj + 0x1cu, 0x1027a614u);

    initFixedSafeString(obj + 0x20u, 0x20u, 0x102db094u, 0x102db0c4u);

    writeU32(obj + 0x4cu, 0x1027a624u);
    writeU32(obj + 0x1cu, 0x1027a664u);

    writeU32(obj + 0x54u, 0u);
    writeU32(obj + 0x50u, readGuestU32(0x102db510u));
    writeU32(obj + 0x1cu, 0x102db11cu);
    writeU32(obj + 0x4cu, 0x102db470u);

    writeU32(obj + 0x4cu, 0x102db4c0u);
    writeU32(obj + 0x1cu, 0x102db13cu);

    u8* const sub = obj + 0x58u;
    callVoid(0x030b70fcu, sub);
    initSafeString(localBase + 0x10u, 0x102db194u);
    callVoid(0x03ad3140u, sub + 0x14u, localBase + 0x10u, 0u);
    writeU32(sub + 0x00u, 0x102db5c4u);
    writeU32(sub + 0x34u, 0x102db5f4u);
    initZeroPair(sub + 0x1a0u);
    callVoid(0x03ad417cu, sub + 0x1a8u);
    writeU32(sub + 0x1ccu, 0u);
    writeU32(sub + 0x1c8u, 0x102db428u);
    initZeroPair(sub + 0x1d0u);
    callVoid(0x03ad417cu, sub + 0x1d8u);
    writeU32(sub + 0x1f8u, 0x102db428u);

    initSafeString(localBase + 0x08u, 0x102db5b0u);
    callVoid(0x037fbbf4u, obj, localBase + 0x08u);
}

u8* constructSoundRootObj_038a87a8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x1bb8u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x10330adcu);
    u8* const inner = self + 0x04u;
    callVoid(0x03b26d6cu, inner);
    if (toGuestAddr(inner) + 0x238u == 0u) {
        callVoid(0x0308e578u, 0x0cu);
    }
    if (toGuestAddr(inner) + 0x244u == 0u) {
        callVoid(0x0308e578u, 0x0cu);
    }
    const u32 defaultVal = readGuestU32(0x103308b8u);
    writeU32(inner + 0x258u, 0u);
    writeU32(inner + 0x254u, defaultVal);
    writeU32(inner + 0x250u, defaultVal);
    writeU32(inner + 0x25cu, defaultVal);

    writeU32(self + 0x274u, 0u);
    writeU32(self + 0x26cu, 0u);
    writeU32(self + 0x270u, 0u);
    writeU32(self + 0x268u, 0u);
    writeU32(self + 0x264u, 0u);

    callVoid(0x04211384u, self + 0x278u, 0x6cu);
    callVoid(kGhsArrayConstructAddr, self + 0x278u, 3u, 0x24u, 0x03999a04u);
    callVoid(0x0399cb8cu, self + 0x2e4u);
    callVoid(0x0399e428u, self + 0x30cu);
    callVoid(0x04211384u, self + 0x318u, 0x810u);
    callVoid(kGhsArrayConstructAddr, self + 0x318u, 3u, 0x2b0u, 0x038ad2c4u);
    callVoid(0x03bf6194u, self + 0xb28u);
    callVoid(0x04211384u, self + 0xb3cu, 0x1000u);

    writeU32(self + 0x1b3cu, 0u);
    initZeroPair(self + 0x1b40u);
    initZeroPair(self + 0x1b48u);
    writeU8(self + 0x1b50u, 0u);
    writeU32(self + 0x1b54u, 0u);

    u8* const delegate = self + 0x1b58u;
    writePtr(delegate + 0x04u, self);
    writeU32(delegate + 0x00u, 0x10330864u);
    writeU32(delegate + 0x08u, 0x0000ffffu);
    writeU32(delegate + 0x0cu, 0x038ac1e0u);
    writeU32(delegate + 0x00u, 0x1033087cu);

    callVoid(kGhsArrayConstructAddr, self + 0x1b68u, 2u, 0x0cu, 0x038ad3e0u);
    callVoid(kGhsArrayConstructAddr, self + 0x1b80u, 3u, 0x08u, 0x038ad1bcu);
    callVoid(kGhsArrayConstructAddr, self + 0x1b98u, 3u, 0x08u, 0x038ad1fcu);
    initZeroPair(self + 0x1bb0u);
    return self;
}

u8* constructActorLinkSubObj_031cf5fc(u8* self, u32 val_0, u32 val_1, u32 val_2) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x118u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x114u, 0x102917f4u);
    initFixedSafeString(self + 0x14u, 0x40u, 0x1029143cu, 0x1029146cu);
    initFixedSafeString(self + 0x60u, 0x80u, 0x102914a4u, 0x102914d4u);
    initFixedSafeString(self + 0xecu, 0x10u, 0x1029150cu, 0x1029153cu);
    writeU32(self + 0x10cu, 0u);

    u8* const sub = callPtr(0x031ce7f8u, self);
    callVoid(0x031ce858u, sub, 8u);
    callVoid(0x031cf3d4u, self, val_0, val_1, val_2);
    return self;
}

void updateAudioVoiceState_03409478(u8* self) {
    callVoid(0x030bb668u, self + 0xbdcu);

    const s8 pendingA = readS8(self + 0xc19u);
    if (pendingA != -1) {
        writeS8(self + 0xc1au, pendingA);
        callVoid(0x03408b48u, self);
        writeU8(self + 0xc19u, 0xffu);
    }

    const s8 pendingB = readS8(self + 0xc1bu);
    if (pendingB != -1) {
        const s8 prevMode = readS8(self + 0xc1cu);
        writeS8(self + 0xc1cu, pendingB);
        u8* const voiceCfg = readPtr(self + 0x84cu);
        writeU16(voiceCfg + 0x0au, readU16(voiceCfg + 0x0au) & 0xff7fu);

        const u8 curMode = readU8(self + 0xc1cu);
        u32 modeArg = 0u;
        if (curMode < 3u) {
            if (curMode == 0u) {
                writeU32(self + 0x15cu, readU32(self + 0x15cu) | 8u);
                if (prevMode == 2 || prevMode == 5) {
                    writeU16(self + 0xc54u, 0u);
                }
            } else if (curMode == 1u) {
                modeArg = 1u;
            } else {
                writeU32(self + 0x15cu, readU32(self + 0x15cu) | 1u);
                u8* const cfg = readPtr(self + 0x84cu);
                writeU16(cfg + 0x0au, readU16(cfg + 0x0au) | 0x80u);
            }
        } else if (curMode < 4u) {
            modeArg = 2u;
        } else if (curMode == 4u) {
            modeArg = 3u;
        } else if (curMode == 5u) {
            writeU32(self + 0x15cu, readU32(self + 0x15cu) | 8u);
            u8* const cfg = readPtr(self + 0x84cu);
            writeU16(cfg + 0x0au, readU16(cfg + 0x0au) | 0x80u);
        }

        u8* const audioNode = readPtr(self + 0x1f4u);
        if (audioNode != nullptr) {
            u32 actorHandle = 0u;
            if (readU32(self + 0xbcu) != 0u) {
                actorHandle = readU32(readPtr(self + 0xc4u));
            }
            const u32 sysArg = callU32(0x033ef448u, readGuestU32(0x1046f37cu));
            callVoid(0x038b3290u, audioNode, modeArg, sysArg, actorHandle);
        }
        writeU8(self + 0xc1bu, 0xffu);
    }

    callVoid(0x030bb69cu, self + 0xbdcu);
    const u16 timer = readU16(self + 0xc54u);
    if (timer != 0u) {
        writeU16(self + 0xc54u, static_cast<u16>(timer - 1u));
    }
    u8* const subObj = readPtr(self + 0x1f0u);
    if (subObj != nullptr) {
        callVoid(0x033f010cu, subObj);
        callVoid(0x033efe80u, readPtr(self + 0x1f0u));
    }

    if (((readU32(self + 0x164u) >> 1u) & 1u) == 0u) {
        if (readPtr(self + 0x870u) == self + 0x874u) {
            callVoid(0x03409450u, self);
        }
    } else if (readPtr(self + 0x870u) == nullptr) {
        callVoid(0x0340942cu, self, self + 0x874u);
        writeU32(self + 0x8b0u, 1u);
        writeU32(self + 0x8b4u, 0u);
    }
    writeU32(self + 0x160u, readU32(self + 0x160u) & 0xffbfffffu);
}

void updateActorTriggerState_03564640(u8* self) {
    if (readU8(self + 0x666eu) == 0u || readU8(self + 0x666fu) == 0u) {
        return;
    }

    if ((readU32(self + 0x04u) != 0u || readU8(self + 0x08u) != 0u) &&
        callS32(0x0378c788u, self + 0x04u) != 0) {
        u8* const actor = callPtr(0x0378c87cu, self + 0x04u);
        writePtr(self + 0x0cu, actor);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x80u);
        callVoid(0x0378c980u, self + 0x04u);
    }

    if (readPtr(self + 0x0cu) == nullptr) {
        return;
    }

    if (callS32(0x03560d5cu, self, self + 0x4448u) == 0) {
        writeU32(self + 0x4448u, readGuestU32(0x10549dd0u));
        writeU32(self + 0x444cu, readGuestU32(0x10549dd4u));
        writeU32(self + 0x4450u, readGuestU32(0x10549dd8u));
    }

    u8* const globalMgr = readGuestPtr(0x1046d688u);
    if (globalMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyStr{};
        initSafeString(keyStr.ptr()->data(), 0x102e2eb8u);
        writeU32(self + 0x673cu, callU32(0x032965b8u, globalMgr, keyStr.ptr()->data()));
    }

    s32 counter = 0;
    bool hasCounter = false;
    if (readU8(self + 0x666cu) == 0u) {
        counter = readS32(self + 0x4460u);
        if (counter == 0) {
            if (readU8(self + 0x666du) == 0u) {
                callVoid(0x03561cf8u, self);
            } else {
                callVoid(0x03561734u, self);
            }
            counter = readS32(self + 0x4460u);
            hasCounter = (counter != 0);
        } else {
            hasCounter = true;
        }
    } else if (callS32(0x03560dd4u, self) == 0) {
        counter = readS32(self + 0x4460u);
        writeU8(self + 0x6671u, 1u);
        hasCounter = (counter != 0);
    } else if (readU8(self + 0x6671u) == 0u) {
        botw::GuestLocal<std::array<u8, 4>> flagBuf{};
        writeU8(flagBuf.ptr()->data(), 0u);
        if (callS32(0x03561608u, self, flagBuf.ptr()->data()) == 0) {
            counter = readS32(self + 0x4460u);
        } else {
            writeU8(self + 0x666cu, 0u);
            writeU8(self + 0x6670u, 1u);
            if (readU8(flagBuf.ptr()->data()) == 0u) {
                writeU8(self + 0x666du, 0u);
            } else {
                callVoid(0x035605b8u, self);
            }
            counter = readS32(self + 0x4460u);
        }
        hasCounter = (counter != 0);
    } else {
        counter = readS32(self + 0x4460u);
        writeU8(self + 0x6671u, 0u);
        hasCounter = (counter != 0);
    }

    if (hasCounter) {
        writeS32(self + 0x4460u, counter - 1);
    }

    if (readU8(self + 0x6670u) != 0u) {
        callVoid(0x03562f48u, self);
        writeU8(self + 0x6670u, 0u);
    }

    callVoid(0x035640f0u, self);
    callVoid(0x035643acu, self);
    u8* const tailObj = readPtr(self + 0x725cu);
    if (tailObj != nullptr) {
        callVoid(0x0357fcf8u, tailObj);
    }
    callVoid(0x035803b8u, self + 0x71e4u);
}

u8* createEnvParamObj_035dd1a8(u32 owner, u8* heap) {
    u8* const obj = callPtr(0x0308e5a0u, 0x160u, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    writeU32(obj + 0x04u, owner);
    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x48u, 0x102ee468u);
    callVoid(0x03ad4ed0u, obj + 0x08u);
    writeU32(obj + 0x20u, 0x102eda58u);
    callVoid(0x03ad417cu, obj + 0x24u);
    writeU32(obj + 0x44u, 0x102eda10u);

    writeU32(obj + 0x48u, 0x102ee540u);
    callVoid(0x035e0dc8u, obj + 0x4cu);

    callVoid(0x03acfe58u, obj + 0xa0u);
    writeU32(obj + 0xa8u, 0x102ed860u);

    writeU32(obj + 0x48u, 0x102ee6c0u);

    static constexpr std::array<u32, 8> kParamOffsets = {
        0xb0u, 0xc0u, 0xd8u, 0xf0u, 0x108u, 0x120u, 0x130u, 0x148u,
    };
    static constexpr std::array<u32, 8> kParamVtbls = {
        0x102ed860u, 0x102ed980u, 0x102ed980u, 0x102ed980u,
        0x102ed980u, 0x102ed860u, 0x102ed980u, 0x102ed980u,
    };
    for (u32 i = 0u; i < 8u; ++i) {
        u8* const param = obj + kParamOffsets[i];
        callVoid(0x03acfe58u, param);
        writeU32(param + 0x08u, kParamVtbls[i]);
    }
    return obj;
}

u8* constructColorParamBlock_0364d0f8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xa0u)) == nullptr) {
        return nullptr;
    }

    initColorParamBlock(self + 0x00u);
    callVoid(0x03acfe58u, self + 0x1cu);
    writeU32(self + 0x24u, 0x102ff544u);

    initColorParamBlock(self + 0x2cu);
    callVoid(0x03acfe58u, self + 0x48u);
    writeU32(self + 0x50u, 0x102ff544u);

    initColorParamBlock(self + 0x58u);
    callVoid(0x03acfe58u, self + 0x74u);
    writeU32(self + 0x7cu, 0x102ff544u);

    initColorParamBlock(self + 0x84u);
    return self;
}

void unpackCellBounds_03924498(const u8* packed, u8* outBounds) {
    const f64 biasS = readGuestF64(0x10339430u);
    const f64 biasU = readGuestF64(0x103394c0u);
    const f32 denom = readGuestF32(0x103394a4u);
    const f32 scale = readGuestF32(0x103394b8u);
    const f32 yOffset = ((readU8(packed + 0x0cu) & 0x0cu) == 0u) ? readGuestF32(0x103393c8u)
                                                                 : readGuestF32(0x103394d4u);

    const s32 x0 = static_cast<s32>(readS16(packed + 0x00u));
    const u32 y0Raw = static_cast<u32>(readU16(packed + 0x02u));
    const s32 z0 = static_cast<s32>(readS16(packed + 0x04u));
    const u32 y1Raw = static_cast<u32>(readU16(packed + 0x06u));

    const f32 fx0 = signedWordToFloat(static_cast<u32>(x0), biasS);
    const f32 fx1 = signedWordToFloat(static_cast<u32>(x0 + 10), biasS);
    const f32 fy0 = (unsignedWordToFloat(y0Raw, biasU) / denom) * scale;
    const f32 fy1 = std::fmaf(unsignedWordToFloat(y1Raw, biasU) / denom, scale, yOffset);
    const f32 fz0 = signedWordToFloat(static_cast<u32>(z0), biasS);
    const f32 fz1 = signedWordToFloat(static_cast<u32>(z0 + 10), biasS);

    if (fx0 < fx1) {
        writeF32(outBounds + 0x0cu, fx1);
        writeF32(outBounds + 0x00u, fx0);
    } else {
        writeF32(outBounds + 0x0cu, fx0);
        writeF32(outBounds + 0x00u, fx1);
    }

    if (fy1 <= fy0) {
        writeF32(outBounds + 0x10u, fy0);
        writeF32(outBounds + 0x04u, fy1);
    } else {
        writeF32(outBounds + 0x10u, fy1);
        writeF32(outBounds + 0x04u, fy0);
    }

    if (fz0 < fz1) {
        writeF32(outBounds + 0x14u, fz1);
        writeF32(outBounds + 0x08u, fz0);
    } else {
        writeF32(outBounds + 0x08u, fz1);
        writeF32(outBounds + 0x14u, fz0);
    }
}

u8* constructSlotArrayHolder_0331f61c(u8* self, u8* name, s32 count, u8* items) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x2d8u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x38u, 0x102af228u);
    initFixedSafeString(self, 0x20u, 0x102af240u, 0x102af270u);
    writePtr(self + 0x2cu, name);
    writeU32(self + 0x30u, kSafeStringVtblAddr);
    writeU32(self + 0x34u, 0u);

    writeU32(self + 0x38u, 0x102af370u);
    initZeroPair(self + 0x3cu);
    callVoid(0x04211384u, self + 0x44u, 0x280u);
    callVoid(kGhsArrayConstructAddr, self + 0x44u, 10u, 0x40u, 0x033211acu);
    initZeroPair(self + 0x2c4u);
    initZeroPair(self + 0x2ccu);
    writeU8(self + 0x2d4u, 0u);

    if (count > 0) {
        if (count > 0x10) {
            count = 0x10;
        }
        if (items != nullptr) {
            writePtr(self + 0x2c8u, items);
            writeS32(self + 0x2c4u, count);
        }
    }
    return self;
}

void collectStateMasks_03330284(u8* outMasks) {
    static constexpr std::array<u32, 5> kKeys = {0u, 2u, 8u, 9u, 12u};
    for (const u32 keyVal : kKeys) {
        botw::GuestLocal<botw::be<u32>> idxKey(keyVal);
        const u32 idx = callU32(0x0332ebe4u, idxKey.ptr());
        botw::GuestLocal<botw::be<u32>> maskKey(keyVal);
        const u32 mask = callU32(0x0332ec0cu, maskKey.ptr());
        u8* const slot = (idx < 2u) ? (outMasks + idx * 8u) : outMasks;
        writeU32(slot, readU32(slot) | mask);
    }
}

u8* initTextureStridePair_036fac4c(u8* self, u32 fmt, u32 width, u32 height, u32 mode) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 8u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x04211384u, self, 8u);
    const u32 texFmt = callU32(0x036f226cu, fmt);
    botw::GuestLocal<std::array<u8, 192>> tempSurf{};
    callVoid(0x03a7e38cu, tempSurf.ptr()->data());

    const u32 aaMode = (mode == 0u) ? 0u : ((mode == 2u) ? 2u : 1u);
    writeU32(self + 0x00u, callU32(0x03a819bcu, 1u, texFmt, width, width, 1u, 1u, aaMode));

    const u32 aaMode2 = (mode == 0u) ? 0u : ((mode == 2u) ? 2u : 1u);
    const s32 sizeTotal = callS32(0x03a819bcu, 1u, texFmt, width, width, 1u, height, aaMode2);
    const s32 sizeHead = callS32(0x03a819bcu, 1u, texFmt, width, width, 1u, 1u, aaMode2);
    writeS32(self + 0x04u, sizeTotal - sizeHead);

    writeU32(self + 0x00u, callU32(0x030ab7a4u, readU32(self + 0x00u), 4u));
    writeU32(self + 0x04u, callU32(0x030ab7a4u, readU32(self + 0x04u), 4u));
    return self;
}

void updateSlotDisplayParams_036c57c8(u8* self) {
    const u32 count = readU32(self + 0x5320u);
    if (count == 0u) {
        return;
    }

    const u32 c0 = readGuestU32(0x10305d90u);
    const u32 c1 = readGuestU32(0x10305d94u);
    const u32 c2 = readGuestU32(0x10306218u);
    const u32 c3 = readGuestU32(0x10306228u);
    const u32 c4 = readGuestU32(0x1030622cu);
    const u32 c5 = readGuestU32(0x10306230u);
    const u32 c6 = readGuestU32(0x10306234u);
    const f64 biasS = readGuestF64(0x10306238u);

    for (u32 idx = 0u; idx < readU32(self + 0x5320u); ++idx) {
        u8* const entry =
            (idx < readU32(self + 0x5318u)) ? (readPtr(self + 0x531cu) + idx * 100u) : nullptr;
        if (readU32(entry + 0x0cu) == 0u) {
            writeU32(entry + 0x14u, 0x8du);
            writeU32(entry + 0x18u, 0x8du);
            writeU32(entry + 0x1cu, c1);
            continue;
        }

        const u32 kind = readU32(entry + 0x10u);
        if (kind < 3u) {
            if (kind == 0u) {
                writeU32(entry + 0x1cu, c4);
                writeU32(entry + 0x14u, 0x78u);
                writeU32(entry + 0x18u, 0x8du);
                writeU32(entry + 0x20u, c4);
            } else if (kind == 1u) {
                writeU32(entry + 0x1cu, c3);
                writeU32(entry + 0x14u, 0x79u);
                writeU32(entry + 0x18u, 0x8du);
                writeU32(entry + 0x20u, c3);
            } else {
                writeU32(entry + 0x1cu, c5);
                writeU32(entry + 0x14u, 0x7au);
                writeU32(entry + 0x18u, 0x8du);
                writeU32(entry + 0x20u, c3);
            }
        } else if (kind < 4u) {
            writeU32(entry + 0x1cu, c2);
            writeU32(entry + 0x14u, 0x7au);
            writeU32(entry + 0x18u, 0x78u);
            writeU32(entry + 0x20u, c3);
        } else if (kind == 4u) {
            writeU32(entry + 0x1cu, c0);
            writeU32(entry + 0x14u, 0x7au);
            writeU32(entry + 0x18u, 0x78u);
            writeU32(entry + 0x20u, c3);
        } else if (kind == 5u) {
            writeU32(entry + 0x1cu, c6);
            writeU32(entry + 0x20u, c3);
            writeU32(entry + 0x14u, 0x7bu);
            writeU32(entry + 0x18u, 0x78u);
        } else {
            const u32 shift = (kind - 5u) & 0x3fu;
            const u32 pow2 = (shift < 32u) ? (2u << shift) : 0u;
            writeU32(entry + 0x14u, 0x7bu);
            writeU32(entry + 0x18u, 0x78u);
            writeF32(entry + 0x1cu, signedWordToFloat(pow2, biasS));
            writeU32(entry + 0x20u, c3);
        }
    }
}

u32 tryCopyResolvedVector_031768a0(const u8* self, u8* outVec) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (readS32(self + 0x08u) == -1) {
        callVoid(0x031f9dc0u, handle, 0u);
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    s32 ok = 0;
    u8* const lockObj = callPtr(0x0378d87cu, readU32(self + 0x04u));
    u8* target =
        callPtr(0x0378d8dcu, readU32(self + 0x04u), readU32(self + 0x08u), readU8(self + 0x0cu));
    if (target != nullptr) {
        getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x1028aeacu);
        if (vcallAt<s32>(target, 0xe8u, 0x0cu) == 0) {
            target = nullptr;
        }
        ok = callS32(0x031f9dc0u, handle, target);
    }
    if (lockObj != nullptr) {
        callVoid(0x030bb69cu, lockObj);
    }
    if (ok == 0) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    const u8* const vecSrc = callPtr(0x030e4334u, handle);
    writeU32(outVec + 0x00u, readU32(vecSrc + 0x00u));
    writeU32(outVec + 0x04u, readU32(vecSrc + 0x04u));
    writeU32(outVec + 0x08u, readU32(vecSrc + 0x08u));
    callVoid(0x031f9d70u, handle, 2u);
    return 1u;
}

s32 countResolvedSlotsA_03290df8(const u8* self) {
    return countResolvedSlotsWithKey(self, 0x1054cc48u);
}

s32 countResolvedSlotsB_03291110(const u8* self) {
    return countResolvedSlotsWithKey(self, 0x1054ccc0u);
}

s32 countResolvedSlotsC_032915dc(const u8* self) {
    return countResolvedSlotsWithKey(self, 0x1054cc68u);
}

s32 countResolvedSlotsD_032918f4(const u8* self) {
    return countResolvedSlotsWithKey(self, 0x1054cc78u);
}

s32 countResolvedSlotsE_03291d88(const u8* self) {
    return countResolvedSlotsWithKey(self, 0x1054cc88u);
}

s32 countResolvedSlotsF_032920a0(const u8* self) {
    return countResolvedSlotsWithKey(self, 0x1054cc98u);
}

u32 releaseThreadEntry_03800d98(u8* self, u8* threadHandle, s32 keepHandle) {
    u32 released = 0u;
    callVoid(0x030bb668u, self + 0x74u);

    if (threadHandle == nullptr) {
        threadHandle = callPtr(0x0434c488u, readPtr(readGuestPtr(0x1046c920u) + 0x60u));
    }

    if (readU32(self + 0x14u) != 0u) {
        callVoid(0x037fed84u, self, 0u, 0u, 0u, 0u);
        callVoid(0x037fed84u, self, 1u, 0u, 0u, 0u);
    }

    botw::GuestLocal<std::array<u8, 12>> keyBuf{};
    u8* const key = keyBuf.ptr()->data();
    writeU32(key + 0x00u, 0u);
    writePtr(key + 0x04u, threadHandle);
    writeU32(key + 0x08u, 0u);

    const s32 count = readS32(self + 0x68u);
    u8* const table = readPtr(self + 0x70u);
    for (s32 i = 0; i < count; ++i) {
        u8* const candidate = readPtr(table + static_cast<u32>(i) * 4u);
        if (callS32(0x03800a1cu, candidate, key) == 0) {
            u8* const found = readPtr(table + static_cast<u32>(i) * 4u);
            if (found != nullptr) {
                callVoid(0x03800ce0u, self, readPtr(found), found + 0x08u, keepHandle);
                if (keepHandle == 0) {
                    u8* const ptr = readPtr(found);
                    u8* cleared = nullptr;
                    if (ptr != nullptr) {
                        cleared = callPtr(0x03f92178u, ptr);
                    }
                    writeU32(found + 0x04u, 0u);
                    writePtr(found, cleared);
                    writeU32(found + 0x08u, 0u);
                }
                released = 1u;
            }
            break;
        }
    }

    if (readU32(self + 0x14u) != 0u) {
        callVoid(0x037fef40u, self, 1u, 0u, 0u, 0u);
        callVoid(0x037fef40u, self, 0u, 0u, 0u, 0u);
    }
    callVoid(0x030bb69cu, self + 0x74u);
    return released;
}

u8* createClothBoneBinding_03362fcc(u8* self, u8* heap) {
    botw::GuestLocal<std::array<u8, 32>> strBuf{};
    u8* const base = strBuf.ptr()->data();

    initSafeString(base + 0x00u, 0x102b5114u);
    u8* const modelObj = callPtr(0x034bcbbcu, self, base + 0x00u);
    if (modelObj == nullptr) {
        return nullptr;
    }

    u8* const binding = callPtr(0x0308e5a0u, 0x60u, heap, 4u);
    if (binding == nullptr) {
        return nullptr;
    }

    initSafeString(base + 0x08u, 0x102b511cu);
    initSafeString(base + 0x10u, 0x102b510cu);
    const s32 idxA = callS32(0x034bc874u, self, base + 0x10u);
    u8* valA = nullptr;
    if (idxA >= 0 && static_cast<u32>(idxA) < readU32(self + 0x3cu)) {
        valA = readPtr(readPtr(self + 0x44u) + static_cast<u32>(idxA) * 4u);
    }

    initSafeString(base + 0x18u, 0x102b511cu);
    const s32 idxB = callS32(0x034bc978u, self, base + 0x18u);
    u8* valB = nullptr;
    if (idxB >= 0 && static_cast<u32>(idxB) < readU32(self + 0x30u)) {
        valB = readPtr(readPtr(self + 0x38u) + static_cast<u32>(idxB) * 4u);
    }

    const u32 boneId = callU32(0x034a9a10u, modelObj, base + 0x08u);
    return callPtr(0x03362e84u, binding, boneId, valA, valB, readU32(self + 0x50u));
}

u8* createShapeBoxNode_03496df0(u8* actor, u32 shapeDesc, u32 extra, u8* layerObj) {
    return createShapeNodeCommon(actor, shapeDesc, extra, layerObj, 0x104871f8u, 0x104871f4u,
                                 0x034acb24u, 0x03493ce0u);
}

u8* createShapeSphereNode_03497860(u8* actor, u32 shapeDesc, u32 extra, u8* layerObj) {
    return createShapeNodeCommon(actor, shapeDesc, extra, layerObj, 0x10493ca8u, 0x10493cb0u,
                                 0x034afeb8u, 0x03494990u);
}

u8* createShapeCylinderNode_03498bf4(u8* actor, u32 shapeDesc, u32 extra, u8* layerObj) {
    return createShapeNodeCommon(actor, shapeDesc, extra, layerObj, 0x10486cb8u, 0x10493cb8u,
                                 0x034ad688u, 0x034962f0u);
}

void updateAudioProfileStats_036accdc(u8* self) {
    u8* mgr = readGuestPtr(0x1047bf14u);
    u8* sub = readPtr(mgr + 0x2c0u);
    u32 divisor = 0x400u;

    if (readPtr(readPtr(sub + 0x4a4cu) + 0x08u) == nullptr) {
        u8* const profileList = readPtr(mgr + 0x940u);
        if (profileList != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> foundOut{};
            callVoid(0x036b8534u, profileList + 0x58u, foundOut.ptr()->data(),
                     guestPtr(0x103051a8u));
            u8* const foundObj = readPtr(foundOut.ptr()->data());
            if (foundObj != nullptr) {
                const f64 secs = callF64(0x04211484u, readGuestU64(0x1054ab18u));
                const u64 ticks = callU64(0x04211720u, readGuestF64(0x103051a0u) * secs);
                writeU64(foundObj + 0x20u, ticks);
                if (readU8(foundOut.ptr()->data() + 0x04u) != 0u) {
                    writeU8(foundObj + 0x2cu, 1u);
                }
            }
            sub = readPtr(readGuestPtr(0x1047bf14u) + 0x2c0u);
        }
    } else {
        vcallAt<void>(readPtr(sub + 0x4a4cu) + 0x08u, 0x04u, 0x64u, 0u);
        divisor = callU32(0x036ea0fcu);
        sub = readPtr(readGuestPtr(0x1047bf14u) + 0x2c0u);
    }

    const u32 count = readU32(readPtr(sub + 0x4a4cu) + 0x618u);
    if (count == 0u) {
        return;
    }

    const f32 scale = unsignedWordToFloat(divisor, readGuestF64(0x10305178u));
    for (u32 i = 0u; i < count; ++i) {
        u8* const entry = self + 0xc0u + i * 0x18u;
        u8* const srcArray =
            readPtr(readPtr(readPtr(readGuestPtr(0x1047bf14u) + 0x2c0u) + 0x4a4cu) + 0x628u);
        writeU32(entry, readU32(srcArray + 0x08u + i * 4u));
        const f32 valA = readF32(entry + 0x08u);
        const f32 valB = readF32(entry + 0x04u);
        const f32 chosen = ppcFsel(valA - valB, valA, valB);
        writeF32(entry + 0x14u, scale * chosen);
    }
}

s32 countResolvedSlotsDirect_03291a80(const u8* self) {
    s32 total = 0;
    const u8* const baseSlots = self + 0x08u;
    for (u32 idx = 0u; idx < 3u; ++idx) {
        const u8* const slot = baseSlots + idx * 0x0cu;
        if (callS32(0x0378da88u, slot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            u8* const handle = handleBuf.ptr()->data();
            initZeroHandle(handle);

            if (readS32(slot + 0x04u) == -1) {
                callVoid(0x031f9dc0u, handle, 0u);
            } else {
                u8* const lockObj = callPtr(0x0378d87cu, readU32(slot));
                u8* target = callPtr(0x0378d8dcu, readU32(slot), readU32(slot + 0x04u),
                                     readU8(slot + 0x08u));
                if (target != nullptr) {
                    u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102a22b0u);
                    if (vcallAt<s32>(target, 0xe8u, 0x0cu, rtti) == 0) {
                        target = nullptr;
                    }
                    callVoid(0x031f9dc0u, handle, target);
                }
                if (lockObj != nullptr) {
                    callVoid(0x030bb69cu, lockObj);
                }
            }
            total += callS32(0x0328b8c8u, handle);
            callVoid(0x031f9d70u, handle, 2u);
        }
    }
    return total;
}

u32 applyBoneOffsetTransform_03129258(u32 unused, u8* actor, u8* srcObj, u8* mtx, u32 param) {
    (void)unused;
    getGuardedRtti(0x1048731cu, 0x10489ac8u, 0x102841fcu);
    if (actor == nullptr || vcallAt<s32>(actor, 0x78u, 0x0cu) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 68>> stackBuf{};
    u8* const base = stackBuf.ptr()->data();
    u8* const vec = base + 0x00u;
    u8* const strPair = base + 0x0cu;
    u8* const mtxCopy = base + 0x14u;

    const u32 zeroF = readGuestU32(0x10284280u);
    writeU32(vec + 0x00u, zeroF);
    writeU32(vec + 0x04u, zeroF);
    writeU32(vec + 0x08u, zeroF);
    initSafeString(strPair, 0x10284384u);

    callVoid(0x03421128u, srcObj, vec, strPair);
    callVoid(0x03c6fdb4u, mtx, vec, vec);

    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(mtxCopy + i * 4u, readU32(mtx + i * 4u));
    }
    writeU32(mtxCopy + 0x0cu, readU32(vec + 0x00u));
    writeU32(mtxCopy + 0x1cu, readU32(vec + 0x04u));
    writeU32(mtxCopy + 0x2cu, readU32(vec + 0x08u));

    callVoid(0x0345b054u, actor, mtx, param, mtxCopy);
    return 1u;
}

void dispatchCommandString_03585008(u8* self, u8* strPtr, u8* dstBuf) {
    if (((readU16(self + 0x45eu) >> 1u) & 1u) == 0u) {
        const u32 resolved = callU32(0x03584be4u, self, strPtr);
        callVoid(0x038289c0u, dstBuf, 0x20u, resolved, 0u);
        callVoid(0x035824b4u, self + 0x18u, strPtr);
    } else {
        botw::GuestLocal<std::array<u8, 8>> cmpPair{};
        initSafeString(cmpPair.ptr()->data(), 0x102e5694u);
        if (callS32(0x03584c70u, self, strPtr, cmpPair.ptr()->data()) != 1) {
            return;
        }
        const u32 resolved = callU32(0x03584be4u, self, strPtr);
        callVoid(0x038289c0u, dstBuf, 0x20u, resolved, 0u);
        callVoid(0x035824b4u, self + 0x18u, strPtr);
    }

    const u8 nullTerm = readGuestU8(kNullCharAddr);
    const u8* const keyStr = readPtr(strPtr);
    u32 refAddr = 0x102e5694u;
    if (readGuestU8(refAddr) != nullTerm) {
        if (readU8(keyStr) != readGuestU8(refAddr)) {
            callVoid(0x038f3180u, readPtr(self + 0x98u));
            writeU16(self + 0x45cu, readU16(self + 0x45cu) | 8u);
            return;
        }
        u32 idx = 1u;
        ++refAddr;
        u8 ch = readGuestU8(refAddr);
        while (ch != nullTerm) {
            if (readU8(keyStr + idx) != ch) {
                callVoid(0x038f3180u, readPtr(self + 0x98u));
                writeU16(self + 0x45cu, readU16(self + 0x45cu) | 8u);
                return;
            }
            ++refAddr;
            ++idx;
            ch = readGuestU8(refAddr);
        }
    }

    callVoid(0x038f311cu, readPtr(self + 0x98u), strPtr);
    writeU16(self + 0x45cu, readU16(self + 0x45cu) | 8u);
}

void initMaterialParamSet_03971c70(u8* self, u8* resHolder, u32 param) {
    callVoid(0x03971b2cu, self);
    callVoid(0x0399d74cu, self + 0xbcu, self, param);
    u8* const listener = readPtr(readGuestPtr(0x1047dc04u) + 0x3cu);
    callVoid(0x039e2780u, self + 0x10u, readU32(resHolder + 0x08u), self, listener);

    const u32 flags = readU32(self + 0x70u);
    if ((flags & 1u) != 0u && ((flags >> 1u) & 1u) != 0u) {
        u8* const resBase = readPtr(self + 0x0cu);
        const u32 tableOff = readU32(resBase + 0x38u);
        u8* const tablePtr = (tableOff != 0u) ? (resBase + 0x38u + tableOff) : nullptr;
        const s32 idx = callS32(0x03c071b4u, tablePtr, guestPtr(0x1034794cu));

        u8* const res = readPtr(self + 0x0cu);
        const u32 arrOff = readU32(res + 0x34u);
        u8* const arrPtr = (arrOff != 0u) ? (res + 0x34u + arrOff) : nullptr;
        const u32 valOff = readU32(res + 0x3cu);
        u8* const valPtr = (valOff != 0u) ? (res + 0x3cu + valOff) : nullptr;

        const u16 elemOff = readU16(arrPtr + static_cast<u32>(idx) * 0x14u + 0x02u);
        const s32 intVal = ppcFctiwz(static_cast<f64>(readF32(valPtr + elemOff)));
        writeU8(self + 0x1dcu, static_cast<u8>(intVal));
    }

    for (u32 i = 0u; i < 4u; ++i) {
        u8* const res = readPtr(self + 0x0cu);
        const u32 tableOff = readU32(res + 0x38u);
        u8* const tablePtr = (tableOff != 0u) ? (res + 0x38u + tableOff) : nullptr;
        const u16 val = callU32(0x03c071b4u, tablePtr, readGuestU32(0x1047da54u + i * 4u));
        writeU16(self + 0x04u + i * 2u, static_cast<u16>(val));
    }

    if (listener != nullptr) {
        vcallAt<void>(listener, 0x00u, 0x14u, resHolder, self);
    }
}

void stepPendingQueueWorker_036dce98(u8* self) {
    if ((readU32(self + 0x428cu) & 0x20u) == 0u) {
        return;
    }

    const s32 status = callS32(0x036dc438u, self);
    callVoid(0x036d5ca0u, self);
    if (status == 2) {
        const u8 retries = readU8(self + 0x428eu);
        if (retries < 0x10u) {
            writeU8(self + 0x428eu, static_cast<u8>(retries + 1u));
        } else {
            callVoid(0x030bb668u, self + 0x50u);
            const u32 nodeOff = readU32(self + 0x21ccu);
            const u32 endAddr = toGuestAddr(self + 0x21c0u) - nodeOff;
            u32 curAddr = readU32(self + 0x21c4u) - nodeOff;
            while (curAddr != endAddr) {
                u8* const node = guestPtr(curAddr);
                if (readS32(node + 0x10u) != 1) {
                    break;
                }
                writeS32(node + 0x24u, readS32(node + 0x24u) - 2);
                curAddr = readU32(node + nodeOff + 0x04u) - nodeOff;
            }
            callVoid(0x030bb69cu, self + 0x50u);
        }
    } else {
        writeU8(self + 0x428eu, 0u);
        if (status != 5) {
            callVoid(0x030bc028u);
            return;
        }
    }

    const u64 timerFreq = readGuestU64(0x1054ab18u);
    botw::GuestLocal<botw::be<u64>> sleepTime(callU64(0x04211df0u, timerFreq * 0x21ull, 1000ull));
    callVoid(0x030bc01cu, sleepTime.ptr());
}

void activateModelResource_03270318(u8* self, u32 val_0, u32 val_1, s32 flag) {
    u16 flags = readU16(self + 0x04u);
    writeU16(self + 0x04u, flags | 0x400u);
    if ((flags & 4u) != 0u) {
        return;
    }

    if (flag == 0) {
        writeU16(self + 0x04u, (flags & 0xfff7u) | 0x400u);
    } else {
        writeU16(self + 0x04u, flags | 0x408u);
    }
    flags = readU16(self + 0x04u);
    writeU32(self + 0x24u, readGuestU32(0x1029c110u));

    if (callS32(0x0326ff48u, self) == 0) {
        callVoid(0x0326ffd8u, self, val_0, val_1);
    }

    writeU16(self + 0x04u, readU16(self + 0x04u) | 0x30u);

    botw::GuestLocal<std::array<u8, 8>> keyPair{};
    initSafeString(keyPair.ptr()->data(), 0x1029c144u);
    u8* const modelObj =
        callPtr(0x034bcbbcu, readPtr(readPtr(self + 0x18u) + 0x3a0u), keyPair.ptr()->data());
    u8* collider = nullptr;
    if (modelObj != nullptr && readU32(modelObj + 0x0cu) != 0u) {
        collider = readPtr(readPtr(modelObj + 0x14u));
    }
    callVoid(0x03485f68u, collider);
    writeU16(self + 0x04u, readU16(self + 0x04u) | 4u);
    callVoid(0x0326f6a4u, self);

    u8* const sub = readPtr(readPtr(self + 0x18u) + 0x330u);
    if (sub != nullptr) {
        callVoid(0x033ee5c0u, readF32(sub + 0x68u), readGuestU32(0x1046f37cu));
    }
}

u32 waitPendingRequest_036dd434(u8* self, u8* condObj, u8* keyEntry) {
    if (readGuestU32(0x10558e80u) == 0u) {
        writeGuestU32(0x10558e80u, 1u);
        const f64 secs = callF64(0x04211484u, readGuestU64(0x1054ab18u));
        writeGuestU64(0x10558e68u, callU64(0x04211720u, readGuestF64(0x10306818u) * secs));
    }
    if (readGuestU32(0x10558e84u) == 0u) {
        writeGuestU32(0x10558e84u, 1u);
        const f64 secs = callF64(0x04211484u, readGuestU64(0x1054ab18u));
        writeGuestU64(0x10558e70u, callU64(0x04211720u, readGuestF64(0x10306820u) * secs));
    }

    while (callS32(0x037e6f28u, condObj, guestPtr(0x10558e68u)) == 0) {
        u8* const inner = readPtr(self);
        if (((readU32(inner + 0x428cu) >> 5u) & 1u) == 0u) {
            writeU8(self + 0x04u, 0u);
            return 0u;
        }
        if (keyEntry != nullptr &&
            callS32(0x03929c98u, keyEntry + 0x28u, inner + 0x4238u, readU32(keyEntry + 0x1cu),
                    readU16(inner + 0x428cu)) == 0) {
            return 0u;
        }
        botw::GuestLocal<botw::be<u64>> sleepTime(readGuestU64(0x10558e70u));
        callVoid(0x030bc01cu, sleepTime.ptr());
    }
    return 1u;
}

void processChainEntries_03436000(u32 ctx, u8* owner, u32 val_2, u8* chainCtx, u8* stateObj,
                                  u32 val_5, u32 val_6) {
    u8* const chain = readPtr(owner + 0xa4u);
    const s32 totalCount = readS32(chain + 0x30u);
    const s32 startIdx = totalCount - 2;

    botw::GuestLocal<botw::be<s32>> curIdxBuf((startIdx < 0) ? 0 : startIdx);
    callVoid(0x03434670u, ctx, owner, chain, stateObj, curIdxBuf.ptr());

    if (readU32(stateObj + 0x240u) == 0u) {
        callVoid(0x03434a68u, ctx, owner, chain, val_2, val_5, stateObj, curIdxBuf.ptr());
        if (chainCtx != nullptr) {
            *curIdxBuf.ptr() = static_cast<s32>(*curIdxBuf.ptr()) + 1;
            callVoid(0x038ca554u, chainCtx, static_cast<s32>(*curIdxBuf.ptr()), stateObj);
            callVoid(0x038ca564u, chainCtx, chain);
            callVoid(0x038ca614u, chainCtx, chain, val_6);
            callVoid(0x038ca88cu, chainCtx, chain, val_2, val_5);
            callVoid(0x03985574u, owner, owner, 2u);
        }
        u8* entryPtr = nullptr;
        if (readU32(owner + 0x1cu) > 1u) {
            entryPtr = readPtr(readPtr(owner + 0x24u) + 0x04u);
        }
        callVoid(0x03435f4cu, ctx, readU32(entryPtr), stateObj);
    }

    const s32 skipIdx = (chainCtx != nullptr) ? readS32(chainCtx + 0x0cu) : -1;
    s32 idx = (startIdx < 0) ? 0 : startIdx;
    for (; idx < totalCount; ++idx) {
        if (idx != skipIdx) {
            callVoid(0x03989e14u, chain, idx);
        }
    }
}

f32 evalBoneSpeedScalar_032c60a4(u8* self) {
    const f32 defaultVal = readGuestF32(0x102a7834u);
    u8* const holder = readPtr(readPtr(self) + 0x39cu);
    u8* const animTable = readPtr(holder + 0x78u);
    if (animTable == nullptr) {
        return defaultVal;
    }

    u8* slot = readPtr(animTable + 0x244u);
    if (readU32(animTable + 0x240u) > 0x1eu) {
        slot += 0x78u;
    }
    u8* const target = readPtr(slot);
    if (target == nullptr) {
        return defaultVal;
    }

    botw::GuestLocal<std::array<u8, 84>> stackBuf{};
    u8* const base = stackBuf.ptr()->data();
    u8* const outSpeed = base + 0x00u;
    u8* const namePair = base + 0x04u;
    u8* const outVec = base + 0x0cu;
    u8* const posVec = base + 0x18u;
    u8* const mtxCopy = base + 0x24u;

    writeF32(outSpeed, defaultVal);
    writeU32(posVec + 0x00u, readU32(target + 0xfcu));
    writeU32(posVec + 0x04u, readU32(target + 0x100u));
    writeU32(posVec + 0x08u, readU32(target + 0x104u));
    initSafeString(namePair, readU32(target + 0x124u));

    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(mtxCopy + i * 4u, readU32(self + 0x6cu + i * 4u));
    }

    const u8 firstChar = readU8(readPtr(namePair));
    if (firstChar == readGuestU8(kNullCharAddr)) {
        const f32 res = callF32(0x032c5818u, self, mtxCopy, posVec);
        writeF32(self + 0x9cu, defaultVal);
        writeF32(self + 0xa0u, defaultVal);
        writeF32(self + 0xa4u, defaultVal);
        return res;
    }

    callVoid(0x032c58bcu, outVec, self, mtxCopy, posVec, namePair, outSpeed);
    writeU32(self + 0x9cu, readU32(outVec + 0x00u));
    writeU32(self + 0xa0u, readU32(outVec + 0x04u));
    writeU32(self + 0xa4u, readU32(outVec + 0x08u));
    return readF32(outSpeed);
}

} // namespace ksys

BOTW_EXPORT(0x03318868, &ksys::resolveAndLoadSlot_03318868);
BOTW_EXPORT(0x0353a608, &ksys::initDebugMonitor_0353a608);
BOTW_EXPORT(0x038a87a8, &ksys::constructSoundRootObj_038a87a8);
BOTW_EXPORT(0x031cf5fc, &ksys::constructActorLinkSubObj_031cf5fc);
BOTW_EXPORT(0x03409478, &ksys::updateAudioVoiceState_03409478);
BOTW_EXPORT(0x03564640, &ksys::updateActorTriggerState_03564640);
BOTW_EXPORT(0x035dd1a8, &ksys::createEnvParamObj_035dd1a8);
BOTW_EXPORT(0x0364d0f8, &ksys::constructColorParamBlock_0364d0f8);
BOTW_EXPORT(0x03924498, &ksys::unpackCellBounds_03924498);
BOTW_EXPORT(0x0331f61c, &ksys::constructSlotArrayHolder_0331f61c);
BOTW_EXPORT(0x03330284, &ksys::collectStateMasks_03330284);
BOTW_EXPORT(0x036fac4c, &ksys::initTextureStridePair_036fac4c);
BOTW_EXPORT(0x036c57c8, &ksys::updateSlotDisplayParams_036c57c8);
BOTW_EXPORT(0x031768a0, &ksys::tryCopyResolvedVector_031768a0);
BOTW_EXPORT(0x03290df8, &ksys::countResolvedSlotsA_03290df8);
BOTW_EXPORT(0x03291110, &ksys::countResolvedSlotsB_03291110);
BOTW_EXPORT(0x032915dc, &ksys::countResolvedSlotsC_032915dc);
BOTW_EXPORT(0x032918f4, &ksys::countResolvedSlotsD_032918f4);
BOTW_EXPORT(0x03291d88, &ksys::countResolvedSlotsE_03291d88);
BOTW_EXPORT(0x032920a0, &ksys::countResolvedSlotsF_032920a0);
BOTW_EXPORT(0x03800d98, &ksys::releaseThreadEntry_03800d98);
BOTW_EXPORT(0x03362fcc, &ksys::createClothBoneBinding_03362fcc);
BOTW_EXPORT(0x03496df0, &ksys::createShapeBoxNode_03496df0);
BOTW_EXPORT(0x03497860, &ksys::createShapeSphereNode_03497860);
BOTW_EXPORT(0x03498bf4, &ksys::createShapeCylinderNode_03498bf4);
BOTW_EXPORT(0x036accdc, &ksys::updateAudioProfileStats_036accdc);
BOTW_EXPORT(0x03291a80, &ksys::countResolvedSlotsDirect_03291a80);
BOTW_EXPORT(0x03129258, &ksys::applyBoneOffsetTransform_03129258);
BOTW_EXPORT(0x03585008, &ksys::dispatchCommandString_03585008);
BOTW_EXPORT(0x03971c70, &ksys::initMaterialParamSet_03971c70);
BOTW_EXPORT(0x036dce98, &ksys::stepPendingQueueWorker_036dce98);
BOTW_EXPORT(0x03270318, &ksys::activateModelResource_03270318);
BOTW_EXPORT(0x036dd434, &ksys::waitPendingRequest_036dd434);
BOTW_EXPORT(0x03436000, &ksys::processChainEntries_03436000);
BOTW_EXPORT(0x032c60a4, &ksys::evalBoneSpeedScalar_032c60a4);
