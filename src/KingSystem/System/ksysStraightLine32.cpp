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

[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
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

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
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

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

template <typename... Args> [[maybe_unused]] inline u8 callU8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline f64 u24ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val & 0x00ffffffu);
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

[[maybe_unused]] inline u8* findLockedEntryPayload(u8* self, u32 key, u32 lookupFnAddr) {
    u8* mutex = self + 0x04u;
    callVoid(0x030bb668u, mutex);
    u8* entry = callPtr(lookupFnAddr, self, key);
    if (entry == nullptr) {
        callVoid(0x030bb69cu, mutex);
        return nullptr;
    }
    callVoid(0x030bb69cu, mutex);
    return entry + 0x28u;
}

[[maybe_unused]] inline void dispatchThreeTransforms(const u8* self, const u8* matA, const u8* matB,
                                                     const u8* matC, u32 ctorAddr, u32 submitAddr) {
    botw::GuestLocal<std::array<u8, 0x40>> xformA;
    botw::GuestLocal<std::array<u8, 0x40>> xformB;
    botw::GuestLocal<std::array<u8, 0x40>> xformC;

    callVoid(ctorAddr, xformA.ptr()->data(), matA);
    callVoid(ctorAddr, xformB.ptr()->data(), matB);
    callVoid(ctorAddr, xformC.ptr()->data(), matC);
    callVoid(submitAddr, readPtr(self + 0x7cu), xformA.ptr()->data(), xformB.ptr()->data(),
             xformC.ptr()->data());
}

[[maybe_unused]] inline void cleanupAudioStreams(u8* self, u32 stopFnAddr) {
    callVoid(stopFnAddr, readPtr(self + 0x4889a8u));
    callVoid(0x038e9facu, self + 0x488a24u);
    u8* stream = readPtr(self + 0x4889fcu);
    if (stream != nullptr) {
        callVoid(0x038e3dacu, readPtr(self + 0x4889f4u), 0u, 0u);
        callVoid(0x038e3dacu, stream, 0u, 0u);
        callVoid(0x038e1d78u, readPtr(self + 0x4889fcu));
        writeU32(self + 0x4889fcu, 0u);
        callVoid(0x0308e6d4u, readPtr(self + 0x4889f8u));
        writeU32(self + 0x4889f8u, 0u);
        callVoid(0x0308e6d4u, readPtr(self + 0x488a00u));
        writeU32(self + 0x488a00u, 0u);
    }
}

[[maybe_unused]] inline f32 readCoreSlotDeltaTime() {
    u8* sys = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slotPtr = sys + 0xc0u;
    if (slotIdx < 3u) {
        slotPtr += slotIdx * 4u;
    }
    return readF32(readPtr(slotPtr));
}

} // namespace

namespace ksys {

u32 syncTerrainGridCell_03561608(u8* self, u8* outDirty) {
    if (readU8(self + 0x666cu) != 0u) {
        const u64 delta = callU64(0x03561538u, self);
        writeU64(self + 0x1120u, delta);
        writeU8(outDirty, 0u);
        if (callS32(0x035613d4u, self, outDirty) == 0) {
            return 0u;
        }
    }
    return 1u;
}

void updateEmitterTick_03586a74(u8* self) {
    u8* handle = readPtr(self + 0x14u);
    callVoid(0x03b9f39cu, handle);
    callVoid(0x03b9f3f4u, handle);
    callVoid(0x035863acu, self);
    callVoid(0x035867b0u, self);
    if ((readU8(self + 0x18cu) & 1u) != 0u) {
        callVoid(0x03586878u, self);
        writeU8(self + 0x18cu, static_cast<u8>(readU8(self + 0x18cu) & 0xfeu));
    }
    const u32 countdown = readU32(self + 0x60u);
    if (countdown != 0u) {
        writeU32(self + 0x60u, countdown - 1u);
    }
    callVoid(0x03571ca0u, self + 0x178u);
    callVoid(0x03571e28u, self + 0x180u);
}

void stepSequenceEntry_035eee10(u8* self) {
    if (readU32(self + 0x1c0u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x04>> foundBuf;
        writeU8(foundBuf.ptr()->data(), 0u);
        callVoid(0x03a30730u, readPtr(self + 0x18u), guestPtr(0x102f3834u), self + 0x1c0u,
                 foundBuf.ptr()->data(), readU32(self + 0x3e4u), 1u);
        callVoid(0x03a3fd18u, self);
        if (readU8(foundBuf.ptr()->data()) != 0u) {
            writeU32(self + 0x3e4u, readU32(self + 0x3e4u) + 1u);
            return;
        }
        writeU32(self + 0x3e4u, 0xffffffffu);
    }
}

u32 releaseRefCountedLocked_035f8efc(u8* self) {
    u8* mutex = self + 0x70u;
    callVoid(0x030bb668u, mutex);
    const s32 count = readS32(self + 0x6cu) - 1;
    writeS32(self + 0x6cu, count);
    if (count < 0) {
        callVoid(0x030bb69cu, mutex);
    } else {
        if (count > 0) {
            callVoid(0x030bb69cu, mutex);
            return 0u;
        }
        callVoid(0x035f8cb4u, self, self + 0x40u);
        callVoid(0x030bb69cu, mutex);
    }
    return 1u;
}

u32 queryBoneEffectActive_0369e33c(u32 boneKey, u32 effectKey, u8* owner) {
    if (readU32(owner + 0x04u) == 0u || (readU32(readGuestPtr(0x1047bf14u) + 0x944u) & 6u) != 6u) {
        return 0u;
    }
    u8* pose = callPtr(0x036b6824u, owner);
    return callU32(0x0369db48u, readGuestF32(0x10304650u), boneKey, effectKey, pose + 0x18u, pose);
}

void bindConstantBuffers_036d25fc(const u8* holder, u8* dst, const u8* src) {
    const u8* entry = readPtr(holder);
    u8* bufPtr0 = readPtr(entry + 0x4cu);
    if (readU32(entry + 0x48u) > 1u) {
        bufPtr0 += 0x0cu;
    }
    callVoid(0x03a833ecu, dst + 0x34u, readU32(src + 0x20u), bufPtr0, 1u, 0u);

    const u8* entry1 = readPtr(holder);
    u8* bufPtr1 = readPtr(entry1 + 0x4cu);
    if (readU32(entry1 + 0x48u) > 2u) {
        bufPtr1 += 0x18u;
    }
    callVoid(0x03a833ecu, dst + 0x1b0u, readU32(src + 0x20u), bufPtr1, 2u, 0u);
}

void loadNamedSoundParams_036ebc98(u8* self, u8* paramReader) {
    writeU32(self + 0x5fcu, callU32(0x036eac98u, paramReader, guestPtr(0x10308ac0u)));
    writeU32(self + 0x600u, callU32(0x036eac98u, paramReader, guestPtr(0x10308ac8u)));
    writeU32(self + 0x604u, callU32(0x036eac98u, paramReader, guestPtr(0x10308ad0u)));
    writeU32(self + 0x608u, callU32(0x036eac98u, paramReader, guestPtr(0x10308adcu)));
    writeU32(self + 0x60cu, callU32(0x036eac98u, paramReader, guestPtr(0x10308ae8u)));
}

u32 evalTrackChannel_03700c30(const u8* self, u8* outVal, const u8* rangePair) {
    u8* target = readPtr(readPtr(self + 0x10u) + 0x14u);
    if (target == nullptr) {
        return 0u;
    }
    if (((readU32(self + 0x04u) >> 14u) & 1u) == 1u) {
        writeF32(outVal, readGuestF32(0x1030a440u));
        return 2u;
    }
    botw::GuestLocal<std::array<u8, 0x08>> pairBuf;
    u8* pair = pairBuf.ptr()->data();
    writeF32(pair + 0x00u, readF32(rangePair + 0x00u));
    writeF32(pair + 0x04u, readF32(rangePair + 0x04u));
    return callU32(0x03699a8cu, outVal, pair, target, 1u);
}

void enqueueLockedListNode_037d91fc(u8* self, u8* node) {
    u8* mutex = self + 0x44u;
    callVoid(0x030bb668u, mutex);
    const u32 idx = callU32(0x037d91ecu, self);
    u8* listPtr = self + 0x100u;
    if (idx < 2u) {
        listPtr += idx * 0x10u;
    }
    callVoid(0x0308e7e8u, listPtr, node + readU32(listPtr + 0x0cu));
    writeU32(listPtr + 0x08u, readU32(listPtr + 0x08u) + 1u);
    callVoid(0x03626ff0u, self + 0x80u);
    callVoid(0x030bb69cu, mutex);
}

void resetAndUnregisterNode_039001dc(u8* self) {
    const f32 defaultVal = readGuestF32(0x10336e2cu);
    writeU8(self + 0xd6u, 0u);
    writeF32(self + 0xccu, defaultVal);
    writeU8(self + 0xd5u, 0u);
    writeU8(readPtr(self + 0x50u), readGuestU8(0x10263a00u));
    if (callS32(0x038fffccu, self, self + 0x04u, readU8(self + 0xd4u)) != 0) {
        callVoid(0x03900198u, readPtr(readGuestPtr(0x1047c390u) + 0x30u) + 0xa0u, self);
        if (callS32(0x037e6128u, self + 0x9cu) != 0) {
            writeU32(self + 0x00u, 0u);
        }
    }
}

void dispatchIndexedChannelA_03947164(const u8* self, u32 key, u32 argA, u32 argB, u32 channelKey) {
    botw::GuestLocal<std::array<u8, 0x04>> idxBuf;
    if (callS32(0x039466a8u, self, idxBuf.ptr()->data(), key, channelKey) != 0) {
        const u32 idx = readU32(idxBuf.ptr()->data());
        u8* ptrSlot = readPtr(self + 0x08u);
        if (idx < readU32(self + 0x04u)) {
            ptrSlot += idx * 4u;
        }
        const u32 subVal = callU32(0x0394670cu, self, channelKey, idx);
        callVoid(0x03719028u, readPtr(ptrSlot), key, argA, argB, idx, subVal);
    }
}

void dispatchIndexedChannelB_0394771c(const u8* self, u32 key, u32 channelKey) {
    botw::GuestLocal<std::array<u8, 0x04>> idxBuf;
    if (callS32(0x039466a8u, self, idxBuf.ptr()->data(), key, channelKey) != 0) {
        const u32 idx = readU32(idxBuf.ptr()->data());
        u8* ptrSlot = readPtr(self + 0x08u);
        if (idx < readU32(self + 0x04u)) {
            ptrSlot += idx * 4u;
        }
        const u32 subVal = callU32(0x0394670cu, self, channelKey, idx);
        callVoid(0x03719700u, readPtr(ptrSlot), key, subVal);
    }
}

void syncRailSampleOffset_031530f4(u8* context, u8* self) {
    const u8* railInfo = callPtr(0x03153054u, context, self);
    if (railInfo == nullptr || callS32(0x033a5e98u, railInfo) == 0) {
        writeF32(self + 0x348u, readGuestF32(0x10287314u));
        callVoid(0x0379a848u, self, 1u);
        return;
    }
    const s32 index = fctiwz(static_cast<f64>(readF32(railInfo + 0x38u)));
    const f32 dist = callF32(0x033aa804u, readPtr(railInfo + 0x1cu), index);
    writeF32(self + 0x348u, dist);
    callVoid(0x0379a848u, self, 1u);
}

u8* initBoundsRecord_03168dd8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
    }
    if (self != nullptr) {
        const u32 dx = readGuestU32(0x10549dd0u);
        const u32 dy = readGuestU32(0x10549dd4u);
        const u32 dz = readGuestU32(0x10549dd8u);
        writeU32(self + 0x00u, dx);
        writeU32(self + 0x04u, dy);
        writeU32(self + 0x08u, dz);
        writeU32(self + 0x0cu, dx);
        writeU32(self + 0x10u, dy);
        writeU32(self + 0x14u, dz);
        writeU32(self + 0x18u, dx);
        writeU32(self + 0x1cu, dy);
        writeF32(self + 0x24u, readGuestF32(0x10289710u));
        writeU32(self + 0x20u, dz);
        writeU32(self + 0x28u, 0xffffffffu);
    }
    return self;
}

void initTimingStateGlobals_0317fa4c() {
    writeGuestU32(0x1054b7c8u, readGuestU32(0x1028b4e4u));
    writeGuestU32(0x1054b7d0u, 0x008004efu);
    writeGuestU32(0x1054b7c4u, 0u);
    writeGuestU32(0x1054b7ccu, readGuestU32(0x1028b4e8u));
    writeGuestU64(0x1054b7b0u, callU64(kOSGetSystemTimeAddr));
    writeGuestU64(0x1054b7b8u, 0ull);
    writeGuestU8(0x1054b7d4u, 2u);
    writeGuestU32(0x1054b7c0u, 0x240u);
}

void resetChannelArrayAndApply_0320b60c(u8* self, u32 value) {
    for (u32 off = 4u; off <= 0x64u; off += 0x0cu) {
        callVoid(0x0320aad4u, self + off);
    }
    callVoid(0x0320aeacu, self, value);
    callVoid(0x0320b4b0u, self);
    writeU32(self + 0x1bcu, value);
}

void updateStateBitflag_032545b8(u8* self, u32 arg) {
    callVoid(0x0325420cu, self, arg);
    const s32 active = callS32(0x0325378cu, self, arg);
    if (((readU8(self + 0x80u) >> 2u) & 1u) != 0u) {
        const u8 prev = readU8(self + 0xaecu);
        if (active != 0) {
            writeU8(self + 0xaecu, static_cast<u8>(prev | 8u));
            return;
        }
        writeU8(self + 0xaecu, static_cast<u8>(prev & 0xf7u));
    }
}

u8* initPhysicsController_03281924(u8* self, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x578u);
    }
    if (self != nullptr) {
        callVoid(0x03282c50u, self, arg);
        writeU32(self + 0xe8u, 0x1029f80cu);
        writeU32(self + 0xf0u, 0x1029fcecu);
        writeU32(self + 0x00u, 0x1029fcdcu);
        writeU32(self + 0xecu, 0x1029fd04u);
        writeU32(self + 0x574u, 0u);
        writeU32(self + 0x570u, 0u);
    }
    return self;
}

u32 tryBuildShapeTransform_03284194(u32 unusedArg, u8* shapeObj, u8* outTransform) {
    (void)unusedArg;
    u8* found = callPtr(0x030e1b88u, shapeObj);
    if (found == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x0c>> vecABuf;
    botw::GuestLocal<std::array<u8, 0x0c>> vecBBuf;
    u8* vecA = vecABuf.ptr()->data();
    u8* vecB = vecBBuf.ptr()->data();
    callVoid(0x031380f0u, vecA, found);
    writeU32(vecB + 0x00u, readU32(found + 0x38u));
    writeU32(vecB + 0x04u, readU32(found + 0x3cu));
    writeU32(vecB + 0x08u, readU32(found + 0x40u));
    callVoid(0x02000afcu, outTransform, vecA, vecB);
    return 1u;
}

u32 buildShapeTransformWithFallback_03284228(u32 unusedArg, u8* shapeObj, u8* outTransform) {
    if (readU32(shapeObj + 0x04u) == 0u) {
        return 0u;
    }
    if (tryBuildShapeTransform_03284194(unusedArg, shapeObj, outTransform) == 0u) {
        callVoid(0x030e30f8u, shapeObj, outTransform);
    }
    return 1u;
}

u8* findEntryPayloadA_032a12a0(u8* self, u32 key) {
    return findLockedEntryPayload(self, key, 0x032a0f48u);
}

u8* findEntryPayloadB_032a1b6c(u8* self, u32 key) {
    return findLockedEntryPayload(self, key, 0x032a1a80u);
}

void applyDeadzoneCurve_03309320(f32 input, const u8* params, u8* outState) {
    const f32 deadzone = readF32(params + 0x00u);
    const f32 exponent = readF32(params + 0x04u);
    if (input < -deadzone) {
        const f32 denom = deadzone + readGuestF32(0x102adebcu);
        const f32 norm = (input + deadzone) / denom;
        const f32 shaped = callF32(0x0421067cu, norm, exponent);
        writeF32(outState + 0x1d0u, -shaped);
        return;
    }
    f32 result = readGuestF32(0x102ade64u);
    if (deadzone < input) {
        const f32 denom = readGuestF32(0x102adec0u) - deadzone;
        const f32 norm = (input - deadzone) / denom;
        result = callF32(0x0421067cu, norm, exponent);
    }
    writeF32(outState + 0x1d0u, result);
}

u32 formatTempLabel_033a2cbc(const u8* strObj) {
    if (strObj == nullptr) {
        return 0u;
    }
    botw::GuestLocal<GuestFixedSafeString<0x200>> labelStr;
    labelStr->cstr = toGuestAddr(labelStr->buffer.data());
    labelStr->vtbl = kFixedSafeStringVtblAddr;
    labelStr->capacity = 0x200u;
    callVoid(0x030b0fbcu, labelStr.ptr());
    labelStr->buffer[0] = readGuestU8(0x10263a00u);
    labelStr->vtbl = 0x102b93bcu;
    callVoid(0x037c6c1cu, labelStr.ptr(), strObj);
    return 1u;
}

void pushPendingSignal_03424ca0(const u8* self) {
    u8* mgr = readPtr(self + 0x18u);
    if (mgr != nullptr) {
        writeU16(mgr + 0x120u, static_cast<u16>(readU16(mgr + 0x120u) | 0x800u));
        u8* mutex = mgr + 0x98u;
        callVoid(0x030bb668u, mutex);
        const s32 cur = readS32(mgr + 0x118u);
        const s32 next = cur + 1;
        writeS32(mgr + 0x118u, next % 16);
        u8* slotPtr = mgr + 0xd4u;
        if (static_cast<u32>(cur) < 16u) {
            slotPtr += static_cast<u32>(cur) * 4u;
        }
        writeU32(slotPtr, 1u);
        callVoid(0x030bb69cu, mutex);
    }
}

void renderMeshSubPass_03436170(u8* passCtx, u8* meshObj, u32 layerIdx, u32 viewMask, u32 drawFlags,
                                const u8* materialInfo, u32 shaderKey, const u8* slotInfo,
                                u32 stageMode, u32 cmdList) {
    if (readU32(materialInfo + 0x240u) == 0u) {
        callVoid(0x03432754u, passCtx, meshObj, readU32(slotInfo), readU32(meshObj + 0xa4u),
                 materialInfo, viewMask, drawFlags, cmdList);
    }
    callVoid(0x03436000u, passCtx, meshObj, layerIdx, stageMode, materialInfo, shaderKey, cmdList);
}

void dispatchRenderStages_03437c7c(u8* passCtx, u8* meshObj, u32 layerIdx, u32 viewMask,
                                   u32 cmdList) {
    callVoid(0x034362d8u, passCtx, meshObj, viewMask, cmdList);
    callVoid(0x0343677cu, passCtx, meshObj, viewMask, cmdList);
    callVoid(0x03436c34u, passCtx, meshObj, layerIdx, viewMask, cmdList);
    callVoid(0x034375ecu, passCtx, meshObj, viewMask, cmdList);
    callVoid(0x03437b3cu, passCtx, meshObj, cmdList);
}

void submitTransformTripleA_0345b054(const u8* self, const u8* matA, const u8* matB,
                                     const u8* matC) {
    dispatchThreeTransforms(self, matA, matB, matC, 0x0345a664u, 0x0345ae3cu);
}

void submitTransformTripleB_0345cb54(const u8* self, const u8* matA, const u8* matB,
                                     const u8* matC) {
    dispatchThreeTransforms(self, matA, matB, matC, 0x0345c390u, 0x0405c63cu);
}

void setResolvedMaskBit_034c9b4c(u8* self, const u8* keyPtr) {
    botw::GuestLocal<std::array<u8, 0x0c>> keyBuf;
    u8* keys = keyBuf.ptr()->data();
    const u32 key = readU32(keyPtr);
    writeU32(keys + 0x00u, key);
    const u32 idx = callU32(0x0332ebe4u, keys + 0x00u);
    writeU32(keys + 0x04u, key);
    if (callS32(0x034c9b08u, self, idx, keys + 0x04u) != 0) {
        writeU32(keys + 0x08u, key);
        const u32 mask = callU32(0x0332ec0cu, keys + 0x08u);
        u8* wordPtr = self + 0x48u;
        if (idx < 2u) {
            wordPtr += idx * 4u;
        }
        writeU32(wordPtr, readU32(wordPtr) | mask);
    }
}

void reparentLockedListNode_034cc628(u8* self, u8* node) {
    u8* mutex = self + 0x04u;
    callVoid(0x030bb668u, mutex);
    u8* prevList = readPtr(node + 0xa4u);
    writeU32(node + 0x88u, 0u);
    if (prevList != nullptr) {
        writeU32(node + 0xa4u, 0u);
        callVoid(0x0308e808u, node + 0x98u);
        writeU32(prevList + 0x08u, readU32(prevList + 0x08u) - 1u);
    }
    u8* listPtr = self + 0x4cu;
    writePtr(node + 0xa4u, listPtr);
    callVoid(0x0308e7e8u, listPtr, node + 0x98u);
    writeU32(self + 0x54u, readU32(self + 0x54u) + 1u);
    callVoid(0x030bb69cu, mutex);
}

void registerDefaultSlots_03514f08(u8* self, u32 arg) {
    u8* target = self + 0x04u;
    callVoid(0x03511d6cu, target, 3u, arg);
    writePtr(self + 0x1cu, self + 0x68u);

    botw::GuestLocal<std::array<u8, 0x0c>> idBuf;
    u8* ids = idBuf.ptr()->data();
    writeU32(ids + 0x00u, 0x14u);
    callVoid(0x03512208u, target, ids + 0x00u, arg);
    writeU32(ids + 0x04u, 0x13u);
    callVoid(0x03512208u, target, ids + 0x04u, arg);
    writeU32(ids + 0x08u, 0x12u);
    callVoid(0x03512208u, target, ids + 0x08u, arg);
}

void initParameterTableA_0351b218() {
    writeGuestU32(0x10555cd8u, kSafeStringVtblAddr);
    writeGuestU32(0x10555cd4u, 0x102d5b30u);
    writeGuestU32(0x10555ce8u, readGuestU32(0x102d5b18u));
    writeGuestU32(0x10555cecu, readGuestU32(0x102d5b1cu));
    writeGuestU32(0x10555cf4u, readGuestU32(0x102d5b20u));
    writeGuestU32(0x10555ce0u, kSafeStringVtblAddr);
    writeGuestU32(0x10555cf8u, readGuestU32(0x102d5b24u));
    writeGuestU32(0x10555cf0u, 0x008004efu);
    writeGuestU32(0x10555cdcu, 0x102d5b28u);
    writeGuestU32(0x10555ce4u, 0u);
}

void evaluateRandomThreshold_0352d7c4(const u8* self) {
    const u32 rngVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 unit = std::bit_cast<f32>((rngVal >> 9u) | 0x3f800000u) - readGuestF32(0x102d8afcu);
    const f32 sample = unit * readGuestF32(0x102d8b24u);
    const f32 threshold = readF32(readPtr(self + 0x10u) + 0x0cu);
    botw::GuestLocal<std::array<u8, 0x04>> resultBuf;
    if (sample < threshold) {
        writeU32(resultBuf.ptr()->data(), 0u);
    } else {
        writeU32(resultBuf.ptr()->data(), 1u);
    }
    callVoid(0x0352ce04u, readPtr(self + 0x08u), resultBuf.ptr()->data());
}

void initParameterTableB_03533348() {
    writeGuestU32(0x10555f58u, readGuestU32(0x102d9820u));
    writeGuestU32(0x10555f3cu, kSafeStringVtblAddr);
    writeGuestU32(0x10555f38u, 0x102d9830u);
    writeGuestU32(0x10555f54u, 0x008004efu);
    writeGuestU32(0x10555f44u, kSafeStringVtblAddr);
    writeGuestU32(0x10555f50u, readGuestU32(0x102d981cu));
    writeGuestU32(0x10555f40u, 0x102d9828u);
    writeGuestU32(0x10555f5cu, readGuestU32(0x102d9824u));
    writeGuestU32(0x10555f4cu, readGuestU32(0x102d9818u));
    writeGuestU32(0x10555f48u, 0u);
}

u32 updateTerrainGridState_035616a0(u8* self) {
    const u64 delta = callU64(0x03561538u, self);
    writeU64(self + 0x1120u, delta);
    botw::GuestLocal<std::array<u8, 0x04>> dirtyBuf;
    writeU8(dirtyBuf.ptr()->data(), 0u);
    if (callS32(0x035613d4u, self, dirtyBuf.ptr()->data()) == 0) {
        writeU32(self + 0x6674u, 2u);
        return 0u;
    }
    writeU32(self + 0x6674u, readU8(dirtyBuf.ptr()->data()) != 0u ? 3u : 4u);
    return 1u;
}

f32 getWorldBoundMinY_035d84f0(const u8* self, u8* shapeObj) {
    botw::GuestLocal<std::array<u8, 0x0c>> vecABuf;
    botw::GuestLocal<std::array<u8, 0x0c>> vecBBuf;
    const u32 dx = readGuestU32(0x10549dd0u);
    const u32 dy = readGuestU32(0x10549dd4u);
    const u32 dz = readGuestU32(0x10549dd8u);
    u8* vecA = vecABuf.ptr()->data();
    u8* vecB = vecBBuf.ptr()->data();
    writeU32(vecA + 0x00u, dx);
    writeU32(vecA + 0x04u, dy);
    writeU32(vecA + 0x08u, dz);
    writeU32(vecB + 0x00u, dx);
    writeU32(vecB + 0x04u, dy);
    writeU32(vecB + 0x08u, dz);

    if (callU8(0x035d84e8u, self) == 0u && callS32(0x030e1e64u, shapeObj, vecB, vecA) != 0) {
        return readF32(vecA + 0x04u);
    }
    return readF32(self + 0xecu);
}

f32 getWorldBoundMaxY_035d858c(const u8* self, u8* shapeObj) {
    botw::GuestLocal<std::array<u8, 0x0c>> vecABuf;
    botw::GuestLocal<std::array<u8, 0x0c>> vecBBuf;
    const u32 dx = readGuestU32(0x10549dd0u);
    const u32 dy = readGuestU32(0x10549dd4u);
    const u32 dz = readGuestU32(0x10549dd8u);
    u8* vecA = vecABuf.ptr()->data();
    u8* vecB = vecBBuf.ptr()->data();
    writeU32(vecB + 0x00u, dx);
    writeU32(vecB + 0x04u, dy);
    writeU32(vecB + 0x08u, dz);
    writeU32(vecA + 0x00u, dx);
    writeU32(vecA + 0x04u, dy);
    writeU32(vecA + 0x08u, dz);

    if (callU8(0x035d8584u, self) == 0u && callS32(0x030e1e64u, shapeObj, vecA, vecB) != 0) {
        return readF32(vecA + 0x04u);
    }
    return readF32(self + 0xfcu);
}

u8* createTaskWrapper_0360ce8c(u8* self, u32 argA, u32 argB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x44u);
    }
    if (self != nullptr) {
        callVoid(0x03a395c0u, self, argA, argB);
        writeU8(self + 0x34u, 0u);
        writeU8(self + 0x40u, 0u);
        writeU32(self + 0x00u, 0x102faab0u);
        writeU32(self + 0x38u, 0u);
        writeF32(self + 0x3cu, readGuestF32(0x102fa950u));
        writeU8(self + 0x41u, 0u);
    }
    return self;
}

void triggerLockedSlotAction_036af2e4(u8* self, u32 idx, u32 argA, u32 argB) {
    if ((readU32(readGuestPtr(0x1047bf14u) + 0x944u) & 6u) == 6u) {
        u8* lockObj = self + 0xec4u;
        callVoid(0x030bc4e8u, lockObj);
        u8* slotPtr = readPtr(self + 0xbcu);
        if (idx < readU32(self + 0xb8u)) {
            slotPtr += idx * 0x38u;
        }
        callVoid(0x0368e700u, readPtr(slotPtr), self, argA, argB);
        callVoid(0x036a9840u, self);
        callVoid(0x030bc56cu, lockObj);
    }
}

void transformClipRect_036ce424(u8* outRect, const u8* minPt, const u8* maxPt, const u8* xform,
                                const u8* weights) {
    const f32 minX = readF32(minPt + 0x00u);
    const f32 dx = readF32(maxPt + 0x00u) - minX;
    const f32 sx = readF32(xform + 0x00u);
    const f32 tx = readF32(xform + 0x08u);
    const f32 lerpX0 = std::fmaf(dx, readF32(weights + 0x00u), minX);
    writeF32(outRect + 0x00u, std::fmaf(lerpX0, sx, tx));

    const f32 minY = readF32(minPt + 0x04u);
    const f32 dy = readF32(maxPt + 0x04u) - minY;
    const f32 sy = readF32(xform + 0x00u);
    const f32 ty = readF32(xform + 0x0cu);
    const f32 lerpY0 = std::fmaf(dy, readF32(weights + 0x04u), minY);
    writeF32(outRect + 0x08u, std::fmaf(lerpY0, sy, ty));

    const f32 dx2 = readF32(maxPt + 0x00u) - readF32(minPt + 0x00u);
    const f32 lerpX1 = std::fmaf(dx2, readF32(weights + 0x08u), readF32(minPt + 0x00u));
    writeF32(outRect + 0x0cu, std::fmaf(lerpX1, readF32(xform + 0x00u), readF32(xform + 0x08u)));

    const f32 minY2 = readF32(minPt + 0x04u);
    const f32 dy2 = readF32(maxPt + 0x04u) - minY2;
    const f32 lerpY1 = std::fmaf(dy2, readF32(weights + 0x0cu), minY2);
    writeF32(outRect + 0x14u, std::fmaf(lerpY1, readF32(xform + 0x00u), readF32(xform + 0x0cu)));
}

void updateSmoothedRate_03793fcc(u8* state) {
    const f32 dt = readCoreSlotDeltaTime();
    const f32 cur = readF32(state + 0x00u);
    const f32 avg = (readF32(state + 0x04u) + cur) * readGuestF32(0x10319d74u);
    writeF32(state + 0x04u, cur);
    writeF32(state + 0x08u, avg * dt);
}

u32 createAndSetupSubObject_037a8014(u8* self, u32 argA, u32 heapArg) {
    botw::GuestLocal<std::array<u8, 0x0c>> initArgsBuf;
    u8* initArgs = initArgsBuf.ptr()->data();
    writePtr(initArgs + 0x00u, self);
    writeU32(initArgs + 0x04u, 0xffffffffu);
    writeU32(initArgs + 0x08u, 0xffffffffu);

    u8* raw = callPtr(0x0308e5a0u, 0xdcu, heapArg, 4u);
    u8* obj = nullptr;
    if (raw != nullptr) {
        obj = callPtr(0x0315acd0u, raw, initArgs);
    }
    writePtr(self + 0x390u, obj);
    if (obj == nullptr) {
        return 0u;
    }
    return callU32(0x0315b394u, obj, argA, heapArg);
}

void dispatchSubsystemUpdates_037dd554(const u8* self, u32 argA, u32 argB, u32 argC, u32 argD) {
    callVoid(0x03bb11b4u, readGuestPtr(0x1047f05cu));
    callVoid(0x0355ef64u, readPtr(self + 0x1cu), argA, argB, argC, argD);
    callVoid(0x03589f68u, readPtr(self + 0x28u), argA, argB, argC, argD);
    u8* optSub = readPtr(self + 0x15cu);
    if (optSub != nullptr) {
        callVoid(0x039014b0u, optSub, argA, argB, argC, argD);
    }
}

void updateActiveComponent_037e3858(u8* self, u32 arg) {
    if (readU32(self + 0x2cu) == 0u) {
        callVoid(0x037fbff0u);
        return;
    }
    callVoid(0x037e2eccu, self);
    callVoid(0x037e2f54u, self);
    if (((readU8(self + 0x24u) >> 1u) & 1u) != 1u) {
        callVoid(0x034fc414u, self + 0x114u);
    }
    callVoid(0x037e37d0u, self, arg);
}

f32 computeScaledRate_0385ed60(u8* self) {
    const f32 dt = readCoreSlotDeltaTime();
    const u8* target = callPtr(0x0385ed54u, self);
    const u8* sub = readPtr(readPtr(target + 0x39cu) + 0x70u);
    const f32 scaleA = readF32(self + 0x70u);
    const f32 scaleB = readF32(self + 0x74u);
    const f32 scaleC = readF32(sub + 0x2d4u);
    return ((dt * scaleA) * scaleB) * scaleC;
}

u32 evaluateAndNotifyPair_03864248(u8* self, u32 argA, u32 argB, u32 argC) {
    if (readS16(self + 0x0cu) == -1 || readS16(self + 0x0eu) == -1) {
        return 1u;
    }
    const u32 result = callU32(0x03861784u, self, argA, argB, argC);
    callVoid(0x038641f8u, self, argA, argB, argC);
    return result;
}

void rebuildAndDispatchState_038edc18(u8* self, u32 argA, u32 argB, u32 argC) {
    callVoid(0x038ebbd8u, self);
    callVoid(0x038ecee4u, self);
    if (argB != 0u) {
        callVoid(0x038ec51cu, self, 0u, 0u);
        callVoid(0x038ed324u, self);
    }
    callVoid(0x038ed594u, self, argA, argB, argC);
    callVoid(0x038edbb4u, self);
}

u8* initTriChannelBlock_0397c46c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xdcu);
    }
    if (self != nullptr) {
        writeU8(self + 0x04u, 0u);
        writeU32(self + 0x00u, 0x103493f8u);
        writeU32(self + 0x08u, readGuestU32(0x10549dd0u));
        writeU32(self + 0x0cu, readGuestU32(0x10549dd4u));
        writeF32(self + 0x14u, readGuestF32(0x10348f40u));
        writeU32(self + 0x10u, readGuestU32(0x10549dd8u));
        callVoid(0x03a83618u, self + 0x18u);
        callVoid(0x03a83618u, self + 0x44u);
        callVoid(0x03a72e90u, self + 0x70u);
    }
    return self;
}

u8* allocAndSetupEntry_0398989c(u32 ownerCtx, u32 entryKey, u32 configFlags, u32 targetId,
                                u32 paramVal, u32 modeIdx, u32 heapArg, u32 extraFlags) {
    u8* raw = callPtr(0x0308e5a0u, 0x7cu, heapArg, 4u);
    u8* obj = nullptr;
    if (raw != nullptr) {
        obj = callPtr(0x0398882cu, raw);
    }
    callVoid(0x03989608u, obj, ownerCtx, entryKey, configFlags, targetId, paramVal, modeIdx,
             heapArg, extraFlags);
    return obj;
}

} // namespace ksys

BOTW_EXPORT(0x03561608, &ksys::syncTerrainGridCell_03561608);
BOTW_EXPORT(0x03586a74, &ksys::updateEmitterTick_03586a74);
BOTW_EXPORT(0x035eee10, &ksys::stepSequenceEntry_035eee10);
BOTW_EXPORT(0x035f8efc, &ksys::releaseRefCountedLocked_035f8efc);
BOTW_EXPORT(0x0369e33c, &ksys::queryBoneEffectActive_0369e33c);
BOTW_EXPORT(0x036d25fc, &ksys::bindConstantBuffers_036d25fc);
BOTW_EXPORT(0x036ebc98, &ksys::loadNamedSoundParams_036ebc98);
BOTW_EXPORT(0x03700c30, &ksys::evalTrackChannel_03700c30);
BOTW_EXPORT(0x037d91fc, &ksys::enqueueLockedListNode_037d91fc);
BOTW_EXPORT(0x039001dc, &ksys::resetAndUnregisterNode_039001dc);
BOTW_EXPORT(0x03947164, &ksys::dispatchIndexedChannelA_03947164);
BOTW_EXPORT(0x0394771c, &ksys::dispatchIndexedChannelB_0394771c);
BOTW_EXPORT(0x031530f4, &ksys::syncRailSampleOffset_031530f4);
BOTW_EXPORT(0x03168dd8, &ksys::initBoundsRecord_03168dd8);
BOTW_EXPORT(0x0317fa4c, &ksys::initTimingStateGlobals_0317fa4c);
BOTW_EXPORT(0x0320b60c, &ksys::resetChannelArrayAndApply_0320b60c);
BOTW_EXPORT(0x032545b8, &ksys::updateStateBitflag_032545b8);
BOTW_EXPORT(0x03281924, &ksys::initPhysicsController_03281924);
BOTW_EXPORT(0x03284194, &ksys::tryBuildShapeTransform_03284194);
BOTW_EXPORT(0x03284228, &ksys::buildShapeTransformWithFallback_03284228);
BOTW_EXPORT(0x032a12a0, &ksys::findEntryPayloadA_032a12a0);
BOTW_EXPORT(0x032a1b6c, &ksys::findEntryPayloadB_032a1b6c);
BOTW_EXPORT(0x03309320, &ksys::applyDeadzoneCurve_03309320);
BOTW_EXPORT(0x033a2cbc, &ksys::formatTempLabel_033a2cbc);
BOTW_EXPORT(0x03424ca0, &ksys::pushPendingSignal_03424ca0);
BOTW_EXPORT(0x03436170, &ksys::renderMeshSubPass_03436170);
BOTW_EXPORT(0x03437c7c, &ksys::dispatchRenderStages_03437c7c);
BOTW_EXPORT(0x0345b054, &ksys::submitTransformTripleA_0345b054);
BOTW_EXPORT(0x0345cb54, &ksys::submitTransformTripleB_0345cb54);
BOTW_EXPORT(0x034c9b4c, &ksys::setResolvedMaskBit_034c9b4c);
BOTW_EXPORT(0x034cc628, &ksys::reparentLockedListNode_034cc628);
BOTW_EXPORT(0x03514f08, &ksys::registerDefaultSlots_03514f08);
BOTW_EXPORT(0x0351b218, &ksys::initParameterTableA_0351b218);
BOTW_EXPORT(0x0352d7c4, &ksys::evaluateRandomThreshold_0352d7c4);
BOTW_EXPORT(0x03533348, &ksys::initParameterTableB_03533348);
BOTW_EXPORT(0x035616a0, &ksys::updateTerrainGridState_035616a0);
BOTW_EXPORT(0x035d84f0, &ksys::getWorldBoundMinY_035d84f0);
BOTW_EXPORT(0x035d858c, &ksys::getWorldBoundMaxY_035d858c);
BOTW_EXPORT(0x0360ce8c, &ksys::createTaskWrapper_0360ce8c);
BOTW_EXPORT(0x036af2e4, &ksys::triggerLockedSlotAction_036af2e4);
BOTW_EXPORT(0x036ce424, &ksys::transformClipRect_036ce424);
BOTW_EXPORT(0x03793fcc, &ksys::updateSmoothedRate_03793fcc);
BOTW_EXPORT(0x037a8014, &ksys::createAndSetupSubObject_037a8014);
BOTW_EXPORT(0x037dd554, &ksys::dispatchSubsystemUpdates_037dd554);
BOTW_EXPORT(0x037e3858, &ksys::updateActiveComponent_037e3858);
BOTW_EXPORT(0x0385ed60, &ksys::computeScaledRate_0385ed60);
BOTW_EXPORT(0x03864248, &ksys::evaluateAndNotifyPair_03864248);
BOTW_EXPORT(0x038edc18, &ksys::rebuildAndDispatchState_038edc18);
BOTW_EXPORT(0x0397c46c, &ksys::initTriChannelBlock_0397c46c);
BOTW_EXPORT(0x0398989c, &ksys::allocAndSetupEntry_0398989c);
