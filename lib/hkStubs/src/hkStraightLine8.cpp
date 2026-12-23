#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsAxSetVoiceDeviceMixAddr = 0x04004ac8u;
[[maybe_unused]] constexpr u32 kCafeOsBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexInitAddr = 0x04005040u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexLockAddr = 0x04005048u;
[[maybe_unused]] constexpr u32 kCafeOsFastMutexUnlockAddr = 0x04005058u;
[[maybe_unused]] constexpr u32 kCafeOsTlsGetAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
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

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
    return std::bit_cast<f32>(readGuestU32(addr));
}

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
    return std::bit_cast<f64>(readGuestU64(addr));
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestPtr(u32 addr, const u8* val) {
    writeGuestU32(addr, toGuestAddr(val));
}

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) { return static_cast<s16>(readU16(ptr)); }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    const be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline void writeS16(u8* ptr, s16 val) { writeU16(ptr, static_cast<u16>(val)); }

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

[[maybe_unused]] inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { writeU32(ptr, std::bit_cast<u32>(val)); }

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, toGuestAddr(val)); }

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

[[maybe_unused]] inline u8* allocFromHkTlsHeap(u32 size) {
    const u32 tls = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
    u8* router = readPtr(guestPtr(tls));
    u8* heap = readPtr(router + 0x2cu);
    return callPtr(readU32(readPtr(heap) + 0x14u), heap, size);
}

[[maybe_unused]] inline void initHkObjectHeader(u8* obj) {
    writeU32(obj + 0x00u, 0x103fe8a4u);
    writeU32(obj + 0x04u, 0xffff0001u);
}

[[maybe_unused]] inline void triggerGuestTrap() {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<volatile u8>(0u) = 0u;
#endif
}

[[maybe_unused]] inline u8* initWrappedHandleObject(u8* self, const u8* valPtr, u32 vtblAddr) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x10u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    writeU32(self + 0x00u, vtblAddr);
    const u32 val = readU32(valPtr);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x08u, val);
    return self;
}

[[maybe_unused]] inline u32 reportHkAssertMessage(u32 msgId, u32 textAddr, u32 fileAddr,
                                                  u32 lineNum) {
    botw::GuestLocal<std::array<u8, 24>> streamHdr{};
    botw::GuestLocal<std::array<u8, 512>> streamBuf{};
    u8* hdr = streamHdr.ptr()->data();
    u8* textBuf = streamBuf.ptr()->data();
    callVoid(0x03f7bae0u, hdr, textBuf, 0x200u);
    callVoid(0x03f94c18u, hdr, guestPtr(textAddr));
    const s32 reportRes =
        static_cast<s32>(callU32(0x03f7bebcu, msgId, textBuf, guestPtr(fileAddr), lineNum));
    if (reportRes != 0) {
        triggerGuestTrap();
    }
    callVoid(0x03f7bc1cu, hdr, 2u);
    return 0u;
}

[[maybe_unused]] inline void registerNodeInLockedList(u8* mgr, u8* node, bool clearFlags) {
    if (clearFlags) {
        writeU32(node + 0x24u, readU32(node + 0x24u) & 0xffffcfffu);
    }
    callVoid(kCafeOsFastMutexLockAddr, readPtr(mgr + 0xbcu));
    if (readS16(node + 0x22u) == -1) {
        writeS16(node + 0x22u, static_cast<s16>(readU32(mgr + 0x44u)));
        u32 count = readU32(mgr + 0x44u);
        if (count == (readU32(mgr + 0x48u) & 0x3fffffffu)) {
            callVoid(0x03f76650u, guestPtr(0x105baf54u), mgr + 0x40u, 4u);
            count = readU32(mgr + 0x44u);
        }
        writePtr(readPtr(mgr + 0x40u) + count * 4u, node);
        writeU32(mgr + 0x44u, readU32(mgr + 0x44u) + 1u);
    }
    callVoid(kCafeOsFastMutexUnlockAddr, readPtr(mgr + 0xbcu));
}

[[maybe_unused]] inline u32 encodeSignedAabbCoord(u32 rawBits) {
    const u32 signMask = static_cast<u32>(static_cast<s32>(rawBits) >> 31) | 0x80000000u;
    return (rawBits ^ signMask) >> 1u;
}

[[maybe_unused]] inline void releaseStreamPoolNode(u8* self, u32 nodePtrOff, u32 poolPtrOff,
                                                   u32 itemPayloadOff, u32 checkActiveAddr,
                                                   u32 deactivateAddr) {
    u8* node = readPtr(self + nodePtrOff);
    if (node != nullptr) {
        u8* pool = readPtr(self + poolPtrOff);
        if (callU32(checkActiveAddr, node) == 0u) {
            callVoid(deactivateAddr, node);
            botw::GuestLocal<std::array<u8, 4>> listArg{};
            writePtr(listArg.ptr()->data(), pool + 0x18u);
            callVoid(0x03c0e660u, pool + 0x14u, listArg.ptr()->data(), node + itemPayloadOff);
            writeU32(self + nodePtrOff, 0u);
        } else {
            botw::GuestLocal<std::array<u8, 4>> listArg{};
            writePtr(listArg.ptr()->data(), pool + 0x24u);
            callVoid(0x03c0e660u, pool + 0x20u, listArg.ptr()->data(), node + itemPayloadOff);
            writeU32(self + nodePtrOff, 0u);
        }
    }
}

[[maybe_unused]] inline void initSingletonSlot(u32 globalAddr, u32 dupWarnStrAddr,
                                               u32 oomWarnStrAddr, u32 ctorAddr, u8* allocator,
                                               u32 val_1, u32 val_2, u32 val_3) {
    if (readGuestU32(globalAddr) != 0u) {
        callVoid(0x03b5b4e0u, guestPtr(dupWarnStrAddr));
    }
    u8* mem = callPtr(readU32(readPtr(allocator) + 0x14u), allocator, 0x24u, 0x80u);
    if (mem == nullptr) {
        callVoid(0x03b5b5acu, guestPtr(oomWarnStrAddr), 0x24u);
        return;
    }
    u8* inst = callPtr(ctorAddr, mem, allocator, val_1, val_2, val_3);
    writeGuestPtr(globalAddr, inst);
}

[[maybe_unused]] inline u8* initEmitterBehavior(u8* self, u32 arg, u32 vtblMain, u32 vtblSubA,
                                                u32 vtblSubB, u32 extraFloatAddr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc8u);
    }
    if (self != nullptr) {
        callVoid(0x03be19c4u, self, arg);
        writeU32(self + 0x08u, vtblMain);
        writeU32(self + 0x20u, vtblSubB);
        writeU32(self + 0x1cu, vtblSubA);
        const u32 extraFloat = readGuestU32(extraFloatAddr);
        writeU32(self + 0xb8u, readGuestU32(0x10549de8u));
        writeU32(self + 0xbcu, readGuestU32(0x10549decu));
        const u32 vecZ = readGuestU32(0x10549df0u);
        writeU32(self + 0xc4u, extraFloat);
        writeU32(self + 0xc0u, vecZ);
    }
    return self;
}

} // namespace

namespace hk {

u8* allocTlsAlignedBlock_04073540(u8* out, u32 count) {
    const u32 tlsAddr = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
    u8* tlsPtr = guestPtr(tlsAddr);
    if (out == nullptr) {
        u8* heap = readPtr(readPtr(tlsPtr) + 0x2cu);
        out = callPtr(readU32(readPtr(heap) + 0x14u), heap, 8u);
        if (out == nullptr) {
            return nullptr;
        }
    }
    u8* arena = readPtr(tlsPtr);
    const u32 alignedSize = (count * 8u + 0x7fu) & 0xffffff80u;
    const u32 curPtr = readU32(arena + 0x0cu);
    const u32 nextPtr = curPtr + alignedSize;
    if (readS32(arena + 0x08u) < static_cast<s32>(alignedSize) ||
        readU32(arena + 0x10u) < nextPtr) {
        const u32 fallbackPtr = callU32(0x03f8aca4u, arena, alignedSize);
        writeU32(out + 0x04u, count);
        writeU32(out + 0x00u, fallbackPtr);
    } else {
        writeU32(arena + 0x0cu, nextPtr);
        writeU32(out + 0x04u, count);
        writeU32(out + 0x00u, curPtr);
    }
    return out;
}

u8* initConstraintSetup_0415b918(u8* self) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x00u, 0x1040e120u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x1cu, 0u);
    return self;
}

u8* initDefaultVec3Holder_0415b620(u8* self) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x14u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    const u32 yVal = readGuestU32(0x1040e094u);
    const u32 xVal = readGuestU32(0x1040e090u);
    writeU32(self + 0x10u, readGuestU32(0x1040e098u));
    writeU32(self + 0x0cu, yVal);
    writeU32(self + 0x08u, xVal);
    writeU32(self + 0x00u, 0x1040e0a0u);
    return self;
}

u8* allocDefaultCounter_03f7ef68() {
    u8* obj = allocFromHkTlsHeap(0x10u);
    if (obj != nullptr) {
        initHkObjectHeader(obj);
        writeU32(obj + 0x0cu, 0x800000u);
        writeU32(obj + 0x08u, 3u);
        writeU32(obj + 0x00u, 0x103fdc0cu);
    }
    return obj;
}

u8* initCollisionAgentExt_040424ec(u8* self, const u8* argPtr) {
    const u32 argVal = readU32(argPtr);
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x18u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    botw::GuestLocal<std::array<u8, 8>> argBuf{};
    writeU32(argBuf.ptr()->data(), argVal);
    callVoid(0x040420dcu, self, argBuf.ptr()->data());
    writeU32(self + 0x00u, 0x10405030u);
    writeU32(self + 0x10u, 0x10404fbcu);
    if (argVal != 0u) {
        self[0x08] = 0x12u;
        self[0x15] = 3u;
    }
    return self;
}

u8* initStringPtrCopy_03f9c10c(u8* out, const u8* srcStr) {
    const u32 tlsAddr = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
    u8* tlsPtr = guestPtr(tlsAddr);
    if (out == nullptr) {
        u8* heap = readPtr(readPtr(tlsPtr) + 0x2cu);
        out = callPtr(readU32(readPtr(heap) + 0x14u), heap, 4u);
        if (out == nullptr) {
            return nullptr;
        }
    }
    writeU32(out, 0u);
    if (srcStr != nullptr) {
        const u32 len = callU32(0x03f9a194u, srcStr);
        u8* buf = callPtr(0x03f92268u, readPtr(readPtr(tlsPtr) + 0x2cu), len + 1u);
        callVoid(0x03f9a018u, buf, srcStr);
        writePtr(out, buf + 1u);
    }
    return out;
}

u8* initIndexedWrapper_040a4efc(u8* self, u32 val) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x14u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    writeU32(self + 0x0cu, val);
    writeU32(self + 0x00u, 0x1040b040u);
    writeU16(self + 0x10u, 0u);
    writeU32(self + 0x08u, 0u);
    return self;
}

u8* initTaggedCallback_040c11dc(u8* self, u32 val) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x10u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    writeU32(self + 0x0cu, val);
    writeU32(self + 0x08u, 0x1040bad8u);
    writeU32(self + 0x00u, 0x1040baa0u);
    return self;
}

u8* initWrappedHandleA_04164910(u8* self, const u8* valPtr) {
    return initWrappedHandleObject(self, valPtr, 0x1040ed7cu);
}

void initDualStringPair_041c6e88(u8* self, u32 strVal) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x10412464u);
    botw::GuestLocal<std::array<u8, 8>> argPair{};
    u8* pairBuf = argPair.ptr()->data();
    writeU32(pairBuf + 0x00u, strVal);
    callVoid(0x03f9c1c4u, self + 0x18u, pairBuf + 0x00u);
    writeU32(pairBuf + 0x04u, strVal);
    callVoid(0x03f9c1c4u, self + 0x1cu, pairBuf + 0x04u);
}

void destroyTrackedObject_04209848(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x10416c90u);
    writeU32(self + 0x1cu, 0x10416d90u);
    writeU32(self + 0x20u, 0x10416dd8u);
    callVoid(0x042079e8u, guestPtr(readGuestU32(0x104809a4u)), self + 0x20u);
    if ((flags & 1u) != 0u) {
        const u32 tlsAddr = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
        const u32 hdrWord = readU32(self + 0x04u);
        u8* heap = readPtr(readPtr(guestPtr(tlsAddr)) + 0x2cu);
        const u32 upperSize = hdrWord >> 16u;
        const u32 allocSize = (upperSize != 0xffffu) ? upperSize : 0x24u;
        callVoid(readU32(readPtr(heap) + 0x1cu), heap, self, allocSize);
    }
}

u8* initDefaultPairValues_040bf1d4(u8* self) {
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x10u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHkObjectHeader(self);
    const u32 valB = readGuestU32(0x1040b9a4u);
    writeU32(self + 0x08u, readGuestU32(0x1040b9a0u));
    writeU32(self + 0x0cu, valB);
    writeU32(self + 0x00u, 0x1040ba00u);
    return self;
}

u8* initMeshWrapper_04286bc4(u8* self, const u8* argPtr) {
    const u32 argVal = readU32(argPtr);
    if (self == nullptr) {
        self = allocFromHkTlsHeap(0x64u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    botw::GuestLocal<std::array<u8, 8>> argBuf{};
    writeU32(argBuf.ptr()->data(), argVal);
    callVoid(0x03ee0250u, self, argBuf.ptr()->data());
    writeU32(self + 0x00u, 0x10435324u);
    writeU32(self + 0x08u, 0x10435304u);
    return self;
}

u8* initMemorySystemState_03f7e0f4(u8* self, u32 val_1, u32 val_2, u32 val_3, u32 val_4) {
    writeU32(self + 0x04u, val_1);
    writeU32(self + 0x00u, 0x103fd96cu);
    callVoid(0x03f923b8u, self + 0x08u, 0u, 0x8000u);
    writeU32(self + 0x10u, val_2);
    writeU32(self + 0x14u, val_3);
    callVoid(0x03f97e08u, self + 0x18u, val_1);
    callVoid(0x03f92178u, self + 0x68u);
    callVoid(0x03f98e10u, self + 0xa8u);
    callVoid(0x0420cbd8u, self + 0x2f8u, 0x40u, 0x130u, 0x03f7e614u);
    callVoid(kCafeOsFastMutexInitAddr, self + 0x4ef8u, guestPtr(0x103fd8f0u));
    writeU32(self + 0x4f24u, val_4);
    return self;
}

void dispatchBodyShapeQuery_040325d8(u8* self, u8* bodyA, u8* bodyB, u32 val_3, u32 val_4,
                                     u32 val_5) {
    botw::GuestLocal<std::array<u8, 4>> outBufA{};
    botw::GuestLocal<std::array<u8, 20>> outBufB{};
    botw::GuestLocal<std::array<u8, 20>> queryCtx{};
    botw::GuestLocal<std::array<u8, 96>> shapePairBuf{};

    u8* ctx = queryCtx.ptr()->data();
    writePtr(ctx + 0x00u, bodyA);
    writePtr(ctx + 0x04u, bodyB);
    writeU32(ctx + 0x08u, 0u);
    writeU32(ctx + 0x0cu, val_3);
    writeU32(ctx + 0x10u, readU32(self + 0x08u));

    callVoid(0x03f9fb38u, shapePairBuf.ptr()->data(), readPtr(bodyA + 0x08u),
             readPtr(bodyB + 0x08u));
    callVoid(0x0411606cu, ctx, outBufA.ptr()->data(), outBufB.ptr()->data(), self + 0x0cu,
             self + 0x30u, self + 0x20u, val_4, val_5);
}

u8* createNamedThreadGroup_04216ecc(u32 tagVal) {
    u8* obj = callPtr(0x042175fcu, 0x24u);
    writeU32(obj + 0x00u, tagVal);
    callVoid(0x042174ecu, obj, guestPtr(0x1041882cu), 3u);
    writeU32(obj + 0x10u, callU32(0x04217520u, obj, guestPtr(0x10418804u)));
    writeU32(obj + 0x14u, callU32(0x04217520u, obj, guestPtr(0x1041880cu)));
    writeU32(obj + 0x18u, callU32(0x04217520u, obj, guestPtr(0x10418814u)));
    writeU32(obj + 0x1cu, callU32(0x04217520u, obj, guestPtr(0x1041881cu)));
    writeU32(obj + 0x20u, callU32(0x04217520u, obj, guestPtr(0x10418824u)));
    return obj;
}

bool compareBodyPairSortKeys_040c26b8(const u8* lhs, const u8* rhs) {
    const u8* lhsBase0 = readPtr(lhs + 0x00u);
    const u8* lhsMid0 = lhsBase0 + readS8(lhsBase0 + 0x05u);
    const u8* rhsBase0 = readPtr(rhs + 0x00u);
    const u8* rhsMid0 = rhsBase0 + readS8(rhsBase0 + 0x05u);
    const s32 lhsKey0 = readS32(lhsMid0 + readS8(lhsMid0 + 0x10u) + 0xd0);
    const s32 rhsKey0 = readS32(rhsMid0 + readS8(rhsMid0 + 0x10u) + 0xd0);
    if (rhsKey0 < lhsKey0) {
        return false;
    }
    if (lhsKey0 < rhsKey0) {
        return true;
    }
    const u8* lhsBase1 = readPtr(lhs + 0x04u);
    const u8* lhsMid1 = lhsBase1 + readS8(lhsBase1 + 0x05u);
    const u8* rhsBase1 = readPtr(rhs + 0x04u);
    const u8* rhsMid1 = rhsBase1 + readS8(rhsBase1 + 0x05u);
    const s32 lhsKey1 = readS32(lhsMid1 + readS8(lhsMid1 + 0x10u) + 0xd0);
    const s32 rhsKey1 = readS32(rhsMid1 + readS8(rhsMid1 + 0x10u) + 0xd0);
    return lhsKey1 < rhsKey1;
}

u32 reportUnimplementedErrorA_04021f38() {
    return reportHkAssertMessage(0x97ef335cu, 0x104028a8u, 0x104028d8u, 0x53u);
}

u32 reportUnimplementedErrorB_040225d0() {
    return reportHkAssertMessage(0x97ef335cu, 0x10402b3cu, 0x10402b88u, 0x53u);
}

u32 reportUnimplementedErrorC_04024504() {
    return reportHkAssertMessage(0x97ef335cu, 0x10402e00u, 0x10402e2cu, 0x53u);
}

u32 reportUnimplementedErrorD_04025064() {
    return reportHkAssertMessage(0x97ef335cu, 0x10402ff0u, 0x1040301cu, 0x53u);
}

u32 reportUnimplementedErrorE_0427aa60() {
    return reportHkAssertMessage(0x478e0ff8u, 0x10434e10u, 0x10434e40u, 0x3a9u);
}

u32 reportUnimplementedErrorF_0427d154() {
    return reportHkAssertMessage(0x478e0ff7u, 0x10434fc8u, 0x10434ff4u, 0x8eu);
}

u32 reportUnimplementedErrorG_042f6b28() {
    return reportHkAssertMessage(0x97ef335cu, 0x10443244u, 0x10443274u, 0x53u);
}

void encodeAabbBoundsU32_03f75470(u8* dst, const u8* src, u32 tag) {
    writeU32(dst + 0x00u, encodeSignedAabbCoord(readU32(src + 0x00u)));
    writeU32(dst + 0x04u, encodeSignedAabbCoord(readU32(src + 0x04u)));
    const u32 zMin = readU32(src + 0x08u);
    writeU32(dst + 0x0cu, tag);
    writeU32(dst + 0x08u, encodeSignedAabbCoord(zMin));
    writeU32(dst + 0x10u, encodeSignedAabbCoord(readU32(src + 0x10u)) + 1u);
    writeU32(dst + 0x14u, encodeSignedAabbCoord(readU32(src + 0x14u)) + 1u);
    writeU32(dst + 0x18u, encodeSignedAabbCoord(readU32(src + 0x18u)) + 1u);
}

void resetPoolSlotState_03f7e51c(u8* mgr, u8* entry, const u8* flagsPtr) {
    const u32 flags = readU32(flagsPtr);
    u8* slot = mgr + 0x2f8u + readS32(entry + 0x38u) * 0x130;
    if ((flags & 2u) != 0u) {
        callVoid(0x03f8ab40u, entry, 0u);
        callVoid(0x03f9f3ecu, slot);
        writeU32(entry + 0x34u, 0u);
        writeU32(entry + 0x28u, 0u);
    }
    if ((flags & 1u) != 0u) {
        callVoid(0x03f9f3ecu, slot);
        writeU32(slot + 0x128u, 0u);
        slot[0x12c] = 0u;
        callVoid(0x03f91d30u, entry, 0u, 0x40u);
    }
}

u32 appendTaggedShortPair_042664f8(u8* self, u16 valA, u16 valB, const u8* idxPtr) {
    const u32 idxVal = readU32(idxPtr);
    if (readU32(self + 0x94u) == (readU32(self + 0x98u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, guestPtr(0x105baf54u), self + 0x90u, 0x10u);
    }
    const u32 count = readU32(self + 0x94u);
    writeU32(self + 0x94u, count + 1u);
    u8* slot = readPtr(self + 0x90u) + count * 0x10u;
    writeU32(slot + 0x00u, (idxVal << 2u) | 1u);
    writeU16(slot + 0x04u, valA);
    writeU16(slot + 0x06u, valB);
    return 1u;
}

u8* initMutexTableState_03f97e08(u8* self, u32 ownerVal) {
    writeU32(self + 0x00u, 0x103fe710u);
    callVoid(kCafeOsFastMutexInitAddr, self + 0x04u, guestPtr(0x103fe6fcu));
    writeU32(self + 0x30u, ownerVal);
    u8* slots = self + 0x34u;
    writeU32(slots + 0x04u, 0xffffffffu);
    writeU32(slots + 0x14u, 0xffffffffu);
    writeU32(slots + 0x0cu, 0xffffffffu);
    writeU32(slots + 0x10u, 0xffffffffu);
    writeU32(slots + 0x00u, 0xffffffffu);
    writeU32(slots + 0x08u, 0xffffffffu);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x3cu, 0u);
    return self;
}

u64 calcModuloU64_04211af0(u64 lhs, u64 rhs) {
    const u32 lhsHi = static_cast<u32>(lhs >> 32u);
    const u32 lhsLo = static_cast<u32>(lhs);
    const u32 rhsHi = static_cast<u32>(rhs >> 32u);
    const u32 rhsLo = static_cast<u32>(rhs);
    if (lhsHi == 0u && rhsHi == 0u) {
        const u32 quot = lhsLo / rhsLo;
        return static_cast<u64>(lhsLo - quot * rhsLo);
    }
    const u64 quot = callU64(0x04211b90u, lhs, rhs);
    return lhs - quot * rhs;
}

void acquireTlsRouterLock_03f984f8() {
    u8* lockObj = guestPtr(readGuestU32(0x1047ffe0u));
    const u32 tlsAddr = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
    u8* tlsSlot = readPtr(guestPtr(tlsAddr));
    if (readU32(tlsSlot + 0x3cu) == 0x23df4554u) {
        writeU32(lockObj + 0x0cu, readU32(lockObj + 0x0cu) + 1u);
        return;
    }
    callVoid(kCafeOsFastMutexLockAddr, lockObj + 0x1cu);
    writeU32(lockObj + 0x0cu, 1u);
    writeU32(tlsSlot + 0x3cu, 0x23df4554u);
}

void getTriangleNeighborIndices_042803ec(const u8* face, u8* outEdgeA, u8* outEdgeB) {
    const u8 packed = face[0x18];
    const s32 base = static_cast<s32>(packed) >> 1;
    if ((packed & 1u) == 0u) {
        writeS32(outEdgeA, (base + 1) % 3);
        writeS32(outEdgeB, (base + 2) % 3);
        return;
    }
    writeS32(outEdgeA, (base + 2) % 3);
    writeS32(outEdgeB, (base + 1) % 3);
}

void swizzleQuadWords_042a19cc(u8* dst, const u8* src) {
    const u32 w0 = readU32(src + 0x00u);
    const u32 w1 = readU32(src + 0x04u);
    const u32 w2 = readU32(src + 0x08u);
    const u32 w3 = readU32(src + 0x0cu);
    const u32 w4 = readU32(src + 0x10u);
    const u32 w5 = readU32(src + 0x14u);
    const u32 w6 = readU32(src + 0x18u);
    const u32 w7 = readU32(src + 0x1cu);
    writeU32(dst + 0x08u, w0);
    writeU32(dst + 0x0cu, w1);
    writeU32(dst + 0x00u, w2);
    writeU32(dst + 0x04u, w3);
    writeU32(dst + 0x18u, w4);
    writeU32(dst + 0x1cu, w5);
    writeU32(dst + 0x10u, w6);
    writeU32(dst + 0x14u, w7);
}

u32 testIndexedAabbOverlap_042d46e4(const u8* self, const u8* idxPtrA, const u8* idxPtrB) {
    const u8* base = readPtr(self + 0xa0u);
    const u8* boxB = base + readS32(idxPtrB) * 0x10;
    const u8* boxA = base + readS32(idxPtrA) * 0x10;

    const u32 zMask = static_cast<u32>(readU16(boxA + 0x04u) - readU16(boxB + 0x00u)) |
                      static_cast<u32>(readU16(boxB + 0x04u) - readU16(boxA + 0x00u)) |
                      static_cast<u32>(readU16(boxB + 0x0au) - readU16(boxA + 0x08u)) |
                      static_cast<u32>(readU16(boxA + 0x0au) - readU16(boxB + 0x08u));
    if ((zMask & 0x8000u) == 0u) {
        const u32 xyMask = (readU32(boxA + 0x04u) - readU32(boxB + 0x00u)) |
                           (readU32(boxB + 0x04u) - readU32(boxA + 0x00u));
        if ((xyMask & 0x80008000u) == 0u) {
            return 1u;
        }
    }
    return 0u;
}

u32 configureStreamChannels_03c3ec34(u8* self, u8* outCfg, const u8* srcCfg, u32 val_3) {
    writeU32(outCfg + 0x04u, readU32(self + 0x1e4u));
    writeU32(outCfg + 0x80u, readU32(self + 0x1e8u));
    writeU32(outCfg + 0x7cu, readU32(srcCfg + 0x08u));
    writeU32(outCfg + 0x08u, readU32(srcCfg + 0x04u));
    writeS32(self + 0x498u, readS32(self + 0x1e4u) * (readS32(srcCfg + 0x08u) + 1));
    if (readU32(self + 0x1c8u) == 2u) {
        if (callU32(0x03c3eb44u, self, val_3, self + 0x1c8u, self + 0x28cu, outCfg + 0x12u) == 0u) {
            return 0u;
        }
        outCfg[0x10] = 1u;
    }
    return 1u;
}

void initWaveStreamInfo_03c0f90c(u32 unused0, u8* state) {
    (void)unused0;
    if (readU32(state + 0x00u) == 0u) {
        writeU32(state + 0x00u, 1u);
        const u32 modeIdx = state[0x0c];
        callVoid(0x03c0f894u, state + 0x10u, readU16(state + 0x0au), readU16(state + 0x08u),
                 state[0x0d], 1u, readGuestU32(0x103d49bcu + modeIdx * 4u), 5u,
                 readGuestU32(0x103d4a04u + modeIdx * 4u));
        const u32 baseOffset = readU32(state + 0x04u);
        writeU32(state + 0x34u, baseOffset);
        u32 secondChannelOff = 0u;
        if (readU32(state + 0x20u) > 1u) {
            secondChannelOff = baseOffset + readU32(state + 0x50u);
        }
        writeU32(state + 0x3cu, secondChannelOff);
    }
}

void setupTileDescriptor_03c0fe10(u8* self, u8* outInfo, u32 idx) {
    u8* desc = readPtr(readPtr(self + 0x0cu) + 0x0cu);
    const u32 tileArea =
        static_cast<u32>(readU16(desc + 0x0cu)) * static_cast<u32>(readU16(desc + 0x0eu));
    const u32 tileIdx = idx / tileArea;
    writeU32(outInfo + 0x00u, readU32(desc + 0x14u) + tileIdx * readU32(desc + 0x04u));
    const u8* tileBytes = callPtr(0x03c0fd0cu, self, idx);
    outInfo[0x04] = tileBytes[0];
    outInfo[0x05] = tileBytes[1];
    outInfo[0x06] = tileBytes[2];
    outInfo[0x13] = static_cast<u8>(tileIdx);
    writePtr(outInfo + 0x14u, self + 0x10u);
    callVoid(0x03c0fda4u, outInfo, idx, desc);
}

void releaseStreamPoolNodeA_03c315a8(u8* self) {
    releaseStreamPoolNode(self, 0x2bcu, 0x2b8u, 0x9cu, 0x03c31568u, 0x03c315a4u);
}

void releaseStreamPoolNodeB_03c33184(u8* self) {
    releaseStreamPoolNode(self, 0x1f4u, 0x1f0u, 0x60u, 0x03c33144u, 0x03c33180u);
}

u32 openMediaContainerHeader_03c3e600(u8* self, u8* src) {
    botw::GuestLocal<std::array<u8, 12>> hdrBuf{};
    botw::GuestLocal<std::array<u8, 76>> infoBuf{};
    u8* hdr = hdrBuf.ptr()->data();

    if (callU32(0x03c39764u, src, hdr, 0u) == 0u) {
        return 0u;
    }
    writeU32(self + 0x48cu, readU32(hdr + 0x00u));
    writeU32(self + 0x494u, readU32(hdr + 0x08u));
    writeU32(self + 0x490u, readU32(hdr + 0x04u));
    callVoid(0x03c39698u, src, infoBuf.ptr()->data());
    u8* trackTbl = callPtr(0x03c38ca0u, readU32(src + 0x04u));
    writeU32(self + 0x1f4u, readU32(trackTbl));
    callVoid(0x03c3944cu, self + 0x1c8u);
    u32 count = readU32(self + 0x1f4u);
    if (count > 0x10u) {
        count = 0x10u;
    }
    writeU32(self + 0x49cu, count);
    return 1u;
}

void enqueueTrackNoteSlot_03c6048c(u8* self, u32 val) {
    u8* trackBase = readPtr(self + 0x14u);
    const s32 trackOff = readS32(self + 0x48u) * 0x18;
    u8* noteDesc = readPtr(readPtr(trackBase + trackOff) + 0x40u) + readS32(self + 0x4cu) * 0x20;
    const s16 noteId = readS16(noteDesc + 0x1cu);
    if (noteId != -1) {
        writeU32(self + 0x38u, val);
        const s32 slotIdx = static_cast<s32>(callU32(0x03c5f198u, self));
        u8* slot = readPtr(self + 0x1cu) + slotIdx * 0x14;
        writeS16(slot + 0x10u, static_cast<s16>(slotIdx));
        writePtr(slot + 0x00u, trackBase + trackOff);
        writeS16(slot + 0x0cu, noteId);
        slot[0x12] = 2u;
        writeU16(slot + 0x0eu, 0xffffu);
        callVoid(0x03c5f490u, self, slot, noteDesc);
        callVoid(0x03c603a8u, self);
    }
}

u32 parseStreamChannelTracks_03c97348(u8* self, u32 val_1, u32 val_2, u32 val_3, u32 val_4) {
    botw::GuestLocal<std::array<u8, 4>> flagsBuf{};
    u8* flags = flagsBuf.ptr()->data();
    callVoid(0x03ca2468u, readU32(self + 0x18u), flags + 0x00u, flags + 0x01u, flags + 0x02u);
    callVoid(0x03c972a4u, self, val_1, 2u, static_cast<u32>(flags[1]), val_3, self + 0x38u);
    callVoid(0x03c972a4u, self, val_1, 1u, static_cast<u32>(flags[0]), val_2, self + 0x34u);
    callVoid(0x03c972a4u, self, val_1, 3u, static_cast<u32>(flags[2]), val_4, self + 0x3cu);
    return 0u;
}

bool compareSampleRangeEnd_03cac7e4(u8* self, u32 key, s32 idxA, s32 idxB) {
    const s32 tblIdxA = static_cast<s32>(callU32(0x03c936dcu, key));
    const u8* entryA = readPtr(readPtr(self + 0x04u + tblIdxA * 4) + idxA * 4);
    const u32 hiA = readU32(entryA + 0x00u);
    const u32 loA = readU32(entryA + 0x04u);
    const u32 lenHiA = readU32(entryA + 0x08u);
    const u32 lenLoA = readU32(entryA + 0x0cu);
    const u64 endA = ((static_cast<u64>(hiA) << 32u) | static_cast<u64>(loA)) +
                     ((static_cast<u64>(lenHiA) << 32u) | static_cast<u64>(lenLoA));

    const s32 tblIdxB = static_cast<s32>(callU32(0x03c936dcu, key));
    const u8* entryB = readPtr(readPtr(self + 0x04u + tblIdxB * 4) + idxB * 4);
    const u64 targetB = (static_cast<u64>(readU32(entryB + 0x00u)) << 32u) |
                        static_cast<u64>(readU32(entryB + 0x04u));
    return endA == targetB;
}

u32 allocVoiceBufferNode_03c28c80(u8* self) {
    u8* mem = callPtr(0x04217964u, readPtr(self + 0x00u), 0x18u, 4u);
    if (mem == nullptr) {
        return 0u;
    }
    callVoid(kCafeOsBlockSetAddr, mem, 0u, 0x18u);
    u8* node = callPtr(0x03c28bc4u, mem);
    botw::GuestLocal<std::array<u8, 4>> listArg{};
    writePtr(listArg.ptr()->data(), self + 0x08u);
    callVoid(0x03c0e660u, self + 0x04u, listArg.ptr()->data(), node);
    return 1u;
}

u32 seekDemuxerStream_03c93868(u8* self, u32 unused1, u32 unused2, const u8* pairPtr,
                               const u8* valPtr) {
    (void)unused1;
    (void)unused2;
    const u64 packed = callU64(0x03c9410cu, self + 0x08u);
    if (pairPtr == nullptr || valPtr == nullptr) {
        return 0xff676984u;
    }
    callVoid(0x03c93858u, self, static_cast<u32>(packed), readU32(pairPtr + 0x00u),
             readU32(pairPtr + 0x04u), readU32(valPtr + 0x00u));
    writeU32(self + 0x00u, 6u);
    return static_cast<u32>(packed >> 32u);
}

void initMediaDecoderState_03caf9b0(u8* self) {
    writeU32(self + 0x04u, 100u);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x08u, 100u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x00u, 100u);
    writeU32(self + 0x18u, 0u);
    callVoid(0x04211a94u, self + 0x54u, 2u);
    writeU32(self + 0x54u, 0xffffffffu);
    writeU32(self + 0x5cu, 0xffffffffu);
    writeU32(self + 0x64u, 0xffffffffu);
}

u32 finalizeRangeTransfer_03bfbc9c(u8* self, u32 startVal, u32 endVal) {
    if (startVal == endVal) {
        return callU32(0x03bfb610u);
    }
    writeU32(self + 0x50u, readU32(self + 0x50u) | 0x20u);
    callVoid(0x03bfb2ecu);
    const u32 result = callU32(0x03bfb6d4u, self, startVal, endVal);
    callVoid(0x03bfb470u, self, startVal);
    return result;
}

u32 unpackSevenChannels_03c13720(u8* self) {
    const u64 packed0 = callU64(0x03c136f8u, readPtr(self + 0x3cu));
    const u8* src = guestPtr(static_cast<u32>(packed0 >> 32u));
    u8* dst0 = guestPtr(static_cast<u32>(packed0));
    if (src == nullptr) {
        return 0u;
    }
    writeU32(dst0 + 0x00u, static_cast<u32>(readU16(src + 0x00u)));
    writeU32(dst0 + 0x04u, static_cast<u32>(readU16(src + 0x02u)));
    writeU32(dst0 + 0x08u, static_cast<u32>(readU16(src + 0x04u)));
    writeU32(dst0 + 0x0cu, static_cast<u32>(readU16(src + 0x06u)));
    writeU32(dst0 + 0x10u, static_cast<u32>(readU16(src + 0x08u)));
    writeU32(dst0 + 0x14u, static_cast<u32>(readU16(src + 0x0au)));
    writeU32(dst0 + 0x18u, static_cast<u32>(readU16(src + 0x0cu)));

    const u64 packed1 = callU64(0x03c13704u, self);
    u32 chCount = 1u;
    if (static_cast<u32>(packed1 >> 32u) != 0u) {
        chCount = static_cast<u32>(src[0x0e]);
    }
    u8* dst1 = guestPtr(static_cast<u32>(packed1));
    writeU32(dst1 + 0x1cu, chCount);
    return 1u;
}

void applyVoiceDeviceMix_03c22454(u8* self, const u8* cfg, s32 mode) {
    callVoid(0x03c221a4u, self, self + 0x78u, self + 0xb8u, cfg + 0x68u, mode == 2 ? 1u : 0u,
             static_cast<u32>(cfg[0x14f]));
    callVoid(kCafeOsAxSetVoiceDeviceMixAddr, readPtr(self + 0x08u), 1u, 0u, self + 0x78u);
    if (mode == 2 && cfg[0x14f] != 0u) {
        callVoid(kCafeOsAxSetVoiceDeviceMixAddr, readPtr(self + 0x08u), 1u, 1u, self + 0xb8u);
    }
}

void initSingletonManagerA_03b782a8(u8* allocator, u32 val_1, u32 val_2, u32 val_3) {
    initSingletonSlot(0x1047f004u, 0x103c512cu, 0x103c514cu, 0x03b7812cu, allocator, val_1, val_2,
                      val_3);
}

void initSingletonManagerB_03b7b714(u8* allocator, u32 val_1, u32 val_2, u32 val_3) {
    initSingletonSlot(0x1047f008u, 0x103c51c0u, 0x103c51e0u, 0x03b7b598u, allocator, val_1, val_2,
                      val_3);
}

void initSingletonManagerC_03b81a70(u8* allocator, u32 val_1, u32 val_2, u32 val_3) {
    initSingletonSlot(0x1047f00cu, 0x103c5280u, 0x103c52a4u, 0x03b818f4u, allocator, val_1, val_2,
                      val_3);
}

void scaleVec3ByAxisCurve_03bb5640(u8* dstVec, const u8* srcVec) {
    botw::GuestLocal<std::array<u8, 12>> localVec{};
    u8* vec = localVec.ptr()->data();
    callVoid(0x0420cbd8u, vec, 3u, 4u, 0x03bb56ecu);

    const f32 x = readF32(srcVec + 0x00u);
    const f32 y = readF32(srcVec + 0x04u);
    const f32 z = readF32(srcVec + 0x08u);
    writeF32(vec + 0x04u, y);
    writeF32(vec + 0x08u, z);
    writeF32(vec + 0x00u, x);

    const f32 sx = callF32(0x03bb55c4u, vec + 0x00u);
    const f32 scaledX = static_cast<f32>(static_cast<f64>(x) * static_cast<f64>(sx));
    const f32 sy = callF32(0x03bb55c4u, vec + 0x04u);
    const f32 scaledY = static_cast<f32>(static_cast<f64>(y) * static_cast<f64>(sy));
    const f32 sz = callF32(0x03bb55c4u, vec + 0x08u);
    const f32 scaledZ = static_cast<f32>(static_cast<f64>(z) * static_cast<f64>(sz));

    writeF32(dstVec + 0x00u, scaledX);
    writeF32(dstVec + 0x04u, scaledY);
    writeF32(dstVec + 0x08u, scaledZ);
}

void dispatchNamedResourceLookup_03bcc1b4(u32 unused0, u8* dst, const u8* srcStr, u32 valA,
                                          u32 valB) {
    (void)unused0;
    botw::GuestLocal<std::array<u8, 48>> strObjBuf{};
    u8* strObj = strObjBuf.ptr()->data();
    writeU32(strObj + 0x00u, 0x10263a00u);
    writeU32(strObj + 0x04u, 0x10263910u);
    writeU32(strObj + 0x08u, 0u);
    writeU32(strObj + 0x0cu, 0u);
    writeU32(strObj + 0x10u, 0u);
    writeU32(strObj + 0x14u, 0u);
    writeU32(strObj + 0x18u, 0u);
    writeU32(strObj + 0x1cu, 0u);
    strObj[0x20] = 1u;
    strObj[0x21] = 1u;
    writeU32(strObj + 0x24u, 0u);
    writeU32(strObj + 0x28u, 0u);
    strObj[0x2c] = 0u;
    callVoid(0x030b0cb8u, strObj, srcStr);
    writeU32(strObj + 0x10u, valA);
    writeU32(strObj + 0x14u, valB);
    callVoid(0x03096c94u, dst, strObj);
}

u32 sampleEmitterJitterVec3_03b72890(u8* outVecA, u8* outVecB, u8* ctx, u32 unused3, u32 unused4,
                                     const u8* params) {
    (void)unused3;
    (void)unused4;
    const f32 scaleParam = readF32(params + 0x98u);
    const f32 zeroConst = readGuestF32(0x103beab0u);
    const u8* tbl0 = readPtr(ctx + 0x10cu);
    const f64 biasConst = readGuestF64(0x103c5040u);
    const f32 ampBase = readF32(tbl0 + 0x858u);
    writeF32(outVecA + 0x04u, zeroConst);
    writeF32(outVecA + 0x00u, zeroConst);

    const u32 seed = readU32(ctx + 0x138u);
    const f32 ampScaled =
        static_cast<f32>(static_cast<f64>(ampBase) * static_cast<f64>(scaleParam));
    const u8* tbl1 = readPtr(ctx + 0x10cu);
    writeU32(ctx + 0x138u, seed * 0x41c64e6du + 0x3039u);

    const f64 seedAsF64 =
        std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(seed));
    const f32 randScalar = static_cast<f32>(seedAsF64 - biasConst);
    const f32 centerRatio = readF32(tbl1 + 0x854u);
    const f32 span = static_cast<f32>(std::fma(
        static_cast<f64>(centerRatio), static_cast<f64>(ampScaled), static_cast<f64>(ampScaled)));
    const f32 halfScale = readGuestF32(0x103c504cu);
    const f32 randNorm = readGuestF32(0x103c5048u);
    const f32 centerBias = static_cast<f32>(static_cast<f64>(span) * static_cast<f64>(halfScale));
    const f32 randSigned =
        static_cast<f32>(static_cast<f64>(randScalar) * static_cast<f64>(randNorm));
    const f32 jitterZ = static_cast<f32>(std::fma(
        static_cast<f64>(randSigned), static_cast<f64>(ampScaled), -static_cast<f64>(centerBias)));

    writeF32(outVecA + 0x08u, jitterZ);
    writeF32(outVecB + 0x00u, zeroConst);
    writeF32(outVecB + 0x04u, zeroConst);
    writeU32(outVecB + 0x08u, readU32(params + 0x6cu));
    return 1u;
}

void bindSectionResourceHash_03ba2f28(u8* self, const u8* nameStr, u32 val_2) {
    u8* found = callPtr(0x03ba2a80u, self, readU32(self + 0x0cu), nameStr, 0u);
    if (found == nullptr) {
        callVoid(0x03ba2b20u, self);
        writeU32(self + 0x10u, callU32(0x030c5d30u, nameStr));
    } else {
        if (readPtr(self + 0x1cu) != found) {
            const u32 sectionId = readU32(readPtr(readPtr(self + 0x00u) + 0x18u) + 0x0cu);
            callVoid(0x03ba2c00u, self, found, val_2, sectionId);
        }
        writeU32(self + 0x10u, callU32(0x030c5d30u, nameStr));
    }
}

void initDualEffectHandles_03bc7a04(u8* self, u32 val_1, u32 val_2, u32 heap) {
    u8* memA = callPtr(0x0308e5a0u, 0x14u, heap, 4u);
    u8* handleA = nullptr;
    if (memA != nullptr) {
        handleA = callPtr(0x03bc7224u, memA);
    }
    writePtr(self + 0x0cu, handleA);
    callVoid(0x03bc74a8u, handleA, val_1, heap);

    u8* memB = callPtr(0x0308e5a0u, 0x14u, heap, 4u);
    u8* handleB = nullptr;
    if (memB != nullptr) {
        handleB = callPtr(0x03bc7224u, memB);
    }
    writePtr(self + 0x08u, handleB);
    callVoid(0x03bc74a8u, handleB, val_2, heap);
}

u32 detachResourceHandle_03bd401c(u8* self, u32 flag) {
    u8* target = readPtr(self + 0x20u);
    if (target == nullptr) {
        return 0u;
    }
    callVoid(0x030bb668u, self + 0x4cu);
    callVoid(0x03be1d4cu, target, self);
    writeU32(self + 0x20u, 0u);
    if (flag != 0u) {
        callVoid(0x03bd3fccu, self);
    }
    callVoid(0x030bb69cu, self + 0x4cu);
    return 1u;
}

u8* initEmitterBehaviorA_03be1df0(u8* self, u32 arg) {
    return initEmitterBehavior(self, arg, 0x103cf3f0u, 0x103cf468u, 0x103cf480u, 0x103cf3e4u);
}

u8* initEmitterBehaviorB_03be2994(u8* self, u32 arg) {
    return initEmitterBehavior(self, arg, 0x103cf59cu, 0x103cf574u, 0x103cf58cu, 0x103cf54cu);
}

u32 queryActiveMtxSetType_03b8474c(const u8* self) {
    if (readU32(self + 0x30u) != 0u) {
        const u32 relAddr = readU32(self + 0x2cu) - readU32(self + 0x34u);
        const u32 accessor = callU32(0x03b884f4u, readU32(self + 0x10u));
        return callU32(0x03b850d0u, accessor, readU32(guestPtr(relAddr + 0x10u)));
    }
    if (readU32(self + 0x40u) == 0u) {
        return 0u;
    }
    const u32 relAddr = readU32(self + 0x3cu) - readU32(self + 0x44u);
    const u32 accessor = callU32(0x03b884f4u, readU32(self + 0x10u));
    return callU32(0x03b850d0u, accessor, readU32(guestPtr(relAddr + 0x10u)));
}

void ensureSectionInitialized_03ba26fc(u8* self, u32 key) {
    const u32 sectionId = readU32(readPtr(readPtr(self + 0x00u) + 0x18u) + 0x0cu);
    const u8* sectionInfo = callPtr(0x03ba2034u, sectionId);
    if ((readU16(sectionInfo + 0x10u) & 1u) == 0u || callPtr(0x03ba7a44u, self, key)[0x0e] == 0u) {
        callVoid(0x03ba78d4u, self, 0u, key, readU32(sectionInfo + 0x14u),
                 readU32(sectionInfo + 0x04u));
        u8* state = callPtr(0x03ba7a44u, self, key);
        state[0x0e] = 1u;
    }
}

void relinkResourceNode_03bd73a0(u8* self, u8* node) {
    callVoid(0x030bb668u, self + 0xfcu);
    u8* prevList = readPtr(node + 0x0cu);
    if (prevList != nullptr) {
        writeU32(node + 0x0cu, 0u);
        callVoid(0x0308e808u, node);
        writeU32(prevList + 0x08u, readU32(prevList + 0x08u) - 1u);
    }
    writePtr(node + 0x0cu, self + 0x50u);
    callVoid(0x0308e7e8u, self + 0x50u, node);
    writeU32(self + 0x58u, readU32(self + 0x58u) + 1u);
    callVoid(0x030bb69cu, self + 0xfcu);
}

u32 transformEffectVector_03bdb4f4(u8* self, u8* obj, u8* vecIn, u8* vecOut) {
    callVoid(0x03bc4884u, obj, vecIn, self + 0x14u);
    if (obj[0xc8] == 0u) {
        writeU32(vecOut + 0x00u, readU32(vecIn + 0x00u));
        writeU32(vecOut + 0x04u, readU32(vecIn + 0x04u));
        writeU32(vecOut + 0x08u, readU32(vecIn + 0x08u));
    } else {
        callVoid(0x03bc498cu, obj, vecOut, self + 0x14u);
    }
    return 1u;
}

BOTW_EXPORT(0x04073540, &hk::allocTlsAlignedBlock_04073540);
BOTW_EXPORT(0x0415b918, &hk::initConstraintSetup_0415b918);
BOTW_EXPORT(0x0415b620, &hk::initDefaultVec3Holder_0415b620);
BOTW_EXPORT(0x03f7ef68, &hk::allocDefaultCounter_03f7ef68);
BOTW_EXPORT(0x040424ec, &hk::initCollisionAgentExt_040424ec);
BOTW_EXPORT(0x03f9c10c, &hk::initStringPtrCopy_03f9c10c);
BOTW_EXPORT(0x040a4efc, &hk::initIndexedWrapper_040a4efc);
BOTW_EXPORT(0x040c11dc, &hk::initTaggedCallback_040c11dc);
BOTW_EXPORT(0x04164910, &hk::initWrappedHandleA_04164910);
BOTW_EXPORT(0x041c6e88, &hk::initDualStringPair_041c6e88);
BOTW_EXPORT(0x04209848, &hk::destroyTrackedObject_04209848);
BOTW_EXPORT(0x040bf1d4, &hk::initDefaultPairValues_040bf1d4);
BOTW_EXPORT(0x04286bc4, &hk::initMeshWrapper_04286bc4);
BOTW_EXPORT(0x03f7e0f4, &hk::initMemorySystemState_03f7e0f4);
BOTW_EXPORT(0x040325d8, &hk::dispatchBodyShapeQuery_040325d8);
BOTW_EXPORT(0x04216ecc, &hk::createNamedThreadGroup_04216ecc);
BOTW_EXPORT(0x040c26b8, &hk::compareBodyPairSortKeys_040c26b8);
BOTW_EXPORT(0x04021f38, &hk::reportUnimplementedErrorA_04021f38);
BOTW_EXPORT(0x040225d0, &hk::reportUnimplementedErrorB_040225d0);
BOTW_EXPORT(0x04024504, &hk::reportUnimplementedErrorC_04024504);
BOTW_EXPORT(0x04025064, &hk::reportUnimplementedErrorD_04025064);
BOTW_EXPORT(0x0427aa60, &hk::reportUnimplementedErrorE_0427aa60);
BOTW_EXPORT(0x0427d154, &hk::reportUnimplementedErrorF_0427d154);
BOTW_EXPORT(0x042f6b28, &hk::reportUnimplementedErrorG_042f6b28);
BOTW_EXPORT(0x03f75470, &hk::encodeAabbBoundsU32_03f75470);
BOTW_EXPORT(0x03f7e51c, &hk::resetPoolSlotState_03f7e51c);
BOTW_EXPORT(0x042664f8, &hk::appendTaggedShortPair_042664f8);
BOTW_EXPORT(0x03f97e08, &hk::initMutexTableState_03f97e08);
BOTW_EXPORT(0x04211af0, &hk::calcModuloU64_04211af0);
BOTW_EXPORT(0x03f984f8, &hk::acquireTlsRouterLock_03f984f8);
BOTW_EXPORT(0x042803ec, &hk::getTriangleNeighborIndices_042803ec);
BOTW_EXPORT(0x042a19cc, &hk::swizzleQuadWords_042a19cc);
BOTW_EXPORT(0x042d46e4, &hk::testIndexedAabbOverlap_042d46e4);
BOTW_EXPORT(0x03c3ec34, &hk::configureStreamChannels_03c3ec34);
BOTW_EXPORT(0x03c0f90c, &hk::initWaveStreamInfo_03c0f90c);
BOTW_EXPORT(0x03c0fe10, &hk::setupTileDescriptor_03c0fe10);
BOTW_EXPORT(0x03c315a8, &hk::releaseStreamPoolNodeA_03c315a8);
BOTW_EXPORT(0x03c33184, &hk::releaseStreamPoolNodeB_03c33184);
BOTW_EXPORT(0x03c3e600, &hk::openMediaContainerHeader_03c3e600);
BOTW_EXPORT(0x03c6048c, &hk::enqueueTrackNoteSlot_03c6048c);
BOTW_EXPORT(0x03c97348, &hk::parseStreamChannelTracks_03c97348);
BOTW_EXPORT(0x03cac7e4, &hk::compareSampleRangeEnd_03cac7e4);
BOTW_EXPORT(0x03c28c80, &hk::allocVoiceBufferNode_03c28c80);
BOTW_EXPORT(0x03c93868, &hk::seekDemuxerStream_03c93868);
BOTW_EXPORT(0x03caf9b0, &hk::initMediaDecoderState_03caf9b0);
BOTW_EXPORT(0x03bfbc9c, &hk::finalizeRangeTransfer_03bfbc9c);
BOTW_EXPORT(0x03c13720, &hk::unpackSevenChannels_03c13720);
BOTW_EXPORT(0x03c22454, &hk::applyVoiceDeviceMix_03c22454);
BOTW_EXPORT(0x03b782a8, &hk::initSingletonManagerA_03b782a8);
BOTW_EXPORT(0x03b7b714, &hk::initSingletonManagerB_03b7b714);
BOTW_EXPORT(0x03b81a70, &hk::initSingletonManagerC_03b81a70);
BOTW_EXPORT(0x03bb5640, &hk::scaleVec3ByAxisCurve_03bb5640);
BOTW_EXPORT(0x03bcc1b4, &hk::dispatchNamedResourceLookup_03bcc1b4);
BOTW_EXPORT(0x03b72890, &hk::sampleEmitterJitterVec3_03b72890);
BOTW_EXPORT(0x03ba2f28, &hk::bindSectionResourceHash_03ba2f28);
BOTW_EXPORT(0x03bc7a04, &hk::initDualEffectHandles_03bc7a04);
BOTW_EXPORT(0x03bd401c, &hk::detachResourceHandle_03bd401c);
BOTW_EXPORT(0x03be1df0, &hk::initEmitterBehaviorA_03be1df0);
BOTW_EXPORT(0x03be2994, &hk::initEmitterBehaviorB_03be2994);
BOTW_EXPORT(0x03b8474c, &hk::queryActiveMtxSetType_03b8474c);
BOTW_EXPORT(0x03ba26fc, &hk::ensureSectionInitialized_03ba26fc);
BOTW_EXPORT(0x03bd73a0, &hk::relinkResourceNode_03bd73a0);
BOTW_EXPORT(0x03bdb4f4, &hk::transformEffectVector_03bdb4f4);

} // namespace hk
