#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kGX2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGX2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGX2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kAXSetDRCVSModeAddr = 0x04004a60u;
[[maybe_unused]] constexpr u32 kKPADGetMplsWorkSizeAddr = 0x04004dc8u;
[[maybe_unused]] constexpr u32 kKPADInitExAddr = 0x04004dd0u;
[[maybe_unused]] constexpr u32 kKPADSetMplsWorkareaAddr = 0x04004de0u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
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

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline s32 fctiwz(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u8* createWrappedNode(u8* heapArg, u8* allocCtx, u32 allocSize, u32 vtbl0,
                                              u32 vtbl6, bool initExtraField) {
    u8* heap = callPtr(0x037d36f8u, heapArg);
    u32 lockState = 1u;
    if (heap != nullptr) {
        lockState = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), heap);
    }

    botw::GuestLocal<std::array<u8, 8>> stackTag;
    u8* obj = callPtr(0x0308e5f8u, allocSize, heap, allocCtx, stackTag.ptr()->data());
    if (obj != nullptr) {
        callVoid(0x037e591cu, obj);
        if (initExtraField) {
            writeU32(obj + 0x00u, vtbl0);
            writeU32(obj + 0x18u, vtbl6);
            writeU32(obj + 0x24u, 0u);
            writeU32(obj + 0x20u, 0u);
        } else {
            writeU32(obj + 0x18u, vtbl6);
            writeU32(obj + 0x00u, vtbl0);
            writeU32(obj + 0x20u, 0u);
        }
    }
    if (lockState != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), lockState);
    }
    return obj;
}

[[maybe_unused]] inline f32 evalClampedCurve(u8* self, u8* paramObj, u32 slotIdx, u32 flagOff,
                                             u32 overrideOff, u32 targetOff) {
    const f64 bias = readGuestF64(0x102c6e78u);
    u8* minPtr = callPtr(0x034418fcu, self, slotIdx, 2u);
    const f32 minVal = static_cast<f32>(s32ToF64Sub(readU32(minPtr), bias));
    u8* maxPtr = callPtr(0x03441928u, self);
    const f32 maxVal = static_cast<f32>(s32ToF64Sub(readU32(maxPtr), bias));
    const f32 baseVal = readF32(callPtr(0x034418a4u, self));
    const f32 scaleVal = readF32(callPtr(0x034418d0u, self));

    f32 clampedVal = 0.0f;
    if (readU8(self + flagOff) != 0u) {
        clampedVal = readF32(self + overrideOff);
    } else {
        clampedVal = readF32(paramObj + targetOff);
        if (clampedVal < maxVal) {
            clampedVal = maxVal;
        } else if (clampedVal > minVal) {
            clampedVal = minVal;
        }
    }
    return static_cast<f32>(std::fma(static_cast<f64>(clampedVal), static_cast<f64>(scaleVal),
                                     static_cast<f64>(baseVal)));
}

[[maybe_unused]] inline u32 dispatchScopedLookup(u8* self, u8* scopedHandle, u32 lookupArg,
                                                 u8* strObj, u32 innerFnAddr) {
    if (callU32(0x0378c788u, scopedHandle) == 0u) {
        return 0u;
    }
    u8* inner = callPtr(0x0378c87cu, scopedHandle);
    callVoid(innerFnAddr, self, inner, lookupArg);
    callVoid(0x0378c980u, scopedHandle);
    if (((readU32(self + 0x7b0u) >> 1u) & 1u) != 0u) {
        if (readU8(readPtr(strObj)) != readGuestU8(0x10263a00u)) {
            callVoid(0x0359bd24u, strObj, 0u);
        }
    }
    return 1u;
}

[[maybe_unused]] inline void submitSlotRequest(u8* self, u32 requestArg, u32 stateFlag, u32 fnInit,
                                               u32 fnPrimary, u32 fnSecondary, u32 fnDestroy) {
    u8* statePtr = self + 0x40828u;
    writeU32(statePtr, stateFlag);
    botw::GuestLocal<std::array<u8, 8>> handleBuf;
    callVoid(fnInit, handleBuf.ptr()->data());
    const u32 cond = callU32(0x037d5468u, readGuestPtr(0x1047c350u));
    u8* flagArg = (readU32(statePtr) != 0u) ? statePtr : nullptr;
    const u32 fn = (cond == 0u) ? fnPrimary : fnSecondary;
    callVoid(fn, handleBuf.ptr()->data(), self + 0x40710u, requestArg, flagArg, 1u);
    callVoid(fnDestroy, handleBuf.ptr()->data(), 2u);
}

} // namespace

namespace ksys {

u8* createNodeTypeA_0341d210(u8* unusedCtx, u8* heapArg, u8* allocCtx) {
    (void)unusedCtx;
    return createWrappedNode(heapArg, allocCtx, 0x28u, 0x102c175cu, 0x102c1244u, true);
}

f32 evalCurveSlot0_03441b00(u8* self, u8* paramObj) {
    return evalClampedCurve(self, paramObj, 0u, 0x2c8u, 0x2ccu, 0x668u);
}

f32 evalCurveSlot1_03441bd8(u8* self, u8* paramObj) {
    return evalClampedCurve(self, paramObj, 1u, 0x430u, 0x434u, 0x514u);
}

u32 initSubObject_034e94e4(u8* self, u32 unusedVal, u8* logOut) {
    (void)unusedVal;
    if (readU32(self + 0x40u) != 0u) {
        callVoid(0x030b0e10u, logOut, guestPtr(0x102cf45cu));
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> stackTag;
    u8* rawMem = callPtr(0x0308e5c8u, 0x14u, readPtr(self + 0x3cu), stackTag.ptr()->data());
    u8* subObj =
        (rawMem != nullptr) ? callPtr(0x038dffbcu, rawMem, readPtr(self + 0x3cu)) : nullptr;
    writePtr(self + 0x40u, subObj);
    if (subObj == nullptr) {
        callVoid(0x030b0e10u, logOut, guestPtr(0x102cf490u));
        return 0u;
    }
    return callU32(0x038e0204u, subObj, readPtr(self + 0x48u), logOut);
}

u8* createTaskNode_03629ebc(u8* self, u8* payloadPtr, u8* initCtx) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 0x38>> stackArea;
    u8* outToken = stackArea.ptr()->data() + 0x00u;
    u8* rhsStr = stackArea.ptr()->data() + 0x04u;
    u8* nameStr = stackArea.ptr()->data() + 0x0cu;

    callVoid(0x0329df04u, self, outToken, initCtx, 1u);
    writeU32(self + 0x08u, 0x102fdc6cu);
    writeU32(self + 0x30u, readU32(payloadPtr));
    if (toGuestAddr(self) + 0x34u == 0u) {
        (void)callPtr(0x0308e578u, 0x0cu);
    }

    callVoid(0x03192504u, nameStr);
    writeU32(rhsStr + 0x00u, 0x102fd584u);
    writeU32(rhsStr + 0x04u, kSafeStringVtblAddr);
    callVoid(0x030b0cb8u, nameStr, rhsStr);

    u8* targetCtx = callPtr(0x0367a1a0u, readGuestPtr(0x1047be88u));
    callVoid(0x031947c4u, self, nameStr, targetCtx);
    return self;
}

u32 bindUniformBlocks_036cef30(u32 unused0, u32 unused1, const u8* baseOffPtr, const u8* slotInfo,
                               s32 relOff, u8* bufPtr) {
    (void)unused0;
    (void)unused1;
    if (readS32(slotInfo) == -1) {
        return 0u;
    }

    const s32 base = readS32(baseOffPtr) + relOff;
    const s32 pixelLoc = static_cast<s8>(readU8(slotInfo + 0x01u));
    if (pixelLoc != -1) {
        callVoid(kGX2SetPixelUniformBlockAddr, pixelLoc, bufPtr, base);
    }
    const s32 vertexLoc = static_cast<s8>(readU8(slotInfo + 0x00u));
    if (vertexLoc != -1) {
        callVoid(kGX2SetVertexUniformBlockAddr, vertexLoc, bufPtr, base);
    }
    const s32 geomLoc = static_cast<s8>(readU8(slotInfo + 0x02u));
    if (geomLoc != -1) {
        callVoid(kGX2SetGeometryUniformBlockAddr, geomLoc, bufPtr, base);
    }
    return 1u;
}

u32 updateLockedEntry_036dba5c(u8* self, u32 keyA, u32 keyB, u32 keyC, u32 doAssign,
                               u32 assignVal) {
    u8* mutex = self + 0x50u;
    callVoid(0x030bb668u, mutex);
    callVoid(0x036db75cu, self, keyA, keyB, keyC);
    if ((readU32(self + 0x428cu) & 0x40u) != 0u) {
        u8* entry = callPtr(0x036d7990u, self, self + 0x1198u, keyA, keyB, keyC);
        if (entry == nullptr) {
            callVoid(0x030bb69cu, mutex);
            return 0u;
        }
        if (doAssign != 0u) {
            callVoid(0x036d877cu, self, entry, assignVal);
        }
        callVoid(0x036d3020u, self, entry);
    }
    callVoid(0x030bb69cu, mutex);
    return 1u;
}

u8* acquireAndWakeProc_0378c8a8(u8* self, u8* procKey, u32 doWake) {
    botw::GuestLocal<std::array<u8, 8>> handleBuf;
    writeU32(handleBuf.ptr()->data() + 0x04u, 0u);
    writeU8(handleBuf.ptr()->data() + 0x00u, 0u);

    u8* mutex = self + 0x220u;
    callVoid(0x030bb668u, mutex);
    const u32 found = callU32(0x0378c590u, self, procKey);
    if (found != 0u && readU32(self + 0x08u) != 0u) {
        callVoid(0x031f9dc0u, handleBuf.ptr()->data(), readPtr(self + 0x08u));
    }
    callVoid(0x030bb69cu, mutex);

    u8* proc = readPtr(handleBuf.ptr()->data() + 0x04u);
    if (proc != nullptr) {
        if (doWake != 0u) {
            callVoid(0x0378a540u, proc, 0u);
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            return proc;
        }
        callVoid(0x0378a1b8u, proc, 0x0fu);
    }
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return proc;
}

u32 ensureSlotHandle_037a895c(u8* self, u8* heapArg) {
    if (callU32(0x03743a58u, readPtr(self + 0x39cu), 0x15u) == 0u) {
        u8* rawMem = callPtr(0x0308e5a0u, 4u, heapArg, 4u);
        u8* handle = (rawMem != nullptr) ? callPtr(0x031850a0u, rawMem) : nullptr;
        writePtr(self + 0x3b4u, handle);
        if (handle == nullptr) {
            return 0u;
        }
        if (callU32(0x03185144u, handle, self, readPtr(readPtr(self + 0x39cu) + 0xbcu), heapArg) ==
            0u) {
            callVoid(0x0308e6d0u, readPtr(self + 0x3b4u));
            writeU32(self + 0x3b4u, 0u);
            return 0u;
        }
    }
    return 1u;
}

u8* createNodeTypeB_03802c24(u8* unusedCtx, u8* heapArg, u8* allocCtx) {
    (void)unusedCtx;
    return createWrappedNode(heapArg, allocCtx, 0x28u, 0x10333730u, 0x103337a0u, true);
}

void applyScaledVec_0311e874(u8* target, u8* srcObj) {
    botw::GuestLocal<std::array<u8, 0x18>> vecPair;
    u8* tmpVec = vecPair.ptr()->data() + 0x00u;
    u8* baseVec = vecPair.ptr()->data() + 0x0cu;

    callVoid(0x0311e774u, baseVec);
    u8* holder = readPtr(srcObj + 0x330u);
    if (holder != nullptr) {
        u8* elem = (readU32(holder + 0x1cu) != 0u) ? readPtr(readPtr(holder + 0x24u)) : nullptr;
        if (readPtr(elem) != nullptr) {
            u8* elemAgain =
                (readU32(holder + 0x1cu) != 0u) ? readPtr(readPtr(holder + 0x24u)) : nullptr;
            const f32 scale = readF32(readPtr(readPtr(elemAgain) + 0x38u) + 0x0cu);
            writeF32(tmpVec + 0x00u, scale * readF32(srcObj + 0x274u));
            writeF32(tmpVec + 0x04u, scale * readF32(srcObj + 0x278u));
            writeF32(tmpVec + 0x08u, scale * readF32(srcObj + 0x27cu));
            callVoid(0x02523e94u, target, tmpVec, baseVec);
            return;
        }
    }
    callVoid(0x02523e94u, target, srcObj + 0x274u, baseVec);
}

u32 dispatchScopedLookupA_032f2024(u8* self, u8* scopedHandle, u32 lookupArg, u8* strObj) {
    return dispatchScopedLookup(self, scopedHandle, lookupArg, strObj, 0x032f1e58u);
}

u32 dispatchScopedLookupB_032f20f8(u8* self, u8* scopedHandle, u32 lookupArg, u8* strObj) {
    return dispatchScopedLookup(self, scopedHandle, lookupArg, strObj, 0x032f1c94u);
}

void destroySubMeshNode_03362db0(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    u8* track = readPtr(self + 0x134u);
    writeU32(self + 0x00u, 0x102b516cu);
    if (track != nullptr && readU32(track + 0x0cu) == readU32(self + 0x138u)) {
        u8* logObj = readPtr(track + 0x10u);
        callVoid(0x03b9f470u, logObj, guestPtr(0x102b4fc0u), readPtr(readPtr(track + 0x14u)));
        u8* trackAgain = readPtr(self + 0x134u);
        callVoid(0x03ba12a8u, logObj, trackAgain, guestPtr(0x102b4fc0u),
                 readPtr(readPtr(trackAgain + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x134u), 0xffffffffu);
    }
    callVoid(0x0333bcecu, self + 0x114u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* constructParamSet_033ec4e8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 val28 = readGuestU32(0x102be79cu);
    const u32 val38 = readGuestU32(0x102be8c4u);
    writeU32(self + 0x2cu, readGuestU32(0x102be8bcu));
    writeU32(self + 0x38u, val38);
    writeU32(self + 0x0cu, 0x102bea48u);
    writeU32(self + 0x08u, 0x102bea20u);
    writeU32(self + 0x28u, val28);
    writeU32(self + 0x00u, 0x102be978u);
    writeU32(self + 0x34u, val38);
    writeU32(self + 0x24u, val28);
    writeU32(self + 0x04u, 0x102be9b8u);
    writeU32(self + 0x20u, readGuestU32(0x102be8b8u));
    writeU32(self + 0x30u, readGuestU32(0x102be8c0u));

    u8* tailPtr = (toGuestAddr(self) + 0x3cu != 0u) ? (self + 0x3cu) : callPtr(0x0308e578u, 4u);
    if (tailPtr != nullptr) {
        writeU32(tailPtr, 0u);
    }
    return self;
}

u32 submitStateUpdate_034fbfc4(u8* self) {
    if (callU32(0x036295e4u, self + 0x1cu) != 0u) {
        callVoid(0x0362951cu, self + 0x1cu);
        const u32 state = readU32(self + 0x20u);
        callVoid(0x03629570u, self + 0x1cu);
        if (state == 3u) {
            callVoid(0x037fbff0u);
            return 1u;
        }
    }

    if (callU32(0x034fbaa8u, self) == 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 8>> msgBuf;
    writeU8(msgBuf.ptr()->data() + 0x00u, 0u);
    writeU8(msgBuf.ptr()->data() + 0x01u, 0u);
    writePtr(msgBuf.ptr()->data() + 0x04u, self);
    return callU32(0x034f5e88u, readGuestPtr(0x1046ffacu), msgBuf.ptr()->data());
}

u8* allocAndLinkItem_0369459c(u8* self, u8* heapArg, u32 keyA, u32 keyB) {
    u8* rawMem = callPtr(0x0308e5a0u, 0x28u, heapArg, 4u);
    u8* item = (rawMem != nullptr) ? callPtr(0x0369f0acu, rawMem) : nullptr;

    botw::GuestLocal<std::array<u8, 8>> keyPair;
    writeU32(keyPair.ptr()->data() + 0x00u, keyA);
    writeU32(keyPair.ptr()->data() + 0x04u, keyB);
    callVoid(0x0369f188u, item, keyPair.ptr()->data());

    u8* listNode = (item != nullptr) ? (item + 0x14u) : nullptr;
    u8* prevList = readPtr(listNode + 0x0cu);
    if (prevList != nullptr) {
        writeU32(listNode + 0x0cu, 0u);
        callVoid(0x0308e808u, listNode);
        writeS32(prevList + 0x08u, readS32(prevList + 0x08u) - 1);
    }

    u8* targetList = self + 0x64u;
    writePtr(listNode + 0x0cu, targetList);
    callVoid(0x0308e7e8u, targetList, listNode);
    writeS32(self + 0x6cu, readS32(self + 0x6cu) + 1);
    return item;
}

u8* createNodeTypeC_0388b5bc(u8* unusedCtx, u8* heapArg, u8* allocCtx) {
    (void)unusedCtx;
    return createWrappedNode(heapArg, allocCtx, 0x24u, 0x1032d428u, 0x1032d498u, false);
}

u8* createNodeTypeD_0388b79c(u8* unusedCtx, u8* heapArg, u8* allocCtx) {
    (void)unusedCtx;
    return createWrappedNode(heapArg, allocCtx, 0x24u, 0x1032d4a8u, 0x1032d518u, false);
}

u32 queryCachedFlag_039044b0(u8* ctx, u8* outFlag, u8* entry) {
    const u32 flags = readU32(entry + 0x14cu);
    if ((flags & 1u) != 0u) {
        writeU8(outFlag, static_cast<u8>((flags >> 1u) & 1u));
        return 1u;
    }
    if ((flags & 4u) == 0u || callU32(0x03904448u, ctx, outFlag, entry) == 0u) {
        return 0u;
    }
    const u32 newBits = (readU8(outFlag) != 0u) ? 3u : 1u;
    callVoid(0x03bd70a8u, entry + 0xf0u, (flags & 0xfffffff8u) | newBits);
    return 1u;
}

u8* initDescriptor_0399c334(u8* self, u8* strPtr, u32 field08, u8* targetPtr, u32 field10,
                            u32 field14, u32 field18, u32 field1c, u32 field20) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* strField = self;
    if (strField == nullptr) {
        strField = callPtr(0x0308e578u, 8u);
    }
    if (strField != nullptr) {
        writeU32(strField + 0x04u, kSafeStringVtblAddr);
        writeU32(strField + 0x00u, readU32(strPtr));
    }

    writeU32(self + 0x08u, field08);
    const u32 targetVal = readU32(targetPtr);
    writeU32(self + 0x20u, field20);
    writeU32(self + 0x28u, 1u);
    writeU32(self + 0x30u, 0xffffffffu);
    writeU32(self + 0x34u, 0xffffffffu);
    writeU32(self + 0x24u, 0x0fu);
    writeU32(self + 0x1cu, field1c);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x14u, field14);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x18u, field18);
    writeU32(self + 0x0cu, targetVal);
    writeU32(self + 0x10u, field10);
    return self;
}

u8* constructMotionController_030da08c(u8* self, u32 field0c, u8* heapArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4d38u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* basePtr = self;
    if (basePtr == nullptr) {
        basePtr = callPtr(0x0308e578u, 0x14u);
    }
    if (basePtr != nullptr) {
        writeU32(basePtr + 0x0cu, field0c);
        writeU32(basePtr + 0x10u, 0x1027ca3cu);
        writeU32(basePtr + 0x04u, 0u);
        writeU32(basePtr + 0x08u, 0u);
        writeU32(basePtr + 0x00u, 0u);
    }

    writeU32(self + 0x10u, 0x1027ca74u);
    callVoid(0x0420cbd8u, self + 0x1118u, 4u, 0xf08u, 0x030da018u);
    writeU32(self + 0x08u, 7u);
    callVoid(kKPADInitExAddr, self + 0x14u, 0x40u);
    const u32 workSize = callU32(kKPADGetMplsWorkSizeAddr);
    u8* workArea = callPtr(0x0308e5b4u, workSize, heapArg, 4u);
    callVoid(kKPADSetMplsWorkareaAddr, workArea);
    return self;
}

u32 requestActorLookup_02b7b388(u8* reqCtx, u8* handle, u32 lookupMode, u32 reqKey) {
    if (readU32(handle + 0x00u) != 0u || readU8(handle + 0x04u) != 0u) {
        if (callU32(0x0378c788u, handle) != 0u) {
            return 1u;
        }
        if (callU32(0x0378c7b0u, handle) == 0u) {
            return 0u;
        }
        callVoid(0x0378c840u, handle);
    }
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), reqCtx, reqKey, handle, lookupMode, 0u, 1u);
    return 0u;
}

void clampPhysicsParams_02befad8(u8* self) {
    const f32 zeroVal = readGuestF32(0x101bc448u);
    const f32 rawMin = readF32(readPtr(self + 0xd8u));
    const f32 clampedMin = (rawMin >= 0.0f) ? rawMin : zeroVal;
    writeF32(self + 0x130u, clampedMin);

    f32 clampedMax = readF32(readPtr(self + 0xdcu));
    if (clampedMax < clampedMin) {
        clampedMax = clampedMin;
    }
    writeF32(self + 0x134u, clampedMax);

    f32 midVal = readF32(readPtr(self + 0xf0u));
    if (std::isnan(midVal)) {
        midVal = zeroVal;
    } else if (midVal < zeroVal) {
        midVal = zeroVal;
    } else {
        const f32 maxLimit = readGuestF32(0x101bc44cu);
        if (midVal > maxLimit) {
            midVal = maxLimit;
        }
    }
    writeF32(self + 0x138u, midVal);

    writeF32(self + 0xc0u, callF32(0x02e58b1cu, readF32(readPtr(self + 0x118u))));
    writeF32(self + 0xc4u, callF32(0x02e58b1cu, readF32(readPtr(self + 0x11cu))));
}

void processCmdVec_02ea83d8(u8* self, u32 cmdArg, u8* vecPtr) {
    botw::GuestLocal<std::array<u8, 0x24>> stackArea;
    u8* savedCode = stackArea.ptr()->data() + 0x00u;
    u8* tmpVecA = stackArea.ptr()->data() + 0x04u;
    u8* tmpVecB = stackArea.ptr()->data() + 0x10u;
    u8* queryCode = stackArea.ptr()->data() + 0x1cu;

    const s32 code = callS32(0x02ea79d0u, self, cmdArg);
    writeS32(savedCode, code);
    writeS32(queryCode, code);

    const s32 kind = callS32(0x02ea2244u, self, queryCode);
    if (kind == 0x15) {
        writeU32(tmpVecA + 0x00u, readU32(vecPtr + 0x00u));
        writeU32(tmpVecA + 0x08u, readU32(vecPtr + 0x08u));
        writeU32(tmpVecA + 0x04u, readU32(vecPtr + 0x04u));
        callVoid(0x02ea2298u, self, readS32(savedCode), tmpVecA);
        return;
    }
    if (kind == 0x16) {
        u8* sub = callPtr(0x02ea235cu, self, readS32(savedCode) - 0x25);
        writePtr(self + 0x4b4u, sub);
        writeU32(tmpVecB + 0x08u, readU32(vecPtr + 0x08u));
        writeU32(tmpVecB + 0x04u, readU32(vecPtr + 0x04u));
        writeU32(tmpVecB + 0x00u, readU32(vecPtr + 0x00u));
        callVoid(0x02ea2398u, self, readS32(savedCode), tmpVecB);
        u8* created = readPtr(self + 0x4b4u);
        if (created != nullptr) {
            callVoid(0x02e9cd48u, created);
        }
    }
}

u8* initStaticTableChain_02ef7594() {
    if (readGuestU32(0x10491e60u) != 0u) {
        return guestPtr(0x10491e5cu);
    }

    writeGuestU32(0x10491e60u, 1u);
    if (readGuestU32(0x10491730u) == 0u) {
        writeGuestU32(0x10491730u, 1u);
        if (readGuestU32(0x10486704u) == 0u) {
            writeGuestU32(0x10486704u, 1u);
            if (readGuestU32(0x104866d0u) == 0u) {
                writeGuestU32(0x104866d0u, 1u);
                if (readGuestU32(0x104866c0u) == 0u) {
                    writeGuestU32(0x104866c0u, 1u);
                    writeGuestU32(0x10491724u, 0u);
                }
                writeGuestU32(0x10491738u, 0x1049173cu);
                writeGuestU32(0x1049173cu, 0x10491724u);
            } else {
                writeGuestU32(0x10491738u, 0x1049173cu);
            }
        }
        writeGuestU32(0x10491734u, 0x10491738u);
    }
    writeGuestU32(0x10491e5cu, 0x10491734u);
    return guestPtr(0x10491e5cu);
}

void selectTripleMode_02fdb184(u8* self, s32 mode) {
    if (mode == 0) {
        callVoid(0x02fdb11cu, self, readPtr(self + 0x0cu), 1u);
        callVoid(0x02fdb11cu, self, readPtr(self + 0x10u), 0u);
        callVoid(0x02fdb11cu, self, readPtr(self + 0x14u), 0u);
    } else if (mode == 1) {
        callVoid(0x02fdb11cu, self, readPtr(self + 0x0cu), 0u);
        callVoid(0x02fdb11cu, self, readPtr(self + 0x10u), 1u);
        callVoid(0x02fdb11cu, self, readPtr(self + 0x14u), 0u);
    } else if (mode == 2) {
        callVoid(0x02fdb11cu, self, readPtr(self + 0x0cu), 0u);
        callVoid(0x02fdb11cu, self, readPtr(self + 0x10u), 0u);
        callVoid(0x02fdb11cu, self, readPtr(self + 0x14u), 1u);
    }
}

void submitSlotRequestA_03047fec(u8* self, u32 requestArg, u32 stateFlag) {
    submitSlotRequest(self, requestArg, stateFlag, 0x02db08ecu, 0x02db0940u, 0x02db09a0u,
                      0x02db092cu);
}

void submitSlotRequestB_03049d3c(u8* self, u32 requestArg, u32 stateFlag) {
    submitSlotRequest(self, requestArg, stateFlag, 0x02db043cu, 0x02db0490u, 0x02db04f0u,
                      0x02db047cu);
}

u32 tryResolveAndApply_0306e0b8(u8* self, u8* ctx) {
    if (readU32(ctx + 0x04u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x20>> stackArea;
    u8* bufA = stackArea.ptr()->data() + 0x00u;
    u8* bufB = stackArea.ptr()->data() + 0x0cu;
    u8* bufC = stackArea.ptr()->data() + 0x18u;

    writeU8(bufA + 0x08u, 0u);
    writeU8(bufB + 0x08u, 0u);
    u8 result = 0u;
    writeU8(bufC + 0x04u, 0u);
    writeU8(bufA + 0x00u, 0u);
    writeU32(bufB + 0x04u, 0u);
    writeU32(bufA + 0x04u, 0u);

    if (callU32(0x0306d244u, bufA, bufB, bufC) != 0u &&
        callU32(0x0306cedcu, self, bufA, bufB, bufC) != 0u) {
        result = 1u;
    }
    callVoid(0x031f9d70u, bufB, 2u);
    callVoid(0x031f9d70u, bufA, 2u);
    return static_cast<u32>(result);
}

s32 computeFrameTickScaled_0307bfdc() {
    u8* globalMgr = readGuestPtr(0x1047be88u);
    if (globalMgr != nullptr) {
        u8* entry =
            (readU32(globalMgr + 0x45cu) != 0u) ? readPtr(readPtr(globalMgr + 0x464u)) : nullptr;
        if (entry != nullptr) {
            const f32 scale = readGuestF32(0x1025d224u);
            const s32 ticks = fctiwz(static_cast<f64>(readF32(entry + 0x98u) * scale));
            const s32 modTicks = ticks % 15000;
            const f32 modFloat = static_cast<f32>(
                s32ToF64Sub(static_cast<u32>(modTicks), readGuestF64(0x1025d228u)));
            const f32 norm = (modFloat / scale) / readGuestF32(0x1025d230u);
            return fctiwz(static_cast<f64>(norm * readGuestF32(0x1025d234u)));
        }
    }
    return 0;
}

u32 setModeAndNotify_030c9710(u8* self, u32 mode) {
    if (readU8(self + 0x1d0u) == 0u || mode > 2u) {
        return 0u;
    }

    const u8 mappedMode = readGuestU8(0x1027be9eu + mode);
    if (readGuestU32(0x1048a8dcu) == 0u) {
        writeGuestU32(0x1048a8dcu, 1u);
        callVoid(0x03c1d184u, guestPtr(0x10485740u));
        callVoid(0x0420ce6cu, guestPtr(0x1046c974u));
    }
    callVoid(0x03c20ff0u, guestPtr(0x10485740u), static_cast<u32>(mappedMode), 1u);
    callVoid(0x030d8710u, self + 0xfcu, mode);
    return 1u;
}

u32 queryRagdollBoneTransform_02b0cd28(u8* selfPtr, u8* outTransform, u32 modelKey, u32 extraArg) {
    u8* ragdoll = callPtr(0x03798d08u, readPtr(selfPtr));
    if (ragdoll != nullptr) {
        const s32 boneIdx = callS32(0x038129e0u, ragdoll, modelKey);
        if (boneIdx >= 0) {
            const u32 uIdx = static_cast<u32>(boneIdx);
            u8* bones = readPtr(ragdoll + 0x18u);
            if (uIdx < readU32(ragdoll + 0x14u)) {
                bones += uIdx * 4u;
            }
            if (readPtr(bones) != nullptr) {
                botw::GuestLocal<std::array<u8, 0x30>> matBuf;
                callVoid(0x038132f8u, matBuf.ptr()->data(), ragdoll, uIdx, extraArg);
                callVoid(0x03c6fe5cu, matBuf.ptr()->data(), outTransform);
                return 1u;
            }
        }
    }
    return 0u;
}

void computeRayTargetPos_02b8352c(u8* outVec, u8* srcObj, u8* hitInfo) {
    if (readGuestU32(0x10485d38u) == 0u) {
        writeGuestU32(0x10485d38u, 1u);
        writeGuestU32(0x10486b1cu, 0x7fc00000u);
    }

    const u32 nanBits = readGuestU32(0x10486b1cu);
    botw::GuestLocal<std::array<u8, 0x34>> stackHit;
    u8* buf = stackHit.ptr()->data();

    writeU8(buf + 0x31u, 0u);
    writeU32(hitInfo + 0x0cu, readGuestU32(0x101b0c1cu));
    writeU32(buf + 0x0cu, nanBits);
    writeU32(buf + 0x28u, nanBits);
    writeU32(buf + 0x14u, nanBits);
    writeU32(buf + 0x18u, nanBits);
    writeU32(buf + 0x08u, nanBits);
    writeU32(buf + 0x1cu, nanBits);
    writeU32(buf + 0x00u, nanBits);
    writeU32(buf + 0x10u, nanBits);
    writeU8(buf + 0x30u, 0u);
    writeU32(buf + 0x04u, nanBits);
    writeU32(buf + 0x20u, nanBits);
    writeU32(buf + 0x24u, nanBits);
    writeU32(buf + 0x2cu, nanBits);

    u8* world = readPtr(srcObj + 0x0cu);
    if (world == nullptr) {
        world = readGuestPtr(0x1046fe50u);
    }
    callVoid(0x0347f1b4u, world, srcObj, hitInfo, buf);
    if (outVec != nullptr) {
        writeU32(outVec + 0x00u, readU32(buf + 0x18u));
        writeU32(outVec + 0x08u, readU32(buf + 0x20u));
        writeU32(outVec + 0x04u, readU32(buf + 0x1cu));
    }
}

u32 stepAsyncSaveLoad_02c29408(u8* self) {
    u32 result = 0u;
    const u32 state = readGuestU32(0x10463dfcu);
    if (state == 0u) {
        botw::GuestLocal<std::array<u8, 0x58>> stackArea;
        u8* outHandle = stackArea.ptr()->data() + 0x00u;
        u8* strParam = stackArea.ptr()->data() + 0x04u;
        u8* copyHandle = stackArea.ptr()->data() + 0x0cu;
        u8* workObj = stackArea.ptr()->data() + 0x10u;

        writeU32(strParam + 0x00u, readGuestU32(0x101c1320u));
        writeU32(strParam + 0x04u, readGuestU32(0x101c1324u));
        u8* taskArg = callPtr(0x02c339c4u, workObj, self, strParam);
        u8* taskHandle = callPtr(0x02c4f4e8u, self + 0x6f8u, taskArg);
        writePtr(self + 0x6f4u, taskHandle);
        writePtr(outHandle, taskHandle);
        writePtr(copyHandle, taskHandle);
        callVoid(0x02c4f04cu, outHandle, 2u);
        callVoid(0x02c4f0dcu, workObj, 2u);
        writeGuestU32(0x10463dfcu, 1u);
    } else if (state == 1u && callU32(0x02c4f060u, self + 0x6f4u) != 0u) {
        result = 1u;
        writeGuestU32(0x10463dfcu, 0u);
    }
    return result;
}

void recordStageEntry_02f10c8c(u8* self) {
    u8* stageMgr = callPtr(0x02f10734u, self);
    if (stageMgr != nullptr) {
        u32 slotIdx = 0u;
        u8* holder = readPtr(self + 0x00u);
        if (holder != nullptr) {
            slotIdx = callU32(0x02e73e44u, holder);
        }
        u8* subObj = readPtr(self + 0x0cu);
        const u32 stageId = readU32(subObj + 0x298u);

        botw::GuestLocal<std::array<u8, 0x10>> outVals;
        u8* outA = outVals.ptr()->data() + 0x00u;
        u8* outB = outVals.ptr()->data() + 0x04u;
        u8* outC = outVals.ptr()->data() + 0x08u;
        u8* outD = outVals.ptr()->data() + 0x0cu;
        writeU32(outB, 0u);
        writeU32(outC, 0u);
        writeU32(outD, 0u);
        writeU32(outA, 0u);

        callVoid(0x02e7cb3cu, subObj, stageId, outC, outA, outB, outD);
        const f32 metric = callF32(0x02e7d9d4u, readPtr(self + 0x0cu), readU32(outA));

        u8* idSlot = stageMgr + 0x29cu;
        if (slotIdx < 4u) {
            idSlot += slotIdx * 4u;
        }
        writeU32(idSlot, stageId);

        u8* metricSlot = stageMgr + 0x2acu;
        if (slotIdx < 4u) {
            metricSlot += slotIdx * 4u;
        }
        writeF32(metricSlot, metric);
    }
}

void updateVoiceMode_030d7bec(u8* self) {
    if (readU8(self + 0x5cu) == 0u) {
        if (readU32(self + 0xccu) == 2u) {
            callVoid(kAXSetDRCVSModeAddr, readU32(self + 0x0cu));
        } else {
            callVoid(kAXSetDRCVSModeAddr, 0u);
        }
        writeU8(self + 0xd0u, 0u);
    } else {
        callVoid(kAXSetDRCVSModeAddr, 0u);
        const u32 mode = readU32(self + 0x0cu);
        const u8 flagB8 = (mode == 0u || readU32(self + 0xccu) != 2u) ? 1u : 0u;
        writeU8(self + 0xb8u, flagB8);
        writeU8(self + 0xd1u, (mode == 2u) ? 1u : 0u);
        writeU8(self + 0xd0u, 0u);
    }
}

} // namespace ksys

BOTW_EXPORT(0x0341d210, &ksys::createNodeTypeA_0341d210);
BOTW_EXPORT(0x03441b00, &ksys::evalCurveSlot0_03441b00);
BOTW_EXPORT(0x03441bd8, &ksys::evalCurveSlot1_03441bd8);
BOTW_EXPORT(0x034e94e4, &ksys::initSubObject_034e94e4);
BOTW_EXPORT(0x03629ebc, &ksys::createTaskNode_03629ebc);
BOTW_EXPORT(0x036cef30, &ksys::bindUniformBlocks_036cef30);
BOTW_EXPORT(0x036dba5c, &ksys::updateLockedEntry_036dba5c);
BOTW_EXPORT(0x0378c8a8, &ksys::acquireAndWakeProc_0378c8a8);
BOTW_EXPORT(0x037a895c, &ksys::ensureSlotHandle_037a895c);
BOTW_EXPORT(0x03802c24, &ksys::createNodeTypeB_03802c24);
BOTW_EXPORT(0x0311e874, &ksys::applyScaledVec_0311e874);
BOTW_EXPORT(0x032f2024, &ksys::dispatchScopedLookupA_032f2024);
BOTW_EXPORT(0x032f20f8, &ksys::dispatchScopedLookupB_032f20f8);
BOTW_EXPORT(0x03362db0, &ksys::destroySubMeshNode_03362db0);
BOTW_EXPORT(0x033ec4e8, &ksys::constructParamSet_033ec4e8);
BOTW_EXPORT(0x034fbfc4, &ksys::submitStateUpdate_034fbfc4);
BOTW_EXPORT(0x0369459c, &ksys::allocAndLinkItem_0369459c);
BOTW_EXPORT(0x0388b5bc, &ksys::createNodeTypeC_0388b5bc);
BOTW_EXPORT(0x0388b79c, &ksys::createNodeTypeD_0388b79c);
BOTW_EXPORT(0x039044b0, &ksys::queryCachedFlag_039044b0);
BOTW_EXPORT(0x0399c334, &ksys::initDescriptor_0399c334);
BOTW_EXPORT(0x030da08c, &ksys::constructMotionController_030da08c);
BOTW_EXPORT(0x02b7b388, &ksys::requestActorLookup_02b7b388);
BOTW_EXPORT(0x02befad8, &ksys::clampPhysicsParams_02befad8);
BOTW_EXPORT(0x02ea83d8, &ksys::processCmdVec_02ea83d8);
BOTW_EXPORT(0x02ef7594, &ksys::initStaticTableChain_02ef7594);
BOTW_EXPORT(0x02fdb184, &ksys::selectTripleMode_02fdb184);
BOTW_EXPORT(0x03047fec, &ksys::submitSlotRequestA_03047fec);
BOTW_EXPORT(0x03049d3c, &ksys::submitSlotRequestB_03049d3c);
BOTW_EXPORT(0x0306e0b8, &ksys::tryResolveAndApply_0306e0b8);
BOTW_EXPORT(0x0307bfdc, &ksys::computeFrameTickScaled_0307bfdc);
BOTW_EXPORT(0x030c9710, &ksys::setModeAndNotify_030c9710);
BOTW_EXPORT(0x02b0cd28, &ksys::queryRagdollBoneTransform_02b0cd28);
BOTW_EXPORT(0x02b8352c, &ksys::computeRayTargetPos_02b8352c);
BOTW_EXPORT(0x02c29408, &ksys::stepAsyncSaveLoad_02c29408);
BOTW_EXPORT(0x02f10c8c, &ksys::recordStageEntry_02f10c8c);
BOTW_EXPORT(0x030d7bec, &ksys::updateVoiceMode_030d7bec);
