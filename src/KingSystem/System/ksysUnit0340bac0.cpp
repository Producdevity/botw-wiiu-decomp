#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstring>
#include <utility>

namespace ksys {

namespace detail_0340bac0 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kGX2DrawExAddr = 0x040045f0u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kZeroF32Addr = 0x102bfd24u;
constexpr u32 kNegConstF32Addr = 0x102bfd10u;
constexpr u32 kPairInitF32Addr = 0x102bfd28u;
constexpr u32 kFieldC44F32Addr = 0x102bfd30u;
constexpr u32 kFieldC74F32Addr = 0x102bfd34u;
constexpr u32 kOneF32Addr = 0x102bfd3cu;
constexpr u32 kLimitWF32Addr = 0x102c0400u;
constexpr u32 kLimitHF32Addr = 0x102c0390u;
constexpr u32 kFillU64Addr = 0x102c04c0u;

constexpr u32 kResolveTypeValueAddr = 0x102bfea8u;
constexpr u32 kResolveKey0Addr = 0x102c025cu;
constexpr u32 kResolveKey1Addr = 0x102c0050u;
constexpr u32 kResolveKey2Addr = 0x102c00c0u;
constexpr u32 kResolveKey3Addr = 0x102c00ccu;
constexpr u32 kResolveKey5Addr = 0x102c0268u;
constexpr u32 kResolveSlotIdxPtr0Addr = 0x10597814u;
constexpr u32 kResolveSlotIdxPtr1Addr = 0x10597808u;
constexpr u32 kResolveSlotIdxPtr2Addr = 0x10597810u;
constexpr u32 kResolveGuard0Addr = 0x10491388u;
constexpr u32 kResolveTypePtr0Addr = 0x10493bc4u;
constexpr u32 kResolveGuard1Addr = 0x10490d08u;
constexpr u32 kResolveTypePtr1Addr = 0x10493bc8u;
constexpr u32 kResolveGuard2Addr = 0x10491384u;
constexpr u32 kResolveTypePtr2Addr = 0x10493bc0u;

constexpr u32 kDisplayKeyRootAddr = 0x102bfd70u;
constexpr u32 kDisplayKeySubBAddr = 0x102c07d4u;
constexpr u32 kDisplayParamTagAddr = 0x1054a51cu;
constexpr u32 kDisplayKeySubAPtrAddr = 0x1046f444u;
constexpr u32 kDisplayFadeKeyAPtrAddr = 0x1046f450u;
constexpr u32 kDisplayFadeKeyBPtrAddr = 0x1046f464u;
constexpr u32 kDisplayEnvDefaultAddr = 0x1046f474u;
constexpr u32 kDisplayEnvMode7Addr = 0x1046f478u;

constexpr u32 kGlobalModeFlagAddr = 0x1046f485u;
constexpr u32 kGlobalPassShaderMgrAddr = 0x1047ed58u;
constexpr u32 kGlobalRenderResMgrAddr = 0x1047ec50u;
constexpr u32 kGlobalDrawMgrAddr = 0x1047ebc0u;
constexpr u32 kGlobalContextAddr = 0x1046f37cu;
constexpr u32 kGlobalSystemStateAddr = 0x1047bf14u;
constexpr u32 kGlobalSubConfigAddr = 0x1047be88u;
constexpr u32 kGlobalOverlayMgrAddr = 0x1047c210u;
constexpr u32 kGlobalTargetHolderAddr = 0x1046e110u;
constexpr u32 kDefaultNameSafeStrAddr = 0x10549fecu;
constexpr u32 kIdentityMtx34Addr = 0x10549864u;

constexpr u32 kDelegateAInnerVtblAddr = 0x102bfef8u;
constexpr u32 kDelegateAVtblAddr = 0x102bff10u;
constexpr u32 kDelegateACallbackAddr = 0x0340b5d8u;
constexpr u32 kDelegateBInnerVtblAddr = 0x102bff28u;
constexpr u32 kDelegateBVtblAddr = 0x102bff40u;
constexpr u32 kDelegateBCallbackAddr = 0x0340b6ccu;

constexpr u32 kCtorBaseVtbl0Addr = 0x102c0274u;
constexpr u32 kCtorBaseVtbl1Addr = 0x102c02ccu;
constexpr u32 kCtorVtbl0Addr = 0x102c0964u;
constexpr u32 kCtorVtbl1Addr = 0x102c0a34u;
constexpr u32 kCtorVtbl7cAddr = 0x102c0aacu;
constexpr u32 kCtorVtbl8cAddr = 0x102c0d4cu;
constexpr u32 kCtorNameStrMidVtblAddr = 0x102bfdb8u;
constexpr u32 kCtorNameStrVtblAddr = 0x102bfde8u;
constexpr u32 kCtorMtxPairInitVtblAddr = 0x1027b26cu;
constexpr u32 kCtorMtxPairVtblAddr = 0x1027b2e4u;

constexpr u32 kCtorField168Addr = 0x102c0350u;
constexpr u32 kCtorField1d0Addr = 0x102c0370u;
constexpr u32 kCtorField1dcAddr = 0x102c04e0u;
constexpr u32 kCtorFieldC3cAddr = 0x102c04e4u;
constexpr u32 kCtorFieldC48Addr = 0x102c04e8u;
constexpr u32 kCtorFieldC4cAddr = 0x102c04ecu;
constexpr u32 kCtorFieldC50Addr = 0x102c04f0u;
constexpr u32 kCtorFieldC5cAddr = 0x102c04f4u;
constexpr u32 kCtorFieldC68Addr = 0x102c04f8u;
constexpr u32 kCtorFieldC6cAddr = 0x102c04fcu;
constexpr u32 kCtorFieldC70Addr = 0x102c0500u;
constexpr u32 kCtorFieldC78Addr = 0x102c0504u;
constexpr u32 kCtorFieldC7cAddr = 0x102c039cu;
constexpr u32 kCtorFieldC80Addr = 0x102c0508u;
constexpr u32 kCtorFieldB84Addr = 0x102c050cu;
constexpr u32 kCtorFieldB88Addr = 0x102c0510u;

constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kMaxSafeStringCmp = 0x80001u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);
BOTW_CHECK_OFFSET(GuestSafeString, cstr, 0x00);
BOTW_CHECK_OFFSET(GuestSafeString, vtbl, 0x04);

inline u32 toGuestAddr(const u8* ptr) { return botw::host_to_guest(ptr); }

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8* placementOrAllocOffset(u8* base, u32 offset, u32 size) {
    const u32 addr = botw::host_to_guest(base) + offset;
    return addr != 0u ? botw::guest_to_host<u8>(addr) : botw::abi::call<u8*>(0x0308e578u, size);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u16 readGuestU16(u32 addr) {
    return static_cast<u16>(*botw::guest_to_host<const botw::be<u16>>(addr));
}

inline s16 readGuestS16(u32 addr) {
    return static_cast<s16>(*botw::guest_to_host<const botw::be<s16>>(addr));
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline u64 readGuestU64(u32 addr) {
    return static_cast<u64>(*botw::guest_to_host<const botw::be<u64>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) {
    const u32 raw = readGuestU32(addr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 raw = readU32(ptr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<botw::be<u16>*>(ptr) = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<botw::be<s32>*>(ptr) = val; }

inline void writeU64(u8* ptr, u64 val) { *reinterpret_cast<botw::be<u64>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, u8* val) {
    writeU32(ptr, val != nullptr ? botw::host_to_guest(val) : 0u);
}

inline u32 encodeBeU32(u32 val) {
    const botw::be<u32> encoded = val;
    u32 raw = 0u;
    std::memcpy(&raw, &encoded, sizeof(raw));
    return raw;
}

inline void atomicOrBeU32(u8* ptr, u32 mask) {
    static_assert(alignof(botw::be<u32>) >= std::atomic_ref<u32>::required_alignment);
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(ptr))
        .fetch_or(encodeBeU32(mask), std::memory_order_acq_rel);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline f32 ppcFsel(f32 cond, f32 whenNonNeg, f32 whenNeg) {
    return (cond >= 0.0f) ? whenNonNeg : whenNeg;
}

inline u32 filterResolvedNode(u32 nodeAddr, u32 guardAddr, u32 typePtrAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(typePtrAddr, kResolveTypeValueAddr);
    }
    if (nodeAddr == 0u) {
        return 0u;
    }
    const u32 vtblAddr = readGuestU32(nodeAddr + 0x18u);
    const u32 fnAddr = readGuestU32(vtblAddr + 0x4cu);
    return callU32(fnAddr, nodeAddr, typePtrAddr) != 0u ? nodeAddr : 0u;
}

inline u32 lookupTableEntry(u32 tableAddr, u32 slotIdx, s32 itemOffset) {
    if (itemOffset < 0) {
        return 0u;
    }
    const u32 groupCount = readGuestU32(tableAddr + 0x08u);
    const u32 groupArrayAddr = readGuestU32(tableAddr + 0x0cu);
    const u32 groupEntryAddr = groupArrayAddr + (slotIdx < groupCount ? slotIdx * 4u : 0u);
    const u16 count = readGuestU16(groupEntryAddr + 0x02u);
    if (itemOffset >= static_cast<s32>(count)) {
        return 0u;
    }
    const u16 base = readGuestU16(groupEntryAddr);
    const u32 flatIdx = static_cast<u32>(base) + static_cast<u32>(itemOffset);
    const u32 itemCount = readGuestU32(tableAddr + 0x10u);
    const u32 ptrAddr = flatIdx < itemCount ? (readGuestU32(tableAddr + 0x14u) + flatIdx * 4u) : 0u;
    return readGuestU32(ptrAddr);
}

inline void resolveRenderSlot(u8* self, u32 outOffset, u32 tableAddr, u32 slotIdxPtrAddr,
                              u32 keyNameAddr, s32 fallbackIdx, u32 guardAddr, u32 typePtrAddr) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr.ptr()->cstr = keyNameAddr;
    keyStr.ptr()->vtbl = kSafeStringVtblAddr;
    const u32 initialSlotIdx = static_cast<u32>(static_cast<s32>(readGuestS16(slotIdxPtrAddr)));
    const s32 foundIdx = callS32(0x03a92740u, tableAddr, initialSlotIdx, keyStr.ptr());
    u32 nodeAddr = lookupTableEntry(tableAddr, initialSlotIdx, foundIdx);
    nodeAddr = filterResolvedNode(nodeAddr, guardAddr, typePtrAddr);
    writeU32(offsetGuestPtr(self, outOffset), nodeAddr);
    if (nodeAddr != 0u) {
        return;
    }
    const u32 fallbackSlotIdx = static_cast<u32>(static_cast<s32>(readGuestS16(slotIdxPtrAddr)));
    nodeAddr = lookupTableEntry(tableAddr, fallbackSlotIdx, fallbackIdx);
    nodeAddr = filterResolvedNode(nodeAddr, guardAddr, typePtrAddr);
    writeU32(offsetGuestPtr(self, outOffset), nodeAddr);
}

inline void drawQuadPass(u8* drawCtx, u8* desc, f32 x, f32 y, f32 w, f32 h) {
    botw::GuestLocal<std::array<u8, 0x18>> rectBuf;
    callVoid(0x030c3fc4u, rectBuf.ptr()->data(), x, y, w, h);
    callVoid(0x030c44ccu, rectBuf.ptr()->data(), drawCtx, readPtr(desc + 0x1b0u));
    u8* const drawMgr = readGuestPtr(kGlobalDrawMgrAddr);
    const u32 vertexCount = readU32(drawMgr + 0x3c8u);
    if (vertexCount != 0u) {
        callVoid(kGX2DrawExAddr, readU32(drawMgr + 0x3b8u), vertexCount, readU32(drawMgr + 0x3b4u),
                 readU32(drawMgr + 0x3bcu) + readU32(drawMgr + 0x3c0u), 0u, 1u, 0u);
    }
}

inline void bindShaderUniformsAndDraw(u8* self, u8* drawCtx, u8* desc, u8* stateBuf,
                                      u8* shaderEntry, f32 alphaParam, f32 zeroF, f32 width,
                                      f32 height, f32 limitW, f32 limitH, f32 clampedW,
                                      f32 clampedH, f32 extraW, f32 extraH, bool clearStateFlags) {
    callVoid(0x03a7ad10u, shaderEntry, drawCtx, 1u);

    const u32 zeroBits = std::bit_cast<u32>(zeroF);
    botw::GuestLocal<std::array<botw::be<u32>, 4>> colorVec;
    (*colorVec.ptr())[0] = zeroBits;
    (*colorVec.ptr())[1] = zeroBits;
    (*colorVec.ptr())[2] = zeroBits;
    (*colorVec.ptr())[3] = zeroBits;

    u8* slotA = readPtr(shaderEntry + 0x34u);
    if (readU32(shaderEntry + 0x30u) > 8u) {
        slotA = offsetGuestPtr(slotA, 0x60u);
    }
    if (readS32(slotA) != -1) {
        callVoid(0x03a788f8u, slotA, drawCtx, 4u, colorVec.ptr()->data());
    }

    botw::GuestLocal<std::array<botw::be<u32>, 4>> paramVec;
    (*paramVec.ptr())[0] = std::bit_cast<u32>(alphaParam);
    (*paramVec.ptr())[1] = 0u;
    (*paramVec.ptr())[2] = 0u;
    (*paramVec.ptr())[3] = 0u;

    u8* slotB = readPtr(shaderEntry + 0x34u);
    if (readU32(shaderEntry + 0x30u) > 0x18u) {
        slotB = offsetGuestPtr(slotB, 0x120u);
    }
    if (readS32(slotB) != -1) {
        callVoid(0x03a788f8u, slotB, drawCtx, 4u, paramVec.ptr()->data());
    }

    u8* const renderResMgr = readGuestPtr(kGlobalRenderResMgrAddr);
    callVoid(0x03a84740u, offsetGuestPtr(renderResMgr, 0x5b0u), drawCtx);

    if (clearStateFlags) {
        writeU32(stateBuf + 0x04u, readU32(stateBuf + 0x04u) & ~0x6u);
    }
    callVoid(0x030c0a80u, stateBuf, drawCtx);

    const u8 mode = readU8(self + 0xc1cu);
    if (mode == 5u) {
        drawQuadPass(drawCtx, desc, zeroF, zeroF, width, clampedH);
        drawQuadPass(drawCtx, desc, zeroF, extraH, width, limitH);
    } else if (mode == 2u) {
        drawQuadPass(drawCtx, desc, zeroF, zeroF, clampedW, height);
        drawQuadPass(drawCtx, desc, extraW, zeroF, limitW, height);
    }
}

inline void setMaterialFloatByName(u8* targetA, u8* targetB, u32 keySubAddr, f32 value) {
    botw::GuestLocal<GuestSafeString> rootKey;
    rootKey.ptr()->cstr = kDisplayKeyRootAddr;
    rootKey.ptr()->vtbl = kSafeStringVtblAddr;
    const u32 findRootFn = readU32(readPtr(targetA + 0x74u) + 0xc4u);
    const s32 rootIdx = callS32(findRootFn, targetA, rootKey.ptr());
    if (rootIdx == -1) {
        return;
    }
    botw::GuestLocal<GuestSafeString> subKey;
    subKey.ptr()->cstr = keySubAddr;
    subKey.ptr()->vtbl = kSafeStringVtblAddr;
    const u32 findSubFn = readU32(readPtr(targetB + 0x74u) + 0xd4u);
    const s32 subIdx = callS32(findSubFn, targetB, rootIdx, subKey.ptr());
    if (subIdx == -1) {
        return;
    }
    const u32 setFloatFn = readU32(readPtr(targetB + 0x74u) + 0x11cu);
    callVoid(setFloatFn, targetB, rootIdx, value);
}

inline s32 scanSafeStringLen(u32 strAddr, u8 nullChar) {
    if (readGuestU8(strAddr) == nullChar) {
        return 0;
    }
    s32 len = 0;
    u32 cursor = strAddr;
    while (true) {
        ++len;
        if (len > kMaxSafeStringLen) {
            return 0;
        }
        ++cursor;
        if (readGuestU8(cursor) == nullChar) {
            return len;
        }
    }
}

inline void copySafeStringToBuffer(u32 dstAddr, const u8* dstCapPtr, u32 srcSafeStrAddr,
                                   u32 srcVtblAddr, bool reloadForScan) {
    callVoid(readGuestU32(srcVtblAddr + 0x1cu), srcSafeStrAddr);
    const u32 srcAddr = readGuestU32(srcSafeStrAddr);
    if (dstAddr == srcAddr) {
        return;
    }
    callVoid(readGuestU32(srcVtblAddr + 0x1cu), srcSafeStrAddr);
    const u32 scanAddr = reloadForScan ? readGuestU32(srcSafeStrAddr) : srcAddr;
    const u8 nullChar = readGuestU8(kNullCharAddr);
    s32 len = scanSafeStringLen(scanAddr, nullChar);
    const s32 dstCap = readS32(dstCapPtr);
    if (len >= dstCap) {
        len = dstCap - 1;
    }
    callVoid(kOSBlockMoveAddr, dstAddr, srcAddr, static_cast<u32>(len), 0u);
    writeGuestU8(dstAddr + static_cast<u32>(len), nullChar);
}

inline bool safeStringEqualsAddr(u8* elem, u32 targetStrAddr) {
    botw::GuestLocal<GuestSafeString> targetStr;
    targetStr.ptr()->cstr = targetStrAddr;
    targetStr.ptr()->vtbl = kSafeStringVtblAddr;
    u8* const nameObj = readPtr(elem);
    const u32 lhsPrepareFn = readU32(readPtr(nameObj + 0x04u) + 0x1cu);
    callVoid(lhsPrepareFn, nameObj);
    callVoid(readU32(readPtr(nameObj + 0x04u) + 0x1cu), nameObj);
    const u32 lhsAddr = readU32(nameObj);
    const u32 rhsPrepareFn = readGuestU32(targetStr.ptr()->vtbl + 0x1cu);
    callVoid(rhsPrepareFn, targetStr.ptr());
    const u32 rhsAddr = targetStr.ptr()->cstr;
    if (lhsAddr == rhsAddr) {
        return true;
    }
    const u8 nullChar = readGuestU8(kNullCharAddr);
    for (u32 i = 0u; i < kMaxSafeStringCmp; ++i) {
        const u8 lhsCh = readGuestU8(lhsAddr + i);
        const u8 rhsCh = readGuestU8(rhsAddr + i);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nullChar) {
            return true;
        }
    }
    return false;
}

inline void assignPassSlotA(u8* elem, u32 idx, u32 strAddr) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr.ptr()->cstr = strAddr;
    keyStr.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x03a7b260u, elem, idx, keyStr.ptr());
}

inline void assignPassSlotB(u8* elem, u32 idx, u32 strAddr) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr.ptr()->cstr = strAddr;
    keyStr.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x03a7b4d4u, elem, idx, keyStr.ptr());
}

inline void initFixedPtrArray(u8* self, u32 offset, u32 allocSize, u32 capacity) {
    u8* const arr = placementOrAllocOffset(self, offset, allocSize);
    if (arr == nullptr) {
        return;
    }
    writeU32(arr + 0x04u, 0u);
    writeU32(arr + 0x00u, 0u);
    writeU32(arr + 0x08u, 0u);
    callVoid(0x0308ea24u, arr, capacity, offsetGuestPtr(arr, 0x0cu));
}

inline void initDelegateSlot(u8* self, u32 offset, u32 innerVtbl, u32 outerVtbl, u32 callbackAddr) {
    u8* const slot = placementOrAllocOffset(self, offset, 0x10u);
    if (slot == nullptr) {
        return;
    }
    writePtr(slot + 0x04u, self);
    writeU32(slot + 0x00u, innerVtbl);
    writeU16(slot + 0x08u, 0u);
    writeU16(slot + 0x0au, 0xffffu);
    writeU32(slot + 0x0cu, callbackAddr);
    writeU32(slot + 0x00u, outerVtbl);
}

inline void copyIdentityMtx34Words(u8* dst) {
    for (u32 i = 0u; i < 12u; ++i) {
        const u32 wordOffset = i * 4u;
        writeU32(dst + wordOffset, readGuestU32(kIdentityMtx34Addr + wordOffset));
    }
}

#endif // BOTW_GUEST_LAYOUT

} // namespace detail_0340bac0

void resolveSceneRenderNodes_033fe1cc(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0340bac0;
    const u32 ownerAddr = readU32(self + 0xbcu) != 0u ? readU32(readPtr(self + 0xc4u)) : 0u;
    const u32 tableAddr = ownerAddr + 0x41f4u;

    const u32 slotIdxPtr0 = readGuestU32(kResolveSlotIdxPtr0Addr);
    resolveRenderSlot(self, 0xa0u, tableAddr, slotIdxPtr0, kResolveKey0Addr, 0, kResolveGuard0Addr,
                      kResolveTypePtr0Addr);

    const u32 slotIdxPtr1 = readGuestU32(kResolveSlotIdxPtr1Addr);
    resolveRenderSlot(self, 0xa4u, tableAddr, slotIdxPtr1, kResolveKey1Addr, 0, kResolveGuard1Addr,
                      kResolveTypePtr1Addr);
    resolveRenderSlot(self, 0xa8u, tableAddr, slotIdxPtr1, kResolveKey2Addr, 1, kResolveGuard1Addr,
                      kResolveTypePtr1Addr);
    resolveRenderSlot(self, 0xacu, tableAddr, slotIdxPtr1, kResolveKey3Addr, 2, kResolveGuard1Addr,
                      kResolveTypePtr1Addr);

    const u32 key4Addr = callU32(0x033fe048u, self);
    const u32 slotIdxPtr2 = readGuestU32(kResolveSlotIdxPtr2Addr);
    resolveRenderSlot(self, 0xb0u, tableAddr, slotIdxPtr2, key4Addr, 0, kResolveGuard2Addr,
                      kResolveTypePtr2Addr);
    resolveRenderSlot(self, 0xb4u, tableAddr, slotIdxPtr2, kResolveKey5Addr, 1, kResolveGuard2Addr,
                      kResolveTypePtr2Addr);
#else
    (void)self;
#endif
}

void drawSplitViewportQuad_034020a0(u8* self, u8* drawCtx, s32 passMode, u8* owner, u8* desc) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0340bac0;
    if (readGuestU8(kGlobalModeFlagAddr) == 0u) {
        return;
    }
    if (readS8(readPtr(self + 0x86cu) + 0x318u) != -1) {
        return;
    }
    const u8 mode = readU8(self + 0xc1cu);
    if (mode != 5u && mode != 2u) {
        return;
    }

    u8* const tableHolder = readPtr(owner + 0x2d18u);
    const f32 zeroF = readGuestF32(kZeroF32Addr);
    const f32 alphaParam = (passMode == 0) ? zeroF : readGuestF32(kOneF32Addr);
    const u32 descIdx = readU8(desc);
    u8* entry = readPtr(tableHolder + 0x08u);
    if (descIdx < readU32(tableHolder + 0x04u)) {
        entry = offsetGuestPtr(entry, descIdx * 0x3444u);
    }
    u8* const targetCtx = readPtr(entry + 0x2e5cu);

    botw::GuestLocal<std::array<u8, 0x98>> stateBufLocal;
    u8* const stateBuf = stateBufLocal.ptr()->data();
    callVoid(0x030c0928u, stateBuf);

    u32 flags04 = readU32(stateBuf + 0x04u) | 0x76u;
    u32 flags18 = readU32(stateBuf + 0x18u) & 0xffff00ffu;

    if (passMode == 0) {
        writeU32(stateBuf + 0x6cu, 0u);
        flags18 = (flags18 & ~0x70u) | 0x10u;
        writeU32(stateBuf + 0x18u, flags18);
        writeU32(stateBuf + 0x04u, flags04);
        callVoid(0x030c078cu, readPtr(desc + 0x1b0u), drawCtx);
    } else if (passMode == 1) {
        writeU32(stateBuf + 0x6cu, 0xfu);
        flags18 &= ~0x70u;
        writeU32(stateBuf + 0x18u, flags18);
        writeU32(stateBuf + 0x04u, flags04);
        callVoid(0x03976bacu, targetCtx, drawCtx, 0u);
    } else if (passMode == 2) {
        writeU32(stateBuf + 0x6cu, 0xfu);
        flags18 &= ~0x70u;
        writeU32(stateBuf + 0x18u, flags18);
        callVoid(0x030c078cu, readPtr(desc + 0x1b0u), drawCtx);
        flags04 = (flags04 & ~0x2u) | 0x4u;
        writeU32(stateBuf + 0x04u, flags04);
    } else {
        writeU32(stateBuf + 0x18u, flags18);
        writeU32(stateBuf + 0x04u, flags04);
    }

    u8* const rectPtr = readPtr(desc + 0x1b4u);
    const f32 width = readF32(rectPtr + 0x08u) - readF32(rectPtr + 0x00u);
    const f32 height = readF32(rectPtr + 0x0cu) - readF32(rectPtr + 0x04u);
    const f32 limitW = readGuestF32(kLimitWF32Addr);
    const f32 limitH = readGuestF32(kLimitHF32Addr);
    const f32 extraW = ppcFsel(width - limitW, width - limitW, zeroF);
    const f32 clampedW = ppcFsel(limitW - width, width, limitW);
    const f32 clampedH = ppcFsel(limitH - height, height, limitH);
    const f32 extraH = ppcFsel(height - limitH, height - limitH, zeroF);

    if (passMode == 1) {
        constexpr std::array<s32, 3> kPassIndices{{0, 1, 3}};
        for (size_t iter = 0u; iter < kPassIndices.size(); ++iter) {
            const s32 passIdx = kPassIndices[iter];
            u8* const shaderMgr = readGuestPtr(kGlobalPassShaderMgrAddr);
            u8* const slotHolder = readU32(shaderMgr + 0x14u) > 0x33u
                                       ? readPtr(readPtr(shaderMgr + 0x1cu) + 0xccu)
                                       : nullptr;
            u8* const passGroup = readPtr(slotHolder);
            u8* shaderEntry = nullptr;
            if (passIdx < 1) {
                shaderEntry = readPtr(passGroup + 0x08u);
            } else {
                shaderEntry = readPtr(passGroup + 0x10u);
                const u32 relIdx = static_cast<u32>(passIdx - 1);
                if (relIdx < readU32(passGroup + 0x0cu)) {
                    shaderEntry = offsetGuestPtr(shaderEntry, relIdx * 0xacu);
                }
            }
            bindShaderUniformsAndDraw(self, drawCtx, desc, stateBuf, shaderEntry, alphaParam, zeroF,
                                      width, height, limitW, limitH, clampedW, clampedH, extraW,
                                      extraH, iter == 1u);
        }
    } else {
        u8* const shaderMgr = readGuestPtr(kGlobalPassShaderMgrAddr);
        u8* const slotHolder = readU32(shaderMgr + 0x14u) > 0x33u
                                   ? readPtr(readPtr(shaderMgr + 0x1cu) + 0xccu)
                                   : nullptr;
        u8* const passGroup = readPtr(slotHolder);
        u8* const shaderEntry = readPtr(passGroup + 0x08u);
        bindShaderUniformsAndDraw(self, drawCtx, desc, stateBuf, shaderEntry, alphaParam, zeroF,
                                  width, height, limitW, limitH, clampedW, clampedH, extraW, extraH,
                                  false);
    }
#else
    (void)self;
    (void)drawCtx;
    (void)passMode;
    (void)owner;
    (void)desc;
#endif
}

void applyDisplayModeState_03408b48(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0340bac0;
    u8* const objA = readPtr(self + 0xb70u);
    u8* const ctx = readU32(self + 0xbcu) != 0u ? readPtr(readPtr(self + 0xc4u)) : nullptr;
    u8* const objB = readPtr(self + 0xb74u);
    if (objA == nullptr || objB == nullptr) {
        return;
    }

    const f32 zeroF = readGuestF32(kZeroF32Addr);
    setMaterialFloatByName(objA, objA, readGuestU32(kDisplayKeySubAPtrAddr), zeroF);
    setMaterialFloatByName(objA, objB, kDisplayKeySubBAddr, zeroF);

    writeU16(objA + 0x04u, 0x00ffu);
    writeU16(objB + 0x04u, 0x0000u);
    callVoid(readU32(readPtr(ctx + 0x74u) + 0x1b4u), ctx, 1u, 1u);

    const f32 oneF = readGuestF32(kOneF32Addr);
    u8 modeFlag = 1u;
    f32 fadeArg = zeroF;
    u8 stateVal = readU8(self + 0xc1au);

    if (stateVal <= 1u || stateVal == 5u) {
        u8* const sysState = readGuestPtr(kGlobalSystemStateAddr);
        if (sysState != nullptr && (readU32(sysState + 0x944u) & 2u) != 0u) {
            const u32 fieldObj = callU32(0x036faa10u, sysState);
            callVoid(0x033ee8d0u, readGuestU32(kGlobalContextAddr), fieldObj, 1u);
            callVoid(0x03986d3cu, fieldObj, 2u);
            callVoid(0x03986dd0u, fieldObj, 0u, 0xffffffffu);
            u8* const subCfg = readGuestPtr(kGlobalSubConfigAddr);
            u8* const cfgTarget =
                readU32(subCfg + 0x45cu) > 8u ? readPtr(readPtr(subCfg + 0x464u) + 0x20u) : nullptr;
            writeU32(cfgTarget + 0x5c4u, readU32(cfgTarget + 0x5c4u) | 4u);
            u8* const stateSub = callPtr(0x036f3c04u, readGuestPtr(kGlobalSystemStateAddr));
            writeU32(stateSub + 0x04u, readU32(stateSub + 0x04u) | 1u);
            u8* const optObj = callPtr(0x0341d98cu);
            if (optObj != nullptr) {
                callVoid(0x036af6d8u, optObj, 0u);
            }
            writeU32(self + 0x160u, readU32(self + 0x160u) | 0x8000u);
        }
        u8* const overlay = readGuestPtr(kGlobalOverlayMgrAddr);
        if (overlay != nullptr) {
            writeU8(offsetGuestPtr(overlay, 0x13518u), 1u);
        }
        stateVal = readU8(self + 0xc1au);
    } else if (stateVal <= 7u) {
        u8* const sysState = readGuestPtr(kGlobalSystemStateAddr);
        if (sysState != nullptr && (readU32(sysState + 0x944u) & 2u) != 0u) {
            const u32 fieldObj = callU32(0x036faa10u, sysState);
            callVoid(0x033ee8d0u, readGuestU32(kGlobalContextAddr), fieldObj, 0u);
            callVoid(0x03986d3cu, fieldObj, 2u);
            u8* const subCfg = readGuestPtr(kGlobalSubConfigAddr);
            u8* const cfgTarget =
                readU32(subCfg + 0x45cu) > 8u ? readPtr(readPtr(subCfg + 0x464u) + 0x20u) : nullptr;
            writeU32(cfgTarget + 0x5c4u, readU32(cfgTarget + 0x5c4u) & ~4u);
            u8* const stateSub = callPtr(0x036f3c04u, readGuestPtr(kGlobalSystemStateAddr));
            writeU32(stateSub + 0x04u, readU32(stateSub + 0x04u) & ~1u);
            u8* const optObj = callPtr(0x0341d98cu);
            if (optObj != nullptr) {
                const u8 curState = readU8(self + 0xc1au);
                if (curState == 3u || curState == 6u || curState == 7u) {
                    callVoid(0x036af6d8u, optObj, offsetGuestPtr(readPtr(self + 0x8d8u), 0x180u));
                } else {
                    callVoid(0x036af6d8u, optObj, 0u);
                }
            }
            writeU32(self + 0x160u, readU32(self + 0x160u) & ~0x8000u);
        }
        u8* const overlay = readGuestPtr(kGlobalOverlayMgrAddr);
        if (overlay != nullptr) {
            writeU8(offsetGuestPtr(overlay, 0x13518u), 0u);
        }
        stateVal = readU8(self + 0xc1au);
        if (stateVal == 4u) {
            writeU16(objB + 0x04u, 0x00ffu);
            writeU16(objA + 0x04u, 0x0000u);
            callVoid(readU32(readPtr(ctx + 0x74u) + 0x1b4u), ctx, 1u, 0u);
            modeFlag = 0u;
            callVoid(0x034086d4u, self, 1u, oneF);
            fadeArg = oneF;
            stateVal = readU8(self + 0xc1au);
        }
    }

    u8* const sub858 = readPtr(self + 0x858u);
    if (stateVal == 0u || stateVal == 1u) {
        if (sub858 != nullptr) {
            writeU32(sub858 + 0xe0cu, readU32(sub858 + 0xe0cu) | 2u);
        }
        writeF32(self + 0xb6cu, oneF);
    } else {
        if (sub858 != nullptr) {
            writeU32(sub858 + 0xe0cu, readU32(sub858 + 0xe0cu) & ~2u);
        }
        writeF32(self + 0xb6cu, zeroF);
    }

    botw::GuestLocal<GuestSafeString> fadeKey;
    fadeKey.ptr()->cstr = readGuestU32(kDisplayFadeKeyAPtrAddr);
    fadeKey.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x034085e8u, self, fadeKey.ptr(), fadeArg);

    fadeKey.ptr()->cstr = readGuestU32(kDisplayFadeKeyBPtrAddr);
    fadeKey.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x034085e8u, self, fadeKey.ptr(), oneF - readF32(self + 0xb6cu));

    stateVal = readU8(self + 0xc1au);
    if (stateVal == 0u || stateVal == 3u) {
        writeF32(self + 0xb64u, oneF);
        callVoid(0x03408724u, self, oneF);
    } else {
        writeF32(self + 0xb64u, zeroF);
        callVoid(0x03408724u, self, zeroF);
    }

    stateVal = readU8(self + 0xc1au);
    u8* const weatherObj = readPtr(self + 0x84cu);
    if (stateVal == 0u || stateVal == 5u) {
        callVoid(0x038a54d8u, weatherObj, 0u);
    } else if (stateVal == 4u) {
        callVoid(0x038a54d8u, weatherObj, 2u);
    } else if (stateVal == 6u || stateVal == 7u) {
        callVoid(0x038a54d8u, weatherObj, 3u);
    } else {
        callVoid(0x038a54d8u, weatherObj, 1u);
    }

    stateVal = readU8(self + 0xc1au);
    u8* const ctx3f5c = readPtr(ctx + 0x3f5cu);
    writeU8(ctx3f5c + 0x1c0u, (stateVal == 2u || stateVal == 3u || stateVal == 7u) ? 1u : 0u);
    writeU8(readPtr(ctx + 0xa0u) + 0x500u, modeFlag);

    const u64 fillVal = readGuestU64(kFillU64Addr);
    u8* const ctx2b08 = readPtr(ctx + 0x2b08u);
    writeF32(offsetGuestPtr(ctx2b08, 0x4bd0u), zeroF);
    u8* block = offsetGuestPtr(ctx2b08, 0x15b0u);
    for (u32 i = 0u; i < 3u; ++i) {
        writeU64(offsetGuestPtr(block, 0x1060u), fillVal);
        writeU64(offsetGuestPtr(block, 0x1040u), fillVal);
        writeU64(offsetGuestPtr(block, 0x1058u), fillVal);
        writeU64(offsetGuestPtr(block, 0x1068u), fillVal);
        writeU64(offsetGuestPtr(block, 0x1048u), fillVal);
        writeU64(offsetGuestPtr(block, 0x1050u), fillVal);
        block = offsetGuestPtr(block, 0x1070u);
    }

    for (u32 slot = 2u; slot < 9u; ++slot) {
        const u8 cur = readU8(self + 0xc1au);
        const u32 enable = (cur == 3u || cur == 6u || cur == 7u) ? 1u : 0u;
        const u32 fnAddr = readU32(readPtr(self + 0x7cu) + 0x1b4u);
        callVoid(fnAddr, offsetGuestPtr(self, 0x08u), slot, enable);
    }

    stateVal = readU8(self + 0xc1au);
    const u32 globalCtx = readGuestU32(kGlobalContextAddr);
    if (stateVal == 3u || stateVal == 6u || stateVal == 7u) {
        writeU8(self + 0x09u, static_cast<u8>(callU32(0x033ef468u, globalCtx)));
    } else {
        writeU8(self + 0x09u, static_cast<u8>(callU32(0x033ef460u, globalCtx)));
    }

    stateVal = readU8(self + 0xc1au);
    u8* const sub85c = readPtr(self + 0x85cu);
    if (stateVal == 5u || stateVal == 4u) {
        writeU32(sub85c + 0x348u, readU32(sub85c + 0x348u) | 0x0cu);
    } else {
        writeU32(sub85c + 0x348u, (readU32(sub85c + 0x348u) & ~0x0cu) | 0x04u);
    }

    u8* const ctx3f4c = readPtr(ctx + 0x3f4cu);
    const u32 envVal = readU8(self + 0xc1au) == 7u ? readGuestU32(kDisplayEnvMode7Addr)
                                                   : readGuestU32(kDisplayEnvDefaultAddr);
    writeU32(ctx3f4c + 0x10u, envVal);

    callVoid(0x03408770u, self, zeroF);
    callVoid(0x034086d4u, self, 0u, oneF);
    callVoid(0x034087bcu, self, zeroF, zeroF);
    callVoid(0x034088d4u, self, zeroF);
    callVoid(0x03408948u, self, oneF, zeroF);

    callVoid(0x03408b08u, self, kDisplayParamTagAddr);
    writeU32(self + 0x15cu, readU32(self + 0x15cu) | 9u);

    u8* const ctx2d18 = readPtr(ctx + 0x2d18u);
    writeU32(ctx2d18 + 0x30u, readU8(self + 0xc1au) == 4u ? 0x14u : 9u);
    callVoid(0x03978b74u, readPtr(offsetGuestPtr(readPtr(ctx2d18 + 0x08u), 0x2e5cu)), 3u, 0u);

    if (readU8(self + 0xc1au) == 7u) {
        callVoid(0x039a87b8u, ctx, 0xfffffff8u, 0xffffffe0u);
    } else {
        callVoid(0x039a87b8u, ctx, 7u, 0x1eu);
    }

    u8* const targetHolder = readGuestPtr(kGlobalTargetHolderAddr);
    if (targetHolder != nullptr) {
        u8* const targetSub = readPtr(targetHolder + 0x24u);
        if (targetSub != nullptr) {
            if (readU8(self + 0xc1au) == 6u) {
                writeU32(targetSub + 0x15cu, readU32(self + 0xc2cu));
                writePtr(targetSub + 0x158u, offsetGuestPtr(self, 0xaf4u));
                writeU32(targetSub + 0x44u, readU32(targetSub + 0x44u) | 0x6000u);
            } else {
                writeU32(targetSub + 0x15cu, 0u);
                writeU32(targetSub + 0x158u, 0u);
                writeU32(targetSub + 0x44u, (readU32(targetSub + 0x44u) | 0x4000u) & ~0x2000u);
            }
        }
    }

    u8* const sysStateAfter = readGuestPtr(kGlobalSystemStateAddr);
    if (sysStateAfter != nullptr && (readU32(sysStateAfter + 0x944u) & 2u) != 0u &&
        readU8(self + 0xc1au) == 6u) {
        callVoid(0x036f3cbcu, sysStateAfter, 1u);
    }

    callVoid(0x03411310u, readU8(self + 0xc1au) == 7u ? 1u : 0u);
#else
    (void)self;
#endif
}

u8* constructSceneRenderSystem_034051f0(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0340bac0;
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc90u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, kCtorBaseVtbl0Addr);
    writeU32(self + 0x04u, kCtorBaseVtbl1Addr);
    callVoid(0x03999278u, offsetGuestPtr(self, 0x08u));
    writeU32(self + 0x00u, kCtorVtbl0Addr);
    writeU32(self + 0x04u, kCtorVtbl1Addr);
    writeU32(self + 0x7cu, kCtorVtbl7cAddr);
    writeU32(self + 0x8cu, kCtorVtbl8cAddr);
    callVoid(0x04211384u, offsetGuestPtr(self, 0xa0u), 0x18u);

    initFixedPtrArray(self, 0xbcu, 0x14u, 2u);
    initFixedPtrArray(self, 0xd0u, 0x8cu, 0x20u);

    if (u8* const slot15c = placementOrAllocOffset(self, 0x15cu, 0x04u)) {
        writeU32(slot15c, 8u);
    }
    if (u8* const slot160 = placementOrAllocOffset(self, 0x160u, 0x04u)) {
        writeU32(slot160, 0x8300u);
    }
    if (u8* const slot164 = placementOrAllocOffset(self, 0x164u, 0x04u)) {
        writeU32(slot164, 0u);
    }

    writeU32(self + 0x168u, readGuestU32(kCtorField168Addr));
    callVoid(0x03a7c1dcu, offsetGuestPtr(self, 0x16cu));

    const u32 zeroBits = readGuestU32(kZeroF32Addr);
    writeU32(self + 0x1ccu, 0u);
    writeU32(self + 0x1d0u, readGuestU32(kCtorField1d0Addr));
    writeU32(self + 0x1d4u, 0u);
    writeU32(self + 0x1d8u, zeroBits);
    writeU32(self + 0x1dcu, readGuestU32(kCtorField1dcAddr));
    writeU32(self + 0x1e0u, 0u);
    writeU32(self + 0x1e4u, 0u);
    writeU32(self + 0x1e8u, 0u);
    writeU32(self + 0x1ecu, 0u);
    writeU32(self + 0x1f0u, 0u);
    writeU32(self + 0x1f4u, 0u);
    writeU32(self + 0x1f8u, 0u);
    writeU32(self + 0x1fcu, 0u);
    writeU32(self + 0x200u, 0u);

    callVoid(0x03a7e38cu, offsetGuestPtr(self, 0x204u));
    callVoid(0x03a82f34u, offsetGuestPtr(self, 0x2a4u));

    writeU32(self + 0x420u, zeroBits);
    if (u8* const vec424 = placementOrAllocOffset(self, 0x424u, 0x0cu)) {
        writeU32(vec424 + 0x04u, zeroBits);
        writeU32(vec424 + 0x00u, zeroBits);
        writeU32(vec424 + 0x08u, zeroBits);
    }
    writeU32(self + 0x434u, 0u);
    writeU32(self + 0x430u, 0xffffffffu);

    if (u8* const nameStr = placementOrAllocOffset(self, 0x438u, 0x40cu)) {
        writePtr(nameStr + 0x00u, offsetGuestPtr(nameStr, 0x0cu));
        writeU32(nameStr + 0x04u, kSafeStringVtblAddr);
        writeU32(nameStr + 0x08u, 0x400u);
        writeU32(nameStr + 0x04u, kBufferedSafeStringVtblAddr);
        callVoid(0x030b0fbcu, nameStr);
        writeU32(nameStr + 0x04u, kCtorNameStrMidVtblAddr);
        const u32 srcVtbl = readGuestU32(kDefaultNameSafeStrAddr + 0x04u);
        copySafeStringToBuffer(readU32(nameStr + 0x00u), nameStr + 0x08u, kDefaultNameSafeStrAddr,
                               srcVtbl, false);
        writeU32(nameStr + 0x04u, kCtorNameStrVtblAddr);
    }

    const u32 negConstBits = readGuestU32(kNegConstF32Addr);
    writeU32(self + 0x844u, 0u);
    writeU32(self + 0x848u, 0u);
    writeU32(self + 0x84cu, 0u);
    writeU32(self + 0x850u, 0u);
    writeU32(self + 0x854u, 0u);
    writeU32(self + 0x858u, 0u);
    writeU32(self + 0x85cu, 0u);
    writeU32(self + 0x860u, 0u);
    writeU32(self + 0x864u, 0u);
    writeU32(self + 0x868u, negConstBits);
    writeU32(self + 0x86cu, 0u);
    writeU32(self + 0x870u, 0u);

    callVoid(0x03404f5cu, offsetGuestPtr(self, 0x874u));

    writeU32(self + 0x8bcu, 0u);
    writeU32(self + 0x8c0u, 0u);
    writeU32(self + 0x8c4u, 0u);
    writeU32(self + 0x8c8u, 0u);
    writeU32(self + 0x8ccu, 0u);
    writeU32(self + 0x8d0u, 0u);
    if (u8* const pair8d4 = placementOrAllocOffset(self, 0x8d4u, 0x08u)) {
        writeU32(pair8d4 + 0x04u, 0u);
        writeU32(pair8d4 + 0x00u, 0u);
    }

    initDelegateSlot(self, 0x8dcu, kDelegateAInnerVtblAddr, kDelegateAVtblAddr,
                     kDelegateACallbackAddr);
    initDelegateSlot(self, 0x8ecu, kDelegateBInnerVtblAddr, kDelegateBVtblAddr,
                     kDelegateBCallbackAddr);

    writeU32(self + 0x8fcu, 0u);
    writeU32(self + 0x900u, 0u);
    callVoid(0x03abd324u, offsetGuestPtr(self, 0x904u));
    writeU32(self + 0xaecu, 0u);
    writeU32(self + 0xaf0u, 0u);

    if (u8* const mtxPair = placementOrAllocOffset(self, 0xaf4u, 0x64u)) {
        writeU32(mtxPair + 0x30u, kCtorMtxPairInitVtblAddr);
        copyIdentityMtx34Words(mtxPair);
        writeU32(mtxPair + 0x30u, kCtorMtxPairVtblAddr);
        copyIdentityMtx34Words(offsetGuestPtr(mtxPair, 0x34u));
    }

    const u32 oneBits = readGuestU32(kOneF32Addr);
    writeU32(self + 0xb58u, zeroBits);
    writeU32(self + 0xb60u, oneBits);
    writeU32(self + 0xb64u, oneBits);
    writeU32(self + 0xb6cu, oneBits);
    writeU16(self + 0xb7cu, 0u);
    writeU32(self + 0xb8cu, zeroBits);
    if (u8* const pairB90 = placementOrAllocOffset(self, 0xb90u, 0x08u)) {
        const u32 initVal = readGuestU32(kPairInitF32Addr);
        writeU32(pairB90 + 0x04u, initVal);
        writeU32(pairB90 + 0x00u, initVal);
    }
    writeU32(self + 0xb98u, zeroBits);
    writeU32(self + 0xb9cu, negConstBits);

    callVoid(0x030bb49cu, offsetGuestPtr(self, 0xba0u));
    callVoid(0x030bb49cu, offsetGuestPtr(self, 0xbdcu));

    writeU8(self + 0xc18u, 0xffu);
    writeU8(self + 0xc19u, 0xffu);
    writeU8(self + 0xc1au, 5u);
    writeU8(self + 0xc1bu, 0xffu);
    writeU8(self + 0xc1cu, 1u);
    writeU8(self + 0xc1du, 0xffu);
    writeU8(self + 0xc1eu, 0u);
    writeU8(self + 0xc1fu, 0xffu);
    writeU8(self + 0xc20u, 2u);
    writeU8(self + 0xc21u, 0u);
    writeU8(self + 0xc22u, 0u);
    writeU8(self + 0xc23u, 0u);
    writeU32(self + 0xc24u, 0u);
    writeU32(self + 0xc28u, 0u);
    writeU32(self + 0xc2cu, 0u);
    writeU32(self + 0xc30u, 0u);
    writeU32(self + 0xc34u, zeroBits);
    writeU32(self + 0xc38u, zeroBits);
    writeU32(self + 0xc3cu, readGuestU32(kCtorFieldC3cAddr));
    writeU32(self + 0xc40u, readGuestU32(kLimitHF32Addr));
    writeU32(self + 0xc44u, readGuestU32(kFieldC44F32Addr));
    writeU32(self + 0xc48u, readGuestU32(kCtorFieldC48Addr));
    writeU32(self + 0xc4cu, readGuestU32(kCtorFieldC4cAddr));
    writeU32(self + 0xc50u, readGuestU32(kCtorFieldC50Addr));
    writeU16(self + 0xc54u, 0u);
    writeU32(self + 0xc58u, oneBits);
    const u32 valC5c = readGuestU32(kCtorFieldC5cAddr);
    writeU32(self + 0xc5cu, valC5c);
    writeU32(self + 0xc60u, valC5c);
    writeU8(self + 0xc64u, 0u);
    writeU8(self + 0xc65u, 0u);
    writeU32(self + 0xc68u, readGuestU32(kCtorFieldC68Addr));
    writeU32(self + 0xc6cu, readGuestU32(kCtorFieldC6cAddr));
    writeU32(self + 0xc70u, readGuestU32(kCtorFieldC70Addr));
    writeU32(self + 0xc74u, readGuestU32(kFieldC74F32Addr));
    writeU32(self + 0xc78u, readGuestU32(kCtorFieldC78Addr));
    writeU32(self + 0xc7cu, readGuestU32(kCtorFieldC7cAddr));
    writeU32(self + 0xc80u, readGuestU32(kCtorFieldC80Addr));
    writeU32(self + 0xc84u, readGuestU32(kLimitWF32Addr));
    writeU32(self + 0xc88u, 4u);
    writeU32(self + 0xc8cu, 0u);

    callVoid(0x034050a0u, self, 0u);
    callVoid(0x034050f4u, self, 0u);
    callVoid(0x03405148u, self, 0u);
    callVoid(0x0340519cu, self, 2u);

    writeU32(self + 0xb80u, oneBits);
    writeU32(self + 0xb84u, readGuestU32(kCtorFieldB84Addr));
    writeU32(self + 0xb88u, readGuestU32(kCtorFieldB88Addr));
    writeU32(self + 0x160u, (readU32(self + 0x160u) & ~1u) | 0x00200000u);

    writeU32(self + 0xa0u, 0u);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xacu, 0u);
    writeU32(self + 0xb0u, 0u);
    writeU32(self + 0xb4u, 0u);
#endif
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x033fe1cc, &ksys::resolveSceneRenderNodes_033fe1cc);
BOTW_EXPORT(0x034020a0, &ksys::drawSplitViewportQuad_034020a0);
BOTW_EXPORT(0x03408b48, &ksys::applyDisplayModeState_03408b48);
BOTW_EXPORT(0x034051f0, &ksys::constructSceneRenderSystem_034051f0);
