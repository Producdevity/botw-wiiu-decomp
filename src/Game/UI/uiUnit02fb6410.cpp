#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace detail_02fb6410 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kFloatZeroAddr = 0x102412b4u;
constexpr u32 kFloatOneAddr = 0x102412b8u;
constexpr u32 kUintToDoubleBiasAddr = 0x102413c0u;

constexpr u32 kTrackingScalePaneAddr = 0x102414d0u;
constexpr u32 kTrackingIconKeyAddr = 0x102414dcu;

constexpr u32 kOverlayVtblCAddr = 0x102415ccu;
constexpr u32 kOverlayVtbl10Addr = 0x1024158cu;
constexpr u32 kOverlayVtblA8Addr = 0x1024159cu;
constexpr u32 kOverlayVtblA4Addr = 0x102415b4u;
constexpr u32 kSubObjAVtblAddr = 0x102183e4u;
constexpr u32 kSubObjBVtblAddr = 0x1021844cu;
constexpr u32 kDelegateVtblAAddr = 0x10240f60u;
constexpr u32 kDelegateVtblBAddr = 0x10240f78u;
constexpr u32 kSubObjASlot98Addr = 0x10549db0u;
constexpr u32 kSubObjASlot9CAddr = 0x10549db4u;
constexpr u32 kDelegateFnAAddr = 0x02e85594u;
constexpr u32 kDelegateFnBAddr = 0x02e856bcu;
constexpr u32 kDelegateFnCAddr = 0x02e85b20u;
constexpr u32 kFixedStrVtblInitAddr = 0x10240e70u;
constexpr u32 kFixedStrVtblFinalAddr = 0x10240ea0u;

constexpr u32 kTrackingMgrGlobalAddr = 0x1046ce48u;
constexpr u32 kTrackingParamBAddr = 0x1046acd0u;
constexpr u32 kTrackingParamAAddr = 0x1046acd4u;
constexpr u32 kTrackingScaleArg2Addr = 0x1046acd8u;
constexpr u32 kTrackingScaleArg1Addr = 0x1046acdcu;
constexpr u32 kTrackingDivAddr = 0x10541ed8u;
constexpr u32 kTrackingShowFlagAddr = 0x1046ad11u;
constexpr u32 kBeaconArg2Addr = 0x1046ace0u;
constexpr u32 kBeaconArg1Addr = 0x1046ace4u;

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kVecNewAddr = 0x0420cbd8u;
constexpr u32 kBaseCtorAddr = 0x03008710u;
constexpr u32 kCriticalSectionCtorAddr = 0x030bb49cu;
constexpr u32 kSubObjBaseCtorAddr = 0x02e83390u;
constexpr u32 kTailSubObjInitAddr = 0x030c174cu;
constexpr u32 kBufferedSafeStringInitAddr = 0x030b0fbcu;
constexpr u32 kMarkerEntryCtorAddr = 0x02fb8670u;
constexpr u32 kDestroyHandleAddr = 0x031f9d70u;
constexpr u32 kGetFrameCountAddr = 0x03c457dcu;
constexpr u32 kSetPaneTextureAddr = 0x03082d88u;
constexpr u32 kConstructEmptyStrPairAddr = 0x03a38bf4u;
constexpr u32 kUpdateWorldPosPaneAddr = 0x02fb3358u;
constexpr u32 kCalcScreenDepthAddr = 0x02fb32e8u;
constexpr u32 kCalcIconScaleAddr = 0x02fb23d4u;
constexpr u32 kClearTrackingPinAddr = 0x02fb2e00u;
constexpr u32 kIsPointVisibleAddr = 0x02fb488cu;
constexpr u32 kBindTrackingTexturesAddr = 0x02fb4938u;
constexpr u32 kShowDebugBannerAddr = 0x02b418c4u;
constexpr u32 kGetTrackingHandleAAddr = 0x03172584u;
constexpr u32 kGetTrackingHandleBAddr = 0x031727e4u;
constexpr u32 kGetTrackingFlagAddr = 0x031724f4u;
constexpr u32 kGetActorIdAddr = 0x030e08e8u;
constexpr u32 kGetActorPosAddr = 0x030e3d28u;
constexpr u32 kGetActorYOffsetAddr = 0x030e3ed8u;
constexpr u32 kQueryActorSubObjBAddr = 0x030e0790u;
constexpr u32 kGetActorNameAddr = 0x030e1d1cu;

constexpr u32 kOverlayAllocSize = 0x25b8u;
constexpr u32 kMarkerCount = 10u;
constexpr u32 kMarkerStride = 0x1cu;
constexpr u32 kHistoryCount = 50u;
constexpr u32 kTrackingTagHash = 0xe09808b3u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u32 guestAddrOf(const u8* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* ptrAdd(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* ptrAddConst(const u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, const u8* val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = guestAddrOf(val);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return guestPtr(botw::abi::call<u32>(target, std::forward<Args>(args)...));
}

template <typename Ret, typename... Args> inline Ret vcallAt(u8* vtbl, u32 offset, Args&&... args) {
    return botw::abi::call<Ret>(readU32(ptrAdd(vtbl, static_cast<s32>(offset))),
                                std::forward<Args>(args)...);
}

inline f32 u32ToF32(u32 value) {
    const u64 bits = (UINT64_C(0x43300000) << 32) | static_cast<u64>(value);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(kUintToDoubleBiasAddr));
}

inline void copyVec3Raw(u8* dst, const u8* src) {
    writeU32(ptrAdd(dst, 0x00), readU32(ptrAddConst(src, 0x00)));
    writeU32(ptrAdd(dst, 0x04), readU32(ptrAddConst(src, 0x04)));
    writeU32(ptrAdd(dst, 0x08), readU32(ptrAddConst(src, 0x08)));
}

inline void fillNegOne(u8* dst, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        writeU32(ptrAdd(dst, static_cast<s32>(i * 4u)), 0xffffffffu);
    }
}

inline void initZeroPtrArray(u8* ptr) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x0cu);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), 0u);
        writeU32(ptrAdd(ptr, 0x00), 0u);
        writeU32(ptrAdd(ptr, 0x08), 0u);
    }
}

inline void initVec3Bits(u8* ptr, u32 bits) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x0cu);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), bits);
        writeU32(ptrAdd(ptr, 0x00), bits);
        writeU32(ptrAdd(ptr, 0x08), bits);
    }
}

inline void initNodePool(u8* pool, u32 poolSize, u32 nodeStride) {
    if (pool == nullptr) {
        pool = callPtr(kOperatorNewAddr, poolSize);
    }
    if (pool == nullptr) {
        return;
    }
    u8* listHdr = pool;
    if (listHdr == nullptr) {
        listHdr = callPtr(kOperatorNewAddr, 0x18u);
    }
    if (listHdr != nullptr) {
        u8* listImpl = listHdr;
        if (listImpl == nullptr) {
            listImpl = callPtr(kOperatorNewAddr, 0x0cu);
        }
        if (listImpl != nullptr) {
            const u32 selfAddr = guestAddrOf(listImpl);
            writeU32(ptrAdd(listImpl, 0x04), selfAddr);
            writeU32(ptrAdd(listImpl, 0x08), 0u);
            writeU32(ptrAdd(listImpl, 0x00), selfAddr);
        }
        writeU32(ptrAdd(listHdr, 0x10), 0u);
        writeU32(ptrAdd(listHdr, 0x0c), 0u);
        writeU32(ptrAdd(listHdr, 0x14), 0u);
    }
    u8* const firstNode = ptrAdd(pool, 0x18);
    writeU32(ptrAdd(pool, 0x0c), guestAddrOf(firstNode));
    for (u32 i = 0u; i < 9u; ++i) {
        u8* const cur = ptrAdd(firstNode, static_cast<s32>(i * nodeStride));
        u8* const next = ptrAdd(firstNode, static_cast<s32>((i + 1u) * nodeStride));
        writeU32(cur, guestAddrOf(next));
    }
    writeU32(ptrAdd(firstNode, static_cast<s32>(9u * nodeStride)), 0u);
    writeU32(ptrAdd(pool, 0x10), guestAddrOf(firstNode));
    writeU32(ptrAdd(pool, 0x14), 10u);
}

inline void initDelegate(u8* dst, u8* owner, u32 fnAddr, u32 vtblAddr) {
    if (dst == nullptr) {
        dst = callPtr(kOperatorNewAddr, 0x10u);
    }
    if (dst == nullptr) {
        return;
    }
    writeU32(ptrAdd(dst, 0x04), guestAddrOf(owner));
    writeU32(ptrAdd(dst, 0x00), vtblAddr);
    writeU32(ptrAdd(dst, 0x08), 0x0000ffffu);
    writeU32(ptrAdd(dst, 0x0c), fnAddr);
}

inline void initColorAnimParams(u8* dst, u32 zeroBits, u32 oneBits) {
    if (dst == nullptr) {
        dst = callPtr(kOperatorNewAddr, 0x18u);
    }
    if (dst == nullptr) {
        return;
    }
    initVec3Bits(dst, zeroBits);
    writeU32(ptrAdd(dst, 0x10), oneBits);
    writeU32(ptrAdd(dst, 0x0c), zeroBits);
    writeU8(ptrAdd(dst, 0x14), 0u);
}

inline void initActorHandle(u8* handle) {
    writeU8(ptrAdd(handle, 0x00), 0u);
    writeU32(ptrAdd(handle, 0x04), 0u);
    writeU8(ptrAdd(handle, 0x08), 0u);
}

inline void initSafeString(u8* dst, u32 strAddr) {
    writeU32(ptrAdd(dst, 0x00), strAddr);
    writeU32(ptrAdd(dst, 0x04), kSafeStringVtblAddr);
}

inline void updateTrackingPosAndGauge(u8* self, u8* pos, f32 zeroF, f32 paramA, f32 paramB,
                                      f32 paramDiv, f32& outVal) {
    u8* const widget = readPtr(ptrAdd(self, 0x2280));
    u8* const root = readPtr(ptrAdd(readPtr(ptrAdd(widget, 0x0c)), 0x0c));
    callVoid(kUpdateWorldPosPaneAddr, zeroF, zeroF, self, root, pos, 0u);
    botw::GuestLocal<std::array<u8, 0x0cu>> posCopy;
    copyVec3Raw(posCopy.ptr()->data(), pos);
    u8* const widget2 = readPtr(ptrAdd(self, 0x2280));
    u8* const root2 = readPtr(ptrAdd(readPtr(ptrAdd(widget2, 0x0c)), 0x0c));
    outVal = callF32(kCalcScreenDepthAddr, paramA, paramB, self, root2, posCopy.ptr()->data());
    const f32 ratio = (outVal - paramA) / paramDiv;
    u8* const gauge = readPtr(ptrAdd(self, 0x2290));
    const f32 maxF = u32ToF32(callU32(kGetFrameCountAddr, gauge));
    u8* const gauge2 = readPtr(ptrAdd(self, 0x2290));
    vcallAt<void>(readPtr(ptrAdd(gauge2, 0x14)), 0xbcu, gauge2, ratio * maxF);
}

inline void updateBeaconPos(u8* self, u8* pos, f32 zeroF) {
    u8* const ctrl = readPtr(ptrAdd(self, 0x22b0));
    u8* const root = readPtr(ptrAdd(readPtr(ptrAdd(ctrl, 0x0c)), 0x0c));
    callVoid(kUpdateWorldPosPaneAddr, zeroF, zeroF, self, root, pos, 0u);
    botw::GuestLocal<std::array<u8, 0x0cu>> posCopy;
    copyVec3Raw(posCopy.ptr()->data(), pos);
    u8* const ctrl2 = readPtr(ptrAdd(self, 0x22b0));
    u8* const root2 = readPtr(ptrAdd(readPtr(ptrAdd(ctrl2, 0x0c)), 0x0c));
    callVoid(kCalcScreenDepthAddr, readGuestF32(kBeaconArg1Addr), readGuestF32(kBeaconArg2Addr),
             self, root2, posCopy.ptr()->data());
}

#endif // BOTW_GUEST_LAYOUT

} // namespace detail_02fb6410

namespace uking {

u8* constructHudOverlay_02faf518(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02fb6410;
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, kOverlayAllocSize);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(kBaseCtorAddr, self);
    writeU32(ptrAdd(self, 0x0c), kOverlayVtblCAddr);
    writeU32(ptrAdd(self, 0x10), kOverlayVtbl10Addr);
    writeU32(ptrAdd(self, 0xa8), kOverlayVtblA8Addr);
    writeU32(ptrAdd(self, 0xa4), kOverlayVtblA4Addr);

    u8* lockA = ptrAdd(self, 0x1b68);
    if (lockA == nullptr) {
        lockA = callPtr(kOperatorNewAddr, 0x48u);
    }
    if (lockA != nullptr) {
        callVoid(kCriticalSectionCtorAddr, lockA);
        initZeroPtrArray(ptrAdd(lockA, 0x3c));
    }

    initZeroPtrArray(ptrAdd(self, 0x1bb0));
    u8* maskPtr = ptrAdd(self, 0x1bbc);
    if (maskPtr == nullptr) {
        maskPtr = callPtr(kOperatorNewAddr, 0x04u);
    }
    if (maskPtr != nullptr) {
        writeU32(maskPtr, 0u);
    }
    initZeroPtrArray(ptrAdd(self, 0x1bc0));
    initZeroPtrArray(ptrAdd(self, 0x1bcc));
    initZeroPtrArray(ptrAdd(self, 0x1bd8));

    callVoid(kVecNewAddr, ptrAdd(self, 0x1be4), kMarkerCount, kMarkerStride, kMarkerEntryCtorAddr);

    const u32 zeroBits = readGuestU32(kFloatZeroAddr);
    const u32 oneBits = readGuestU32(kFloatOneAddr);

    writeU32(ptrAdd(self, 0x1e90), guestAddrOf(ptrAdd(self, 0x1dc4)));
    writeU32(ptrAdd(self, 0x1e8c), guestAddrOf(ptrAdd(self, 0x1cfc)));
    initVec3Bits(ptrAdd(self, 0x1e94), zeroBits);
    writeU8(ptrAdd(self, 0x1ea0), 0u);

    u8* lockB = ptrAdd(self, 0x1ea4);
    if (lockB == nullptr) {
        lockB = callPtr(kOperatorNewAddr, 0x194u);
    }
    if (lockB != nullptr) {
        callVoid(kCriticalSectionCtorAddr, lockB);
        initNodePool(ptrAdd(lockB, 0x3c), 0x158u, 0x20u);
    }

    initNodePool(ptrAdd(self, 0x2038), 0x248u, 0x38u);

    writeU32(ptrAdd(self, 0x2280), 0u);
    writeU32(ptrAdd(self, 0x2294), 0u);
    writeU32(ptrAdd(self, 0x229c), 0xffffffffu);
    writeU32(ptrAdd(self, 0x228c), 0u);
    writeU32(ptrAdd(self, 0x2288), 0u);
    writeU32(ptrAdd(self, 0x22a0), 0u);
    writeU32(ptrAdd(self, 0x2290), 0u);
    writeU32(ptrAdd(self, 0x2298), 0u);
    writeU32(ptrAdd(self, 0x2284), 0u);
    initVec3Bits(ptrAdd(self, 0x22a4), zeroBits);

    writeU32(ptrAdd(self, 0x22b0), 0u);
    writeU8(ptrAdd(self, 0x22c5), 0u);
    writeU32(ptrAdd(self, 0x22bc), 0xffffffffu);
    writeU32(ptrAdd(self, 0x22cc), zeroBits);
    writeU32(ptrAdd(self, 0x22c0), 0xffffffffu);
    writeU8(ptrAdd(self, 0x22c4), 0u);
    writeU32(ptrAdd(self, 0x22b8), 0u);
    writeU32(ptrAdd(self, 0x22b4), 0u);
    writeU32(ptrAdd(self, 0x22c8), zeroBits);
    writeU32(ptrAdd(self, 0x22d0), zeroBits);
    writeU32(ptrAdd(self, 0x22d4), zeroBits);
    initVec3Bits(ptrAdd(self, 0x22d8), zeroBits);
    writeU32(ptrAdd(self, 0x22e4), 0u);

    u8* subA = ptrAdd(self, 0x22e8);
    if (subA == nullptr) {
        subA = callPtr(kOperatorNewAddr, 0xc4u);
    }
    if (subA != nullptr) {
        callVoid(kSubObjBaseCtorAddr, subA);
        writeU32(ptrAdd(subA, 0x7c), 0u);
        writeU32(ptrAdd(subA, 0x78), 0u);
        writeU32(ptrAdd(subA, 0x74), kSubObjAVtblAddr);
        initColorAnimParams(ptrAdd(subA, 0x80), zeroBits, oneBits);
        writeU32(ptrAdd(subA, 0x98), readGuestU32(kSubObjASlot98Addr));
        writeU32(ptrAdd(subA, 0x9c), readGuestU32(kSubObjASlot9CAddr));
        writeU32(ptrAdd(subA, 0xa0), 4u);
        initDelegate(ptrAdd(subA, 0xa4), subA, kDelegateFnAAddr, kDelegateVtblAAddr);
        initDelegate(ptrAdd(subA, 0xb4), subA, kDelegateFnBAddr, kDelegateVtblAAddr);
    }

    u8* subB = ptrAdd(self, 0x23ac);
    if (subB == nullptr) {
        subB = callPtr(kOperatorNewAddr, 0x8cu);
    }
    if (subB != nullptr) {
        callVoid(kSubObjBaseCtorAddr, subB);
        writeU32(ptrAdd(subB, 0x74), kSubObjBVtblAddr);
        initDelegate(ptrAdd(subB, 0x7c), subB, kDelegateFnCAddr, kDelegateVtblBAddr);
    }

    u8* vec2 = ptrAdd(self, 0x2438);
    if (vec2 == nullptr) {
        vec2 = callPtr(kOperatorNewAddr, 0x08u);
    }
    if (vec2 != nullptr) {
        writeU32(ptrAdd(vec2, 0x04), zeroBits);
        writeU32(ptrAdd(vec2, 0x00), zeroBits);
    }
    writeU32(ptrAdd(self, 0x2448), zeroBits);
    writeU32(ptrAdd(self, 0x2444), zeroBits);
    writeU32(ptrAdd(self, 0x2440), zeroBits);
    initColorAnimParams(ptrAdd(self, 0x244c), zeroBits, oneBits);
    writeU8(ptrAdd(self, 0x2465), 0u);
    writeU32(ptrAdd(self, 0x2468), 0u);
    writeU8(ptrAdd(self, 0x2464), 0u);

    callVoid(kTailSubObjInitAddr, ptrAdd(self, 0x246c));
    writeU32(ptrAdd(self, 0x2524), zeroBits);
    writeU32(ptrAdd(self, 0x2528), zeroBits);

    u8* strObj = ptrAdd(self, 0x252c);
    if (strObj == nullptr) {
        strObj = callPtr(kOperatorNewAddr, 0x8cu);
    }
    if (strObj != nullptr) {
        writeU32(ptrAdd(strObj, 0x00), guestAddrOf(ptrAdd(strObj, 0x0c)));
        writeU32(ptrAdd(strObj, 0x04), kBufferedSafeStringVtblAddr);
        writeU32(ptrAdd(strObj, 0x08), 0x80u);
        callVoid(kBufferedSafeStringInitAddr, strObj);
        writeU32(ptrAdd(strObj, 0x04), kFixedStrVtblInitAddr);
        writeU8(readPtr(strObj), readGuestU8(kNullCharAddr));
        writeU32(ptrAdd(strObj, 0x04), kFixedStrVtblFinalAddr);
    }

    fillNegOne(ptrAdd(self, 0x1cfc), kHistoryCount);
    fillNegOne(ptrAdd(self, 0x1dc4), kHistoryCount);
    return self;
#else
    return self;
#endif
}

void updateHudTrackingPin_02fb4aac(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02fb6410;
    u8* const mgr = readGuestPtr(kTrackingMgrGlobalAddr);
    botw::GuestLocal<std::array<u8, 0x0cu>> handleA;
    initActorHandle(handleA.ptr()->data());
    const u32 hasA = callU32(kGetTrackingHandleAAddr, mgr, handleA.ptr()->data());

    botw::GuestLocal<std::array<u8, 0x0cu>> handleB;
    initActorHandle(handleB.ptr()->data());
    const u32 hasB = callU32(kGetTrackingHandleBAddr, mgr, 1u, 0u, handleB.ptr()->data());

    const u32 idA = callU32(kGetActorIdAddr, handleA.ptr()->data());
    u8* const entries = ptrAdd(self, 0x1be4);
    bool foundActive = false;
    for (u32 idx = 9u; idx >= 1u; --idx) {
        u8* const entry =
            (idx < kMarkerCount) ? ptrAdd(entries, static_cast<s32>(idx * kMarkerStride)) : entries;
        if (readU32(ptrAdd(entry, 0x14)) == idA && readU8(ptrAdd(entry, 0x19)) != 0u) {
            foundActive = true;
            break;
        }
    }
    u8* const iconGauge = readPtr(ptrAdd(self, 0x2294));
    vcallAt<void>(readPtr(ptrAdd(iconGauge, 0x14)), foundActive ? 0xd4u : 0xccu, iconGauge);

    const u32 modeFlag = callU32(kGetTrackingFlagAddr, mgr);
    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 oneF = readGuestF32(kFloatOneAddr);
    const f32 paramA = readGuestF32(kTrackingParamAAddr);
    const f32 paramB = readGuestF32(kTrackingParamBAddr);
    const f32 paramDiv = readGuestF32(kTrackingDivAddr);

    if (modeFlag != 0u) {
        if (hasA != 0u) {
            botw::GuestLocal<std::array<u8, 0x0cu>> pos;
            copyVec3Raw(pos.ptr()->data(), callPtr(kGetActorPosAddr, handleA.ptr()->data()));
            const u32 targetId = callU32(kGetActorIdAddr, handleA.ptr()->data());
            const u32 visible = callU32(kIsPointVisibleAddr, self, pos.ptr()->data());
            u8* const root =
                readPtr(ptrAdd(readPtr(ptrAdd(readPtr(ptrAdd(self, 0x2280)), 0x0c)), 0x0c));
            if (visible == 0u) {
                writeU8(ptrAdd(root, 0x44), static_cast<u8>(readU8(ptrAdd(root, 0x44)) & 0xfeu));
            } else {
                writeU8(ptrAdd(root, 0x44),
                        static_cast<u8>((readU8(ptrAdd(root, 0x44)) & 0xfeu) + 1u));
                const f32 yOff = callF32(kGetActorYOffsetAddr, handleA.ptr()->data());
                const f32 newY = readF32(ptrAdd(pos.ptr()->data(), 0x04)) + yOff;
                writeF32(ptrAdd(pos.ptr()->data(), 0x04), newY);
                writeU32(ptrAdd(self, 0x22a4), readU32(ptrAdd(pos.ptr()->data(), 0x00)));
                writeF32(ptrAdd(self, 0x22a8), newY);
                writeU32(ptrAdd(self, 0x22ac), readU32(ptrAdd(pos.ptr()->data(), 0x08)));
                f32 depthVal = zeroF;
                updateTrackingPosAndGauge(self, pos.ptr()->data(), zeroF, paramA, paramB, paramDiv,
                                          depthVal);
                if (readPtr(ptrAdd(self, 0x228c)) == nullptr ||
                    readU32(ptrAdd(self, 0x22bc)) != targetId) {
                    u8* const g84 = readPtr(ptrAdd(self, 0x2284));
                    vcallAt<void>(readPtr(ptrAdd(g84, 0x14)), 0xacu, g84, oneF);
                    writePtr(ptrAdd(self, 0x228c), g84);
                }
                u8* const widget = readPtr(ptrAdd(self, 0x2280));
                vcallAt<void>(readPtr(ptrAdd(widget, 0x10)), 0x2cu, widget, 1u);
            }
            writeU32(ptrAdd(self, 0x22bc), targetId);
        } else {
            u8* const widget = readPtr(ptrAdd(self, 0x2280));
            if (readU32(ptrAdd(widget, 0x8c)) != 0u) {
                callVoid(kUpdateWorldPosPaneAddr, zeroF, zeroF, self,
                         readPtr(ptrAdd(readPtr(ptrAdd(widget, 0x0c)), 0x0c)), ptrAdd(self, 0x22a4),
                         0u);
            }
            callVoid(kClearTrackingPinAddr, self);
        }

        u8* const g98 = readPtr(ptrAdd(self, 0x2298));
        if (g98 != nullptr && readF32(ptrAdd(g98, 0x0c)) != zeroF) {
            vcallAt<void>(readPtr(ptrAdd(g98, 0x14)), 0xccu, g98);
            writeU32(ptrAdd(self, 0x229c), 0xffffffffu);
        }
    } else if (hasA == 0u && hasB != 0u &&
               callU32(kQueryActorSubObjBAddr, handleB.ptr()->data(), kTrackingTagHash) == 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> pos;
        copyVec3Raw(pos.ptr()->data(), callPtr(kGetActorPosAddr, handleB.ptr()->data()));
        const u32 visible = callU32(kIsPointVisibleAddr, self, pos.ptr()->data());
        u8* const root =
            readPtr(ptrAdd(readPtr(ptrAdd(readPtr(ptrAdd(self, 0x2280)), 0x0c)), 0x0c));
        if (visible == 0u) {
            writeU8(ptrAdd(root, 0x44), static_cast<u8>(readU8(ptrAdd(root, 0x44)) & 0xfeu));
        } else {
            writeU8(ptrAdd(root, 0x44), static_cast<u8>((readU8(ptrAdd(root, 0x44)) & 0xfeu) + 1u));
            const f32 yOff = callF32(kGetActorYOffsetAddr, handleB.ptr()->data());
            const f32 newY = readF32(ptrAdd(pos.ptr()->data(), 0x04)) + yOff;
            writeF32(ptrAdd(pos.ptr()->data(), 0x04), newY);
            writeU32(ptrAdd(self, 0x22a4), readU32(ptrAdd(pos.ptr()->data(), 0x00)));
            writeF32(ptrAdd(self, 0x22a8), newY);
            writeU32(ptrAdd(self, 0x22ac), readU32(ptrAdd(pos.ptr()->data(), 0x08)));
            f32 depthVal = zeroF;
            updateTrackingPosAndGauge(self, pos.ptr()->data(), zeroF, paramA, paramB, paramDiv,
                                      depthVal);
            if (readPtr(ptrAdd(self, 0x228c)) != nullptr) {
                u8* const g84 = readPtr(ptrAdd(self, 0x2284));
                vcallAt<void>(readPtr(ptrAdd(g84, 0x14)), 0xc4u, g84);
                u8* const g88 = readPtr(ptrAdd(self, 0x2288));
                vcallAt<void>(readPtr(ptrAdd(g88, 0x14)), 0xacu, g88, oneF);
                writePtr(ptrAdd(self, 0x228c), nullptr);
            }

            if (readPtr(ptrAdd(self, 0x2298)) != nullptr) {
                const u32 targetId = callU32(kGetActorIdAddr, handleB.ptr()->data());
                if (targetId != readU32(ptrAdd(self, 0x229c))) {
                    botw::GuestLocal<std::array<u8, 0x08u>> nameStr;
                    initSafeString(nameStr.ptr()->data(), kNullCharAddr);
                    callVoid(kGetActorNameAddr, handleB.ptr()->data(), nameStr.ptr()->data());
                    botw::GuestLocal<std::array<u8, 0x08u>> texStr;
                    callVoid(kConstructEmptyStrPairAddr, texStr.ptr()->data());
                    callVoid(kBindTrackingTexturesAddr, texStr.ptr()->data(),
                             nameStr.ptr()->data());
                    botw::GuestLocal<std::array<u8, 0x04u>> bannerOut;
                    writeU8(bannerOut.ptr()->data(), 0u);
                    if (callU32(kShowDebugBannerAddr, nameStr.ptr()->data(),
                                bannerOut.ptr()->data()) == 0u) {
                        writeU8(bannerOut.ptr()->data(), 0u);
                    }
                    const bool hasTex = (readU32(ptrAdd(texStr.ptr()->data(), 0x04)) != 0u);
                    const bool show = hasTex && (readU8(bannerOut.ptr()->data()) != 0u ||
                                                 readGuestU8(kTrackingShowFlagAddr) != 0u);
                    if (show) {
                        botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
                        initSafeString(keyStr.ptr()->data(), kTrackingIconKeyAddr);
                        callVoid(kSetPaneTextureAddr,
                                 readPtr(ptrAdd(readPtr(ptrAdd(self, 0x2280)), 0x0c)),
                                 keyStr.ptr()->data(), texStr.ptr()->data());
                        u8* const g98 = readPtr(ptrAdd(self, 0x2298));
                        const f32 maxF = u32ToF32(callU32(kGetFrameCountAddr, g98));
                        if (readF32(ptrAdd(g98, 0x0c)) != maxF) {
                            vcallAt<void>(readPtr(ptrAdd(g98, 0x14)), 0xd4u, g98);
                        }
                        u8* const flagObj = readPtr(ptrAdd(self, 0x22a0));
                        if (flagObj != nullptr) {
                            writeU8(ptrAdd(flagObj, 0xa5), 1u);
                        }
                    } else {
                        u8* const g98 = readPtr(ptrAdd(self, 0x2298));
                        if (readF32(ptrAdd(g98, 0x0c)) != zeroF) {
                            vcallAt<void>(readPtr(ptrAdd(g98, 0x14)), 0xccu, g98);
                        }
                    }
                }
                writeU32(ptrAdd(self, 0x229c), targetId);
            }

            botw::GuestLocal<std::array<u8, 0x08u>> paneNameStr;
            initSafeString(paneNameStr.ptr()->data(), kTrackingScalePaneAddr);
            u8* const parentCtrl = readPtr(ptrAdd(readPtr(ptrAdd(self, 0x2280)), 0x0c));
            callVoid(readGuestU32(kSafeStringVtblAddr + 0x1cu), paneNameStr.ptr()->data());
            u8* const paneRoot = readPtr(ptrAdd(parentCtrl, 0x0c));
            u8* const targetPane = vcallAt<u8*>(readPtr(ptrAdd(paneRoot, 0x08)), 0x5cu, paneRoot,
                                                readPtr(paneNameStr.ptr()->data()), 1u);
            if (targetPane != nullptr) {
                botw::GuestLocal<std::array<u8, 0x0cu>> posCopy;
                copyVec3Raw(posCopy.ptr()->data(), pos.ptr()->data());
                const f32 sc =
                    callF32(kCalcIconScaleAddr, readGuestF32(kTrackingScaleArg1Addr),
                            readGuestF32(kTrackingScaleArg2Addr), self, posCopy.ptr()->data());
                const f32 scale = (oneF / depthVal) * sc;
                writeU8(ptrAdd(targetPane, 0x44),
                        static_cast<u8>(readU8(ptrAdd(targetPane, 0x44)) | 0x10u));
                writeF32(ptrAdd(targetPane, 0x34), scale);
                writeF32(ptrAdd(targetPane, 0x38), scale);
            }
            u8* const widget = readPtr(ptrAdd(self, 0x2280));
            vcallAt<void>(readPtr(ptrAdd(widget, 0x10)), 0x2cu, widget, 1u);
        }
        writeU32(ptrAdd(self, 0x22bc), 0xffffffffu);
    } else {
        u8* const widget = readPtr(ptrAdd(self, 0x2280));
        if (readU32(ptrAdd(widget, 0x8c)) != 0u) {
            callVoid(kUpdateWorldPosPaneAddr, zeroF, zeroF, self,
                     readPtr(ptrAdd(readPtr(ptrAdd(widget, 0x0c)), 0x0c)), ptrAdd(self, 0x22a4),
                     0u);
        }
        callVoid(kClearTrackingPinAddr, self);
    }

    callVoid(kDestroyHandleAddr, handleB.ptr()->data(), 2u);
    callVoid(kDestroyHandleAddr, handleA.ptr()->data(), 2u);
#else
    (void)self;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02faf518, &uking::constructHudOverlay_02faf518);
BOTW_EXPORT(0x02fb4aac, &uking::updateHudTrackingPin_02fb4aac);
