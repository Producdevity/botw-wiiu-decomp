#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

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

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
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

[[maybe_unused]] inline u8* getGuardedRtti(u32 guardAddr, u32 slotAddr, u32 rttiAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, rttiAddr);
    }
    return guestPtr(slotAddr);
}

[[maybe_unused]] inline void initZeroPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initZeroTriple(u8* triple) {
    writeU32(triple + 0x04u, 0u);
    writeU32(triple + 0x00u, 0u);
    writeU32(triple + 0x08u, 0u);
}

[[maybe_unused]] inline void initZeroHandle(u8* handleBuf) {
    writeU8(handleBuf + 0x00u, 0u);
    writeU32(handleBuf + 0x04u, 0u);
    writeU8(handleBuf + 0x08u, 0u);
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

[[maybe_unused]] inline void initHeapRingBuffer(u8* ring, u32 cap) {
    initZeroTriple(ring);
    callVoid(0x0308ea24u, ring, cap, ring + 0x0cu);
}

[[maybe_unused]] inline void initSmallInlineString(u8* strObj) {
    writeU32(strObj + 0x00u, 0x102e6accu);
    initZeroPair(strObj + 0x04u);
    writeU8(strObj + 0x0cu, 0u);
}

[[maybe_unused]] inline void writeRelNodeOffset(u8* owner, u32 fieldOff, const u8* target) {
    if (target == nullptr) {
        writeS32(owner + fieldOff, 0);
        return;
    }
    const std::ptrdiff_t diff = target - (owner + 0x14u);
    writeS32(owner + fieldOff, static_cast<s32>(diff));
}

[[maybe_unused]] inline void resolveActorHandleInto(const u8* handleSpec, u8* handleBuf,
                                                    u32 rttiAddr) {
    initZeroHandle(handleBuf);
    if (readS32(handleSpec + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return;
    }
    u8* const mgr = readPtr(handleSpec + 0x00u);
    u8* const lock = callPtr(0x0378d87cu, mgr);
    u8* actorPtr = callPtr(0x0378d8dcu, mgr, readU32(handleSpec + 0x04u),
                           static_cast<u32>(readU8(handleSpec + 0x08u)));
    if (actorPtr != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, rttiAddr);
        if (vcallAt<s32>(actorPtr, 0xe8u, 0x0cu, rtti) == 0) {
            actorPtr = nullptr;
        }
        callVoid(0x031f9dc0u, handleBuf, actorPtr);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

[[maybe_unused]] inline u32 queryActorHandleSimple(const u8* handleSpec, u32 rttiAddr,
                                                   u32 queryFnAddr) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleInto(handleSpec, handleBuf.ptr()->data(), rttiAddr);
    const u32 result = callU32(queryFnAddr, handleBuf.ptr()->data());
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

} // namespace

namespace ksys {

void updateLightOrShadowState_03195b04(u8* self) {
    if (callS32(0x031a3fbcu, readPtr(self + 0x4cu), self) != 0 &&
        (readU8(readGuestPtr(0x1046d224u) + 0x64u) & 1u) != 0u) {
        callVoid(0x0434c488u, readPtr(readGuestPtr(0x1046c920u) + 0x60u));
        u8* const active = readGuestPtr(0x1046d224u);
        if (self != active) {
            writeU8(active + 0x65u, 100u);
        }
    }

    const f32 cMaxVal = readGuestF32(0x1028c594u);
    const f32 cLimit = readGuestF32(0x1028c590u);
    const f32 cZero = readGuestF32(0x1028c564u);
    u8* const sub = readPtr(self + 0x50u);
    u8* base = nullptr;

    if (sub == nullptr) {
        base = readPtr(self + 0x14u);
        writeF32(self + 0x144u, cMaxVal);
        writeF32(self + 0x150u, cZero);
        writeU8(self + 0x88u, 0u);
        writeF32(self + 0x158u, cZero);
        writeF32(self + 0x160u, cZero);
        writeF32(self + 0x164u, cZero);
        writeF32(self + 0x14cu, cZero);
        writeF32(self + 0x168u, cZero);
        writeU8(self + 0x16cu, 0xffu);
        writeU8(self + 0x89u, 0u);
        writeU8(self + 0x14au, 0u);
        writeF32(self + 0x140u, cMaxVal);
        writeF32(self + 0x13cu, cMaxVal);
        writeF32(self + 0x15cu, cZero);
    } else if (((readU32(sub + 0x04u) >> 6u) & 1u) == 0u || (readU32(sub + 0x04u) & 1u) == 0u) {
        const f32 subVal = readF32(sub + 0x08u);
        base = readPtr(self + 0x14u);
        writeU8(self + 0x89u, 0u);
        writeF32(self + 0x15cu, cZero);
        writeF32(self + 0x168u, cZero);
        writeF32(self + 0x158u, cZero);
        writeF32(self + 0x14cu, cZero);
        writeF32(self + 0x160u, cZero);
        writeF32(self + 0x150u, cZero);
        writeF32(self + 0x164u, cZero);
        writeF32(self + 0x140u, subVal);
        writeF32(self + 0x13cu, subVal);
        writeU8(self + 0x16cu, 0xffu);
        writeU8(self + 0x14au, 0u);
        writeF32(self + 0x144u, subVal);
        writeU8(self + 0x88u, 0u);
    } else {
        const f32 rawVal = readF32(sub + 0x08u);
        writeU8(self + 0x16cu, 0xffu);
        writeU8(self + 0x89u, 0u);
        writeU8(self + 0x88u, 0u);
        const f32 clamped = !((rawVal - cLimit) >= 0.0f) ? rawVal : cLimit;
        base = readPtr(self + 0x14u);
        writeF32(self + 0x15cu, cZero);
        writeF32(self + 0x158u, cZero);
        writeF32(self + 0x164u, cZero);
        writeF32(self + 0x14cu, cZero);
        writeF32(self + 0x13cu, clamped);
        writeF32(self + 0x168u, cZero);
        writeF32(self + 0x150u, cZero);
        writeF32(self + 0x160u, cZero);
        writeF32(self + 0x144u, clamped);
        writeF32(self + 0x140u, clamped);
        writeU8(self + 0x14au, 0u);
    }

    const f32 cOne = readGuestF32(0x1028c400u);
    if (((readU32(base + 0x19cu) >> 11u) & 1u) != 0u) {
        base = readPtr(self + 0x14u);
        writeF32(self + 0x158u, cOne);
    }
    if (((readU32(base + 0x19cu) >> 6u) & 1u) != 0u ||
        ((readU32(base + 0x19cu) >> 19u) & 1u) != 0u) {
        const f32 baseVal = readF32(self + 0x3cu);
        writeF32(self + 0x13cu, cZero);
        writeU8(self + 0x89u, 1u);
        writeF32(self + 0x15cu, baseVal);
        writeF32(self + 0x164u, cOne);
        writeF32(self + 0x160u, baseVal);
        writeF32(self + 0x140u, cZero);
        base = readPtr(self + 0x14u);
        writeF32(self + 0x144u, cZero);
        writeF32(self + 0x158u, cOne);
    }
    const u32 midFlags = readU32(base + 0x19cu);
    const bool notBit2 = ((readU8(self + 0x86u) >> 2u) & 1u) != 1u;
    if ((((midFlags >> 7u) & 1u) != 0u && ((midFlags >> 3u) & 1u) != 0u && notBit2) ||
        (((midFlags >> 8u) & 1u) != 0u && ((midFlags >> 3u) & 1u) != 0u && notBit2)) {
        base = readPtr(self + 0x14u);
        writePtr(self + 0x170u, self);
    }
    const u32 endFlags = readU32(base + 0x19cu);
    if (((endFlags >> 8u) & 1u) != 0u && ((endFlags >> 3u) & 1u) != 0u &&
        ((readU8(self + 0x86u) >> 2u) & 1u) != 1u) {
        writeU8(self + 0x16cu, 0u);
    }

    callVoid(0x03195418u, self);
    callVoid(0x031958d4u, self);
    callVoid(0x031959acu, self);
    callVoid(0x03195a74u, self);
    callVoid(0x03195a10u, self);
    callVoid(0x03195ac0u, self);
}

void bindShaderUniforms_033f8838(u8* self, u8* shaderProg, u8* paramBlock) {
    writePtr(self + 0x08u, shaderProg);
    callVoid(0x03a7ad10u, shaderProg, readPtr(self + 0x04u), 1u);

    const auto bindSlot = [&](u32 slotIdx, u8* dataPtr) {
        u8* const prog = readPtr(self + 0x08u);
        u8* entry = readPtr(prog + 0x34u);
        if (slotIdx < readU32(prog + 0x30u)) {
            entry += slotIdx * 0x0cu;
        }
        if (readS32(entry) != -1) {
            callVoid(0x03a788f8u, entry, readPtr(self + 0x04u), 4u, dataPtr);
        }
    };

    bindSlot(0u, paramBlock + 0x00u);
    bindSlot(1u, paramBlock + 0x10u);
    bindSlot(2u, paramBlock + 0x40u);
    bindSlot(3u, paramBlock + 0x50u);
    bindSlot(4u, paramBlock + 0x60u);
    bindSlot(5u, paramBlock + 0x70u);
    bindSlot(6u, readPtr(self + 0x00u) + 0x6c0u);

    botw::GuestLocal<botw::be<u32>> tmpVal7;
    *tmpVal7.ptr() = readU32(readPtr(self + 0x00u) + 0x6e8u);
    bindSlot(7u, reinterpret_cast<u8*>(tmpVal7.ptr()));

    botw::GuestLocal<botw::be<u32>> tmpVal8;
    *tmpVal8.ptr() = readU32(readPtr(self + 0x00u) + 0x6f8u);
    bindSlot(8u, reinterpret_cast<u8*>(tmpVal8.ptr()));

    botw::GuestLocal<botw::be<u32>> tmpVal9;
    *tmpVal9.ptr() = readU32(readPtr(self + 0x00u) + 0x6bcu);
    bindSlot(9u, reinterpret_cast<u8*>(tmpVal9.ptr()));

    botw::GuestLocal<botw::be<u32>> tmpVal10;
    *tmpVal10.ptr() = readU32(readPtr(self + 0x00u) + 0x6d8u);
    bindSlot(10u, reinterpret_cast<u8*>(tmpVal10.ptr()));
}

void createTerrainResource_0388a298(u8* heap) {
    u8* const obj = callPtr(0x0308e5a0u, 0x7cu, heap, 4u);
    if (obj == nullptr) {
        botw::GuestLocal<GuestSafeString> msg;
        msg->cstr = 0x1032d418u;
        msg->vtbl = kSafeStringVtblAddr;
        callVoid(0x037fbbf4u, nullptr, msg.ptr());
        return;
    }

    writeU32(obj + 0x04u, 0u);
    writePtr(obj + 0x08u, obj);
    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x0cu, 0u);
    callVoid(0x030a594cu, obj + 0x10u);
    writeU32(obj + 0x4cu, 0x1027a5dcu);
    writeU32(obj + 0x1cu, 0x1027a614u);
    initFixedSafeString(obj + 0x20u, 0x20u, 0x1032d008u, 0x1032d038u);
    writeU32(obj + 0x4cu, 0x1027a624u);
    writeU32(obj + 0x1cu, 0x1027a664u);
    writeU32(obj + 0x1cu, 0x1032d090u);
    writeU32(obj + 0x50u, readGuestU32(0x1032d414u));
    writeU32(obj + 0x4cu, 0x1032d22cu);
    writeU32(obj + 0x54u, 0x24u);
    writeU32(obj + 0x4cu, 0x1032d27cu);
    writeU32(obj + 0x1cu, 0x1032d0d0u);

    u8* const tail = obj + 0x58u;
    callVoid(0x037e591cu, tail);
    writeU32(tail + 0x20u, 0u);
    writeU32(tail + 0x18u, 0x1032d498u);
    writeU32(tail + 0x00u, 0x1032d428u);

    botw::GuestLocal<GuestSafeString> msg;
    msg->cstr = 0x1032d418u;
    msg->vtbl = kSafeStringVtblAddr;
    callVoid(0x037fbbf4u, obj, msg.ptr());
}

void insertHashBucketNode_038e1100(u8* self, u8* node) {
    if (readU32(node) == 0xad000d1eu) {
        return;
    }
    if (readU32(node) != 0xd15ab1edu) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
    }
    const s32 prevOff = readS32(node + 0x14u);
    if ((prevOff != 0 && (node + 0x14u + static_cast<std::ptrdiff_t>(prevOff)) != nullptr) ||
        (readU32(node) != 0xad000d1eu && readU32(node) != 0xd15ab1edu)) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
    }
    const s32 nextOff = readS32(node + 0x18u);
    if ((nextOff != 0 && (node + 0x14u + static_cast<std::ptrdiff_t>(nextOff)) != nullptr) ||
        (readU32(node) != 0xad000d1eu && readU32(node) != 0xd15ab1edu)) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
    }

    botw::GuestLocal<botw::be<u32>> bucketIdx;
    botw::GuestLocal<botw::be<u32>> bitIdx;
    *bucketIdx.ptr() = 0u;
    *bitIdx.ptr() = 0u;
    callVoid(0x038e108cu, bucketIdx.ptr(), bitIdx.ptr(), readU32(node + 0x04u));

    const u32 bucket = static_cast<u32>(*bucketIdx.ptr());
    const u32 bit = static_cast<u32>(*bitIdx.ptr());
    u8* const slotPtr = self + 0x217cu + bucket * 0x80u + bit * 4u;
    u8* const head = readPtr(slotPtr);

    if (head != nullptr) {
        const s32 headNextOff = readS32(head + 0x18u);
        u8* const tail = (headNextOff != 0)
                             ? (head + 0x14u + static_cast<std::ptrdiff_t>(headNextOff))
                             : nullptr;
        if (readU32(head) != 0xd15ab1edu) {
            callVoid(0x038e0780u, self, self + 0x2ff4u);
            callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
        }
        if (tail == nullptr || readU32(tail) != 0xd15ab1edu) {
            callVoid(0x038e0780u, self, self + 0x2ff4u);
            callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
        }
        writeRelNodeOffset(tail, 0x14u, node);
        writeRelNodeOffset(node, 0x18u, tail);
        writeRelNodeOffset(node, 0x14u, head);
        writeRelNodeOffset(head, 0x18u, node);
        writePtr(slotPtr, node);
        return;
    }

    writeRelNodeOffset(node, 0x18u, node);
    writeRelNodeOffset(node, 0x14u, node);
    writePtr(slotPtr, node);

    const u32 bitMask = ((bit & 0x3fu) < 32u) ? (1u << (bit & 0x3fu)) : 0u;
    const u32 bucketMask = ((bucket & 0x3fu) < 32u) ? (1u << (bucket & 0x3fu)) : 0u;
    u8* const wordPtr = self + 0x2110u + bucket * 4u;
    writeU32(wordPtr, readU32(wordPtr) | bitMask);
    writeU32(self + 0x210cu, readU32(self + 0x210cu) | bucketMask);
}

u8* createParamWorkObj_0372af20(u8* unused, u8* paramName, u32 allocFlags) {
    (void)unused;
    u8* const heapSpec = callPtr(0x037d36f8u, paramName);
    u32 prevHeap = 1u;
    if (heapSpec != nullptr) {
        prevHeap = callU32(0x030aa420u, readGuestU32(0x1046c8b0u), heapSpec);
    }

    botw::GuestLocal<std::array<u8, 4>> infoBuf;
    u8* const base = callPtr(0x0308e5f8u, 0x27cu, heapSpec, allocFlags, infoBuf.ptr()->data());
    u8* result = nullptr;

    if (base != nullptr) {
        botw::GuestLocal<GuestSafeString> nameStr;
        nameStr->cstr = 0x1030bca0u;
        nameStr->vtbl = kSafeStringVtblAddr;
        callVoid(0x03ad3140u, base, nameStr.ptr(), 0u);
        writeU32(base + 0x190u, 0x1cu);
        writeU32(base + 0x20u, 0x1030c550u);
        writeU32(base + 0x18cu, 0x1030beb8u);
        initFixedSafeString(base + 0x194u, 0x80u, 0x1030bd08u, 0x1030bd38u);

        callVoid(0x037e591cu, base + 0x220u);
        writeU32(base + 0x20u, 0x102f267cu);
        writeU32(base + 0x238u, 0x102f2724u);
        writeU32(base + 0x18cu, 0x102f2714u);
        writeU32(base + 0x220u, 0x102f2734u);
        callVoid(0x03ad4ed0u, base + 0x240u);
        writeU32(base + 0x258u, 0x1030c5c0u);
        callVoid(0x03acfe58u, base + 0x25cu);
        writeU32(base + 0x264u, 0x1030c238u);
        initZeroPair(base + 0x26cu);
        initZeroPair(base + 0x274u);
        result = base + 0x220u;
    }

    if (prevHeap != 1u) {
        callVoid(0x030aa420u, readGuestU32(0x1046c8b0u), prevHeap);
    }
    return result;
}

u8* constructResourceLoader_0394798c(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x214u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037d7818u, self, param);
    writeU32(self + 0x70u, 0x1033f9d0u);
    initFixedSafeString(self + 0x84u, 0x40u, 0x1033f92cu, 0x1033f95cu);
    initFixedSafeString(self + 0xd0u, 0x40u, 0x1033f92cu, 0x1033f95cu);
    callVoid(0x03420860u, self + 0x11cu);
    writeU32(self + 0x12cu, 0u);
    writeU32(self + 0x124u, 0u);
    writeU32(self + 0x128u, 0u);
    writePtr(self + 0x134u, self);
    writeU32(self + 0x130u, 0x1033f994u);
    writeU32(self + 0x138u, 0x0000ffffu);
    writeU32(self + 0x13cu, 0x03947fa0u);
    writeU32(self + 0x130u, 0x1033f9acu);
    callVoid(0x0378dca0u, self + 0x140u);
    writeU32(self + 0x14cu, readGuestU32(0x1033f9c4u));
    callVoid(0x031f9818u, self + 0x150u);
    return self;
}

u8* constructPhysicsController_034a5b64(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1c0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x102cb598u);
    callVoid(0x0420cbd8u, self + 0x04u, 2u, 0x10u, 0x034a8edcu);
    callVoid(0x034a8f24u, self + 0x24u);
    callVoid(0x034a8f24u, self + 0x34u);
    callVoid(0x0420cbd8u, self + 0x44u, 2u, 0x10u, 0x034a8edcu);
    callVoid(0x034a8f6cu, self + 0x64u);
    callVoid(0x034a8fb4u, self + 0x74u);
    callVoid(0x034a8ffcu, self + 0x84u);
    callVoid(0x034a8ffcu, self + 0x94u);
    initZeroTriple(self + 0xa4u);
    initZeroPair(self + 0xb0u);
    writeU32(self + 0xb8u, 0u);
    initZeroPair(self + 0xbcu);
    writeU32(self + 0xc4u, 0u);
    initZeroPair(self + 0xc8u);
    writeU32(self + 0xd0u, 0u);
    writeU32(self + 0xd4u, 0u);
    callVoid(0x0420cbd8u, self + 0xd8u, 2u, 0x3cu, 0x030bb49cu);
    callVoid(0x030bb49cu, self + 0x150u);

    const u32 cZero = readGuestU32(0x102cb528u);
    writeU32(self + 0x18cu, readGuestU32(0x102cb510u));
    writeU32(self + 0x190u, cZero);
    writeU32(self + 0x198u, cZero);
    writeU32(self + 0x19cu, cZero);
    writeU32(self + 0x194u, cZero);
    writeU32(self + 0x1a0u, 0u);
    writeU32(self + 0x1a8u, 0u);
    writeU32(self + 0x1acu, 0u);
    writeU32(self + 0x1a4u, 0u);
    writePtr(self + 0x1b4u, self);
    writeU32(self + 0x1b0u, 0x102cb4b8u);
    writeU32(self + 0x1b8u, 0x102cb4f8u);
    writeU32(self + 0x1bcu, 0x034a5824u);
    return self;
}

u8* constructSceneObj_03585c80(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 400u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x00u, 0x102e59b0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x18u, 2u);
    initHeapRingBuffer(self + 0x24u, 8u);
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x50u, 0u);

    u8* const listNode = self + 0x64u;
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x00u, listNode);
    writeU32(listNode + 0x10u, 0u);
    writeU32(listNode + 0x0cu, 0u);
    writeU32(listNode + 0x14u, 0u);

    callVoid(0x030bb49cu, self + 0x7cu);
    initHeapRingBuffer(self + 0xb8u, 0x10u);
    initHeapRingBuffer(self + 0x104u, 0x10u);

    writeU32(self + 0x150u, 0u);
    callVoid(0x03bb5748u, self + 0x154u, readGuestF32(0x102e5914u));
    writeU32(self + 0x16cu, 0u);
    writeU32(self + 0x170u, 0u);
    writeU32(self + 0x168u, readGuestU32(0x102e5918u));
    callVoid(0x035a11b8u, self + 0x174u);
    writeU8(self + 0x17cu, 0u);
    writeU32(self + 0x178u, 0x0du);
    writeU8(self + 0x188u, 0u);
    writeU32(self + 0x184u, 0u);
    writeU32(self + 0x180u, 0x0du);
    writeU8(self + 0x18cu, 0u);
    return self;
}

u8* constructActorWork_031e3f04(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x114u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0u);
    initFixedSafeString(self + 0x0cu, 0x40u, 0x102938c4u, 0x102938f4u);
    initFixedSafeString(self + 0x58u, 0x80u, 0x1029392cu, 0x1029395cu);
    callVoid(0x0396bd98u, self + 0xe8u);
    initZeroPair(self + 0xfcu);

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0xf0u, 0xffffffffu);
    const u32 valA = readGuestU32(0x10549db0u);
    const u32 valB = readGuestU32(0x10549db4u);
    writeU32(self + 0x10cu, valA);
    writeU32(self + 0xf4u, 0u);
    writeU32(self + 0x110u, valB);
    writeU8(self + 0xf8u, 0u);
    writeU32(self + 0x108u, valB);
    writeU32(self + 0xe4u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x104u, valA);
    return self;
}

u8* constructRenderTargetConfig_0380d644(u8* self, u8* owner) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x88u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x00u, 0x10321dc4u);
    writePtr(self + 0x10u, owner);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    initZeroPair(self + 0x14u);
    initZeroPair(self + 0x1cu);
    initZeroPair(self + 0x24u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x34u, kSafeStringVtblAddr);
    writeU32(self + 0x30u, kNullCharAddr);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x38u, 0u);
    initZeroPair(self + 0x44u);
    writeU32(self + 0x4cu, readGuestU32(0x10321d7cu));
    writeU32(self + 0x50u, readGuestU32(0x10321b58u));
    initZeroPair(self + 0x54u);
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x7cu, 0u);
    const u8 flagVal = readGuestU8(0x1047c435u);
    writeU8(self + 0x80u, flagVal);
    writeU32(self + 0x84u, 5u);
    writeU8(self + 0x81u, flagVal);
    writeU8(self + 0x82u, 0u);
    writeU8(self + 0x83u, 0u);
    return self;
}

u8* constructAudioParamObj_031c18b0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xf0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x1028fd34u);
    initFixedSafeString(self + 0x18u, 0x40u, 0x1028fdacu, 0x1028fddcu);
    initFixedSafeString(self + 0x64u, 0x80u, 0x1028fee4u, 0x1028ff14u);
    const u8 nullCh = readGuestU8(kNullCharAddr);
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x08u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x0cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x10u, readGuestU32(0x10549dd8u));
    writeU8(readPtr(self + 0x18u), nullCh);
    writeU8(readPtr(self + 0x64u), nullCh);
    return self;
}

u8* constructEffectEmitter_0354e490(u8* self, const u8* namePtr) {
    const u32 name = readU32(namePtr);
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xb0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x102e0770u);
    initFixedSafeString(self + 0x04u, 0x40u, 0x102e06c8u, 0x102e06f8u);
    writeU32(self + 0x50u, 0u);
    initSmallInlineString(self + 0x54u);

    u8* const listNode = self + 0x64u;
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x00u, listNode);
    writeU32(listNode + 0x0cu, 0xffffffffu);

    const f32 cVal = readGuestF32(0x102e0760u);
    writeF32(self + 0x74u, cVal);
    writeF32(self + 0x78u, cVal);
    botw::GuestLocal<botw::be<u32>> flagLocal;
    *flagLocal.ptr() = 1u;
    callVoid(0x03bb5df0u, self + 0x7cu, flagLocal.ptr(), cVal, cVal);

    writeU32(self + 0xa0u, name);
    writeU8(self + 0xa4u, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xacu, 0u);
    writeU32(self + 0x70u, 0x28u);
    return self;
}

u8* constructStageParamObj_038ff9e0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x118u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x114u, 0x10336ea8u);
    writeU32(self + 0x00u, 0u);
    initFixedSafeString(self + 0x04u, 0x40u, 0x10336d3cu, 0x10336d6cu);
    initFixedSafeString(self + 0x50u, 0x40u, 0x10336d3cu, 0x10336d6cu);
    callVoid(0x037e5ec0u, self + 0x9cu);
    writeU8(self + 0xd5u, 0u);
    writeU8(self + 0xd4u, 0u);
    writeU8(self + 0xd6u, 0u);
    writeU32(self + 0xd0u, 0u);
    writeU32(self + 0xccu, readGuestU32(0x10336e2cu));
    callVoid(0x030bb49cu, self + 0xd8u);
    writeU8(readPtr(self + 0x50u), readGuestU8(kNullCharAddr));
    return self;
}

u32 tryAttachActorLink_031f83c8(u8* self, s32 immediate) {
    const u8 nullCh = readGuestU8(kNullCharAddr);
    if (readU8(readPtr(self + 0x84u)) == nullCh && readU8(readPtr(self + 0x24u)) == nullCh) {
        return 1u;
    }
    if (readU8(self + 0x109u) == 0u) {
        return 0u;
    }
    if (readU8(self + 0x100u) != 0u) {
        if (callS32(0x037e72a8u, self + 0xd0u) == 0) {
            return 0u;
        }
        writeU8(self + 0x100u, 0u);
    }

    bool skipLink = false;
    if (readU8(self + 0x10au) == 0u) {
        if (callS32(0x031f8058u, self) != 0) {
            writeU8(self + 0x10au, 1u);
        } else if (immediate != 0) {
            skipLink = true;
        }
    }

    if (readU8(self + 0x80u) != 0u) {
        if (callS32(0x0359230cu, self + 0x70u, self + 0x24u, 0u) == 0) {
            return 0u;
        }
        writeU8(self + 0x80u, 0u);
    }

    if (!skipLink) {
        if (readU8(self + 0x10au) == 0u) {
            return 0u;
        }
        if (readU32(self + 0x00u) != 0u || readU8(self + 0x04u) != 0u) {
            if (callS32(0x0378c788u, self) == 0) {
                if (callS32(0x0378c7b0u, self) != 0) {
                    if (immediate != 0) {
                        return 1u;
                    }
                    writeU8(self + 0x10au, 0u);
                    if (callS32(0x031f8058u, self) != 0) {
                        writeU8(self + 0x10au, 1u);
                    }
                }
                return 0u;
            }
            u8* const target = callPtr(0x0378c9f4u, self);
            writeU32(target + 0x364u, readU32(target + 0x364u) | 0x80u);
            callVoid(0x0378dce8u, self + 0x08u, target, 0u);
            if ((readU8(self + 0x7cu) & 1u) != 0u) {
                u8* const linked = callPtr(0x031f8258u, self);
                if (linked != nullptr) {
                    callVoid(0x0382b120u, linked, self + 0x70u);
                }
            }
        }
    }
    return 1u;
}

u8* constructSevenParamsObj_033f0b00(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x8cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    for (u32 i = 0u; i < 7u; ++i) {
        u8* const param = self + i * 0x10u;
        callVoid(0x03acfe58u, param);
        writeU32(param + 0x08u, 0x102beee8u);
    }
    u8* const lastParam = self + 0x70u;
    callVoid(0x03acfe58u, lastParam);
    writeU32(lastParam + 0x08u, 0x102bef78u);
    const u32 val = readGuestU32(0x1027b338u);
    writeU32(lastParam + 0x0cu, val);
    writeU32(lastParam + 0x10u, val);
    writeU32(lastParam + 0x14u, val);
    writeU32(lastParam + 0x18u, readGuestU32(0x1027b334u));
    return self;
}

void createDefaultArchiveTask_0356bc80(u8* self) {
    u8* const resMgr = readPtr(readGuestPtr(0x1047c318u) + 0xe4u);
    vcallAt<void>(guestPtr(0x10556420u), 0x04u, 0x1cu);
    u8* const task = callPtr(0x0359ca44u, readGuestPtr(0x10556420u), resMgr, 0u, 0u, 0u);
    writePtr(self + 0x13a0u, task);
    if (task != nullptr) {
        u8* const taskMgr = readPtr(readGuestPtr(0x1047c390u) + 0x30u);
        u8* const strObj = callPtr(0x0308e5a0u, 0x10u, readPtr(taskMgr + 0x0cu), 4u);
        if (strObj == nullptr) {
            writePtr(self + 0x13a4u, nullptr);
            callVoid(0x0356b0d8u, self);
            return;
        }
        initSmallInlineString(strObj);
        writePtr(self + 0x13a4u, strObj);
        if (callS32(0x03593ce8u, taskMgr, guestPtr(0x10556420u), strObj, resMgr, 0u, 0u, 0u) != 0) {
            return;
        }
    }
    callVoid(0x0356b0d8u, self);
}

void copyDescriptorAndInit_034fc5d0(u8* self, u8* src) {
    u8* const rtti = getGuardedRtti(0x10493fb8u, 0x10493fbcu, 0x102d0a1cu);
    if (src != nullptr && vcallAt<s32>(src, 0x24u, 0x0cu, rtti) != 0 && src != nullptr) {
        writeU8(self + 0x84u, readU8(src + 0x28u));
        writeU8(self + 0x85u, readU8(src + 0x29u));
        writeU8(self + 0x86u, readU8(src + 0x2au));
        writeU8(self + 0x87u, readU8(src + 0x2bu));
        writeU8(self + 0x88u, readU8(src + 0x2cu));
        writeU32(self + 0x8cu, readU32(src + 0x30u));
        writeU32(self + 0x90u, readU32(src + 0x34u));
        writeU32(self + 0x94u, readU32(src + 0x38u));
        callVoid(0x030b0cb8u, self + 0x98u, src + 0x3cu);
        writeU32(self + 0xa0u, readU32(src + 0x44u));
        callVoid(0x030b0cb8u, self + 0xa4u, src + 0x48u);
        writeU32(self + 0xacu, readU32(src + 0x50u));
        writeU32(self + 0xb0u, readU32(src + 0x54u));
        writeU32(self + 0xb4u, readU32(src + 0x58u));
        writeU32(self + 0xb8u, readU32(src + 0x5cu));
        callVoid(0x030b0cb8u, self + 0xbcu, src + 0x60u);
        if (callS32(0x037d8968u, self) == 0) {
            callVoid(0x037d83b4u, self, self + 0x80u);
        }
    }
}

void applyActorSlotParams_03316c90(u8* self, u32 val1, u32 val2) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (readS32(self + 0x14u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    u8* const mgr = readPtr(self + 0x10u);
    u8* const lock = callPtr(0x0378d87cu, mgr);
    u8* actorPtr =
        callPtr(0x0378d8dcu, mgr, readU32(self + 0x14u), static_cast<u32>(readU8(self + 0x18u)));
    s32 attached = 0;
    if (actorPtr != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102ae000u);
        if (vcallAt<s32>(actorPtr, 0xe8u, 0x0cu, rtti) == 0) {
            actorPtr = nullptr;
        }
        attached = callS32(0x031f9dc0u, handle, actorPtr);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (attached != 0) {
        callVoid(0x032ef6fcu, handle, 0u);
        callVoid(0x032ef284u, handle, val1, val2);
    }
    callVoid(0x031f9d70u, handle, 2u);
}

u32 queryActorLinkA_0339488c(const u8* handleSpec, u32 val_1) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleInto(handleSpec, handleBuf.ptr()->data(), 0x102b9304u);
    const u32 result = callU32(0x030e0790u, handleBuf.ptr()->data(), val_1);
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

u32 resetActorLinkAndNotify_033b5cf0(u8* self, const u8* vec3) {
    callVoid(0x030bb668u, self + 0x53cu);
    callVoid(0x0378da14u, self + 0x578u);
    writeU32(self + 0x5f4u, 0xffffffffu);
    writeU8(self + 0x5f8u, 2u);
    writeU32(self + 0x5e8u, readU32(vec3 + 0x00u));
    writeU32(self + 0x5ecu, readU32(vec3 + 0x04u));
    writeU8(self + 0x5fau, 1u);
    writeU32(self + 0x5f0u, readU32(vec3 + 0x08u));
    writeU8(self + 0x5fbu, 0u);
    writeU8(self + 0x5fcu, 0u);
    writeU8(self + 0x60du, 1u);

    if (callS32(0x0378da88u, self + 0x628u) != 0) {
        u8* const actorPtr = callPtr(0x0378de50u, self + 0x628u, 0u, 0u);
        u8* const rtti = getGuardedRtti(0x1048823cu, 0x10488240u, 0x102ba8e8u);
        if (actorPtr != nullptr && vcallAt<s32>(actorPtr, 0xe8u, 0x0cu, rtti) != 0 &&
            actorPtr != nullptr) {
            callVoid(0x033af364u, actorPtr);
        }
        callVoid(0x0378da14u, self + 0x584u);
    }
    callVoid(0x030bb69cu, self + 0x53cu);
    return 1u;
}

void clearLinkedActorState_0328dfb4(const u8* self) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (readS32(self + 0x48u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    u8* const mgr = readPtr(self + 0x44u);
    u8* const lock = callPtr(0x0378d87cu, mgr);
    u8* actorPtr =
        callPtr(0x0378d8dcu, mgr, readU32(self + 0x48u), static_cast<u32>(readU8(self + 0x4cu)));
    s32 attached = 0;
    if (actorPtr != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102a22b0u);
        if (vcallAt<s32>(actorPtr, 0xe8u, 0x0cu, rtti) == 0) {
            actorPtr = nullptr;
        }
        attached = callS32(0x031f9dc0u, handle, actorPtr);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (attached != 0) {
        callVoid(0x030e0bd0u, handle, 0u);
    }
    callVoid(0x031f9d70u, handle, 2u);
}

u32 resolveLockedActorHandle_032c651c(u8* self, u8* outHandle) {
    if (outHandle == nullptr) {
        return 0u;
    }
    u8* const mutex = self + 0x114u;
    callVoid(0x030bb668u, mutex);
    u32 ok = 0u;

    if (readS32(self + 0x154u) == -1) {
        callVoid(0x031f9dc0u, outHandle, nullptr);
    } else {
        u8* const mgr = readPtr(self + 0x150u);
        u8* const lock = callPtr(0x0378d87cu, mgr);
        u8* actorPtr = callPtr(0x0378d8dcu, mgr, readU32(self + 0x154u),
                               static_cast<u32>(readU8(self + 0x158u)));
        if (actorPtr != nullptr) {
            u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102a785cu);
            if (vcallAt<s32>(actorPtr, 0xe8u, 0x0cu, rtti) == 0) {
                actorPtr = nullptr;
            }
            ok = callU32(0x031f9dc0u, outHandle, actorPtr);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
            callVoid(0x030bb69cu, mutex);
            return ok;
        }
    }
    callVoid(0x030bb69cu, mutex);
    return ok;
}

u32 checkSubSystemReady_0312e758(u8* self, u32 idx, s32 flag) {
    u8* slot = self + 0x120u;
    if (idx < 4u) {
        slot += idx * 0x34u;
    }
    u8* const obj = callPtr(0x037e61a8u, slot);
    u8* const rtti = getGuardedRtti(0x10492644u, 0x10492640u, 0x10284628u);
    if (obj == nullptr || vcallAt<s32>(obj, 0x00u, 0x0cu, rtti) == 0 || obj == nullptr) {
        return 1u;
    }

    s32 active = callS32(0x034d23a8u, obj);
    if (active == 0) {
        active = callS32(0x034d23a8u, obj);
    } else if (flag == 0) {
        callVoid(0x034d261cu, obj);
        active = callS32(0x034d23a8u, obj);
    } else {
        callVoid(0x034d2698u, obj);
        active = callS32(0x034d23a8u, obj);
    }
    if (active == 0 && callS32(0x034d2450u, obj) == 0) {
        return 1u;
    }
    return 0u;
}

void clearActorNameAndFlag_038df774(u8* handleSpec) {
    u8* const mgrGlobal = readGuestPtr(0x1046cd60u);
    if ((mgrGlobal != nullptr && readPtr(mgrGlobal + 0x78u) != nullptr) ||
        readU8(handleSpec + 0x11u) == 0u) {
        if (callS32(0x0378da88u, handleSpec) != 0) {
            u8* const actorPtr = callPtr(0x0378df20u, handleSpec, 0u);
            u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x103341dcu);
            if (actorPtr != nullptr && vcallAt<s32>(actorPtr, 0xe8u, 0x0cu, rtti) != 0 &&
                actorPtr != nullptr) {
                u8* const nameHolder = readPtr(actorPtr + 0x404u);
                if (nameHolder != nullptr) {
                    callVoid(0x030ee170u, nameHolder, 0u, guestPtr(kNullCharAddr), 0u);
                    u8* const inner = readPtr(actorPtr + 0x404u);
                    writeU32(inner + 0x1b4u, readU32(inner + 0x1b8u));
                    callVoid(0x0339bf38u, actorPtr);
                    writeU32(actorPtr + 0x364u, readU32(actorPtr + 0x364u) & 0xfffffeffu);
                }
            }
        }
        callVoid(0x0378da14u, handleSpec);
    }
}

void updateControllerTargetState_035340a8(u8* self, const u8* modePtr) {
    vcallAt<void>(self, 0x00u, 0x44u, 1u);
    u8* const target = readPtr(self + 0x148u);
    if (target == nullptr || callS32(0x03510f04u, target, self + 0x0cu) == 0 ||
        readU32(self + 0x144u) != readU32(modePtr)) {
        callVoid(0x03548814u, self + 0x0cu);
        u32 mode = readU32(modePtr);
        if (mode == 0u) {
            u8* const curTarget = readPtr(self + 0x148u);
            if (curTarget != nullptr) {
                if (callS32(0x03510f04u, curTarget, self + 0x0cu) != 0) {
                    callVoid(0x03510d6cu, readPtr(self + 0x148u), readGuestF32(0x102d9c34u));
                }
                mode = readU32(modePtr);
            }
            writeU32(self + 0x144u, mode);
            u8* const res = callPtr(0x03534024u, self, readF32(readPtr(self + 0x134u) + 0x1bcu));
            callVoid(0x03534040u, res);
            return;
        }
        writeU32(self + 0x144u, mode);
        if (mode == 1u) {
            callVoid(0x03534024u, self, readF32(readPtr(self + 0x134u) + 0x1dcu));
            return;
        }
        callVoid(0x03534024u, self, readF32(readPtr(self + 0x134u) + 0x1ecu));
    }
}

void releaseResourceSlot_037d9294(u8* mgr, u8* slotPtr) {
    const bool wasNull = readPtr(slotPtr) == nullptr;
    if (wasNull) {
        callVoid(0x037d90f4u, mgr, slotPtr, 1u);
    }
    if (readPtr(slotPtr) != nullptr) {
        if (callS32(0x037d8e18u, mgr, slotPtr) == 0) {
            u8* const resObj = readPtr(slotPtr);
            u8* const rtti = getGuardedRtti(0x10486280u, 0x10492664u, 0x1031db74u);
            if (resObj != nullptr && vcallAt<s32>(resObj, 0x70u, 0x0cu, rtti) != 0 &&
                resObj != nullptr) {
                callVoid(0x037d7b60u, resObj, 0u, 0u);
                if (wasNull) {
                    callVoid(0x037d91fcu, mgr, resObj);
                    writePtr(slotPtr, nullptr);
                    return;
                }
                return;
            }
        }
        if (wasNull) {
            writePtr(slotPtr, nullptr);
        }
    }
}

u32 initBoneLookupEntry_03462bcc(u8* self, const u8* desc) {
    writeU32(self + 0x04u, readU32(desc + 0x00u));
    writeU32(self + 0x34u, readU32(desc + 0x08u));
    writeU32(self + 0x38u, readU32(desc + 0x0cu));

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = readU32(desc + 0x04u);
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x0398863cu, self + 0x10u, readPtr(self + 0x04u), keyStr.ptr());

    u8* holder = nullptr;
    u8* const modelOwner = readPtr(self + 0x04u);
    const s32 boneIdx = static_cast<s32>(readS16(self + 0x0cu));
    if (static_cast<u32>(boneIdx) < readU32(modelOwner + 0x1cu)) {
        holder = readPtr(readPtr(modelOwner + 0x24u) + boneIdx * 4u);
    }

    u8* modelObj = readPtr(holder);
    u8* const rtti = getGuardedRtti(0x10486344u, 0x10486b2cu, 0x102c8b44u);
    if (modelObj == nullptr || vcallAt<s32>(modelObj, 0x74u, 0x0cu, rtti) == 0) {
        modelObj = nullptr;
    }

    u8* const tableHeader = readPtr(readPtr(modelObj + 0x9cu));
    const s32 relOff = readS32(tableHeader + 0x14u);
    u8* const tableBase =
        (relOff != 0) ? (tableHeader + 0x14u + static_cast<std::ptrdiff_t>(relOff)) : nullptr;
    const s32 subIdx = static_cast<s32>(readS16(self + 0x0eu));
    writeU32(self + 0x08u, static_cast<u32>(readU16(tableBase + subIdx * 0x40 + 4)));
    return 1u;
}

u8* allocateNodeEntry_035120e8(u8* pool, u32 key) {
    u8* const item = callPtr(0x03511140u, key);
    if (item == nullptr) {
        return nullptr;
    }
    if (readS32(pool + 0x08u) < readS32(pool + 0x14u)) {
        u8* node = readPtr(pool + 0x0cu);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, pool, 8u);
            writeS32(pool + 0x08u, readS32(pool + 0x08u) + 1);
        } else {
            writePtr(pool + 0x0cu, readPtr(node));
            writeU32(node + 0x0cu, 0u);
            writeU32(node + 0x04u, 0u);
            writeU32(node + 0x00u, 0u);
            writeU32(node + 0x08u, 0u);
            callVoid(0x0308e7e8u, pool, node + 0x08u);
            writeS32(pool + 0x08u, readS32(pool + 0x08u) + 1);
        }
        if (node != nullptr) {
            writePtr(node + 0x00u, item);
            writeU32(node + 0x04u, 1u);
            u8* const observer = readPtr(pool + 0x18u);
            if (observer != nullptr) {
                vcallAt<void>(observer, 0x00u, 0x0cu, item);
            }
            return node;
        }
    }
    callVoid(0x03511abcu, item);
    return nullptr;
}

u32 queryActorLinkB_03396670(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x0339395cu);
}

u32 queryActorLinkC_03396c90(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03396ad4u);
}

u32 queryActorLinkD_033976b4(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x0339761cu);
}

u32 queryActorLinkE_03397cdc(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03394058u);
}

u32 queryActorLinkF_033980b4(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03398090u);
}

u32 queryActorLinkG_0339843c(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03398348u);
}

u32 queryActorLinkH_033988c0(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03398880u);
}

u32 queryActorLink54c_033ad754(const u8* self) {
    return queryActorHandleSimple(self + 0x54cu, 0x102ba314u, 0x033bb9e8u);
}

u32 queryActorLink610_033b0f84(const u8* self) {
    return queryActorHandleSimple(self + 0x610u, 0x102ba8c8u, 0x030e63ccu);
}

void handleActorSignal_0338b5cc(u8* mgr, s32 mode) {
    if (callS32(0x03458d44u, mgr) != 0) {
        return;
    }
    botw::GuestLocal<botw::be<u32>> flagLocal;
    *flagLocal.ptr() = 1u;
    u8* const entry = callPtr(0x03458d18u, mgr, flagLocal.ptr());
    if (entry == nullptr) {
        return;
    }
    u8* const actorPtr = readPtr(entry + 0x60u);
    u8* const rtti = getGuardedRtti(0x10485e9cu, 0x10486518u, 0x102b7118u);
    if (actorPtr != nullptr && vcallAt<s32>(actorPtr, 0x00u, 0x0cu, rtti) != 0 &&
        actorPtr != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> handleBuf;
        u8* const handle = handleBuf.ptr()->data();
        initZeroHandle(handle);
        callVoid(0x0312a6e4u, actorPtr, handle);
        if (readPtr(handle + 0x04u) != nullptr) {
            if (mode == 0) {
                callVoid(0x030e8e1cu, handle);
                callVoid(0x031f9d70u, handle, 2u);
                return;
            }
            if (mode == 1) {
                callVoid(0x030e8eb4u, handle);
            }
        }
        callVoid(0x031f9d70u, handle, 2u);
    }
}

} // namespace ksys

BOTW_EXPORT(0x03195b04, &ksys::updateLightOrShadowState_03195b04);
BOTW_EXPORT(0x033f8838, &ksys::bindShaderUniforms_033f8838);
BOTW_EXPORT(0x0388a298, &ksys::createTerrainResource_0388a298);
BOTW_EXPORT(0x038e1100, &ksys::insertHashBucketNode_038e1100);
BOTW_EXPORT(0x0372af20, &ksys::createParamWorkObj_0372af20);
BOTW_EXPORT(0x0394798c, &ksys::constructResourceLoader_0394798c);
BOTW_EXPORT(0x034a5b64, &ksys::constructPhysicsController_034a5b64);
BOTW_EXPORT(0x03585c80, &ksys::constructSceneObj_03585c80);
BOTW_EXPORT(0x031e3f04, &ksys::constructActorWork_031e3f04);
BOTW_EXPORT(0x0380d644, &ksys::constructRenderTargetConfig_0380d644);
BOTW_EXPORT(0x031c18b0, &ksys::constructAudioParamObj_031c18b0);
BOTW_EXPORT(0x0354e490, &ksys::constructEffectEmitter_0354e490);
BOTW_EXPORT(0x038ff9e0, &ksys::constructStageParamObj_038ff9e0);
BOTW_EXPORT(0x031f83c8, &ksys::tryAttachActorLink_031f83c8);
BOTW_EXPORT(0x033f0b00, &ksys::constructSevenParamsObj_033f0b00);
BOTW_EXPORT(0x0356bc80, &ksys::createDefaultArchiveTask_0356bc80);
BOTW_EXPORT(0x034fc5d0, &ksys::copyDescriptorAndInit_034fc5d0);
BOTW_EXPORT(0x03316c90, &ksys::applyActorSlotParams_03316c90);
BOTW_EXPORT(0x0339488c, &ksys::queryActorLinkA_0339488c);
BOTW_EXPORT(0x033b5cf0, &ksys::resetActorLinkAndNotify_033b5cf0);
BOTW_EXPORT(0x0328dfb4, &ksys::clearLinkedActorState_0328dfb4);
BOTW_EXPORT(0x032c651c, &ksys::resolveLockedActorHandle_032c651c);
BOTW_EXPORT(0x0312e758, &ksys::checkSubSystemReady_0312e758);
BOTW_EXPORT(0x038df774, &ksys::clearActorNameAndFlag_038df774);
BOTW_EXPORT(0x035340a8, &ksys::updateControllerTargetState_035340a8);
BOTW_EXPORT(0x037d9294, &ksys::releaseResourceSlot_037d9294);
BOTW_EXPORT(0x03462bcc, &ksys::initBoneLookupEntry_03462bcc);
BOTW_EXPORT(0x035120e8, &ksys::allocateNodeEntry_035120e8);
BOTW_EXPORT(0x03396670, &ksys::queryActorLinkB_03396670);
BOTW_EXPORT(0x03396c90, &ksys::queryActorLinkC_03396c90);
BOTW_EXPORT(0x033976b4, &ksys::queryActorLinkD_033976b4);
BOTW_EXPORT(0x03397cdc, &ksys::queryActorLinkE_03397cdc);
BOTW_EXPORT(0x033980b4, &ksys::queryActorLinkF_033980b4);
BOTW_EXPORT(0x0339843c, &ksys::queryActorLinkG_0339843c);
BOTW_EXPORT(0x033988c0, &ksys::queryActorLinkH_033988c0);
BOTW_EXPORT(0x033ad754, &ksys::queryActorLink54c_033ad754);
BOTW_EXPORT(0x033b0f84, &ksys::queryActorLink610_033b0f84);
BOTW_EXPORT(0x0338b5cc, &ksys::handleActorSignal_0338b5cc);
