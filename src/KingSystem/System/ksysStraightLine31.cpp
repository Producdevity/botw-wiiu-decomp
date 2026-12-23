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

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

template <std::size_t N> struct GuestFixedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<u32> capacity;
    std::array<u8, N> buffer;
};

[[maybe_unused]] constexpr u32 kOSGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;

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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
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

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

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

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline f64 u24ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val & 0x00ffffffu);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline void initUniformVec4Group(u8* self, u32 blockArg, u32 compCount) {
    u8* uniformBlock = self + 0x50u;
    callVoid(0x03a837f4u, uniformBlock, 3u, blockArg);
    callVoid(0x03a83d34u, uniformBlock, 6u, 6u, 0u, 1u);
    callVoid(0x03a83d34u, uniformBlock, 6u, compCount, 0u, 1u);
    callVoid(0x03a83d34u, uniformBlock, 6u, compCount, 0u, 1u);
    callVoid(0x03a83958u, uniformBlock, blockArg, 2u, 1u);
}

[[maybe_unused]] inline s32 computeWrappedGridIndex(f32 coord, const u8* gridState, u32 offsetOff,
                                                    u32 baseOff) {
    const f32 ratio = coord / readGuestF32(0x10339458u);
    s32 cell = static_cast<s32>(ratio);
    const f32 truncVal =
        static_cast<f32>(s32ToF64Sub(static_cast<u32>(cell), readGuestF64(0x10339430u)));
    if (truncVal != ratio && ratio < readGuestF32(0x10339300u)) {
        cell -= 1;
    }
    const s32 rel = cell - readS32(gridState + offsetOff) + readS32(gridState + baseOff) + 0x1d;
    return rel % 0x3b;
}

[[maybe_unused]] inline u32 queryWorldBoundVec(u8* self, u8* outVec, bool swapArgs) {
    botw::GuestLocal<std::array<u8, 0x0c>> vecA;
    botw::GuestLocal<std::array<u8, 0x0c>> vecB;
    const u32 dx = readGuestU32(0x10549dd0u);
    const u32 dy = readGuestU32(0x10549dd4u);
    const u32 dz = readGuestU32(0x10549dd8u);

    u8* ptrA = vecA.ptr()->data();
    u8* ptrB = vecB.ptr()->data();
    writeU32(ptrA + 0x00u, dx);
    writeU32(ptrA + 0x04u, dy);
    writeU32(ptrA + 0x08u, dz);
    writeU32(ptrB + 0x00u, dx);
    writeU32(ptrB + 0x04u, dy);
    writeU32(ptrB + 0x08u, dz);

    const u32 found =
        swapArgs ? callU32(0x030e1e64u, self, ptrB, ptrA) : callU32(0x030e1e64u, self, ptrA, ptrB);
    if (found == 0u) {
        return 0u;
    }

    writeF32(outVec + 0x08u, readF32(ptrA + 0x08u));
    writeF32(outVec + 0x04u, readF32(ptrA + 0x04u));
    writeF32(outVec + 0x00u, readF32(ptrA + 0x00u));
    return 1u;
}

[[maybe_unused]] inline u32 resolveAndReadEntry(u8* self, u8* outVal, u32 key, u32 resolveFnAddr,
                                                u32 readFnAddr) {
    botw::GuestLocal<std::array<u8, 0x0c>> entryBuf;
    callVoid(0x0396cf14u, entryBuf.ptr()->data());
    if (callS32(resolveFnAddr, self, entryBuf.ptr()->data(), key) == 0 ||
        callS32(readFnAddr, self, outVal, entryBuf.ptr()->data()) == 0) {
        return 0u;
    }
    return 1u;
}

} // namespace

namespace ksys {

u8* createTaskHandleNode_034b4944(u8* self, u8* parentArg, u32 argA, u32 argB, u32 argC,
                                  u8* contextKey) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x034b4888u, self, parentArg, 0u);
    writeU32(self + 0x44u, 1u);
    writeU32(self + 0x40u, 0x102cbe20u);

    u8* resolved = callPtr(0x03800f24u, readGuestPtr(0x1047c3d8u), contextKey);
    u8* bound = callPtr(0x034c97f0u, resolved, argA, argB, argC, 0u);
    writePtr(self + 0x04u, bound);
    return self;
}

void appendLockedListNode_034f6d98(u8* self, u8* entry) {
    callVoid(0x030bb668u, self + 0x2cu);
    if (readU32(entry + 0xd0u) != 0u) {
        callVoid(0x0308e7e8u, self + 0xb0u, entry + readS32(self + 0xbcu));
        writeS32(self + 0xb8u, readS32(self + 0xb8u) + 1);
        u8* tail = callPtr(0x034fa934u, self + 0xc0u, readPtr(self + 0xc0u), entry + 0xb8u);
        writePtr(self + 0xc0u, tail);
        writeU32(tail + 0x08u, 1u);
    }
    callVoid(0x030bb69cu, self + 0x2cu);
}

void initSystemTimingGlobals_035179c8() {
    writeGuestU32(0x10555c5cu, readGuestU32(0x102d51b4u));
    writeGuestU32(0x10555c60u, readGuestU32(0x102d51b8u));
    writeGuestU64(0x10555c48u, callU64(kOSGetSystemTimeAddr));
    writeGuestU32(0x10555c50u, 0u);
    writeGuestU32(0x10555c54u, 0u);
    writeGuestU32(0x10555c64u, 0x8004efu);
    writeGuestU32(0x10555c70u, 0u);
    writeGuestU32(0x10555c74u, 0u);
    writeGuestU32(0x10555c68u, readGuestU32(0x102d51bcu));
    writeGuestU32(0x10555c58u, 0u);
    writeGuestU32(0x10555c6cu, readGuestU32(0x102d51c0u));
}

u8* createAudioEffectNode_03531a00(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 0x08>> modeBuf;
    writeU32(self + 0x00u, 0u);
    writeU32(modeBuf.ptr()->data(), 3u);
    callVoid(0x03bb5df0u, self + 0x04u, modeBuf.ptr()->data(), readGuestF32(0x102d94f8u),
             readGuestF32(0x102d94fcu));
    writeU32(self + 0x34u, 0u);
    writeU8(self + 0x39u, 0u);
    writeU32(self + 0x28u, 0xffffffffu);
    writeU8(self + 0x38u, 1u);
    writeU32(self + 0x30u, readGuestU32(0x102d9520u));
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x2cu, 0xffffffffu);
    return self;
}

void dispatchSingleEntryArray_0359ccec(u8* self, u8* item, u32 extraArg) {
    botw::GuestLocal<std::array<u8, 0x0c>> arrayBuf;
    botw::GuestLocal<std::array<u8, 0x08>> scratchBuf;
    u8* arr = arrayBuf.ptr()->data();
    writeS32(arr + 0x00u, 0);
    writeS32(arr + 0x04u, 0);
    writeU32(arr + 0x08u, 0u);

    callVoid(0x0308ea24u, arr, 1u, scratchBuf.ptr()->data());
    const s32 count = readS32(arr + 0x00u);
    const s32 capacity = readS32(arr + 0x04u);
    if (item != nullptr && count < capacity) {
        u8* dataPtr = readPtr(arr + 0x08u);
        writePtr(dataPtr + count * 4, item);
        writeS32(arr + 0x00u, count + 1);
    }
    callVoid(0x0359cc8cu, self, arr, extraArg);
}

void registerModelSlotLocked_035a64ec(u8* self, u8* slotDesc) {
    callVoid(0x030bb668u, self);
    callVoid(0x030c078cu, self + 0x290u, slotDesc);
    callVoid(0x030c44ccu, self + 0x428u, slotDesc, self + 0x290u);

    botw::GuestLocal<std::array<u8, 0x10>> boundsBuf;
    u8* bounds = boundsBuf.ptr()->data();
    const u32 minBound = readGuestU32(0x102e906cu);
    const u32 maxBound = readGuestU32(0x102e9068u);
    writeU32(bounds + 0x00u, minBound);
    writeU32(bounds + 0x04u, minBound);
    writeU32(bounds + 0x08u, maxBound);
    writeU32(bounds + 0x0cu, maxBound);

    callVoid(0x03a76184u, self + 0x290u, slotDesc, 0u, 1u, bounds, 0u, readGuestF32(0x102e9158u));
    callVoid(0x030bb69cu, self);
}

void initDebugTimerGlobals_03628e6c() {
    writeGuestU64(0x10558970u, callU64(kOSGetSystemTimeAddr));
    writeGuestU32(0x1055897cu, 0u);
    writeGuestU32(0x10558978u, 0u);
    writeGuestU8(0x10558980u, 0x40u);
    writeGuestU8(0x10558982u, 0x40u);
    writeGuestU8(0x10558981u, 0x40u);
    writeGuestU8(0x10558983u, 0xffu);

    const u64 scaled = readGuestU64(0x1054ab18u) * 10ull;
    const u64 millis = callU64(0x04211df0u, scaled, 1000ull);
    writeGuestU64(0x10558968u, callU64(0x04211df0u, millis, 1000ull));
}

u32 resolveParamSlotValue_03701028(const u8* self, u8* outVal, u32 keyArg, const u8* pairVec) {
    u8* ctx = readPtr(self + 0x10u);
    u8* target = readPtr(ctx + 0x14u);
    if (target == nullptr) {
        return 0u;
    }
    if (((readU32(self + 0x04u) >> 14u) & 1u) == 1u) {
        writeU32(outVal, readGuestU32(0x1030a440u));
        return 2u;
    }

    botw::GuestLocal<std::array<u8, 0x08>> pairBuf;
    writeF32(pairBuf.ptr()->data() + 0x00u, readF32(pairVec + 0x00u));
    writeF32(pairBuf.ptr()->data() + 0x04u, readF32(pairVec + 0x04u));
    return callU32(0x0369c724u, outVal, keyArg, pairBuf.ptr()->data(), target, 1u);
}

void updateStateAndNotifyEvents_037dd3f0(u8* self, const u8* statePtr) {
    const u32 nextState = readU32(statePtr);
    if (readU32(self + 0x78u) == nextState) {
        return;
    }
    if (readPtr(self + 0x20u) != nullptr) {
        botw::GuestLocal<GuestSafeString> eventStr;
        eventStr->cstr = 0x1031e360u;
        eventStr->vtbl = kSafeStringVtblAddr;
        callVoid(0x0359a950u, readPtr(self + 0x20u), eventStr.ptr(), 0u);

        eventStr->cstr = 0x1031e370u;
        eventStr->vtbl = kSafeStringVtblAddr;
        callVoid(0x0359a950u, readPtr(self + 0x20u), eventStr.ptr(), 0u);
    }
    writeU32(self + 0x78u, nextState);
}

u32 lookupLockedMapEntry_037e7ee8(u8* self, u32 key) {
    u8* mutex = guestPtr(0x10580738u);
    callVoid(0x030bb668u, mutex);
    u8* node = callPtr(0x03790ff8u, self + 0x08u, readPtr(self + 0x08u), key);
    if (node == nullptr || toGuestAddr(node) + 0x1cu == 0u) {
        callVoid(0x030bb69cu, mutex);
        return 0u;
    }
    const u32 result = readU32(node + 0x1cu);
    callVoid(0x030bb69cu, mutex);
    return result;
}

void initUniformGroup44A_038b6e30(u8* self, u32 blockArg) {
    initUniformVec4Group(self, blockArg, 4u);
}

void initUniformGroup44B_038b8718(u8* self, u32 blockArg) {
    initUniformVec4Group(self, blockArg, 4u);
}

void initUniformGroup33_038b9998(u8* self, u32 blockArg) {
    initUniformVec4Group(self, blockArg, 3u);
}

s32 computeWrappedGridIndexX_03921610(f32 coordX, const u8* gridState) {
    return computeWrappedGridIndex(coordX, gridState, 0x12a50u, 0x12a48u);
}

s32 computeWrappedGridIndexZ_039216b0(f32 coordZ, const u8* gridState) {
    return computeWrappedGridIndex(coordZ, gridState, 0x12a54u, 0x12a4cu);
}

void bindBufferAndAllocateSpan_03971e84(u8* self, u8* allocArg) {
    botw::GuestLocal<std::array<u8, 0x38>> descBuf{};
    u8* desc = descBuf.ptr()->data();
    writeU32(desc + 0x00u, readU32(self + 0x0cu));
    writeU32(desc + 0x04u, 1u);
    writeU32(desc + 0x08u, 0u);
    writeU32(desc + 0x0cu, 0u);
    writeU32(desc + 0x30u, 0u);
    writeU8(desc + 0x34u, 0u);

    const u32 handle = callU32(0x03bf6f98u, desc);
    writeU32(desc + 0x30u, handle);
    writeU8(desc + 0x34u, 1u);

    const u32 byteSize = readU32(self + 0x1e0u);
    u8* mem = callPtr(0x039840dcu, allocArg, byteSize, 4u);
    callVoid(0x03bf705cu, self + 0x164u, desc, mem, byteSize);
    writeU32(self + 0x1e4u, callU32(0x03bf721cu, self + 0x164u));
}

void destroySoundInstance_0317c104(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x1028b4ecu);
    callVoid(0x0317bf7cu, self);
    callVoid(0x039883bcu, self + 0x174u, 2u);
    callVoid(0x0420cd64u, self + 0x24u, 4u, 0x54u, 0x0317fd38u, 0u, 0u);
    callVoid(0x0378da14u, self + 0x18u);
    callVoid(0x0317821cu, self + 0x04u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* createFloatParamNode_031a17dc(u8* self, const u8* valuePtr, const u8* name, const u8* label,
                                  u8* paramObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x10u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03acfe58u, self);
    writeU32(self + 0x08u, 0x1028ca2cu);

    botw::GuestLocal<GuestSafeString> metaStr;
    metaStr->cstr = 0x1028c938u;
    metaStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03acfdfcu, self, name, label, metaStr.ptr(), paramObj);
    writeF32(self + 0x0cu, readF32(valuePtr));
    return self;
}

u8* createPhysicsTaskNode_03270e40(u8* self, u8* parentArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x53cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03795650u, self, parentArg);
    writeU32(self + 0xe8u, 0x1029c1bcu);
    writeU32(self + 0x00u, 0x1029c65cu);
    writeU32(self + 0xf0u, 0x1029c66cu);
    writeU32(self + 0xecu, 0x1029c684u);
    writeU32(self + 0x10cu, 3u);
    writeU32(self + 0x7cu, 0u);
    writeU32(self + 0x80u, 0u);
    return self;
}

void initWorldEnvironmentGlobals_033de950() {
    writeGuestU32(0x10552ff0u, readGuestU32(0x102bd8fcu));
    writeGuestU32(0x10552ff4u, readGuestU32(0x102bd900u));
    writeGuestU32(0x10552ffcu, readGuestU32(0x102bd904u));
    writeGuestU32(0x10552ff8u, 0x8004efu);
    writeGuestU32(0x10553000u, readGuestU32(0x102bd3bcu));
    writeGuestU32(0x10553004u, readGuestU32(0x102bd3c0u));
    writeGuestU32(0x10553018u, readGuestU32(0x102bd3c8u));
    writeGuestU32(0x1055301cu, readGuestU32(0x102bd3c0u));
    writeGuestU32(0x10553020u, readGuestU32(0x102bd3c8u));
    writeGuestU32(0x10553008u, readGuestU32(0x102bd3c0u));
    writeGuestU32(0x10553024u, readGuestU32(0x102bd3c4u));
    writeGuestU32(0x10553028u, readGuestU32(0x102bd3c4u));
    writeGuestU32(0x10552fecu, 0u);
    writeGuestU32(0x1055302cu, readGuestU32(0x102bd3c4u));
}

void updateScaledTimerOutputs_03422478(const u8* self) {
    const u32 denom = readU32(self + 0x60u);
    if (denom == 0u) {
        u8* dst = readGuestPtr(0x10553b80u);
        writeF32(dst + 0x1814u, readF32(self + 0x64u));
        dst = readGuestPtr(0x10553b80u);
        writeF32(dst + 0x1818u, readF32(self + 0x68u));
        return;
    }

    const f64 bias = readGuestF64(0x102c3280u);
    const f32 numF = static_cast<f32>(s32ToF64Sub(denom - readU32(self + 0x5cu), bias));
    const f32 denF = static_cast<f32>(s32ToF64Sub(denom, bias));
    const f32 scale = numF / denF;

    u8* dst = readGuestPtr(0x10553b80u);
    writeF32(dst + 0x1814u, readF32(self + 0x64u) * scale);
    dst = readGuestPtr(0x10553b80u);
    writeF32(dst + 0x1818u, readF32(self + 0x68u) * scale);
}

u8* createNavMeshQuery_03491e88(u8* self, u8* val_1, u32 tagVal, u32 val_3, u32 val_4, u32 val_5,
                                u32 val_6) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x94u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x034930b4u, self, val_1, val_3, val_4, val_5, val_6);
    const f32 initFloat = readGuestF32(0x102ca0f0u);
    writeU32(self + 0x8cu, tagVal);
    writeF32(self + 0x90u, initFloat);
    writeU32(self + 0x10u, 0x102ca17cu);
    writeU32(self + 0x0cu, 0x102ca0f4u);
    return self;
}

u8* initAabbTriple_034a1664(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x38u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 dx = readGuestU32(0x10549dd0u);
    const u32 dy = readGuestU32(0x10549dd4u);
    const u32 dz = readGuestU32(0x10549dd8u);
    const f32 pad = readGuestF32(0x102cb090u);

    writeU32(self + 0x00u, dx);
    writeU32(self + 0x04u, dy);
    writeF32(self + 0x0cu, pad);
    writeU32(self + 0x08u, dz);

    writeU32(self + 0x10u, dx);
    writeU32(self + 0x14u, dy);
    writeF32(self + 0x1cu, pad);
    writeU32(self + 0x18u, dz);

    writeU32(self + 0x20u, dx);
    writeU32(self + 0x24u, dy);
    writeF32(self + 0x34u, pad);
    writeU32(self + 0x28u, dz);
    writeF32(self + 0x2cu, pad);
    writeF32(self + 0x30u, pad);
    return self;
}

bool tryPushLockedPtr_034a6cb4(u8* self, u8* item) {
    callVoid(0x030bb668u, self + 0x150u);
    const s32 cap = readS32(self + 0xa8u);
    const s32 count = readS32(self + 0xa4u);
    if (count < cap && count < cap) {
        u8* arrayPtr = readPtr(self + 0xacu);
        writePtr(arrayPtr + count * 4, item);
        writeS32(self + 0xa4u, readS32(self + 0xa4u) + 1);
    }
    callVoid(0x030bb69cu, self + 0x150u);
    return count < cap;
}

void syncEmptySlotFlag_034c34b8(u8* self) {
    botw::GuestLocal<GuestFixedSafeString<0x80>> strBuf;
    strBuf->cstr = toGuestAddr(strBuf->buffer.data());
    strBuf->vtbl = kFixedSafeStringVtblAddr;
    strBuf->capacity = 0x80u;
    callVoid(0x030b0fbcu, strBuf.ptr());
    strBuf->buffer[0] = readGuestU8(0x10263a00u);
    strBuf->vtbl = 0x102cc374u;

    const s32 res = callS32(0x03808884u, readPtr(self + 0x7cu), strBuf.ptr(), 1u);
    if (res == 0) {
        const u32 flags = readU32(self + 0x10u);
        if (((flags >> 14u) & 1u) != 1u) {
            writeU32(self + 0x10u, flags | 0x4000u);
        }
    }
}

u32 dispatchIndexedSlot_034e5d28(u8* self, u32 keyArg, u32 argA, u32 argB, u32 argC) {
    const s32 idx = callS32(0x034e5760u, self, keyArg);
    if (idx < 0 || callS32(0x034e589cu, self, idx, argA, argB, argC) == 0) {
        return 0u;
    }
    return 1u;
}

u32 invokeLockedNodeAction_03527574(u8* self, u32 key) {
    u8* mutex = self + 0x14u;
    callVoid(0x030bb668u, mutex);
    u8* node = callPtr(0x0352725cu, self, key);
    if (node == nullptr) {
        callVoid(0x030bb69cu, mutex);
        return 1u;
    }
    const u32 res = callU32(0x0354f048u, node + 0x04u);
    callVoid(0x030bb69cu, mutex);
    return res;
}

void copyGlobalVec3Slice_0352fcf8(u8* self) {
    const u8* baseA = callPtr(0x03519568u);
    writeU32(self + 0x38u, readU32(baseA + 0x24u));
    const u8* baseB = callPtr(0x03519568u);
    writeU32(self + 0x3cu, readU32(baseB + 0x28u));
    const u8* baseC = callPtr(0x03519568u);
    writeU32(self + 0x40u, readU32(baseC + 0x2cu));
}

void updateTerrainCellSample_035cf26c(u8* self, u8* sample) {
    const s32 cellX = callS32(0x035c9ba8u, readF32(sample + 0x00u));
    const s32 cellZ = callS32(0x035c9c2cu, readF32(sample + 0x08u));
    u8* cellPtr = readPtr(self + 0x04u) + cellX * 0xce0 + cellZ * 0x19c;
    callVoid(0x035c9e1cu, cellPtr, readU32(sample + 0x20u), sample, readF32(sample + 0x2cu));

    const u32 slotIdx = readU32(sample + 0x20u);
    u8* slotPtr = readPtr(self + 0x08u);
    if (slotIdx < 2u) {
        slotPtr += slotIdx * 4u;
    }
    callVoid(0x035d0150u, readPtr(slotPtr), sample, sample + 0x18u, sample + 0x0cu,
             readU32(sample + 0x24u), readU32(sample + 0x28u), readF32(sample + 0x2cu));
}

void initWorldBoundsGlobals_035d54c0() {
    const u32 gx = readGuestU32(0x10549dd0u);
    const u32 gy = readGuestU32(0x10549dd4u);
    const u32 gz = readGuestU32(0x10549dd8u);
    const u32 zero = readGuestU32(0x102ecf58u);
    const u32 one = readGuestU32(0x102ed148u);

    writeGuestU32(0x105581acu, readGuestU32(0x102ed150u));
    writeGuestU32(0x105581a8u, gz);
    writeGuestU32(0x105581a0u, gx);
    writeGuestU32(0x10558194u, gx);
    writeGuestU32(0x105581b0u, readGuestU32(0x102ed154u));
    writeGuestU32(0x1055819cu, gz);
    writeGuestU32(0x10558188u, zero);
    writeGuestU32(0x10558198u, gy);
    writeGuestU32(0x1055818cu, one);
    writeGuestU32(0x10558190u, zero);
    writeGuestU32(0x1055817cu, zero);
    writeGuestU32(0x10558180u, one);
    writeGuestU32(0x10558184u, readGuestU32(0x102ed14cu));
    writeGuestU32(0x105581b4u, readGuestU32(0x102ed158u));
    writeGuestU32(0x105581a4u, gy);
}

u32 getWorldBoundMin_035d91c8(u8* self, u8* outVec) {
    return queryWorldBoundVec(self, outVec, false);
}

u32 getWorldBoundMax_035d9318(u8* self, u8* outVec) {
    return queryWorldBoundVec(self, outVec, true);
}

u32 checkFlagAndThreshold_0365ecbc(const u8* self) {
    botw::GuestLocal<std::array<u8, 0x04>> flagBuf{};
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x10301854u;
    keyStr->vtbl = kSafeStringVtblAddr;

    u8* mgrBase = readGuestPtr(0x1046d5b0u);
    u8* mgrObj = readPtr(readPtr(mgrBase + 0x700u));
    callVoid(0x0320fa14u, mgrObj, flagBuf.ptr()->data(), keyStr.ptr(), readU8(mgrBase + 0x704u),
             1u);

    if (readU8(flagBuf.ptr()->data()) != 0u && readGuestF32(0x10301850u) < readF32(self + 0xa8u)) {
        return 1u;
    }
    return 0u;
}

u32 finalizeActorRequest_03715040(u8* self, u32 notifyFlag) {
    u8* target = readPtr(self + 0x0cu);
    if (target == nullptr) {
        return 0u;
    }
    if (notifyFlag != 0u) {
        callVoid(0x03714724u, self, target, 1u, readGuestF32(0x1030b0fcu));
    }
    callVoid(0x03714248u, self);
    writeU16(self + 0x28u, static_cast<u16>(readU16(self + 0x28u) | 8u));
    writeF32(readPtr(self + 0x00u) + 0x70u, readGuestF32(0x1030afe8u));
    callVoid(0x0371489cu, self);
    return 1u;
}

void unpackEncodedHorizOffset_037ce2a8(f32 scale, u8* outVec, const u8* packedPtr) {
    const f32 factor = readGuestF32(0x1031ca28u);
    const f64 bias = readGuestF64(0x1031ca10u);

    const u32 packedX = readU32(packedPtr);
    const u32 bucketX = (packedX >> 20u) & 0xff0u;
    const f32 mantissaX = static_cast<f32>(u24ToF64Sub(packedX, bias));
    const f32 valX = (readGuestF32(0x1026136cu + bucketX) * mantissaX * factor +
                      readGuestF32(0x10261368u + bucketX)) *
                     scale;
    writeF32(outVec + 0x00u, valX);

    const u32 packedZ = readU32(packedPtr);
    const u32 bucketZ = (packedZ >> 20u) & 0xff0u;
    const f32 mantissaZ = static_cast<f32>(u24ToF64Sub(packedZ, bias));
    const f32 valZ = (readGuestF32(0x10261374u + bucketZ) * mantissaZ * factor +
                      readGuestF32(0x10261370u + bucketZ)) *
                     scale;
    writeF32(outVec + 0x08u, valZ);
}

void selectActiveModeSlot_037dc16c(u8* self) {
    u8* pair = callPtr(0x03bb14c0u);
    if (pair == nullptr) {
        return;
    }
    if ((readU8(self + 0x80u) & 1u) != 1u) {
        writeU32(self + 0x7cu, readU32(pair + 0x08u));
        return;
    }
    writeU32(self + 0x7cu, readU32(pair + 0x04u));
}

void moveNodeToLockedList_037e39dc(u8* self, u8* node) {
    callVoid(0x030bb668u, self + 0x7cu);
    u8* prevList = readPtr(node + 0x0cu);
    if (prevList != nullptr) {
        writePtr(node + 0x0cu, nullptr);
        callVoid(0x0308e808u, node);
        writeS32(prevList + 0x08u, readS32(prevList + 0x08u) - 1);
    }
    writePtr(node + 0x0cu, self + 0x34u);
    callVoid(0x0308e7e8u, self + 0x34u, node);
    writeS32(self + 0x3cu, readS32(self + 0x3cu) + 1);
    callVoid(0x030bb69cu, self + 0x7cu);
}

u8* createSplineSampler_038155b4(u8* desc, u32 allocArg) {
    u8* mem = callPtr(0x0308e5a0u, 0x0cu, allocArg, 4u);
    u8* obj = nullptr;
    if (mem != nullptr) {
        obj = callPtr(0x03814e08u, mem);
    }
    botw::GuestLocal<std::array<u8, 0x08>> countBuf;
    writeU32(countBuf.ptr()->data() + 0x00u, static_cast<u32>(readU8(desc + 0x30u)));
    writeU32(countBuf.ptr()->data() + 0x04u, readU32(desc + 0x0cu));
    callVoid(0x038150c0u, obj, readU32(desc + 0x00u), allocArg, readU32(desc + 0x04u),
             readU32(desc + 0x08u), countBuf.ptr()->data() + 0x04u, desc + 0x10u, desc + 0x20u,
             readF32(desc + 0x28u), readF32(desc + 0x2cu));
    return obj;
}

f32 evalHermiteSegment_0381d510(f32 x, u32 unusedArg, const u8* keyA, const u8* keyB) {
    (void)unusedArg;
    const f32 x0 = readF32(keyA + 0x00u);
    const f32 x1 = readF32(keyB + 0x00u);
    const f32 y1 = readF32(keyB + 0x04u);
    if (x0 == x1) {
        return y1;
    }

    const f32 dx = x1 - x0;
    const f32 t = (x - x0) / dx;
    const f32 c0 = readGuestF32(0x10322f00u);
    const f32 twoT = t + t;
    const f32 c0t = c0 * t;
    const f32 c1 = readGuestF32(0x10322f04u);
    const f32 twoT2 = twoT * t;
    const f32 c1t = c1 * t;
    const f32 c0t2 = c0t * t;
    const f32 c1t2 = c1t * t;
    const f32 t2 = t * t;
    const f32 h01 = c1t2 * t + c0t2;
    const f32 t3 = t2 * t;
    const f32 h00Sub = twoT2 * t - c0t2;
    const f32 h10Base = (t3 - twoT2) + t;
    const f32 c2 = readGuestF32(0x10322d48u);
    const f32 y1Term = y1 * h01;
    const f32 h00 = h00Sub + c2;
    const f32 y0 = readF32(keyA + 0x04u);
    const f32 y0y1 = y0 * h00 + y1Term;
    const f32 h10 = h10Base * dx;
    const f32 m0 = readF32(keyA + 0x0cu);
    const f32 m0y0y1 = m0 * h10 + y0y1;
    const f32 h11 = (t3 - t2) * dx;
    const f32 m1 = readF32(keyB + 0x08u);
    return m1 * h11 + m0y0y1;
}

u32 readConfigEntryA0_0396c450(u8* self, u8* outVal, u32 key) {
    return resolveAndReadEntry(self, outVal, key, 0x0396c0c0u, 0x0396c42cu);
}

u32 readConfigEntryA1_0396c540(u8* self, u8* outVal, u32 key) {
    return resolveAndReadEntry(self, outVal, key, 0x0396c0c0u, 0x0396c4ecu);
}

u32 readConfigEntryA2_0396c600(u8* self, u8* outVal, u32 key) {
    return resolveAndReadEntry(self, outVal, key, 0x0396c0c0u, 0x0396c5dcu);
}

u32 readConfigEntryA3_0396c6c8(u8* self, u8* outVal, u32 key) {
    return resolveAndReadEntry(self, outVal, key, 0x0396c0c0u, 0x0396c69cu);
}

void setUniformColorAndFlush_03971de8(f32 r, f32 g, f32 b, f32 a, u8* self) {
    botw::GuestLocal<std::array<u8, 0x10>> colorBuf;
    u8* color = colorBuf.ptr()->data();
    writeF32(color + 0x00u, r);
    writeF32(color + 0x04u, g);
    writeF32(color + 0x08u, b);
    writeF32(color + 0x0cu, a);
    callVoid(0x03a83f6cu, self + 0x1b0u, readU32(self + 0x1b4u), 7u, color, 0u, 1u);

    botw::GuestLocal<std::array<u8, 0x0c>> viewBuf;
    u8* view = viewBuf.ptr()->data();
    const u32 size = readS32(self + 0x1bcu) * static_cast<s32>(readU8(self + 0x1d1u)) *
                         static_cast<s32>(readU16(self + 0x1d4u)) +
                     readS32(self + 0x1c8u);
    writeU32(view + 0x00u, readU32(self + 0x1c4u));
    writeS32(view + 0x04u, size);
    writeU32(view + 0x08u, readU32(self + 0x1ccu));
    callVoid(0x03a4d724u, view, readU32(self + 0x1b8u));
}

u32 loadActorMapPairParams_0314ed3c(u8* self, u8* paramReader) {
    const u32 res = callU32(0x0314eb80u, self, paramReader);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = readGuestU32(0x1046ccf4u);
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03420f1cu, paramReader, self + 0x58u, keyStr.ptr());

    keyStr->cstr = readGuestU32(0x1046ccf0u);
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03420f1cu, paramReader, self + 0x5cu, keyStr.ptr());
    return res;
}

void initActorTagHashes_0314f144() {
    writeGuestU32(0x1054b418u, 0u);
    writeGuestU32(0x1054b414u, readGuestU32(0x10286980u));
    writeGuestU32(0x1054b41cu, callU32(0x030c5c8cu, guestPtr(0x10286a60u), 5u));
    writeGuestU32(0x1054b420u, callU32(0x030c5c8cu, guestPtr(0x10286a70u), 0x0bu));
    writeGuestU32(0x1054b428u, callU32(0x030c5c8cu, guestPtr(0x10286a68u), 5u));
    writeGuestU32(0x1054b424u, callU32(0x030c5c8cu, guestPtr(0x10286a7cu), 0x0bu));
}

u8* selectIndexedSlotPtr_0315bea4(u8* self, u8* tagKey) {
    const s32 side = callS32(0x030ffab8u, tagKey);
    u8* basePtr = self + 0x8cu + (side != 0 ? 1u : 0u) * 0x0cu;
    const u32 idx = callU32(0x030ffa88u, tagKey);
    if (idx < 3u) {
        return basePtr + idx * 4u;
    }
    return basePtr;
}

u32 lookupSoundParamEntry_0317a5cc(u8* self, u32 keyCstr) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = keyCstr;
    keyStr->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<std::array<u8, 0x08>> queryBuf;
    writeU32(queryBuf.ptr()->data() + 0x04u, callU32(0x0318040cu, keyStr.ptr()));
    writeU32(queryBuf.ptr()->data() + 0x00u, 0u);

    u8* node = callPtr(0x0317b3ccu, self + 0x84u, readPtr(self + 0x84u), queryBuf.ptr()->data());
    if (node == nullptr) {
        return 0u;
    }
    return readU32(node + 0x0cu);
}

} // namespace ksys

BOTW_EXPORT(0x034b4944, &ksys::createTaskHandleNode_034b4944);
BOTW_EXPORT(0x034f6d98, &ksys::appendLockedListNode_034f6d98);
BOTW_EXPORT(0x035179c8, &ksys::initSystemTimingGlobals_035179c8);
BOTW_EXPORT(0x03531a00, &ksys::createAudioEffectNode_03531a00);
BOTW_EXPORT(0x0359ccec, &ksys::dispatchSingleEntryArray_0359ccec);
BOTW_EXPORT(0x035a64ec, &ksys::registerModelSlotLocked_035a64ec);
BOTW_EXPORT(0x03628e6c, &ksys::initDebugTimerGlobals_03628e6c);
BOTW_EXPORT(0x03701028, &ksys::resolveParamSlotValue_03701028);
BOTW_EXPORT(0x037dd3f0, &ksys::updateStateAndNotifyEvents_037dd3f0);
BOTW_EXPORT(0x037e7ee8, &ksys::lookupLockedMapEntry_037e7ee8);
BOTW_EXPORT(0x038b6e30, &ksys::initUniformGroup44A_038b6e30);
BOTW_EXPORT(0x038b8718, &ksys::initUniformGroup44B_038b8718);
BOTW_EXPORT(0x038b9998, &ksys::initUniformGroup33_038b9998);
BOTW_EXPORT(0x03921610, &ksys::computeWrappedGridIndexX_03921610);
BOTW_EXPORT(0x039216b0, &ksys::computeWrappedGridIndexZ_039216b0);
BOTW_EXPORT(0x03971e84, &ksys::bindBufferAndAllocateSpan_03971e84);
BOTW_EXPORT(0x0317c104, &ksys::destroySoundInstance_0317c104);
BOTW_EXPORT(0x031a17dc, &ksys::createFloatParamNode_031a17dc);
BOTW_EXPORT(0x03270e40, &ksys::createPhysicsTaskNode_03270e40);
BOTW_EXPORT(0x033de950, &ksys::initWorldEnvironmentGlobals_033de950);
BOTW_EXPORT(0x03422478, &ksys::updateScaledTimerOutputs_03422478);
BOTW_EXPORT(0x03491e88, &ksys::createNavMeshQuery_03491e88);
BOTW_EXPORT(0x034a1664, &ksys::initAabbTriple_034a1664);
BOTW_EXPORT(0x034a6cb4, &ksys::tryPushLockedPtr_034a6cb4);
BOTW_EXPORT(0x034c34b8, &ksys::syncEmptySlotFlag_034c34b8);
BOTW_EXPORT(0x034e5d28, &ksys::dispatchIndexedSlot_034e5d28);
BOTW_EXPORT(0x03527574, &ksys::invokeLockedNodeAction_03527574);
BOTW_EXPORT(0x0352fcf8, &ksys::copyGlobalVec3Slice_0352fcf8);
BOTW_EXPORT(0x035cf26c, &ksys::updateTerrainCellSample_035cf26c);
BOTW_EXPORT(0x035d54c0, &ksys::initWorldBoundsGlobals_035d54c0);
BOTW_EXPORT(0x035d91c8, &ksys::getWorldBoundMin_035d91c8);
BOTW_EXPORT(0x035d9318, &ksys::getWorldBoundMax_035d9318);
BOTW_EXPORT(0x0365ecbc, &ksys::checkFlagAndThreshold_0365ecbc);
BOTW_EXPORT(0x03715040, &ksys::finalizeActorRequest_03715040);
BOTW_EXPORT(0x037ce2a8, &ksys::unpackEncodedHorizOffset_037ce2a8);
BOTW_EXPORT(0x037dc16c, &ksys::selectActiveModeSlot_037dc16c);
BOTW_EXPORT(0x037e39dc, &ksys::moveNodeToLockedList_037e39dc);
BOTW_EXPORT(0x038155b4, &ksys::createSplineSampler_038155b4);
BOTW_EXPORT(0x0381d510, &ksys::evalHermiteSegment_0381d510);
BOTW_EXPORT(0x0396c450, &ksys::readConfigEntryA0_0396c450);
BOTW_EXPORT(0x0396c540, &ksys::readConfigEntryA1_0396c540);
BOTW_EXPORT(0x0396c600, &ksys::readConfigEntryA2_0396c600);
BOTW_EXPORT(0x0396c6c8, &ksys::readConfigEntryA3_0396c6c8);
BOTW_EXPORT(0x03971de8, &ksys::setUniformColorAndFlush_03971de8);
BOTW_EXPORT(0x0314ed3c, &ksys::loadActorMapPairParams_0314ed3c);
BOTW_EXPORT(0x0314f144, &ksys::initActorTagHashes_0314f144);
BOTW_EXPORT(0x0315bea4, &ksys::selectIndexedSlotPtr_0315bea4);
BOTW_EXPORT(0x0317a5cc, &ksys::lookupSoundParamEntry_0317a5cc);
