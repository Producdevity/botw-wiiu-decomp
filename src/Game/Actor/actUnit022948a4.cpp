// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct Unit022948a4SafeString {
    be<u32> cstr;
    be<u32> vtbl;
};
BOTW_CHECK_SIZE(Unit022948a4SafeString, 0x08);
BOTW_CHECK_OFFSET(Unit022948a4SafeString, cstr, 0x00);
BOTW_CHECK_OFFSET(Unit022948a4SafeString, vtbl, 0x04);

struct Unit022948a4PtrSpan {
    be<u32> begin;
    be<u32> end;
};
BOTW_CHECK_SIZE(Unit022948a4PtrSpan, 0x08);
BOTW_CHECK_OFFSET(Unit022948a4PtrSpan, begin, 0x00);
BOTW_CHECK_OFFSET(Unit022948a4PtrSpan, end, 0x04);

constexpr u32 kUnit022948a4ZeroAddr = 0x1006cbdcu;
constexpr u32 kUnit022948a4SignedBiasDoubleAddr = 0x1006cbe0u;
constexpr u32 kUnit022948a4EventPairAAddr = 0x1006cbfcu;
constexpr u32 kUnit022948a4EventPairBAddr = 0x1006cc00u;
constexpr u32 kUnit022948a4CastTagAddr = 0x1006cd44u;
constexpr u32 kUnit022948a4OneAddr = 0x1006ce58u;
constexpr u32 kUnit022948a4ThreeAddr = 0x1006ce5cu;
constexpr u32 kUnit022948a4ConstCe60Addr = 0x1006ce60u;
constexpr u32 kUnit022948a4ConstCe68Addr = 0x1006ce68u;
constexpr u32 kUnit022948a4ConstCe78Addr = 0x1006ce78u;
constexpr u32 kUnit022948a4NegOneAddr = 0x1006ce7cu;
constexpr u32 kUnit022948a4MaxAngleAddr = 0x1006ce80u;
constexpr u32 kUnit022948a4HalfAddr = 0x1006ce84u;
constexpr u32 kUnit022948a4ConstCe88Addr = 0x1006ce88u;
constexpr u32 kUnit022948a4UnsignedBiasDoubleAddr = 0x1006ce98u;
constexpr u32 kUnit022948a4DefaultHalfAngleAddr = 0x1006ced0u;
constexpr u32 kUnit022948a4ConstCefcAddr = 0x1006cefcu;
constexpr u32 kUnit022948a4ConstCf00Addr = 0x1006cf00u;
constexpr u32 kUnit022948a4ConstCf04Addr = 0x1006cf04u;
constexpr u32 kUnit022948a4ConstCf08Addr = 0x1006cf08u;
constexpr u32 kUnit022948a4ConstCf0cAddr = 0x1006cf0cu;
constexpr u32 kUnit022948a4ConstCf10Addr = 0x1006cf10u;
constexpr u32 kUnit022948a4ConstCf14Addr = 0x1006cf14u;
constexpr u32 kUnit022948a4ConstCf18Addr = 0x1006cf18u;
constexpr u32 kUnit022948a4ConstCf1cAddr = 0x1006cf1cu;
constexpr u32 kUnit022948a4ConstCf20Addr = 0x1006cf20u;
constexpr u32 kUnit022948a4ConstCf24Addr = 0x1006cf24u;
constexpr u32 kUnit022948a4EventNameAddr = 0x1006cf28u;
constexpr u32 kUnit022948a4MinSpeedAddr = 0x1006cf30u;
constexpr u32 kUnit022948a4ConstCf34Addr = 0x1006cf34u;
constexpr u32 kUnit022948a4ConstCf38Addr = 0x1006cf38u;
constexpr u32 kUnit022948a4ConstCf3cAddr = 0x1006cf3cu;
constexpr u32 kUnit022948a4ConstCf40Addr = 0x1006cf40u;
constexpr u32 kUnit022948a4ConstCf44Addr = 0x1006cf44u;
constexpr u32 kUnit022948a4ConstCf48Addr = 0x1006cf48u;
constexpr u32 kUnit022948a4AngleScaleAddr = 0x1006cf58u;

constexpr u32 kUnit022948a4SafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit022948a4EmptyStringAddr = 0x10263a00u;

constexpr u32 kUnit022948a4GlobalRandomAddr = 0x1046c948u;
constexpr u32 kUnit022948a4WorldMgrAddr = 0x1046cd00u;
constexpr u32 kUnit022948a4TargetMgrAddr = 0x1046ce48u;
constexpr u32 kUnit022948a4GameDataMgrAddr = 0x1046d5b0u;
constexpr u32 kUnit022948a4VfrMgrAddr = 0x1047c258u;
constexpr u32 kUnit022948a4CastGuardAddr = 0x10485cd8u;
constexpr u32 kUnit022948a4CastTypeIdAddr = 0x10485cdcu;
constexpr u32 kUnit022948a4ModeTableInnerGuardAddr = 0x104862f4u;
constexpr u32 kUnit022948a4ModeTableGuardAddr = 0x104862f8u;
constexpr u32 kUnit022948a4ModeTableValuesAddr = 0x10489458u;
constexpr u32 kUnit022948a4ModeTableCountAddr = 0x10489470u;
constexpr u32 kUnit022948a4ModeTablePtrAddr = 0x10489474u;
constexpr u32 kUnit022948a4SpreadAngleAddr = 0x104b28f4u;
constexpr u32 kUnit022948a4UpVecAddr = 0x10549de8u;
constexpr u32 kUnit022948a4CoreSlotTableAddr = 0x1054aba0u;
constexpr u32 kUnit022948a4DefaultNumAddr = 0x1054d580u;
constexpr u32 kUnit022948a4DefaultDenAddr = 0x1054d584u;

inline u8 readU8Unit022948a4(const u8* ptr) { return *ptr; }

inline u32 readU32Unit022948a4(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32Unit022948a4(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline f32 readF32Unit022948a4(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtrUnit022948a4(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
}

inline void writeU8Unit022948a4(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32Unit022948a4(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

inline void writeS32Unit022948a4(u8* ptr, s32 val) { *reinterpret_cast<be<s32>*>(ptr) = val; }

inline void writeF32Unit022948a4(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

inline void writePtrUnit022948a4(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

inline u8 readGuestU8Unit022948a4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32Unit022948a4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32Unit022948a4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline f64 readGuestF64Unit022948a4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

inline void writeGuestU32Unit022948a4(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8* guestPtrUnit022948a4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtrUnit022948a4(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u8* callPtrUnit022948a4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline u32 callU32Unit022948a4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u64 callU64Unit022948a4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callF32Unit022948a4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline void callVoidUnit022948a4(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 negateF32Unit022948a4(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u);
}

inline f32 invSqrtUnit022948a4(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return std::fmaf(-estSq, value, three) * halfEst;
}

inline f32 fselUnit022948a4(f32 cond, f32 ifGeZero, f32 ifLtZero) {
    return cond >= 0.0f ? ifGeZero : ifLtZero;
}

inline f32 convertUnsignedU32ToF32Unit022948a4(u32 rawVal) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawVal;
    return static_cast<f32>(std::bit_cast<f64>(bits) -
                            readGuestF64Unit022948a4(kUnit022948a4UnsignedBiasDoubleAddr));
}

inline f32 convertSignedU32ToF32Unit022948a4(u32 rawVal) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) -
                            readGuestF64Unit022948a4(kUnit022948a4SignedBiasDoubleAddr));
}

inline void copyVec3RawUnit022948a4(u8* dst, const u8* src) {
    const u32 xBits = readU32Unit022948a4(src + 0x00u);
    const u32 yBits = readU32Unit022948a4(src + 0x04u);
    const u32 zBits = readU32Unit022948a4(src + 0x08u);
    writeU32Unit022948a4(dst + 0x00u, xBits);
    writeU32Unit022948a4(dst + 0x04u, yBits);
    writeU32Unit022948a4(dst + 0x08u, zBits);
}

inline f32 readVfrDeltaUnit022948a4(u32 tableOff) {
    const u8* const vfrMgr = readGuestPtrUnit022948a4(kUnit022948a4VfrMgrAddr);
    const u32 coreId = callU32Unit022948a4(0x020077c4u);
    const u32 slot = readGuestU32Unit022948a4(kUnit022948a4CoreSlotTableAddr + coreId * 4u);
    const u32 entryOff = tableOff + (slot < 3u ? slot * 4u : 0u);
    return readF32Unit022948a4(readPtrUnit022948a4(vfrMgr + entryOff));
}

inline f32 lookupParamPairUnit022948a4(const u8* param, s32 slotIdx, bool second) {
    const u8* const table = readPtrUnit022948a4(param + 0xf4u);
    const f32 scale = readF32Unit022948a4(param + 0xecu);
    if (slotIdx == 0 || table == nullptr) {
        const u32 defAddr = second ? kUnit022948a4DefaultDenAddr : kUnit022948a4DefaultNumAddr;
        return readGuestF32Unit022948a4(defAddr) * scale;
    }
    const std::ptrdiff_t byteOff = static_cast<std::ptrdiff_t>(slotIdx) * 8 - (second ? 0 : 4);
    return readF32Unit022948a4(table + byteOff) * scale;
}

inline f32 randFloat01Unit022948a4(f32 oneF) {
    const u32 rnd =
        callU32Unit022948a4(0x030c499cu, readGuestPtrUnit022948a4(kUnit022948a4GlobalRandomAddr));
    return std::bit_cast<f32>((rnd >> 9) | 0x3f800000u) - oneF;
}

inline f32 randSignF32Unit022948a4() {
    const u32 rnd =
        callU32Unit022948a4(0x030c499cu, readGuestPtrUnit022948a4(kUnit022948a4GlobalRandomAddr));
    return convertSignedU32ToF32Unit022948a4((rnd & 2u) - 1u);
}

inline u8* resolveActorCastUnit022948a4(u8* dstHandle, const u8* linkRef) {
    if (readS32Unit022948a4(linkRef + 0x04u) == -1) {
        callVoidUnit022948a4(0x031f9dc0u, dstHandle, nullptr);
        return nullptr;
    }
    const u32 mgrId = readU32Unit022948a4(linkRef + 0x00u);
    u8* const lockObj = callPtrUnit022948a4(0x0378d87cu, mgrId);
    u8* resolved = callPtrUnit022948a4(0x0378d8dcu, mgrId, readU32Unit022948a4(linkRef + 0x04u),
                                       readU8Unit022948a4(linkRef + 0x08u));
    u8* assigned = nullptr;
    if (resolved != nullptr) {
        if (readGuestU32Unit022948a4(kUnit022948a4CastGuardAddr) == 0u) {
            writeGuestU32Unit022948a4(kUnit022948a4CastTypeIdAddr, kUnit022948a4CastTagAddr);
            writeGuestU32Unit022948a4(kUnit022948a4CastGuardAddr, 1u);
        }
        const u8* const vtbl = readPtrUnit022948a4(resolved + 0xe8u);
        const u32 castFn = readU32Unit022948a4(vtbl + 0x0cu);
        const u32 ok = callU32Unit022948a4(castFn, resolved,
                                           guestPtrUnit022948a4(kUnit022948a4CastTypeIdAddr));
        if (ok == 0u) {
            resolved = nullptr;
        }
        assigned = callPtrUnit022948a4(0x031f9dc0u, dstHandle, resolved);
    }
    if (lockObj != nullptr) {
        callVoidUnit022948a4(0x030bb69cu, lockObj);
    }
    return assigned;
}

inline void resetAvoidanceOutputsUnit022948a4(u8* self, u32 zeroBits) {
    writeU32Unit022948a4(self + 0x17cu, zeroBits);
    writeU32Unit022948a4(self + 0x180u, zeroBits);
    writeU32Unit022948a4(self + 0x184u, zeroBits);
    writeU32Unit022948a4(self + 0x18cu, zeroBits);
    writeU32Unit022948a4(self + 0x224u, zeroBits);
}

inline f32 clampCosineUnit022948a4(f32 val, f32 lo, f32 hi) {
    if (val < lo) {
        return lo;
    }
    if (val > hi) {
        return hi;
    }
    return val;
}

inline void ensureModeTableUnit022948a4() {
    if (readGuestU32Unit022948a4(kUnit022948a4ModeTableGuardAddr) != 0u) {
        return;
    }
    writeGuestU32Unit022948a4(kUnit022948a4ModeTableCountAddr, 0u);
    writeGuestU32Unit022948a4(kUnit022948a4ModeTablePtrAddr, 0u);
    writeGuestU32Unit022948a4(kUnit022948a4ModeTableGuardAddr, 1u);
    u8* const lockObj = callPtrUnit022948a4(0x030ac77cu);
    callVoidUnit022948a4(0x030bb668u, lockObj);
    if (readGuestU32Unit022948a4(kUnit022948a4ModeTablePtrAddr) == 0u) {
        if (readGuestU32Unit022948a4(kUnit022948a4ModeTableInnerGuardAddr) == 0u) {
            constexpr std::array<u32, 6> kModeValues = {
                0u, 1u, 3u, 0xffffffffu, 0xfffffffcu, 0xfffffffeu,
            };
            for (u32 idx = 0u; idx < kModeValues.size(); ++idx) {
                writeGuestU32Unit022948a4(kUnit022948a4ModeTableValuesAddr + idx * 4u,
                                          kModeValues[idx]);
            }
            writeGuestU32Unit022948a4(kUnit022948a4ModeTableInnerGuardAddr, 1u);
        }
        writeGuestU32Unit022948a4(kUnit022948a4ModeTableCountAddr, 6u);
        writeGuestU32Unit022948a4(kUnit022948a4ModeTablePtrAddr, kUnit022948a4ModeTableValuesAddr);
    }
    callVoidUnit022948a4(0x030bb69cu, lockObj);
}

inline s32 findModeIndexUnit022948a4(u32 target) {
    const s32 count = static_cast<s32>(readGuestU32Unit022948a4(kUnit022948a4ModeTableCountAddr));
    if (count > 0) {
        const u8* const arr = readGuestPtrUnit022948a4(kUnit022948a4ModeTablePtrAddr);
        const u32 countU = static_cast<u32>(count);
        for (u32 idx = 0u; idx < countU; ++idx) {
            if (readU32Unit022948a4(arr + idx * 4u) == target) {
                return static_cast<s32>(idx);
            }
        }
    }
    return -1;
}

inline f32 stepTargetTimersUnit022948a4(u8* self, f32 step) {
    const f32 prevTimer = readF32Unit022948a4(self + 0x1f0u);
    callVoidUnit022948a4(0x0379241cu, self + 0x1f0u, step);
    callVoidUnit022948a4(0x0379241cu, self + 0x1ecu, step);
    callVoidUnit022948a4(0x0379241cu, self + 0x1f8u, step);
    callVoidUnit022948a4(0x0379241cu, self + 0x1f4u, step);
    return prevTimer;
}

inline void clearTargetTimersUnit022948a4(u8* self, u32 negOneBits, f32 negOneF) {
    writeU32Unit022948a4(self + 0x1ecu, negOneBits);
    writeU32Unit022948a4(self + 0x1f0u, negOneBits);
    callVoidUnit022948a4(0x0379241cu, self + 0x1f8u, negOneF);
    writeU32Unit022948a4(self + 0x1f4u, negOneBits);
}

inline u8 readParamByteFallbackUnit022948a4(const u8* param) {
    const u8 primary = readU8Unit022948a4(param + 0x0fu);
    return primary != 0u ? primary : readU8Unit022948a4(param + 0x0du);
}

inline bool isRaySlotClearUnit022948a4(const u8* ctx, u32 slot) {
    const u32 off = slot < 8u ? slot * 0x34u : 0u;
    return readU8Unit022948a4(ctx + 0x50u + off + 0x30u) != 0u;
}

inline f32 readRaySlotDistUnit022948a4(const u8* ctx, u32 slot) {
    const u32 off = slot < 8u ? slot * 4u : 0u;
    return readF32Unit022948a4(ctx + 0x1f0u + off);
}

#if BOTW_GUEST_LAYOUT
inline void writeGuestF32AddrUnit022948a4(u32 addr, f32 val) {
#if BOTW_GUEST_LAYOUT
    if (addr == 0u || addr == 0x04u) {
        *botw::guest_to_host<volatile u32>(addr) = __builtin_bswap32(std::bit_cast<u32>(val));
        return;
    }
    *botw::guest_to_host<be<f32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

#endif

inline void pushAngleSpanUnit022948a4(u8* ringBuf, f32 startAng, f32 endAng, f32 loDepth,
                                      f32 hiDepth, bool writeStartFirst) {
    const s32 count = readS32Unit022948a4(ringBuf + 0x0cu);
    const s32 capacity = readS32Unit022948a4(ringBuf + 0x04u);
    if (count >= capacity) {
#if BOTW_GUEST_LAYOUT
        if (writeStartFirst) {
            writeGuestF32AddrUnit022948a4(0x00u, startAng);
        } else {
            writeGuestF32AddrUnit022948a4(0x04u, endAng);
        }
#else
        (void)startAng;
        (void)endAng;
        (void)loDepth;
        (void)hiDepth;
        (void)writeStartFirst;
#endif
        return;
    }
    const s32 head = readS32Unit022948a4(ringBuf + 0x08u);
    s32 slot = static_cast<s32>(static_cast<u32>(head) + static_cast<u32>(count));
    writeS32Unit022948a4(ringBuf + 0x0cu, static_cast<s32>(static_cast<u32>(count) + 1u));
    if (slot >= capacity) {
        slot = static_cast<s32>(static_cast<u32>(slot) - static_cast<u32>(capacity));
    }
#if BOTW_GUEST_LAYOUT
    const u32 elemGuest = readU32Unit022948a4(ringBuf + 0x00u) + static_cast<u32>(slot) * 0x10u;
    if (elemGuest == 0u) {
        if (writeStartFirst) {
            writeGuestF32AddrUnit022948a4(0x00u, startAng);
        } else {
            writeGuestF32AddrUnit022948a4(0x04u, endAng);
        }
        return;
    }
    if (writeStartFirst) {
        writeGuestF32AddrUnit022948a4(elemGuest + 0x04u, endAng);
        writeGuestF32AddrUnit022948a4(elemGuest + 0x00u, startAng);
        writeGuestF32AddrUnit022948a4(elemGuest + 0x08u, loDepth);
    } else {
        writeGuestF32AddrUnit022948a4(elemGuest + 0x04u, endAng);
        writeGuestF32AddrUnit022948a4(elemGuest + 0x08u, loDepth);
        writeGuestF32AddrUnit022948a4(elemGuest + 0x00u, startAng);
    }
    writeGuestF32AddrUnit022948a4(elemGuest + 0x0cu, hiDepth);
#else
    u8* const elem = readPtrUnit022948a4(ringBuf + 0x00u) + static_cast<u32>(slot) * 0x10u;
    writeF32Unit022948a4(elem + 0x00u, startAng);
    writeF32Unit022948a4(elem + 0x04u, endAng);
    writeF32Unit022948a4(elem + 0x08u, loDepth);
    writeF32Unit022948a4(elem + 0x0cu, hiDepth);
#endif
}

inline bool safeStringsEqualUnit022948a4(Unit022948a4SafeString* lhs, Unit022948a4SafeString* rhs) {
    const u32 lhsVtblAddr = static_cast<u32>(lhs->vtbl);
    const u32 rhsVtblAddr = static_cast<u32>(rhs->vtbl);
    callVoidUnit022948a4(readU32Unit022948a4(guestPtrUnit022948a4(lhsVtblAddr) + 0x1cu), lhs);
    callVoidUnit022948a4(readU32Unit022948a4(guestPtrUnit022948a4(lhsVtblAddr) + 0x1cu), lhs);
    const u8* const lhsStr = guestPtrUnit022948a4(static_cast<u32>(lhs->cstr));
    callVoidUnit022948a4(readU32Unit022948a4(guestPtrUnit022948a4(rhsVtblAddr) + 0x1cu), rhs);
    const u8* const rhsStr = guestPtrUnit022948a4(static_cast<u32>(rhs->cstr));
    if (lhsStr == rhsStr) {
        return true;
    }
    const u8 term = readGuestU8Unit022948a4(kUnit022948a4EmptyStringAddr);
    for (u32 idx = 0u; idx < 0x80001u; ++idx) {
        const u8 chA = readU8Unit022948a4(lhsStr + idx);
        const u8 chB = readU8Unit022948a4(rhsStr + idx);
        if (chA != chB) {
            return false;
        }
        if (chA == term) {
            return true;
        }
    }
    return false;
}

inline bool readGameDataFlagUnit022948a4(u32 flagHandle) {
    u8* const gdt = readGuestPtrUnit022948a4(kUnit022948a4GameDataMgrAddr);
    botw::GuestLocal<u8> outVal;
    *outVal.ptr() = 0u;
    if (((readU32Unit022948a4(gdt + 0x730u) >> 15) & 1u) == 1u) {
        if ((flagHandle >> 24) == readU32Unit022948a4(gdt + 0x740u)) {
            callVoidUnit022948a4(
                0x0320f994u, readPtrUnit022948a4(readPtrUnit022948a4(gdt + 0x710u)), outVal.ptr(),
                flagHandle & 0x00ffffffu, readU8Unit022948a4(gdt + 0x714u));
        }
    } else if (flagHandle != 0xffffffffu) {
        callVoidUnit022948a4(0x0320f994u, readPtrUnit022948a4(readPtrUnit022948a4(gdt + 0x710u)),
                             outVal.ptr(), flagHandle, readU8Unit022948a4(gdt + 0x714u));
    }
    return *outVal.ptr() != 0u;
}

} // namespace

namespace uking {

u32 updateAvoidanceSteering0228b89c(u8* self, u8* outSteering, u8* outVertical, u8* ctx) {
    botw::GuestLocal<std::array<u8, 0x0c>> targetLink;
    callVoidUnit022948a4(0x0378dca0u, targetLink.ptr()->data());
    u8* const targetMgr = readGuestPtrUnit022948a4(kUnit022948a4TargetMgrAddr);
    const u32 zeroBits = readGuestU32Unit022948a4(kUnit022948a4ZeroAddr);
    const f32 zeroF = std::bit_cast<f32>(zeroBits);

    if (callU32Unit022948a4(0x0317251cu, targetMgr, targetLink.ptr()->data()) == 0u) {
        writeU32Unit022948a4(self + 0x28cu, readU32Unit022948a4(self + 0x28cu) & ~0x800u);
        callVoidUnit022948a4(0x03471628u, readPtrUnit022948a4(ctx + 0x08u));
        resetAvoidanceOutputsUnit022948a4(self, zeroBits);
        callVoidUnit022948a4(0x0378da14u, targetLink.ptr()->data());
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handlePrimary;
    botw::GuestLocal<std::array<u8, 0x0c>> handleResolved;
    writeU8Unit022948a4(handlePrimary.ptr()->data() + 0x00u, 0u);
    writeU32Unit022948a4(handlePrimary.ptr()->data() + 0x04u, 0u);
    writeU8Unit022948a4(handlePrimary.ptr()->data() + 0x08u, 0u);
    writeU8Unit022948a4(handleResolved.ptr()->data() + 0x00u, 0u);
    writeU32Unit022948a4(handleResolved.ptr()->data() + 0x04u, 0u);
    writeU8Unit022948a4(handleResolved.ptr()->data() + 0x08u, 0u);

    u8* const primaryObj =
        resolveActorCastUnit022948a4(handlePrimary.ptr()->data(), targetLink.ptr()->data());
    bool resolvedFromSubLink = false;
    if (primaryObj != nullptr) {
        const u8* const subLink = callPtrUnit022948a4(0x02000570u, handlePrimary.ptr()->data());
        if (resolveActorCastUnit022948a4(handleResolved.ptr()->data(), subLink) != nullptr) {
            resolvedFromSubLink = true;
        }
    }
    if (!resolvedFromSubLink) {
        resolveActorCastUnit022948a4(handleResolved.ptr()->data(), targetLink.ptr()->data());
    }
    callVoidUnit022948a4(0x031f9d70u, handlePrimary.ptr()->data(), 2u);

    writeU32Unit022948a4(self + 0x28cu, readU32Unit022948a4(self + 0x28cu) | 0x800u);
    u8* const actorObj = callPtrUnit022948a4(0x030e16f8u, handleResolved.ptr()->data());
    if (actorObj != nullptr) {
        callVoidUnit022948a4(0x03471444u, readPtrUnit022948a4(ctx + 0x08u), actorObj);
    }

    botw::GuestLocal<be<u32>> targetStatus;
    if (callU32Unit022948a4(0x031725ecu, targetMgr, targetStatus.ptr()) == 0u ||
        (static_cast<u32>(*targetStatus.ptr()) & 1u) != 0u) {
        resetAvoidanceOutputsUnit022948a4(self, zeroBits);
        callVoidUnit022948a4(0x031f9d70u, handleResolved.ptr()->data(), 2u);
        callVoidUnit022948a4(0x0378da14u, targetLink.ptr()->data());
        return 0u;
    }

    const u8* const mtx = callPtrUnit022948a4(0x030e3a9cu, handleResolved.ptr()->data());
    botw::GuestLocal<std::array<u8, 0x0c>> targetPos;
    writeU32Unit022948a4(targetPos.ptr()->data() + 0x00u, readU32Unit022948a4(mtx + 0x0cu));
    writeU32Unit022948a4(targetPos.ptr()->data() + 0x04u, readU32Unit022948a4(mtx + 0x1cu));
    writeU32Unit022948a4(targetPos.ptr()->data() + 0x08u, readU32Unit022948a4(mtx + 0x2cu));

    u8* const body = readPtrUnit022948a4(ctx + 0x04u);
    botw::GuestLocal<std::array<u8, 0x0c>> bodyPos;
    callVoidUnit022948a4(0x0344c0b8u, body, bodyPos.ptr()->data());

    const f32 halfF = readGuestF32Unit022948a4(kUnit022948a4HalfAddr);
    const f32 threeF = readGuestF32Unit022948a4(kUnit022948a4ThreeAddr);

    f32 fwdX = readF32Unit022948a4(body + 0x34u);
    f32 fwdZ = readF32Unit022948a4(body + 0x3cu);
    const f32 fwdSq = std::fmaf(fwdX, fwdX, fwdZ * fwdZ);
    if (fwdSq > zeroF) {
        const f32 inv = invSqrtUnit022948a4(fwdSq, halfF, threeF);
        fwdZ *= inv;
        fwdX *= inv;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> diffVec;
    const f32 diffXRaw = readF32Unit022948a4(targetPos.ptr()->data() + 0x00u) -
                         readF32Unit022948a4(bodyPos.ptr()->data() + 0x00u);
    const f32 diffZRaw = readF32Unit022948a4(targetPos.ptr()->data() + 0x08u) -
                         readF32Unit022948a4(bodyPos.ptr()->data() + 0x08u);
    f32 diffX = diffXRaw;
    f32 diffY = zeroF;
    f32 diffZ = diffZRaw;
    f32 diffLen = std::fmaf(diffX, diffX, diffZ * diffZ);
    if (diffLen > zeroF) {
        const f32 inv = invSqrtUnit022948a4(diffLen, halfF, threeF);
        diffX *= inv;
        diffY *= inv;
        diffZ *= inv;
        diffLen *= inv;
    }
    writeF32Unit022948a4(diffVec.ptr()->data() + 0x00u, diffX);
    writeF32Unit022948a4(diffVec.ptr()->data() + 0x04u, diffY);
    writeF32Unit022948a4(diffVec.ptr()->data() + 0x08u, diffZ);

    const s32 slotIdx = readS32Unit022948a4(ctx + 0x2cu);
    const u8* const param0 = readPtrUnit022948a4(ctx + 0x00u);
    const f32 numVal = lookupParamPairUnit022948a4(param0, slotIdx, false);
    const f32 denVal = lookupParamPairUnit022948a4(param0, slotIdx, true);
    const f32 ratio = numVal / denVal;

    botw::GuestLocal<be<f32>> surfaceHeight;
    *surfaceHeight.ptr() = zeroF;
    callVoidUnit022948a4(0x0330cb1cu, body, surfaceHeight.ptr(), 0u, 0u);

    const f32 minSpeed = readGuestF32Unit022948a4(kUnit022948a4MinSpeedAddr);
    const f32 targetSpeed = callF32Unit022948a4(0x030e20f0u, handleResolved.ptr()->data()) < zeroF
                                ? ratio * minSpeed
                                : callF32Unit022948a4(0x030e20f0u, handleResolved.ptr()->data());
    f32 curSpeed = readF32Unit022948a4(self + 0x224u);
    if (!(curSpeed > minSpeed)) {
        curSpeed = targetSpeed / ratio;
        if (curSpeed < minSpeed) {
            curSpeed = minSpeed;
        }
        writeF32Unit022948a4(self + 0x224u, curSpeed);
    }
    const f32 scaledDist = ratio * curSpeed;

    u8* const worldSub =
        readPtrUnit022948a4(readGuestPtrUnit022948a4(kUnit022948a4WorldMgrAddr) + 0x90u);
    bool useModeA = true;
    if (callU32Unit022948a4(0x030e2270u, handleResolved.ptr()->data()) == 0u) {
        if (worldSub == nullptr ||
            callU32Unit022948a4(readU32Unit022948a4(readPtrUnit022948a4(worldSub) + 0xd4u),
                                worldSub) == 0u) {
            useModeA = false;
        }
    }

    const f32 oneF = readGuestF32Unit022948a4(kUnit022948a4OneAddr);
    const f32 steerLo = readGuestF32Unit022948a4(kUnit022948a4ConstCe78Addr);
    f32 crossY = 0.0f;

    if (useModeA) {
        botw::GuestLocal<std::array<u8, 0x14>> hitInfo;
        if (callU32Unit022948a4(0x03309f50u, hitInfo.ptr()->data(), 0u, body, diffVec.ptr()->data(),
                                diffLen, scaledDist, scaledDist, zeroF,
                                readGuestF32Unit022948a4(kUnit022948a4ConstCf34Addr)) == 0u) {
            callVoidUnit022948a4(0x031f9d70u, handleResolved.ptr()->data(), 2u);
            callVoidUnit022948a4(0x0378da14u, targetLink.ptr()->data());
            return 0u;
        }
        const f32 denSecond = lookupParamPairUnit022948a4(readPtrUnit022948a4(ctx + 0x00u),
                                                          readS32Unit022948a4(ctx + 0x2cu), true);
        if (callU32Unit022948a4(0x03309e20u, outSteering, self + 0x164u, hitInfo.ptr()->data(),
                                body, denSecond) == 0u) {
            callVoidUnit022948a4(0x031f9d70u, handleResolved.ptr()->data(), 2u);
            callVoidUnit022948a4(0x0378da14u, targetLink.ptr()->data());
            return 0u;
        }
        callVoidUnit022948a4(
            0x04211114u, clampCosineUnit022948a4(readF32Unit022948a4(body + 0x3cu), steerLo, oneF));
        callVoidUnit022948a4(
            0x04211114u, clampCosineUnit022948a4(readF32Unit022948a4(hitInfo.ptr()->data() + 0x08u),
                                                 steerLo, oneF));
        writeF32Unit022948a4(
            outSteering, clampCosineUnit022948a4(readF32Unit022948a4(outSteering), steerLo, oneF));
        crossY = std::fmaf(fwdX, diffZ, -(fwdZ * diffX));
        writeU32Unit022948a4(outVertical, zeroBits);
    } else {
        f32 probeDist = callF32Unit022948a4(0x030e21b0u, handleResolved.ptr()->data());
        if (probeDist < zeroF) {
            const f32 bbVal = callF32Unit022948a4(0x030e8084u, handleResolved.ptr()->data());
            probeDist = (bbVal + static_cast<f32>(*surfaceHeight.ptr())) +
                        readGuestF32Unit022948a4(kUnit022948a4ConstCf38Addr);
        } else {
            probeDist = callF32Unit022948a4(0x030e21b0u, handleResolved.ptr()->data());
        }

        botw::GuestLocal<std::array<u8, 0x0c>> rayStart;
        if (probeDist > zeroF) {
            botw::GuestLocal<std::array<u8, 0x0c>> sideVec;
            callVoidUnit022948a4(0x03c6fc8cu, diffVec.ptr()->data(),
                                 guestPtrUnit022948a4(kUnit022948a4UpVecAddr),
                                 sideVec.ptr()->data());
            f32 sideX = readF32Unit022948a4(sideVec.ptr()->data() + 0x00u);
            f32 sideY = readF32Unit022948a4(sideVec.ptr()->data() + 0x04u);
            f32 sideZ = readF32Unit022948a4(sideVec.ptr()->data() + 0x08u);
            const f32 sideSq = std::fmaf(sideZ, sideZ, std::fmaf(sideX, sideX, sideY * sideY));
            if (sideSq > zeroF) {
                const f32 inv = invSqrtUnit022948a4(sideSq, halfF, threeF);
                sideZ *= inv;
                sideX *= inv;
                sideY *= inv;
                writeF32Unit022948a4(sideVec.ptr()->data() + 0x00u, sideX);
                writeF32Unit022948a4(sideVec.ptr()->data() + 0x04u, sideY);
                writeF32Unit022948a4(sideVec.ptr()->data() + 0x08u, sideZ);
            }
            const f32 negProbe = negateF32Unit022948a4(probeDist);
            writeF32Unit022948a4(
                rayStart.ptr()->data() + 0x00u,
                std::fmaf(sideX, negProbe, readF32Unit022948a4(targetPos.ptr()->data() + 0x00u)));
            writeF32Unit022948a4(
                rayStart.ptr()->data() + 0x04u,
                std::fmaf(sideY, negProbe, readF32Unit022948a4(targetPos.ptr()->data() + 0x04u)));
            writeF32Unit022948a4(
                rayStart.ptr()->data() + 0x08u,
                std::fmaf(sideZ, negProbe, readF32Unit022948a4(targetPos.ptr()->data() + 0x08u)));
        } else {
            copyVec3RawUnit022948a4(rayStart.ptr()->data(), targetPos.ptr()->data());
        }

        botw::GuestLocal<be<u32>> hitKind;
        botw::GuestLocal<be<f32>> hitParam;
        *hitKind.ptr() = 0u;
        *hitParam.ptr() = zeroF;
        if (callU32Unit022948a4(0x0330ad58u, hitKind.ptr(), hitParam.ptr(), 0u, body,
                                rayStart.ptr()->data(), 0u, scaledDist, scaledDist, zeroF,
                                zeroF) == 0u) {
            callVoidUnit022948a4(0x031f9d70u, handleResolved.ptr()->data(), 2u);
            callVoidUnit022948a4(0x0378da14u, targetLink.ptr()->data());
            return 0u;
        }

        const u32 kindVal = static_cast<u32>(*hitKind.ptr());
        if (kindVal == 0u) {
            f32 weight = readGuestF32Unit022948a4(kUnit022948a4ConstCf3cAddr) *
                         (oneF - static_cast<f32>(*hitParam.ptr()));
            if (weight > oneF) {
                weight = oneF;
            }
            const f32 cmd = (steerLo / readF32Unit022948a4(self + 0x224u)) * weight;
            writeF32Unit022948a4(outSteering, callF32Unit022948a4(0x032f6114u, self + 0x188u, cmd));
        } else if (kindVal == 1u || kindVal == 3u) {
            writeF32Unit022948a4(outSteering,
                                 callF32Unit022948a4(0x032f6114u, self + 0x188u, zeroF));
        } else if (kindVal == 2u) {
            f32 weight = readGuestF32Unit022948a4(kUnit022948a4ConstCf3cAddr) *
                         (oneF - static_cast<f32>(*hitParam.ptr()));
            if (weight > oneF) {
                weight = oneF;
            }
            const f32 cmd = (oneF / readF32Unit022948a4(self + 0x224u)) * weight;
            writeF32Unit022948a4(outSteering, callF32Unit022948a4(0x032f6114u, self + 0x188u, cmd));
        } else {
            writeU32Unit022948a4(self + 0x18cu, zeroBits);
            writeU32Unit022948a4(outSteering, zeroBits);
        }
        crossY = std::fmaf(fwdX, diffZ, -(fwdZ * diffX));
        writeU32Unit022948a4(outVertical, zeroBits);
    }

    const f32 turnProd = readF32Unit022948a4(ctx + 0x14u) * crossY;
    f32 nextSpeed = readF32Unit022948a4(self + 0x224u);
    if (turnProd < zeroF) {
        const f32 vfrDelta = readVfrDeltaUnit022948a4(0xc0u);
        nextSpeed = std::fmaf(readGuestF32Unit022948a4(kUnit022948a4ConstCf40Addr), vfrDelta,
                              readF32Unit022948a4(self + 0x224u));
    } else if (turnProd > zeroF) {
        const f32 vfrDelta = readVfrDeltaUnit022948a4(0xc0u);
        nextSpeed = std::fmaf(-readGuestF32Unit022948a4(kUnit022948a4ConstCf44Addr), vfrDelta,
                              readF32Unit022948a4(self + 0x224u));
    }

    const f32 maxScale = useModeA ? readGuestF32Unit022948a4(kUnit022948a4ConstCf0cAddr)
                                  : readGuestF32Unit022948a4(kUnit022948a4ConstCf48Addr);
    const f32 maxSpeed = (maxScale / minSpeed) * (targetSpeed / ratio);
    if (nextSpeed < minSpeed) {
        nextSpeed = minSpeed;
    } else if (nextSpeed > maxSpeed) {
        nextSpeed = maxSpeed;
    }
    writeF32Unit022948a4(self + 0x224u, nextSpeed);
    callVoidUnit022948a4(0x031f9d70u, handleResolved.ptr()->data(), 2u);
    callVoidUnit022948a4(0x0378da14u, targetLink.ptr()->data());
    return 1u;
}

void updateTargetBehaviorTimers02286e48(u8* self, u8* param, u8* out) {
    writeU32Unit022948a4(out + 0x00u, readU32Unit022948a4(param + 0x1d0u));
    writeU32Unit022948a4(out + 0x04u, readU32Unit022948a4(param + 0x1d4u));
    writeU32Unit022948a4(out + 0x08u, readU32Unit022948a4(param + 0x1d8u));
    writeU32Unit022948a4(out + 0x0cu, readU32Unit022948a4(param + 0x1dcu));
    writeU32Unit022948a4(out + 0x10u, readU32Unit022948a4(param + 0x1e0u));

    const s32 modeKey = static_cast<s32>(static_cast<s8>(readU8Unit022948a4(param + 0x1e4u)));
    ensureModeTableUnit022948a4();
    const s32 modeIdx = findModeIndexUnit022948a4(static_cast<u32>(modeKey));
    writeS32Unit022948a4(out + 0x14u, modeIdx == -1 ? 0 : modeIdx);

    writeU8Unit022948a4(out + 0x18u, readU8Unit022948a4(param + 0x1e5u));
    const u8 activeFlag = (readU32Unit022948a4(param + 0x108u) & 2u) != 0u ? 1u : 0u;
    writeU8Unit022948a4(out + 0x19u, activeFlag);

    const f32 oneF = readGuestF32Unit022948a4(kUnit022948a4OneAddr);
    if (activeFlag != 0u) {
        writeU32Unit022948a4(self + 0x28cu, readU32Unit022948a4(self + 0x28cu) | 0x200000u);
    } else {
        const u32 curFlags = readU32Unit022948a4(self + 0x28cu);
        if ((curFlags & 0x200000u) != 0u) {
            if (readParamByteFallbackUnit022948a4(param) == 0u) {
                writeU32Unit022948a4(self + 0x28cu, curFlags & ~0x200000u);
            } else {
                writeU8Unit022948a4(out + 0x19u, 1u);
            }
        }
    }

    const f32 prevTimer1f0 = stepTargetTimersUnit022948a4(self, oneF);
    const u32 zeroBits = readGuestU32Unit022948a4(kUnit022948a4ZeroAddr);
    const f32 zeroF = std::bit_cast<f32>(zeroBits);
    if (readF32Unit022948a4(out + 0x00u) == zeroF) {
        callVoidUnit022948a4(0x0379241cu, self + 0x1e8u, oneF);
    } else {
        writeU32Unit022948a4(self + 0x1e8u, zeroBits);
    }

    const u32 paramDistFn = readU32Unit022948a4(readPtrUnit022948a4(param + 0xfcu) + 0xfcu);
    const f32 paramDist = callF32Unit022948a4(paramDistFn, param);
    const f32 maxDist = readF32Unit022948a4(readPtrUnit022948a4(self + 0x60u));
    const u32 negOneBits = readGuestU32Unit022948a4(kUnit022948a4NegOneAddr);
    const f32 negOneF = std::bit_cast<f32>(negOneBits);

    if (!(paramDist < maxDist) || static_cast<s32>(readParamByteFallbackUnit022948a4(param)) <= 0) {
        clearTargetTimersUnit022948a4(self, negOneBits, negOneF);
        return;
    }

    const f32 paramDist2 = callF32Unit022948a4(paramDistFn, param);
    const f32 distRatio = paramDist2 / readF32Unit022948a4(readPtrUnit022948a4(self + 0x60u));
    const f32 weight = std::fmaf(-distRatio, oneF, oneF);
    const f32 vfrDelta = readVfrDeltaUnit022948a4(0xc0u);
    const s32 stateVal = static_cast<s32>(readParamByteFallbackUnit022948a4(param));

    if (prevTimer1f0 < zeroF) {
        if (stateVal < 2) {
            writeU32Unit022948a4(self + 0x1f0u, negOneBits);
        } else if (!(readF32Unit022948a4(self + 0x1f0u) < zeroF)) {
            ensureModeTableUnit022948a4();
            const s32 zeroIdx = findModeIndexUnit022948a4(0u);
            if (static_cast<u32>(readS32Unit022948a4(out + 0x14u)) == static_cast<u32>(zeroIdx)) {
                ensureModeTableUnit022948a4();
                const s32 fallbackIdx = findModeIndexUnit022948a4(0xffffffffu);
                writeS32Unit022948a4(out + 0x14u, fallbackIdx == -1 ? 0 : fallbackIdx);
            }
        }
    } else if (stateVal >= 2) {
        const f32 chance =
            (readF32Unit022948a4(readPtrUnit022948a4(self + 0x68u)) * vfrDelta) * weight;
        if (randFloat01Unit022948a4(oneF) < chance) {
            writeF32Unit022948a4(self + 0x1f0u, negateF32Unit022948a4(readF32Unit022948a4(
                                                    readPtrUnit022948a4(self + 0x80u))));
            writeF32Unit022948a4(self + 0x1f4u, negateF32Unit022948a4(readF32Unit022948a4(
                                                    readPtrUnit022948a4(self + 0x7cu))));
        }
    }

    if (readF32Unit022948a4(self + 0x1f8u) < zeroF) {
        return;
    }

    if (readF32Unit022948a4(self + 0x1ecu) < zeroF) {
        f32 updated = readF32Unit022948a4(out + 0x00u) + readF32Unit022948a4(self + 0x21cu);
        const f32 loLimit = readGuestF32Unit022948a4(kUnit022948a4ConstCe78Addr);
        if (updated < loLimit) {
            updated = loLimit;
        } else if (updated > oneF) {
            updated = oneF;
        }
        writeF32Unit022948a4(out + 0x00u, updated);
        return;
    }

    const u32 curFlags = readU32Unit022948a4(self + 0x28cu);
    if ((curFlags & (1u << 14)) != 0u) {
        const f32 sgn = randSignF32Unit022948a4();
        const f32 halfF = readGuestF32Unit022948a4(kUnit022948a4HalfAddr);
        writeF32Unit022948a4(
            self + 0x21cu, (sgn * halfF) * readF32Unit022948a4(readPtrUnit022948a4(self + 0x78u)));
        const f32 durA = readF32Unit022948a4(readPtrUnit022948a4(self + 0x74u));
        const f32 durB = readF32Unit022948a4(readPtrUnit022948a4(self + 0x84u));
        writeF32Unit022948a4(self + 0x1ecu, negateF32Unit022948a4(durA + durB));
        writeF32Unit022948a4(self + 0x1f8u, negateF32Unit022948a4(durB));
        writeU32Unit022948a4(self + 0x28cu, curFlags & ~(1u << 14));
        writeF32Unit022948a4(self + 0x1f4u, negateF32Unit022948a4(readF32Unit022948a4(
                                                readPtrUnit022948a4(self + 0x7cu))));
        return;
    }

    const f32 chance2 =
        (readF32Unit022948a4(readPtrUnit022948a4(self + 0x6cu)) * vfrDelta) * weight;
    if (randFloat01Unit022948a4(oneF) < chance2) {
        const f32 sgn = randSignF32Unit022948a4();
        const f32 magRf = randFloat01Unit022948a4(oneF);
        const f32 kScale = readGuestF32Unit022948a4(kUnit022948a4ConstCe88Addr);
        const f32 mag = std::fmaf(magRf, kScale, kScale);
        writeF32Unit022948a4(self + 0x21cu,
                             (sgn * mag) * readF32Unit022948a4(readPtrUnit022948a4(self + 0x78u)));
        const f32 loDur = readF32Unit022948a4(readPtrUnit022948a4(self + 0x70u));
        const f32 hiDur = readF32Unit022948a4(readPtrUnit022948a4(self + 0x74u));
        const f32 durRf = randFloat01Unit022948a4(oneF);
        const f32 baseDur = readF32Unit022948a4(readPtrUnit022948a4(self + 0x84u));
        writeF32Unit022948a4(
            self + 0x1ecu, negateF32Unit022948a4(std::fmaf(durRf, hiDur - loDur, loDur) + baseDur));
        writeF32Unit022948a4(self + 0x1f8u, negateF32Unit022948a4(baseDur));
        writeF32Unit022948a4(self + 0x1f4u, negateF32Unit022948a4(readF32Unit022948a4(
                                                readPtrUnit022948a4(self + 0x7cu))));
    }
}

f32 evaluatePathObstacleAvoid0228ac4c(u8* self, u8* ctx, u8* outFlag) {
    const f32 oneF = readGuestF32Unit022948a4(kUnit022948a4OneAddr);
    if (readS32Unit022948a4(ctx + 0x2cu) < 3) {
        writeU32Unit022948a4(self + 0x22cu, 0u);
        return oneF;
    }

    botw::GuestLocal<Unit022948a4SafeString> eventStr;
    botw::GuestLocal<std::array<be<u32>, 2>> eventPair;
    eventStr.ptr()->cstr = kUnit022948a4EmptyStringAddr;
    eventStr.ptr()->vtbl = kUnit022948a4SafeStringVtblAddr;
    (*eventPair.ptr())[0] = readGuestU32Unit022948a4(kUnit022948a4EventPairAAddr);
    (*eventPair.ptr())[1] = readGuestU32Unit022948a4(kUnit022948a4EventPairBAddr);

    u8* const actor = readPtrUnit022948a4(self + 0x00u);
    if (callU32Unit022948a4(0x0370f4fcu, readPtrUnit022948a4(actor + 0x394u), 0x16u, eventStr.ptr(),
                            eventPair.ptr()->data(), 1u) != 0u) {
        botw::GuestLocal<Unit022948a4SafeString> expectedStr;
        expectedStr.ptr()->cstr = kUnit022948a4EventNameAddr;
        expectedStr.ptr()->vtbl = kUnit022948a4SafeStringVtblAddr;
        if (safeStringsEqualUnit022948a4(eventStr.ptr(), expectedStr.ptr())) {
            writeU32Unit022948a4(self + 0x22cu, 0u);
            return oneF;
        }
    }

    u8* const paramInit = readPtrUnit022948a4(ctx + 0x00u);
    const f32 startParam = callF32Unit022948a4(0x032fde24u, paramInit + 0x08u);
    u8* const paramScale = readPtrUnit022948a4(ctx + 0x00u);
    const f32 scaleLen = callF32Unit022948a4(0x032fdf34u, paramScale + 0x08u) *
                         readF32Unit022948a4(paramScale + 0xecu);
    const f32 totalLen = callF32Unit022948a4(0x032fdeacu, readPtrUnit022948a4(ctx + 0x00u) + 0x08u);
    const f32 heightScale = lookupParamPairUnit022948a4(readPtrUnit022948a4(ctx + 0x00u),
                                                        readS32Unit022948a4(ctx + 0x2cu), false);
    const f32 baseSpeed = readF32Unit022948a4(self + 0x1d4u);
    const bool flagActive = readGameDataFlagUnit022948a4(readU32Unit022948a4(self + 0x248u));

    u8* const actorCur = readPtrUnit022948a4(self + 0x00u);
    botw::GuestLocal<std::array<u8, 0x0c>> actorPos;
    writeU32Unit022948a4(actorPos.ptr()->data() + 0x00u, readU32Unit022948a4(actorCur + 0x204u));
    writeU32Unit022948a4(actorPos.ptr()->data() + 0x04u, readU32Unit022948a4(actorCur + 0x214u));
    writeU32Unit022948a4(actorPos.ptr()->data() + 0x08u, readU32Unit022948a4(actorCur + 0x224u));

    u8* const fwdVec = readPtrUnit022948a4(ctx + 0x04u) + 0x34u;
    if (readS32Unit022948a4(ctx + 0x224u) != 1) {
        writeU32Unit022948a4(self + 0x22cu, 0u);
        return oneF;
    }

    const f32 divConst = readGuestF32Unit022948a4(kUnit022948a4ConstCefcAddr);
    const f32 normDist = (baseSpeed * (totalLen / scaleLen)) / divConst;
    u8* const paramForList = readPtrUnit022948a4(ctx + 0x00u);
    u8* const listPtr = callPtrUnit022948a4(
        readU32Unit022948a4(readPtrUnit022948a4(paramForList + 0xfcu) + 0x6cu), paramForList);
    if (listPtr == nullptr) {
        writeU32Unit022948a4(self + 0x22cu, 0u);
        return oneF;
    }

    const u32 count = readU32Unit022948a4(listPtr + 0x00u);
    u8* seg = readPtrUnit022948a4(listPtr + 0x04u);
    u8* const end = seg + count * 0x58u;
    if (seg == end) {
        writeU32Unit022948a4(self + 0x22cu, 0u);
        return oneF;
    }

    const u32 zeroBits = readGuestU32Unit022948a4(kUnit022948a4ZeroAddr);
    const f32 zeroF = std::bit_cast<f32>(zeroBits);
    const f32 stepDist = baseSpeed / divConst;
    const f32 kCf0c = readGuestF32Unit022948a4(kUnit022948a4ConstCf0cAddr);
    const f32 kCf10 = readGuestF32Unit022948a4(kUnit022948a4ConstCf10Addr);
    const f32 kCf00 = readGuestF32Unit022948a4(kUnit022948a4ConstCf00Addr);
    const f32 kCf04 = readGuestF32Unit022948a4(kUnit022948a4ConstCf04Addr);
    const f32 kCf08 = readGuestF32Unit022948a4(kUnit022948a4ConstCf08Addr);
    const f32 kCf14 = readGuestF32Unit022948a4(kUnit022948a4ConstCf14Addr);
    const f32 kCf18 = readGuestF32Unit022948a4(kUnit022948a4ConstCf18Addr);
    const f32 kCf1c = readGuestF32Unit022948a4(kUnit022948a4ConstCf1cAddr);
    const f32 kCf20 = readGuestF32Unit022948a4(kUnit022948a4ConstCf20Addr);
    const f32 kCf24 = readGuestF32Unit022948a4(kUnit022948a4ConstCf24Addr);
    const f32 kCe60 = readGuestF32Unit022948a4(kUnit022948a4ConstCe60Addr);
    const f32 kCe68 = readGuestF32Unit022948a4(kUnit022948a4ConstCe68Addr);
    const f32 kCe88 = readGuestF32Unit022948a4(kUnit022948a4ConstCe88Addr);

    while (seg != end) {
        botw::GuestLocal<std::array<be<f32>, 2>> segRange;
        botw::GuestLocal<be<s32>> slotLocal;
        (*segRange.ptr())[0] = zeroF;
        (*segRange.ptr())[1] = zeroF;
        *slotLocal.ptr() = readS32Unit022948a4(ctx + 0x2cu);
        callVoidUnit022948a4(0x03303344u, seg, segRange.ptr()->data(), slotLocal.ptr());

        const f32 diffSeg = static_cast<f32>((*segRange.ptr())[1]) - startParam;
        const f32 wrapLen = fselUnit022948a4(diffSeg, zeroF, totalLen);
        const f32 segPos = stepDist * ((diffSeg + wrapLen) / scaleLen);

        botw::GuestLocal<be<f32>> distOut;
        botw::GuestLocal<be<f32>> heightOut;
        botw::GuestLocal<be<f32>> lateralOut;
        *distOut.ptr() = zeroF;
        *heightOut.ptr() = oneF;
        *lateralOut.ptr() = zeroF;

        bool useCached = false;
        bool skipSeg = false;
        if (readU8Unit022948a4(ctx + 0x1ecu) != 0u && readU8Unit022948a4(ctx + 0x1edu) != 0u &&
            seg == readPtrUnit022948a4(self + 0x22cu)) {
            useCached = true;
        } else {
            const f32 modeWeight = flagActive ? kCf10 : kCf0c;
            const u32 isNewSeg = seg != readPtrUnit022948a4(self + 0x22cu) ? 1u : 0u;
            const f32 hitScore = callF32Unit022948a4(
                0x03302aa8u, seg, readPtrUnit022948a4(ctx + 0x08u), actorPos.ptr()->data(), fwdVec,
                ctx + 0x1bcu, isNewSeg, distOut.ptr(), lateralOut.ptr(), heightOut.ptr(), baseSpeed,
                heightScale, normDist, segPos, modeWeight, kCf00, zeroF);
            if (!(hitScore < zeroF)) {
                writePtrUnit022948a4(self + 0x22cu, seg);
                writeF32Unit022948a4(self + 0x230u, static_cast<f32>(*distOut.ptr()));
                writeF32Unit022948a4(self + 0x234u, static_cast<f32>(*lateralOut.ptr()));
                writeF32Unit022948a4(self + 0x238u, static_cast<f32>(*heightOut.ptr()));
            } else if (seg == readPtrUnit022948a4(self + 0x22cu)) {
                writeU32Unit022948a4(self + 0x22cu, 0u);
                useCached = true;
            } else {
                skipSeg = true;
            }
        }

        if (skipSeg) {
            seg += 0x58u;
            continue;
        }

        if (useCached) {
            const f32 vfrDelta = readVfrDeltaUnit022948a4(0xccu);
            const f32 decDist = std::fmaf(-baseSpeed, vfrDelta, readF32Unit022948a4(self + 0x230u));
            *distOut.ptr() = fselUnit022948a4(decDist, decDist, zeroF);
            *lateralOut.ptr() = readF32Unit022948a4(self + 0x234u);
            *heightOut.ptr() = readF32Unit022948a4(self + 0x238u);
        }

        const f32 curDist = static_cast<f32>(*distOut.ptr());
        const f32 curHeight = static_cast<f32>(*heightOut.ptr());
        const f32 curLateral = static_cast<f32>(*lateralOut.ptr());
        const f32 projLen = (((curDist / baseSpeed) * divConst) * scaleLen) * curLateral;

        const f32 checkThr = flagActive ? oneF : zeroF;
        if (callU32Unit022948a4(0x032fdcb0u, readPtrUnit022948a4(ctx + 0x00u) + 0x08u, seg,
                                checkThr) != 0u) {
            const f32 extraArg = flagActive ? kCf1c : kCf20;
            callVoidUnit022948a4(0x0228aa4cu, self, readPtrUnit022948a4(ctx + 0x00u),
                                 readPtrUnit022948a4(ctx + 0x08u), readPtrUnit022948a4(ctx + 0x04u),
                                 readF32Unit022948a4(seg + 0x0cu), readF32Unit022948a4(seg + 0x14u),
                                 heightScale * readF32Unit022948a4(seg + 0x28u), curHeight,
                                 extraArg);
            return zeroF;
        }

        if ((readU8Unit022948a4(self + 0x28bu) & 1u) != 0u &&
            callU32Unit022948a4(0x033a5e98u, self + 0x98u) != 0u &&
            callU32Unit022948a4(0x033a5e98u, self + 0xe8u) != 0u) {
            const f32 posX = readF32Unit022948a4(actorPos.ptr()->data() + 0x00u);
            const f32 posZ = readF32Unit022948a4(actorPos.ptr()->data() + 0x08u);
            const f32 fwdX = readF32Unit022948a4(fwdVec + 0x00u);
            const f32 fwdZ = readF32Unit022948a4(fwdVec + 0x08u);
            const u8* const ptA = callPtrUnit022948a4(0x033a6198u, self + 0x108u);
            const u8* const ptB = callPtrUnit022948a4(0x033a6198u, self + 0x108u);
            const f32 targetX = readF32Unit022948a4(ptA + 0x00u);
            const f32 targetZ = readF32Unit022948a4(ptB + 0x08u);
            const f32 dx = targetX - std::fmaf(fwdX, curDist, posX);
            const f32 dz = targetZ - std::fmaf(fwdZ, curDist, posZ);
            const f32 dot = std::fmaf(dz, fwdZ, dx * fwdX);
            const f32 rx = dx - fwdX;
            const f32 rz = dz - fwdZ;
            const f32 perpSq = std::fmaf(-dot, dot, std::fmaf(rx, rx, rz * rz));
            if (dot > zeroF && perpSq < kCf08) {
                seg += 0x58u;
                continue;
            }
        }

        f32 testLateral = curLateral;
        if (curLateral < kCf18) {
            const f32 maxDelta = flagActive ? kCf00 : kCe68;
            f32 delta = curDist * kCf04;
            if (delta > maxDelta) {
                delta = maxDelta;
            }
            testLateral = curLateral - delta;
            if (!(testLateral >= kCe60)) {
                testLateral = kCe60;
            }
        } else if (curLateral > kCf14) {
            const f32 maxDelta = flagActive ? kCf00 : kCe68;
            f32 delta = curDist * kCf04;
            if (delta > maxDelta) {
                delta = maxDelta;
            }
            testLateral = curLateral + delta;
        }

        if (callU32Unit022948a4(0x032fdc14u, readPtrUnit022948a4(ctx + 0x00u) + 0x08u, seg, outFlag,
                                testLateral, projLen, curHeight) != 0u) {
            if (readU8Unit022948a4(outFlag) != 0u) {
                f32 retVal = (curDist - kCf24) * kCe88;
                if (!(retVal < zeroF)) {
                    if (retVal > oneF) {
                        retVal = oneF;
                    }
                    return retVal;
                }
            }
            return zeroF;
        }

        seg += 0x58u;
    }

    writeU32Unit022948a4(self + 0x22cu, 0u);
    return oneF;
}

void collectBlockedAngleSpans0228e5ec(u8* self, u8* ringBuf, u8* ctx, s32 forcedIdx, f32 radius) {
    const u32 baseSpread = readGuestU32Unit022948a4(kUnit022948a4SpreadAngleAddr);
    const f32 angleScale = readGuestF32Unit022948a4(kUnit022948a4AngleScaleAddr);
    const f32 angFull = convertUnsignedU32ToF32Unit022948a4(baseSpread) * angleScale;
    const f32 angHalf = convertUnsignedU32ToF32Unit022948a4(baseSpread >> 1) * angleScale;

    const std::array<f32, 5> angles = {
        negateF32Unit022948a4(angFull), negateF32Unit022948a4(angHalf), 0.0f, angHalf, angFull,
    };
    constexpr std::array<u32, 5> kSlotOrder = {1u, 3u, 0u, 4u, 2u};

    const f32 zeroF = readGuestF32Unit022948a4(kUnit022948a4ZeroAddr);
    const f32 oneF = readGuestF32Unit022948a4(kUnit022948a4OneAddr);
    const f32 maxAngle = readGuestF32Unit022948a4(kUnit022948a4MaxAngleAddr);
    const f32 negMaxAngle = readGuestF32Unit022948a4(kUnit022948a4NegOneAddr);
    const f32 defaultHalf = readGuestF32Unit022948a4(kUnit022948a4DefaultHalfAngleAddr);
    const f32 biasSelected = readGuestF32Unit022948a4(kUnit022948a4ConstCf0cAddr);

    bool inSpan = false;
    bool foundClear = false;
    s32 bestIdx = -1;
    f32 spanStart = 0.0f;
    f32 spanEnd = 0.0f;
    f32 spanLo = 0.0f;
    f32 spanHi = 0.0f;
    f32 prevStart = 0.0f;

    for (s32 idx = 0; idx < 6; ++idx) {
        if (!foundClear && forcedIdx < 0 && idx < 5) {
            const u32 slot = kSlotOrder[static_cast<u32>(idx)];
            if (isRaySlotClearUnit022948a4(ctx, slot)) {
                foundClear = true;
                bestIdx = idx;
            } else if (bestIdx < 0) {
                bestIdx = idx;
            } else {
                const s32 savedIdx =
                    static_cast<s32>(static_cast<s8>(readU8Unit022948a4(self + 0x28au)));
                const f32 curBias = idx == savedIdx ? biasSelected : zeroF;
                const f32 bestBias = bestIdx == savedIdx ? biasSelected : zeroF;
                const f32 curScore = readRaySlotDistUnit022948a4(ctx, slot) + curBias;
                const f32 bestScore =
                    readRaySlotDistUnit022948a4(ctx, kSlotOrder[static_cast<u32>(bestIdx)]) +
                    bestBias;
                if (curScore > bestScore) {
                    bestIdx = idx;
                }
            }
        }

        if (inSpan) {
            if (idx == 5 || idx == forcedIdx ||
                isRaySlotClearUnit022948a4(ctx, kSlotOrder[static_cast<u32>(idx)])) {
                if (idx < 5) {
                    const f32 lim = angles[static_cast<u32>(idx)];
                    if (lim < spanEnd) {
                        spanEnd = lim;
                    }
                }
                const bool writeStartFirst = foundClear && forcedIdx < 0;
                pushAngleSpanUnit022948a4(ringBuf, spanStart, spanEnd, spanLo, spanHi,
                                          writeStartFirst);
                inSpan = false;
                continue;
            }
        } else if (idx == 5 || isRaySlotClearUnit022948a4(ctx, kSlotOrder[static_cast<u32>(idx)])) {
            continue;
        }

        const u32 slot = kSlotOrder[static_cast<u32>(idx)];
        const f32 dist = readRaySlotDistUnit022948a4(ctx, slot);
        const f32 centerAng = angles[static_cast<u32>(idx)];
        f32 loAng = 0.0f;
        f32 hiAng = 0.0f;
        f32 depth = 0.0f;
        if (dist > zeroF) {
            f32 sinArg = (radius + radius) / (dist + radius);
            if (sinArg > oneF) {
                sinArg = oneF;
            }
            const f32 halfArc = callF32Unit022948a4(0x04211088u, sinArg);
            loAng = centerAng - halfArc;
            hiAng = centerAng + halfArc;
            const f32 cosVal = callF32Unit022948a4(0x04210d48u, centerAng);
            depth = std::fmaf(dist + radius, cosVal, -radius);
        } else {
            loAng = centerAng - defaultHalf;
            hiAng = centerAng + defaultHalf;
            depth = zeroF;
        }

        if (!inSpan) {
            prevStart = idx < 1 ? maxAngle : angles[static_cast<u32>(idx - 1)];
            spanStart = loAng < prevStart ? prevStart : loAng;
            spanEnd = hiAng;
            spanHi = fselUnit022948a4(centerAng, depth, negMaxAngle);
            spanLo = fselUnit022948a4(-centerAng, depth, negMaxAngle);
            inSpan = true;
        } else {
            const f32 clampedLo = loAng < prevStart ? prevStart : loAng;
            spanStart = fselUnit022948a4(spanStart - clampedLo, clampedLo, spanStart);
            spanEnd = fselUnit022948a4(spanEnd - hiAng, spanEnd, hiAng);
            if (!(centerAng > zeroF)) {
                spanLo = fselUnit022948a4(spanLo - depth, depth, spanLo);
            }
            if (!(centerAng < zeroF)) {
                spanHi = fselUnit022948a4(spanHi - depth, depth, spanHi);
            }
        }
    }

    if (forcedIdx < 0) {
        if (!foundClear) {
            writeS32Unit022948a4(ringBuf + 0x08u, 0);
            writeS32Unit022948a4(ringBuf + 0x0cu, 0);
            collectBlockedAngleSpans0228e5ec(self, ringBuf, ctx, bestIdx, radius);
            writeU8Unit022948a4(self + 0x28au, static_cast<u8>(bestIdx));
        } else {
            writeU8Unit022948a4(self + 0x28au, 0xffu);
        }
    }
}

} // namespace uking

BOTW_EXPORT(0x0228b89c, &uking::updateAvoidanceSteering0228b89c);
BOTW_EXPORT(0x02286e48, &uking::updateTargetBehaviorTimers02286e48);
BOTW_EXPORT(0x0228ac4c, &uking::evaluatePathObstacleAvoid0228ac4c);
BOTW_EXPORT(0x0228e5ec, &uking::collectBlockedAngleSpans0228e5ec);
