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

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

[[maybe_unused]] constexpr u32 kVPADSetSamplingCallbackAddr = 0x04004d08u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOSTlsGetValueAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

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

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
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

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<const u8>*>(p) = v;
}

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

[[maybe_unused]] inline u8* lookupActorSubResource(u8* self, u32 categoryNameAddr,
                                                   u32 itemNameAddr) {
    botw::GuestLocal<GuestSafeString> categoryStr{};
    categoryStr.ptr()->cstr = categoryNameAddr;
    categoryStr.ptr()->vtbl = kSafeStringVtblAddr;
    u8* section = callPtr(0x034bcbbcu, readPtr(self + 0x3a0u), categoryStr.ptr());
    u8* entry = nullptr;
    if (section != nullptr) {
        botw::GuestLocal<GuestSafeString> itemStr{};
        itemStr.ptr()->cstr = itemNameAddr;
        itemStr.ptr()->vtbl = kSafeStringVtblAddr;
        entry = callPtr(0x034a9a10u, section, itemStr.ptr());
        if (readGuestU32(0x10486ce0u) == 0u) {
            writeGuestU32(0x10486ce0u, 1u);
            writeGuestU32(0x10486cdcu, 0x102b71d0u);
        }
        if (entry == nullptr || callS32(readGuestU32(readU32(entry + 0x0cu) + 0x14u), entry) == 0) {
            entry = nullptr;
        }
    }
    return entry;
}

[[maybe_unused]] inline void destroyTlsBackedNode(u8* self, u32 flags, u32 vtbl0, u32 vtbl1,
                                                  u32 vtbl2, u32 vtbl3, u32 defaultAllocSize) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x08u, vtbl0);
    writeU32(self + 0x0cu, vtbl1);
    writeU32(self + 0x10u, vtbl2);
    writeU32(self + 0x14u, vtbl3);
    callVoid(0x037fc45cu, self, 0u);
    if ((flags & 1u) != 0u) {
        u8* tlsSlot = callPtr(kOSTlsGetValueAddr, guestPtr(0x1045cc14u));
        u8* heap = readPtr(readPtr(tlsSlot) + 0x2cu);
        const u32 sizeField = readU32(self + 0x04u) >> 16;
        const u32 freeSize = (sizeField != 0xffffu) ? sizeField : defaultAllocSize;
        callVoid(readGuestU32(readU32(heap) + 0x1cu), heap, self, freeSize);
    }
}

[[maybe_unused]] inline void destroyHeapBackedHolder(u8* self, u32 flags, u32 vtbl0, u32 vtbl1,
                                                     u32 subVtbl) {
    if (self == nullptr) {
        return;
    }
    writeU32(self, vtbl0);
    writeU32(self + 0x0cu, vtbl1);
    if (readPtr(self + 0x164u) != nullptr) {
        u8* heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), readPtr(self + 0x164u));
        callVoid(readGuestU32(readU32(heap + 0x0cu) + 0x3cu), heap, readPtr(self + 0x164u));
        writeU32(self + 0x160u, 0u);
        writeU32(self + 0x164u, 0u);
    }
    if (self != nullptr) {
        writeU32(self + 0x0cu, subVtbl);
        callVoid(0x035486b0u, self + 0x0cu, 0u);
    }
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

[[maybe_unused]] inline u32 dispatchIndexedMgrCall(u8* self, u32 openFlag, u32 divSize, u32 subArg,
                                                   u8* outBuf, u32 vtableOffset) {
    u32 asyncFlag = 0u;
    if (readPtr(self + 0x2cu) != nullptr &&
        callS32(0x03797790u, readPtr(self + 0x2cu), 0x2eu) != 0 && outBuf != nullptr) {
        asyncFlag = 1u;
    }
    u8* device = callPtr(0x037d6cd4u, self);
    const u32 vtbl = readU32(device);
    u8* handlePath = callPtr(0x03625d64u, self + 0x0cu);
    const u32 res = callU32(readGuestU32(vtbl + vtableOffset), device, handlePath, openFlag,
                            divSize, subArg, outBuf, asyncFlag);
    if (res != 0u) {
        callVoid(0x0362623cu, self + 0x0cu, outBuf);
    }
    return res;
}

[[maybe_unused]] inline void setupAlignedWorkBuffer(u8* self, u8* heap) {
    callVoid(0x03a837f4u, self + 0x50u, 1u, heap);
    callVoid(0x03a83d34u, self + 0x50u, 6u, 7u, 0u, 1u);
    callVoid(0x03a83958u, self + 0x50u, heap, 2u, 1u);
    if (heap == nullptr) {
        heap = callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u));
    }
    u8* buf = callPtr(readGuestU32(readU32(heap + 0x0cu) + 0x34u), heap, 0x80u, 0x20u);
    if (buf != nullptr) {
        writePtr(self + 0x80u, buf);
        writeU32(self + 0x7cu, 0x80u);
    }
}

} // namespace

namespace ksys {

u8* lookupActorSubResourceA_0337a21c(u8* self) {
    return lookupActorSubResource(self, 0x102b7290u, 0x102b7298u);
}

u8* lookupActorSubResourceB_0337a2ec(u8* self) {
    return lookupActorSubResource(self, 0x102b72acu, 0x102b72a4u);
}

u32 findMapEntry_0359a950(u8* self, u8* keyObj, u8* outPair) {
    if (readPtr(self + 0x10u) == nullptr) {
        return 0u;
    }
    callVoid(readGuestU32(readU32(keyObj + 0x04u) + 0x1cu), keyObj);
    const u64 packed = callU64(0x03b91130u, readPtr(self + 0x10u), readU32(keyObj));
    const u32 nodeAddr = static_cast<u32>(packed >> 32);
    const u32 keyVal = static_cast<u32>(packed);
    if (outPair != nullptr) {
        writeU32(outPair, nodeAddr);
        writeU32(outPair + 4u, keyVal);
    }
    if (nodeAddr != 0u && readGuestU32(nodeAddr + 0x0cu) == keyVal) {
        return 1u;
    }
    return 0u;
}

void accumulateScaledValue_03865678(u8* ctx, u8* outFloat, u8* map, u8* target) {
    if (readGuestU32(0x10489e8cu) == 0u) {
        writeGuestU32(0x10489e8cu, 1u);
        writeGuestU32(0x10496664u, 0x10328798u);
    }
    if (target != nullptr && callS32(readGuestU32(readU32(target + 0x54u) + 0x0cu), target) != 0 &&
        target != nullptr) {
        u8* subKey = callPtr(0x03718e6cu, ctx, target);
        u8* entry = callPtr(0x0385de60u, map, subKey);
        const f32 accum = readF32(entry + 4u) * readF32(target + 0xb4u) + readF32(outFloat);
        writeF32(outFloat, accum);
    }
}

void applyActorParamFloat_03127ad4(u8* unusedCtx, u8* actor, u8* paramReader) {
    (void)unusedCtx;
    if (readGuestU32(0x10492630u) == 0u) {
        writeGuestU32(0x10492630u, 1u);
        writeGuestU32(0x1049262cu, 0x102841fcu);
    }
    if (actor != nullptr && callS32(readGuestU32(readU32(actor + 0x78u) + 0x0cu), actor) != 0 &&
        actor != nullptr) {
        botw::GuestLocal<botw::be<f32>> valBuf{};
        *valBuf.ptr() = readGuestF32(0x10284284u);
        botw::GuestLocal<GuestSafeString> keyStr{};
        keyStr.ptr()->cstr = 0x102842f8u;
        keyStr.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x03420d1cu, paramReader, valBuf.ptr(), keyStr.ptr());
        callVoid(0x0346042cu, actor, static_cast<f32>(*valBuf.ptr()));
    }
}

u32 dispatchActorAction_031287bc(u8* unusedCtx, u8* actor, u8* unusedArg, u32 actionKind,
                                 u32 actionParam) {
    (void)unusedCtx;
    (void)unusedArg;
    if (readGuestU32(0x10486f30u) == 0u) {
        writeGuestU32(0x10486f30u, 1u);
        writeGuestU32(0x10486f34u, 0x102841fcu);
    }
    if (actor != nullptr) {
        if (callS32(readGuestU32(readU32(actor + 0x78u) + 0x0cu), actor) != 0 && actor != nullptr) {
            callVoid(0x0345cb54u, actor, actionKind, actionParam, actionKind);
            return 1u;
        }
    }
    return 0u;
}

void destroyBufferedTable_03476670(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self, 0x102c96ecu);
    callVoid(0x03476480u, self);
    if (toGuestAddr(self) + 0x104u != 0u) {
        const u32 capAndFlag = readU32(self + 0x10cu);
        writeU32(self + 0x108u, 0u);
        if ((capAndFlag & 0x80000000u) == 0u) {
            callVoid(readGuestU32(readGuestU32(0x105baf54u) + 0x2cu), guestPtr(0x105baf54u),
                     readPtr(self + 0x104u), capAndFlag << 2u);
        }
        writeU32(self + 0x104u, 0u);
        writeU32(self + 0x10cu, 0x80000000u);
    }
    callVoid(0x030dea80u, self + 0x9cu, 2u);
    callVoid(0x030dea80u, self + 0x64u, 2u);
    callVoid(0x030bb614u, self + 0x28u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void destroyResourceHandleBase_037fc45c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x08u, 0x103207fcu);
    writeU32(self + 0x0cu, 0x10320814u);
    writeU32(self + 0x10u, 0x1032083cu);
    writeU32(self + 0x14u, 0x10320854u);
    callVoid(0x030bb614u, self + 0x130u, 2u);
    callVoid(0x04030ed0u, self, 0u);
    if ((flags & 1u) != 0u) {
        u8* tlsSlot = callPtr(kOSTlsGetValueAddr, guestPtr(0x1045cc14u));
        u8* heap = readPtr(readPtr(tlsSlot) + 0x2cu);
        const u32 sizeField = readU32(self + 0x04u) >> 16;
        const u32 freeSize = (sizeField != 0xffffu) ? sizeField : 0x180u;
        callVoid(readGuestU32(readU32(heap) + 0x1cu), heap, self, freeSize);
    }
}

u32 evaluateScaledPair_0318436c(u8* self, u8* outPair) {
    if (readGuestU32(0x1048cd84u) == 0u) {
        writeGuestU32(0x1048cd84u, 1u);
        writeGuestU32(0x10492804u, 0x1028b880u);
    }
    if (outPair == nullptr || callS32(readGuestU32(readU32(outPair) + 0x0cu), outPair) == 0 ||
        outPair == nullptr) {
        return 0u;
    }
    const f32 scale = callF32(0x03181cecu, self);
    const f32 firstVal = readF32(self + 0x3cu);
    writeF32(outPair + 0x08u, readF32(self + 0x40u));
    writeF32(outPair + 0x04u, firstVal * scale);
    return 1u;
}

u8* createInitializedNode_03804340(u8* owner, u8* config, u8* container, u8* initArg, u8* heap,
                                   u32 flags) {
    u8* mem = callPtr(0x0308e5a0u, 0x60u, heap, 4u);
    if (mem == nullptr) {
        return nullptr;
    }
    u8* obj = callPtr(0x03802eecu, mem, container, initArg);
    if (obj != nullptr &&
        callS32(0x03803bd4u, obj, owner, container + 0x2cu, config, heap, flags) == 0) {
        callVoid(readGuestU32(readU32(obj) + 0x14u), obj, 3u);
        return nullptr;
    }
    return obj;
}

void updateLinkedActorState_03859ca4(u8* self, u8* targetKey) {
    u8* actor = readPtr(self + 0x04u);
    if (readPtr(actor + 0x39cu) != nullptr) {
        if (callS32(0x037a25dcu, actor, readPtr(readPtr(actor + 0x39cu) + 0x6cu)) != 0) {
            u8* curActor = readPtr(self + 0x04u);
            callVoid(readGuestU32(readU32(curActor + 0xe8u) + 0x364u), curActor, 0u);
        }
        actor = readPtr(self + 0x04u);
    }
    u8* globalMgr = readGuestPtr(0x1046f694u);
    if (callS32(0x03798bfcu, actor) != 0 && globalMgr != nullptr) {
        u8* curActor = readPtr(self + 0x04u);
        callVoid(0x0343a900u, globalMgr, targetKey, readU32(curActor + 0x528u),
                 readU32(curActor + 0x52cu));
    }
    u8* curActor = readPtr(self + 0x04u);
    writeU32(curActor + 0x364u, readU32(curActor + 0x364u) | 0x400000u);
}

void dispatchResolvedActor_031d1698(u8* self, u8* actorLink, u8* extraArg) {
    u8* actor = callPtr(0x0378de50u, actorLink, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x1029194cu);
    }
    if (actor == nullptr || callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor) == 0) {
        callVoid(0x031d15d8u, self, nullptr, extraArg);
    } else {
        callVoid(0x031d15d8u, self, actor, extraArg);
    }
}

u32 evaluateScaledScalar_03184b50(u8* self, u8* outScalar) {
    if (readGuestU32(0x1048ba48u) == 0u) {
        writeGuestU32(0x1048ba48u, 1u);
        writeGuestU32(0x1048ba4cu, 0x1028b95cu);
    }
    if (outScalar == nullptr || callS32(readGuestU32(readU32(outScalar) + 0x0cu), outScalar) == 0 ||
        outScalar == nullptr) {
        return 0u;
    }
    const f32 scale = callF32(0x03181cecu, self);
    writeF32(outScalar + 0x04u, readF32(self + 0x3cu) * scale);
    return 1u;
}

void bindChildActorTransform_031bc2d8(u8* self, u8* childActor) {
    if (childActor == nullptr) {
        return;
    }
    callVoid(0x0378dce8u, self, childActor, 0u);
    if (callS32(0x031bc2ccu, self) != 0) {
        u8* sub = readPtr(self + 0xd0u);
        callVoid(readGuestU32(readU32(self + 0x64u) + 0x1cu), self + 0x60u);
        callVoid(0x0379760cu, childActor, readPtr(sub + 0x10u), readPtr(self + 0x60u));
    }
    const u32 flags = readU32(childActor + 0x364u);
    writeU32(childActor + 0x364u, flags | 0x100000u);
    if ((readU32(readPtr(readPtr(self + 0xd0u) + 0x10u) + 0x278u) & 8u) != 0u) {
        writeU32(childActor + 0x364u, flags | 0x300000u);
    }
    callVoid(0x03c6fe5cu, childActor + 0x1f8u, self + 0x104u);
}

void destroyDerivedResourceA_034b8db8(u8* self, u32 flags) {
    destroyTlsBackedNode(self, flags, 0x102cc190u, 0x102cc1a8u, 0x102cc1d0u, 0x102cc1e8u, 0x270u);
}

u32 checkMaskPairOverlap_034ba630(u8* unusedCtx, u32 maskA, u32 maskB, u8* idxPtrA, u8* idxPtrB) {
    (void)unusedCtx;
    const u32 idxA = readU32(idxPtrA);
    const u32 idxB = readU32(idxPtrB);
    u8 result = 1u;
    u8* worldMgr = callPtr(0x03800064u, readGuestPtr(0x1047c3d8u), 0u);
    botw::GuestLocal<botw::be<u32>> bufA{};
    botw::GuestLocal<botw::be<u32>> bufB{};
    *bufA.ptr() = idxA;
    *bufB.ptr() = idxB;
    if (callS32(readGuestU32(readU32(worldMgr) + 0x7cu), worldMgr, bufA.ptr(), bufB.ptr()) == 0) {
        const u32 bitB = static_cast<u32>(1ULL << (idxB & 0x3fu));
        const u32 bitA = static_cast<u32>(1ULL << (idxA & 0x3fu));
        if ((maskA & bitB) != 0u && (maskB & bitA) != 0u) {
            result = 0u;
        }
    }
    return static_cast<u32>(result);
}

void destroyDerivedResourceB_034cf3cc(u8* self, u32 flags) {
    destroyTlsBackedNode(self, flags, 0x102cd164u, 0x102cd17cu, 0x102cd1a4u, 0x102cd1bcu, 0x180u);
}

void destroyHeapHolderA_035328a4(u8* self, u32 flags) {
    destroyHeapBackedHolder(self, flags, 0x102d9844u, 0x102d98ccu, 0x102d9788u);
}

void destroyHeapHolderB_03535ef8(u8* self, u32 flags) {
    destroyHeapBackedHolder(self, flags, 0x102da630u, 0x102da6b8u, 0x102da564u);
}

u32 writeLockedStream_0362522c(u8* self, u32 byteCount, u8* srcBuf) {
    if ((readU16(self + 0x90u) & 1u) != 0u) {
        callVoid(0x030bb668u, self + 0x54u);
    }
    u32 res = callU32(0x030a76c4u, self, byteCount, srcBuf);
    if (res == 0u) {
        u8* child = readPtr(self + 0xb8u);
        if (child != nullptr) {
            writeU32(self + 0xbcu, readU32(self + 0xbcu) + byteCount);
            res = callU32(readGuestU32(readU32(child + 0x0cu) + 0x34u), child, byteCount, srcBuf);
        }
    }
    if ((readU16(self + 0x90u) & 1u) != 0u) {
        callVoid(0x030bb69cu, self + 0x54u);
    }
    return res;
}

void updateActorRegistryState_037a4340(u8* self) {
    u8* statePtr = callPtr(readGuestU32(readU32(self + 0xe8u) + 0x434u), self);
    if (statePtr != nullptr) {
        const s32 state = readS32(statePtr);
        if (state == 2) {
            callVoid(0x037970d4u, self, 0u);
            return;
        }
        if (state == 1 && callS32(0x0310c020u, readGuestPtr(0x1046ca70u), self) != 0) {
            callVoid(0x0310bd9cu, readGuestPtr(0x1046ca70u), self, 1u);
            writeS32(statePtr, 2);
        }
    }
}

u32 ensureActorComponent_037a86a8(u8* self, u8* heap) {
    if (callS32(0x03743a58u, readPtr(self + 0x39cu), 0x16u) != 0) {
        return 1u;
    }
    u8* mem = callPtr(0x0308e5a0u, 0x1ccu, heap, 4u);
    u8* comp = (mem != nullptr) ? callPtr(0x030ed470u, mem, self) : nullptr;
    writePtr(self + 0x404u, comp);
    if (comp == nullptr) {
        return 0u;
    }
    return callU32(readGuestU32(readU32(comp + 0x1c8u) + 0x14u), comp, heap);
}

void setWorldChannelState_037da53c(u8* self, s32 mode) {
    if (mode == 2) {
        if (readS32(self + 0x10cu) != -1) {
            callVoid(0x03800d98u, readGuestPtr(0x1047c3d8u), 0u, 0u);
        }
        writeU8(self + 0x108u, readU8(self + 0x108u) | 2u);
        return;
    }
    if (readS32(self + 0x10cu) == -1) {
        writeU8(self + 0x108u, readU8(self + 0x108u) & 0xfeu);
        const u32 handle = callU32(0x03800b08u, readGuestPtr(0x1047c3d8u), self + 0x10u);
        writeU32(self + 0x10cu, handle);
    }
    if (mode == 1) {
        callVoid(readGuestU32(readU32(self + 0x0cu) + 0x9cu), self);
    }
}

u32 copyFloatPairOut_03184434(u8* self, u8* outPair) {
    if (readGuestU32(0x1048cd84u) == 0u) {
        writeGuestU32(0x1048cd84u, 1u);
        writeGuestU32(0x10492804u, 0x1028b880u);
    }
    if (outPair == nullptr || callS32(readGuestU32(readU32(outPair) + 0x0cu), outPair) == 0 ||
        outPair == nullptr) {
        return 0u;
    }
    const f32 x = readF32(self + 0x3cu);
    const f32 y = readF32(self + 0x40u);
    writeF32(outPair + 0x04u, x);
    writeF32(outPair + 0x08u, y);
    return 1u;
}

u8* resolveCoreActorSlot_031f63a0(u8* linkArray) {
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    if (slotIdx < 3u) {
        linkArray += slotIdx * 0x18u;
    }
    u8* actor = callPtr(0x0378de50u, linkArray, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x10295764u);
    }
    if (actor == nullptr || callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor) == 0) {
        actor = nullptr;
    }
    return actor;
}

void updateModelHeightOffset_0331d7cc(u8* self) {
    u8* model = readPtr(readPtr(self + 0x0cu) + 0x330u);
    if (model != nullptr && (readU32(self + 0x08u) & 0x80u) != 0u) {
        const s32 packed = callS32(0x03985f28u, model, guestPtr(0x1054debcu));
        const u32 unitIdx = static_cast<u32>(packed >> 16);
        u8* listPtr = nullptr;
        if (unitIdx < readU32(model + 0x1cu)) {
            listPtr = readPtr(readPtr(model + 0x24u) + unitIdx * 4u);
        }
        u8* unit = readPtr(listPtr);
        botw::GuestLocal<std::array<u8, 48>> mtxBuf{};
        const s32 boneIdx = static_cast<s32>(static_cast<s16>(packed));
        callVoid(readGuestU32(readU32(unit + 0x74u) + 0x74u), unit, mtxBuf.ptr()->data(), boneIdx);
        const f32 mtxY = readF32(mtxBuf.ptr()->data() + 0x1cu);
        writeF32(self + 0x20u, mtxY - readF32(readPtr(self + 0x0cu) + 0x214u));
    }
}

void notifySubTarget_03517110(u8* self, u8* targetArg) {
    botw::GuestLocal<botw::be<u32>> keyBuf{};
    *keyBuf.ptr() = 5u;
    u8* obj = callPtr(0x035123f0u, self + 0x04u, keyBuf.ptr());
    if (readGuestU32(0x10494148u) == 0u) {
        writeGuestU32(0x10494148u, 1u);
        writeGuestU32(0x1049420cu, 0x102d50ecu);
    }
    if (obj != nullptr && callS32(readGuestU32(readU32(obj) + 0x14u), obj) != 0 && obj != nullptr) {
        callVoid(0x035559fcu, obj, targetArg, static_cast<u32>(readU8(self + 0xa0u) & 1u));
    }
}

void resetActiveChannel_03614bb0(u8* self, u8* slotInfo) {
    if (readS32(self + 0x1e8u) == 3) {
        const u32 idx = readU32(slotInfo + 0x28u);
        u8* bytePtr = readPtr(self + 0x1c0u) + 0x44u;
        if (idx < 4u) {
            bytePtr += idx;
        }
        const u8 flagByte = readU8(bytePtr);
        writeU32(self + 0x43cu, static_cast<u32>(flagByte));
        if (readS32(self + 0x4e8u) >= 0) {
            if (flagByte != 0u) {
                writeS32(self + 0x4ecu, -1);
            }
            writeS32(self + 0x4e8u, -1);
            u8* globalState = readGuestPtr(0x1047b054u);
            writeS32(globalState + 0x74u, -1);
            writeU8(globalState + 0x15u, 0u);
        }
        callVoid(0x0361205cu, self, 0u);
        u8* sub = readPtr(self + 0x1fcu);
        callVoid(readGuestU32(readU32(sub + 0x14u) + 0xbcu), sub, readGuestF32(0x102fb294u));
        callVoid(0x03612618u, self);
    }
}

u32 dispatchDeviceOpen_03626870(u8* self, u32 openFlag, u32 divSize, u32 subArg, u8* outBuf) {
    return dispatchIndexedMgrCall(self, openFlag, divSize, subArg, outBuf, 0x34u);
}

u32 dispatchDeviceLoad_0362692c(u8* self, u32 openFlag, u32 divSize, u32 subArg, u8* outBuf) {
    return dispatchIndexedMgrCall(self, openFlag, divSize, subArg, outBuf, 0x3cu);
}

void updateMappedBoneInfo_03983ee8(u8* self, u8* model, const u8* boneKey) {
    botw::GuestLocal<GuestSafeString> keyStr{};
    keyStr.ptr()->cstr = 0x10349f74u;
    keyStr.ptr()->vtbl = kSafeStringVtblAddr;
    const u64 packed = callU64(0x039861f0u, model, boneKey, keyStr.ptr());
    const s32 unitIdx = static_cast<s32>(static_cast<s16>(packed >> 48));
    const s32 boneIdx = static_cast<s32>(static_cast<s16>((packed >> 32) & 0xffffu));
    const s32 subIdx = static_cast<s32>(static_cast<s16>((packed >> 16) & 0xffffu));
    if (unitIdx != -1 && boneIdx != -1 && subIdx != -1) {
        u8* listPtr = nullptr;
        if (static_cast<u32>(unitIdx) < readU32(model + 0x1cu)) {
            listPtr = readPtr(readPtr(model + 0x24u) + static_cast<u32>(unitIdx) * 4u);
        }
        u8* unit = readPtr(listPtr);
        const u32 result =
            callU32(readGuestU32(readU32(unit + 0x74u) + 0x134u), unit, boneIdx, subIdx);
        writeU32(self + 0x2f0u, result);
    }
}

u32 registerStreamDevice_0324f17c(u8* self) {
    u8* mgr = readGuestPtr(0x1046c86cu);
    if (readS32(self + 0x20u) == 2 || mgr == nullptr) {
        return 0u;
    }
    callVoid(readGuestU32(readU32(self + 0x58u) + 0x1cu), self + 0x54u);
    botw::GuestLocal<GuestSafeString> devStr{};
    devStr.ptr()->cstr = readU32(self + 0x54u);
    devStr.ptr()->vtbl = kSafeStringVtblAddr;
    u8* device = callPtr(0x03098b7cu, mgr, devStr.ptr());
    const u32 res = callU32(0x03095160u, device);
    if (res == 0u) {
        writeU32(self + 0x20u, 2u);
    }
    writeU8(self + 0xa78u, 1u);
    return res;
}

u32 tryTriggerTimedReaction_0330b6fc(u8* self, u8* eventArg) {
    if (self != nullptr &&
        !(readF32(self + 0x7c4u) + readGuestF32(0x102abd58u) > readGuestF32(0x102adec0u))) {
        u8* mgr = readPtr(readPtr(self + 0x39cu) + 0x78u);
        u8* arr = readPtr(mgr + 0x244u);
        if (readU32(mgr + 0x240u) > 0x33u) {
            arr += 0x33u * 4u;
        }
        u8* target = readPtr(arr);
        if (target != nullptr) {
            u8* handler = callPtr(readGuestU32(readU32(self + 0xe8u) + 0x16cu), self);
            return callU32(0x0330b474u, handler, target + 0xd0u, eventArg);
        }
    }
    return 0u;
}

void destroySingletonBuffer_03619dcc(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self, 0x102fc018u);
    writeGuestU32(0x1047b3fcu, 0u);
    if (toGuestAddr(self) + 0xe0u != 0u) {
        u8* buf = readPtr(self + 0xe4u);
        writeU32(self + 0xe0u, 0x102fc000u);
        if (buf != nullptr) {
            u8* heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), buf);
            callVoid(readGuestU32(readU32(heap + 0x0cu) + 0x3cu), heap, readPtr(self + 0xe4u));
            writeU32(self + 0xe4u, 0u);
        }
    }
    callVoid(0x03091c34u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void syncLockedActorFlags_037a7c00(u8* self) {
    callVoid(0x03793000u, readGuestPtr(0x1047c258u));
    callVoid(0x037a7af8u, self);
    u8* sub = readPtr(self + 0x3b0u);
    if (sub == nullptr || (readU32(sub + 0x0cu) & 0x1000u) == 0u ||
        callS32(0x0382c664u, readPtr(self + 0x398u)) != 0 ||
        callS32(0x0382c5a0u, readPtr(self + 0x398u)) == 0) {
        callVoid(readGuestU32(readU32(self + 0xe8u) + 0x25cu), self);
        const u8 bit =
            static_cast<u8>(static_cast<u32>(1ULL << (readGuestU32(0x1047c2acu) & 0x3fu)));
        writeU8(self + 0x42du, readU8(self + 0x42du) | bit);
    }
    callVoid(0x03793128u, readGuestPtr(0x1047c258u));
}

u32 queryModelBoneState_03839694(u8* self, const u8* boneName) {
    u8* model = callPtr(0x03839680u, self);
    if (model != nullptr) {
        botw::GuestLocal<GuestSafeString> nameStr{};
        nameStr.ptr()->cstr = toGuestAddr(boneName);
        nameStr.ptr()->vtbl = kSafeStringVtblAddr;
        const s32 packed = callS32(0x03985f28u, model, nameStr.ptr());
        const s32 unitIdx = packed >> 16;
        const s32 boneIdx = static_cast<s32>(static_cast<s16>(packed));
        if (unitIdx != -1 && boneIdx != -1) {
            u8* listPtr = nullptr;
            if (static_cast<u32>(unitIdx) < readU32(model + 0x1cu)) {
                listPtr = readPtr(readPtr(model + 0x24u) + static_cast<u32>(unitIdx) * 4u);
            }
            u8* unit = readPtr(listPtr);
            return callU32(readGuestU32(readU32(unit + 0x74u) + 0x7cu), unit, boneIdx);
        }
    }
    return 0u;
}

void initWorkBufferA_038b6250(u8* self, u8* heap) { setupAlignedWorkBuffer(self, heap); }

void initWorkBufferB_038bb0dc(u8* self, u8* heap) { setupAlignedWorkBuffer(self, heap); }

u32 dispatchSubResourceQuery_039325b8(u8* self, u8* queryArg) {
    u8* sub = callPtr(0x037e61a8u, self + 0x14u);
    if (readGuestU32(0x10489e70u) == 0u) {
        writeGuestU32(0x10489e70u, 1u);
        writeGuestU32(0x10496c24u, 0x1033b0f4u);
    }
    if (sub != nullptr && callS32(readGuestU32(readU32(sub) + 0x0cu), sub) != 0 &&
        toGuestAddr(sub) - 0x18cu != 0u) {
        return callU32(0x039324bcu, sub - 0x18cu, queryArg);
    }
    return 0u;
}

u32 copyActorLinkToOut_03177374(u8* self, u8* outLink) {
    if (readGuestU32(0x104865b4u) == 0u) {
        writeGuestU32(0x104865b4u, 1u);
        writeGuestU32(0x10486c48u, 0x1028aebcu);
    }
    if (outLink == nullptr || callS32(readGuestU32(readU32(outLink) + 0x0cu), outLink) == 0 ||
        outLink == nullptr) {
        return 0u;
    }
    return callU32(0x0378daccu, self + 0x04u, outLink + 0x04u);
}

u32 assignActorLinkFromSelf_0317e1d0(u8* self, u8* outLink) {
    if (readGuestU32(0x104865b4u) == 0u) {
        writeGuestU32(0x104865b4u, 1u);
        writeGuestU32(0x10486c48u, 0x1028b430u);
    }
    if (outLink == nullptr || callS32(readGuestU32(readU32(outLink) + 0x0cu), outLink) == 0 ||
        outLink == nullptr) {
        return 0u;
    }
    return callU32(0x0378da58u, outLink + 0x04u, readPtr(self + 0x220u));
}

u32 copyFloatFieldOut_03184c10(u8* self, u8* outObj) {
    if (readGuestU32(0x1048ba48u) == 0u) {
        writeGuestU32(0x1048ba48u, 1u);
        writeGuestU32(0x1048ba4cu, 0x1028b95cu);
    }
    if (outObj == nullptr || callS32(readGuestU32(readU32(outObj) + 0x0cu), outObj) == 0 ||
        outObj == nullptr) {
        return 0u;
    }
    writeF32(outObj + 0x04u, readF32(self + 0x3cu));
    return 1u;
}

u32 storeFloatFieldFromIn_03184cc4(u8* self, u8* inObj) {
    if (readGuestU32(0x1048ba48u) == 0u) {
        writeGuestU32(0x1048ba48u, 1u);
        writeGuestU32(0x1048ba4cu, 0x1028b95cu);
    }
    if (inObj == nullptr || callS32(readGuestU32(readU32(inObj) + 0x0cu), inObj) == 0 ||
        inObj == nullptr) {
        return 0u;
    }
    writeF32(self + 0x3cu, readF32(inObj + 0x04u));
    return 1u;
}

} // namespace ksys

BOTW_EXPORT(0x0337a21c, &ksys::lookupActorSubResourceA_0337a21c);
BOTW_EXPORT(0x0337a2ec, &ksys::lookupActorSubResourceB_0337a2ec);
BOTW_EXPORT(0x0359a950, &ksys::findMapEntry_0359a950);
BOTW_EXPORT(0x03865678, &ksys::accumulateScaledValue_03865678);
BOTW_EXPORT(0x03127ad4, &ksys::applyActorParamFloat_03127ad4);
BOTW_EXPORT(0x031287bc, &ksys::dispatchActorAction_031287bc);
BOTW_EXPORT(0x03476670, &ksys::destroyBufferedTable_03476670);
BOTW_EXPORT(0x037fc45c, &ksys::destroyResourceHandleBase_037fc45c);
BOTW_EXPORT(0x0318436c, &ksys::evaluateScaledPair_0318436c);
BOTW_EXPORT(0x03804340, &ksys::createInitializedNode_03804340);
BOTW_EXPORT(0x03859ca4, &ksys::updateLinkedActorState_03859ca4);
BOTW_EXPORT(0x031d1698, &ksys::dispatchResolvedActor_031d1698);
BOTW_EXPORT(0x03184b50, &ksys::evaluateScaledScalar_03184b50);
BOTW_EXPORT(0x031bc2d8, &ksys::bindChildActorTransform_031bc2d8);
BOTW_EXPORT(0x034b8db8, &ksys::destroyDerivedResourceA_034b8db8);
BOTW_EXPORT(0x034ba630, &ksys::checkMaskPairOverlap_034ba630);
BOTW_EXPORT(0x034cf3cc, &ksys::destroyDerivedResourceB_034cf3cc);
BOTW_EXPORT(0x035328a4, &ksys::destroyHeapHolderA_035328a4);
BOTW_EXPORT(0x03535ef8, &ksys::destroyHeapHolderB_03535ef8);
BOTW_EXPORT(0x0362522c, &ksys::writeLockedStream_0362522c);
BOTW_EXPORT(0x037a4340, &ksys::updateActorRegistryState_037a4340);
BOTW_EXPORT(0x037a86a8, &ksys::ensureActorComponent_037a86a8);
BOTW_EXPORT(0x037da53c, &ksys::setWorldChannelState_037da53c);
BOTW_EXPORT(0x03184434, &ksys::copyFloatPairOut_03184434);
BOTW_EXPORT(0x031f63a0, &ksys::resolveCoreActorSlot_031f63a0);
BOTW_EXPORT(0x0331d7cc, &ksys::updateModelHeightOffset_0331d7cc);
BOTW_EXPORT(0x03517110, &ksys::notifySubTarget_03517110);
BOTW_EXPORT(0x03614bb0, &ksys::resetActiveChannel_03614bb0);
BOTW_EXPORT(0x03626870, &ksys::dispatchDeviceOpen_03626870);
BOTW_EXPORT(0x0362692c, &ksys::dispatchDeviceLoad_0362692c);
BOTW_EXPORT(0x03983ee8, &ksys::updateMappedBoneInfo_03983ee8);
BOTW_EXPORT(0x0324f17c, &ksys::registerStreamDevice_0324f17c);
BOTW_EXPORT(0x0330b6fc, &ksys::tryTriggerTimedReaction_0330b6fc);
BOTW_EXPORT(0x03619dcc, &ksys::destroySingletonBuffer_03619dcc);
BOTW_EXPORT(0x037a7c00, &ksys::syncLockedActorFlags_037a7c00);
BOTW_EXPORT(0x03839694, &ksys::queryModelBoneState_03839694);
BOTW_EXPORT(0x038b6250, &ksys::initWorkBufferA_038b6250);
BOTW_EXPORT(0x038bb0dc, &ksys::initWorkBufferB_038bb0dc);
BOTW_EXPORT(0x039325b8, &ksys::dispatchSubResourceQuery_039325b8);
BOTW_EXPORT(0x03177374, &ksys::copyActorLinkToOut_03177374);
BOTW_EXPORT(0x0317e1d0, &ksys::assignActorLinkFromSelf_0317e1d0);
BOTW_EXPORT(0x03184c10, &ksys::copyFloatFieldOut_03184c10);
BOTW_EXPORT(0x03184cc4, &ksys::storeFloatFieldFromIn_03184cc4);
