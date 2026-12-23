#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

struct [[maybe_unused]] GuestBufferedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, 48> data;
};

struct [[maybe_unused]] InlineParamPackStorage {
    std::array<u8, 32 * 52> params;
    botw::be<s32> count;
};

[[maybe_unused]] constexpr u32 kMEMAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kMEMFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOSGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kOSTlsGetValueAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kMemcpyAddr = 0x04005298u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;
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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void writeGuestF32(u32 addr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<f32>>(addr) = val;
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

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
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

[[maybe_unused]] inline void resolveOptionalVec3(u8* self, u8* arg, u8* outVec, u32 checkFn,
                                                 u32 lookupFn, u32 fallbackOff) {
    if (callU32(checkFn, self) == 0u) {
        botw::GuestLocal<std::array<botw::be<u32>, 3>> tempVec{};
        (*tempVec.ptr())[0] = readGuestU32(0x10549dd0u);
        (*tempVec.ptr())[1] = readGuestU32(0x10549dd4u);
        (*tempVec.ptr())[2] = readGuestU32(0x10549dd8u);
        if (callU32(lookupFn, arg, tempVec.ptr()->data()) != 0u) {
            writeU32(outVec + 0x00u, static_cast<u32>((*tempVec.ptr())[0]));
            writeU32(outVec + 0x04u, static_cast<u32>((*tempVec.ptr())[1]));
            writeU32(outVec + 0x08u, static_cast<u32>((*tempVec.ptr())[2]));
            return;
        }
    }
    writeU32(outVec + 0x00u, readU32(self + fallbackOff + 0x00u));
    writeU32(outVec + 0x04u, readU32(self + fallbackOff + 0x04u));
    writeU32(outVec + 0x08u, readU32(self + fallbackOff + 0x08u));
}

[[maybe_unused]] inline void loadSixKeyedValues(u8* self, u8* src, u32 baseOff,
                                                const std::array<u32, 6>& keyAddrs) {
    for (u32 i = 0u; i < 6u; ++i) {
        writeU32(self + baseOff + i * 4u, callU32(0x036eac98u, src, guestPtr(keyAddrs[i])));
    }
}

[[maybe_unused]] inline u32 growAllocatorBuffer(u8* self, u32 bufOff, u32 capOff) {
    u8* allocator = readPtr(self + 0x04u);
    const u32 curCap = readU32(self + capOff);
    const u32 nextCap = curCap << 1u;
    u8* nextBuf = callPtr(kMEMAllocFromAllocatorAddr, allocator, nextCap);
    if (nextBuf == nullptr) {
        return 0xff676981u;
    }
    callVoid(kMemsetAddr, nextBuf, 0u, nextCap);
    u8* prevBuf = readPtr(self + bufOff);
    callVoid(kMemcpyAddr, nextBuf, prevBuf, curCap);
    writeU32(self + capOff, nextCap);
    callVoid(kMEMFreeToAllocatorAddr, allocator, prevBuf);
    writePtr(self + bufOff, nextBuf);
    return 0u;
}

[[maybe_unused]] inline void resolveMeshMaterialHandle(u8* self, u8* table, u32 key, u32 nameAddr) {
    botw::GuestLocal<GuestSafeString> name{};
    name.ptr()->cstr = nameAddr;
    name.ptr()->vtbl = kSafeStringVtblAddr;

    const u64 packed = callU64(0x039861f0u, table, key, name.ptr());
    const u32 hiWord = static_cast<u32>(packed >> 32u);
    const u32 loWord = static_cast<u32>(packed & 0xffffffffull);
    const s16 idx = static_cast<s16>(hiWord >> 16u);
    const s16 subA = static_cast<s16>(hiWord & 0xffffu);
    const s16 subB = static_cast<s16>(loWord >> 16u);

    if (idx != -1 && subA != -1 && subB != -1) {
        u8* slotPtr = nullptr;
        if (static_cast<u32>(static_cast<s32>(idx)) < readU32(table + 0x1cu)) {
            slotPtr =
                readPtr(readPtr(table + 0x24u) + static_cast<u32>(static_cast<s32>(idx)) * 4u);
        }
        u8* obj = readPtr(slotPtr);
        const u32 fnAddr = readGuestU32(readU32(obj + 0x74u) + 0x134u);
        const u32 handle = callU32(fnAddr, obj, static_cast<s32>(subA), static_cast<s32>(subB));
        writeU32(self + 0x2f0u, handle);
    }
}

} // namespace

namespace ksys {

u32 acquireEntryRef_035f8d7c(u8* self, u8* arg) {
    u8* mutex = self + 0x70u;
    callVoid(0x030bb668u, mutex);
    const s32 nextCount = readS32(self + 0x6cu) + 1;
    writeS32(self + 0x6cu, nextCount);
    if (nextCount == 1) {
        callVoid(0x035f8a20u, self, arg, self + 0x40u, guestPtr(0x102f6b24u), 1u);
        callVoid(0x030bb69cu, mutex);
        return 1u;
    }
    callVoid(0x030bb69cu, mutex);
    return 0u;
}

void applyNodeTint_03610348(u8* self) {
    u8* node = callPtr(0x03a3fd78u, self, guestPtr(0x102fb29cu));
    const u32 defaultVal = readGuestU32(0x102fb294u);
    if (node != nullptr) {
        const u32 xBits = readU32(node + 0x1cu);
        const u32 zBits = readU32(node + 0x24u);
        const u8 useMember = readU8(readPtr(self + 0x518u) + 0x40u);
        const u32 yBits = (useMember == 0u) ? defaultVal : readU32(self + 0x4f0u);
        writeU32(node + 0x1cu, xBits);
        writeU32(node + 0x20u, yBits);
        writeU8(node + 0x44u, readU8(node + 0x44u) | 0x10u);
        writeU32(node + 0x24u, zBits);
    }
}

u32 dispatchGuardedCallback_0362964c(u8* self, u8* arg) {
    if (readU32(self + 0x10u) == 0u) {
        return 1u;
    }
    callVoid(0x03629450u, self);
    u8* target = readPtr(self + 0x0cu);
    if (target == nullptr) {
        callVoid(0x036294a4u, self);
        return 1u;
    }
    const u32 res = callU32(0x037d88b8u, target, arg);
    callVoid(0x036294a4u, self);
    return res;
}

u32 queryRangeEffect_0369d144(u8* a0, u8* a1, u8* a2) {
    if (readU32(a2 + 0x04u) != 0u) {
        u8* mgr = readGuestPtr(0x1047bf14u);
        if ((readU32(mgr + 0x944u) & 6u) == 6u) {
            u8* inner = callPtr(0x036b6824u, a2);
            return callU32(0x0369c990u, readGuestF32(0x1030461cu), readF32(mgr + 0x310u), a0, a1,
                           inner + 0x18u);
        }
    }
    return 0u;
}

void swapRecord24_036bedbc(u8* array, s32 idxA, s32 idxB) {
    u8* elemA = array + idxA * 0x18;
    u8* elemB = array + idxB * 0x18;
    const std::array<u32, 6> aWords = {
        readU32(elemA + 0x00u), readU32(elemA + 0x04u), readU32(elemA + 0x08u),
        readU32(elemA + 0x0cu), readU32(elemA + 0x10u), readU32(elemA + 0x14u),
    };
    const std::array<u32, 6> bWords = {
        readU32(elemB + 0x00u), readU32(elemB + 0x04u), readU32(elemB + 0x08u),
        readU32(elemB + 0x0cu), readU32(elemB + 0x10u), readU32(elemB + 0x14u),
    };
    for (u32 i = 0u; i < 6u; ++i) {
        writeU32(elemA + i * 4u, bWords[i]);
        writeU32(elemB + i * 4u, aWords[i]);
    }
}

void initPrimaryChannelHandles_036eacb4(u8* self, u8* src) {
    static constexpr std::array<u32, 6> kKeys = {
        0x103087f4u, 0x103087ecu, 0x103087fcu, 0x10308804u, 0x10308810u, 0x1030881cu,
    };
    loadSixKeyedValues(self, src, 0x614u, kKeys);
}

void initSecondaryChannelHandles_036ee638(u8* self, u8* src) {
    static constexpr std::array<u32, 6> kKeys = {
        0x1030921cu, 0x10309214u, 0x10309224u, 0x1030922cu, 0x10309238u, 0x10309244u,
    };
    loadSixKeyedValues(self, src, 0x5f8u, kKeys);
}

s32 decrementActiveCount_03743cd0(u8* self) {
    u8* mutex = self + 0xe8u;
    callVoid(0x030bb668u, mutex);
    if (readU8(readPtr(self + 0x08u)) == readGuestU8(0x10263a00u)) {
        callVoid(0x030bb69cu, mutex);
        return 0;
    }
    s32 count = readS32(self + 0xe4u) - 1;
    writeS32(self + 0xe4u, count);
    if (count == 0) {
        callVoid(0x03743464u, self);
        count = readS32(self + 0xe4u);
    }
    callVoid(0x030bb69cu, mutex);
    return count;
}

u32 resolveActorAndDispatch_037b5e8c(u8* self, u8* actorName, u8* a2, u8* a3, u32 a4, u32 a5,
                                     u32 a6) {
    botw::GuestLocal<botw::be<u32>> resolvedName{};
    if (callU32(0x0310f1a0u, readGuestPtr(0x1046ca84u), resolvedName.ptr(), actorName) == 0u) {
        return 0u;
    }
    botw::GuestLocal<std::array<botw::be<u32>, 2>> lookupOut{};
    callVoid(0x035d5e7cu, readGuestPtr(0x1047ae64u), lookupOut.ptr()->data(),
             static_cast<u32>(*resolvedName.ptr()));
    return callU32(0x037b5d64u, self, static_cast<u32>((*lookupOut.ptr())[0]), actorName, a2, a3,
                   a4, a5, a6);
}

u8* allocFromCoreOrRouter_0380091c(u8* self, s32 size) {
    if (static_cast<s32>(readGuestU32(0x1047c3e0u)) < size) {
        u8* tlsSlot = callPtr(kOSTlsGetValueAddr, guestPtr(0x1045cc14u));
        return callPtr(0x03f921c0u, readPtr(readPtr(tlsSlot) + 0x2cu), size, 0x10u);
    }
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* poolArr = self + 0x2c8u;
    if (slotIdx < 3u) {
        poolArr += slotIdx * 4u;
    }
    return readPtr(poolArr);
}

void pushTimedQueueEntry_0385c064(u8* self, u8* a1, u8* a2, u8 flag, f32 timeVal) {
    const s32 count = readS32(self + 0x24u);
    if (count > 0x3f) {
        return;
    }
    const u32 uCount = static_cast<u32>(count);
    u8* entry = self + 0x28u;
    if (uCount < 0x40u) {
        entry += uCount * 0x2cu;
    }
    writeU32(self + 0x24u, uCount + 1u);
    writeU32(entry + 0x00u, readU32(self + 0x0cu));
    writePtr(entry + 0x04u, a1);
    writePtr(entry + 0x08u, a2);
    const f32 scaled = readF32(self + 0x04u) * readF32(a2 + 0x04u);
    writeF32(entry + 0x14u, timeVal);
    writeF32(entry + 0x0cu, scaled);
    writeU32(entry + 0x18u, readU32(self + 0x10u));
    writeU32(entry + 0x1cu, readU32(self + 0x08u));
    const u32 tag = readU32(self + 0x20u);
    writeU8(entry + 0x24u, flag);
    writeU32(entry + 0x20u, tag);
    const s32 mode = readS32(self + 0x18u);
    writeS32(entry + 0x28u, mode);
    if (mode == 2) {
        writeF32(entry + 0x10u, readF32(self + 0x1cu));
        return;
    }
    const f32 entryWeight = readF32(entry + 0x0cu);
    writeF32(entry + 0x10u, entryWeight);
    if (readS32(entry + 0x28u) != 1) {
        return;
    }
    const f32 curMax = readF32(self + 0x1cu);
    writeF32(self + 0x1cu, ((entryWeight - curMax) >= 0.0f) ? entryWeight : curMax);
}

void updateTableNodeMetric_03863a14(u8* self, u8* table) {
    const s16 idx0 = static_cast<s16>(readU32(self + 0x0cu));
    const u32 count = readU32(table + 0x38u);
    u8* slot0 = readPtr(table + 0x3cu);
    if (static_cast<u32>(static_cast<s32>(idx0)) < count) {
        slot0 += static_cast<s32>(idx0) * 20;
    }
    u8* node0 = readPtr(readPtr(slot0));
    const f64 bias = readGuestF64(0x10328740u);
    const f32 metric = static_cast<f32>(s32ToF64Sub(readU32(node0 + 0x10u), bias));
    writeF32(self + 0x08u, metric);

    const s16 idx1 = static_cast<s16>(readU32(self + 0x0cu));
    const u32 count1 = readU32(table + 0x38u);
    u8* slot1 = readPtr(table + 0x3cu);
    if (static_cast<u32>(static_cast<s32>(idx1)) < count1) {
        slot1 += static_cast<s32>(idx1) * 20;
    }
    u8* node1 = readPtr(readPtr(slot1));
    callVoid(0x0386158cu, self, (readU32(node1 + 0x0cu) >> 2u) & 1u);
}

void formatAndPushDebugEntry_038f5414(u8* self, u8* arg) {
    botw::GuestLocal<GuestBufferedSafeString> str{};
    str.ptr()->cstr = toGuestAddr(str.ptr()->data.data());
    str.ptr()->vtbl = 0x10263950u;
    str.ptr()->bufSize = 0x30;
    callVoid(0x030b0fbcu, str.ptr());
    writeU8(guestPtr(static_cast<u32>(str.ptr()->cstr)), readGuestU8(0x10263a00u));
    str.ptr()->vtbl = 0x10335bd0u;
    callVoid(0x038f50f8u, self, str.ptr(), arg);
    u8* entry = callPtr(0x038f3024u, guestPtr(0x10594b78u), arg);
    callVoid(0x038f4c34u, self, entry, str.ptr(), readGuestF32(0x10335d04u));
}

void resetAudioMonitorState_03917068() {
    writeGuestU32(0x105952a4u, readGuestU32(0x10338fd0u));
    writeGuestU32(0x105952acu, 0x008004efu);
    writeGuestU32(0x105952a0u, 0u);
    writeGuestU32(0x105952a8u, readGuestU32(0x10338fd4u));
    writeGuestU64(0x10595290u, callU64(kOSGetSystemTimeAddr));
    writeGuestU64(0x10595298u, 0ull);
    writeGuestU8(0x105952b0u, 0u);
    writeGuestU8(0x105952b1u, 0xfeu);
    writeGuestF32(0x105952b4u, readGuestF32(0x1047d014u) * readGuestF32(0x10338ee0u));
}

void enterEnableFlagAction_0272794c(u8* self) {
    callVoid(0x0272739cu, self);
    botw::GuestLocal<InlineParamPackStorage> pack{};
    callVoid(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x027285ccu);
    pack.ptr()->count = 0;
    botw::GuestLocal<GuestSafeString> key{};
    key.ptr()->cstr = 0x1011e4bcu;
    key.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x030ec860u, pack.ptr(), 1u, key.ptr(), -1);
    callVoid(0x037b8284u, self, guestPtr(0x1011e4b4u), pack.ptr());
    callVoid(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x02728668u, 0u, 0u);
}

u32 evalClampedRate_02784dc4(u8* self, u8* outVal, u8* arg) {
    if (callU32(0x037987d8u, readPtr(self)) == 0u) {
        const f32 val = callF32(0x02784cdcu, readF32(readPtr(self + 0x270u)), self, arg);
        const f32 threshold = readGuestF32(0x1012bf38u);
        writeF32(outVal, val);
        return static_cast<u32>(!(threshold < std::fabsf(val)));
    }
    return callU32(0x02784c34u, self, outVal, arg);
}

void enterParamU32Action_027d9ff0(u8* self) {
    callVoid(0x027d9fb8u, self);
    botw::GuestLocal<InlineParamPackStorage> pack{};
    callVoid(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x027da19cu);
    pack.ptr()->count = 0;
    botw::GuestLocal<GuestSafeString> key{};
    key.ptr()->cstr = 0x10134194u;
    key.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x030ec7dcu, pack.ptr(), readU32(self + 0x20u), key.ptr(), -1);
    callVoid(0x037b8284u, self, guestPtr(0x1013418cu), pack.ptr());
    callVoid(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x027da238u, 0u, 0u);
}

u32 tryApplyOffsetToActor_0287de0c(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> offsetVec{};
    callVoid(0x0287dcbcu, self, offsetVec.ptr()->data());
    if (callU32(0x02b66890u, readF32(readPtr(self + 0x20u)), offsetVec.ptr()->data(),
                readPtr(self) + 0x1f8u) == 0u) {
        return 0u;
    }
    u8* actor = readPtr(self);
    botw::GuestLocal<std::array<botw::be<u32>, 3>> posVec{};
    (*posVec.ptr())[0] = readU32(actor + 0x204u);
    (*posVec.ptr())[1] = readU32(actor + 0x214u);
    (*posVec.ptr())[2] = readU32(actor + 0x224u);
    return callU32(0x02b67e64u, actor, posVec.ptr()->data(), offsetVec.ptr()->data(), 0u);
}

void enterParamPtrAction_0290c0d8(u8* self) {
    callVoid(0x0290bfecu, self);
    botw::GuestLocal<InlineParamPackStorage> pack{};
    callVoid(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x0290c44cu);
    pack.ptr()->count = 0;
    botw::GuestLocal<GuestSafeString> key{};
    key.ptr()->cstr = 0x101618dcu;
    key.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x030ec7dcu, pack.ptr(), self + 0x3cu, key.ptr(), -1);
    callVoid(0x037b8284u, self, guestPtr(0x101618d4u), pack.ptr());
    callVoid(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x0290c4e8u, 0u, 0u);
}

u32 trySendMessageToActor_029c0974(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> guard{};
    callVoid(0x0378dca0u, guard.ptr()->data());
    callVoid(0x02b7162cu, guard.ptr()->data(), readPtr(self));
    u32 ok = 0u;
    if (callU32(0x0378da88u, guard.ptr()->data()) != 0u) {
        botw::GuestLocal<std::array<botw::be<u32>, 2>> msgParam{};
        (*msgParam.ptr())[0] = readGuestU32(0x1017cc30u);
        (*msgParam.ptr())[1] = readGuestU32(0x1017cc34u);
        if (callU32(0x0370f324u, readPtr(readPtr(self) + 0x394u), 0xeu, 0u, 0u, 0u,
                    msgParam.ptr()->data(), 1u) != 0u) {
            ok = 1u;
        }
    }
    callVoid(0x0378da14u, guard.ptr()->data());
    return ok;
}

void updateCooldownTimer_02ae2cfc(u8* self) {
    const u32 rawCount = callU32(0x02ae2114u);
    const f32 elapsed = static_cast<f32>(s32ToF64Sub(rawCount, readGuestF64(0x101a8640u)));
    writeU16(self, static_cast<u16>(readU16(self) | 0x400u));
    writeF32(self + 0x2cu, elapsed);
    if (callU32(0x02ae2b90u, self) != 0u) {
        callVoid(0x02ae2c74u, self);
        return;
    }
    if (!(elapsed < readGuestF32(0x101a8634u))) {
        writeU32(self + 0x2cu, readGuestU32(0x101a8664u));
    }
}

u8* constructActorBehaviorA_020078f0(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x838u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02af38f4u, self, arg);
    writeU32(self + 0x00u, 0x100027f8u);
    writeU32(self + 0xe8u, 0x10002270u);
    writeU32(self + 0xf0u, 0x10002808u);
    writeU32(self + 0xecu, 0x10002820u);
    callVoid(0x033bcbfcu, self + 0x7ccu, self);
    const u32 val = readGuestU32(0x10002228u);
    writeU32(self + 0x10cu, 2u);
    writeU32(self + 0x834u, val);
    return self;
}

void initActorEffectParams_0205d31c(u8* self, u8* outParams) {
    writeU32(outParams + 0x18u, readGuestU32(0x10462d6cu));
    writeU32(outParams + 0x1cu, readGuestU32(0x10462d70u));
    writeU32(outParams + 0x20u, readGuestU32(0x10462d74u));
    const f32 baseA = callF32(0x02041540u, readPtr(self));
    writeF32(outParams + 0x28u, baseA + readGuestF32(0x10009f80u));
    const f32 baseB = callF32(0x02041540u, readPtr(self));
    writeF32(outParams + 0x24u, baseB);
    writeU32(outParams + 0x2cu, readGuestU32(0x10462d78u));
    writeU32(outParams + 0x30u, readGuestU32(0x10462d7cu));
    const u32 tail = readGuestU32(0x10462d80u);
    writeU32(outParams + 0x50u, 3u);
    writeU32(outParams + 0x34u, tail);
}

u8* constructActorBehaviorB_0247d7fc(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7e4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02af38f4u, self, arg);
    writeU32(self + 0xe8u, 0x100c0a98u);
    writeU32(self + 0x00u, 0x100c0a58u);
    writeU32(self + 0x7ccu, 0u);
    writeU32(self + 0xf0u, 0x100c0a68u);
    writeU32(self + 0xecu, 0x100c0a80u);
    callVoid(0x0312682cu, self + 0x7d0u, self);
    writeU8(self + 0x7e0u, 0u);
    writeU8(self + 0x7e1u, 1u);
    return self;
}

u8* constructTimerNode_0249b270(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x60u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    const u32 f4 = readGuestU32(0x100c4a20u);
    writeU32(self + 0x00u, 0x100c4a44u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x04u, f4);
    callVoid(0x039886b4u, self + 0x0cu);
    callVoid(0x039886b4u, self + 0x2cu);
    const u32 v50 = readGuestU32(0x100c49ecu);
    const u32 v5c = readGuestU32(0x100c4a2cu);
    writeU32(self + 0x50u, v50);
    const u32 v58 = readGuestU32(0x100c4a28u);
    writeU32(self + 0x5cu, v5c);
    const u32 v54 = readGuestU32(0x100c4a24u);
    writeU32(self + 0x58u, v58);
    writeU32(self + 0x54u, v54);
    writeU8(self + 0x4cu, 1u);
    return self;
}

void triggerRandomTimedAction_02592eb8(u8* self) {
    writeU32(self + 0x7cu, readU32(self + 0x7cu) | 2u);
    const u32 range = readU32(readPtr(self + 0x30u));
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 hi = static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(range)) >> 32u);
    const u32 rawSum = readU32(readPtr(self + 0x2cu)) + hi;
    const f32 delay = static_cast<f32>(s32ToF64Sub(rawSum, readGuestF64(0x100e7d98u)));
    writeF32(self + 0x74u, delay);
    if (callU32(0x02591e4cu, self) != 0u) {
        callVoid(0x02591abcu, self);
    }
    callVoid(0x02591cf0u, self);
}

void updateSmoothedTargetValue_028b5388(u8* self) {
    u8* ctx = readGuestPtr(0x1047c258u);
    u8* targetPtr = readPtr(self + 0x110u);
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* dtArr = ctx + 0xc0u;
    if (slotIdx < 3u) {
        dtArr += slotIdx * 4u;
    }
    const f32 decay = callF32(0x0421067cu, readGuestF32(0x10155e78u), readF32(readPtr(dtArr)));
    const f32 alpha = readGuestF32(0x10155c38u) - decay;
    const f32 cur = readF32(self + 0x178u);
    const f32 diff = readF32(targetPtr) - cur;
    writeF32(self + 0x178u, std::fmaf(diff, alpha, cur));
}

bool findActorBoneWorldPos_029a3678(u8* self, u8* outBuf, u8* arg) {
    botw::GuestLocal<GuestSafeString> name{};
    name.ptr()->cstr = 0x10177528u;
    name.ptr()->vtbl = kSafeStringVtblAddr;
    u8* found = callPtr(0x0339a630u, readPtr(self), name.ptr(), arg, 0u);
    if (found != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> mtxVec{};
        botw::GuestLocal<std::array<botw::be<u32>, 3>> posVec{};
        callVoid(0x031380f0u, mtxVec.ptr()->data(), found);
        (*posVec.ptr())[0] = readU32(found + 0x38u);
        (*posVec.ptr())[1] = readU32(found + 0x3cu);
        (*posVec.ptr())[2] = readU32(found + 0x40u);
        callVoid(0x02000afcu, outBuf, mtxVec.ptr()->data(), posVec.ptr()->data());
    }
    return found != nullptr;
}

u32 dispatchLockedSlotAction_02a2921c(u8* self, u8* arg) {
    u8* lock = self + 0x30u;
    callVoid(0x030bc45cu, lock);
    const u32 idx = readU32(self + 0xa8u);
    if (idx > 3u) {
        callVoid(0x030bc4c4u, lock);
        return 0u;
    }
    u8* slot = (idx < 4u) ? (self + idx * 0xcu) : self;
    const u32 res = callU32(0x0378da58u, slot, arg);
    callVoid(0x030bc4c4u, lock);
    return res;
}

void acquireRefCountedNode_02a3e628(u8* self, u8* arg) {
    u8* node = callPtr(0x02a3df64u, readGuestPtr(0x10463820u), readU32(arg), self, arg + 0x04u);
    writePtr(self, node);
    u8* mutex = node + 0x24u;
    callVoid(0x030bb668u, mutex);
    const s32 prevCount = readS32(node + 0x04u);
    writeS32(node + 0x04u, prevCount + 1);
    if (prevCount == 0) {
        u8* inner = readPtr(node);
        writeU32(inner + 0x1c4u, readU32(inner + 0x1c4u) | 2u);
    }
    callVoid(0x030bb69cu, mutex);
    writeU8(self + 0x05u, 0u);
    writeU8(self + 0x06u, 0u);
}

u32 openAudioStreamPath_03c3cf30(u8* self) {
    botw::GuestLocal<std::array<u8, 256>> pathBuf{};
    const u32 ok = callU32(0x03c39360u, self, pathBuf.ptr()->data(), 0u);
    writeU8(self + 0x2f6u, static_cast<u8>(ok));
    const u32 cb = readU32(self + 0x38u);
    if (ok == 0u || cb == 0u) {
        writeU32(self + 0x300u, 0u);
        writeU32(self + 0x304u, readU32(readPtr(self + 0x18u) + 0x10u));
        writeU32(self + 0x2fcu, readU32(self + 0x300u));
    } else {
        botw::GuestLocal<botw::be<u32>> handleOut{};
        *handleOut.ptr() = 0u;
        if (callU32(cb, handleOut.ptr(), readU32(self + 0x3cu)) == 0u) {
            return 0u;
        }
        writeU32(self + 0x2f8u, static_cast<u32>(*handleOut.ptr()));
        callVoid(0x03c3ce60u, self);
        writeU32(self + 0x2fcu, readU32(self + 0x300u));
    }
    return 1u;
}

u32 finishStreamReadIfReady_03c2d5dc(u8* self, s32 pos) {
    if (readU32(self + 0x04u) != 0u) {
        u8* base = readPtr(self + 0x08u) - 0x4d4u;
        if (readS32(base + 0x3a0u) <= pos) {
            const u32 cb = readU32(base + 0x36cu);
            const u32 userData = readU32(base + 0x370u);
            const u32 retVal = readU32(base + 0x368u);
            callVoid(0x03c1e728u, base);
            callVoid(0x03c1e9b0u, base);
            if (cb != 0u) {
                callVoid(cb, base, 2u, userData);
            }
            return retVal;
        }
    }
    return 0u;
}

u32 releaseDecoderResources_03c95914(u8* self) {
    u8* slot34 = readPtr(self + 0x34u);
    if (slot34 != nullptr) {
        u8* inner = readPtr(slot34);
        if (inner != nullptr) {
            callVoid(readGuestU32(readU32(inner + 0x28u) + 0x1cu), inner);
            callVoid(kMEMFreeToAllocatorAddr, readPtr(self + 0x04u),
                     readPtr(readPtr(self + 0x34u)));
        }
        writeU32(readPtr(self + 0x34u), 0u);
    }
    u8* slot30 = readPtr(self + 0x30u);
    if (slot30 != nullptr) {
        callVoid(0x03c9a3d0u, slot30, readPtr(self + 0x04u));
        callVoid(kMEMFreeToAllocatorAddr, readPtr(self + 0x04u), readPtr(self + 0x30u));
    }
    u8* slot34After = readPtr(self + 0x34u);
    if (slot34After != nullptr) {
        callVoid(0x03ca32b4u, slot34After, readPtr(self + 0x04u));
        callVoid(kMEMFreeToAllocatorAddr, readPtr(self + 0x04u), readPtr(self + 0x34u));
    }
    callVoid(0x03c9409cu, self);
    return 0u;
}

u32 readSubStreamDescriptor_03c133d4(u8* self, u32 key, u8* outInfo) {
    u8* entry = callPtr(0x03c125ecu, readPtr(self + 0x3cu), key);
    if (entry == nullptr || callU32(0x03c12e40u, entry) != 1u) {
        return 0u;
    }
    u8* data = callPtr(0x03c13268u, entry);
    writeU32(outInfo + 0x00u, callU32(0x03c13274u, data));
    writeU32(outInfo + 0x14u, readU32(data + 0x08u));
    writeU8(outInfo + 0x18u, static_cast<u8>(callU32(0x03c13290u, data)));
    writeU8(outInfo + 0x19u, static_cast<u8>(callU32(0x03c132fcu, data)));
    callVoid(0x03c1337cu, data, outInfo + 0x04u);
    return 1u;
}

u32 openBufferedAudioSource_03c2193c(u8* self, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (readU8(self + 0x709u) != 0u) {
        callVoid(0x03c218e8u, self);
    }
    writeU8(self + 0x708u, 0u);
    botw::GuestLocal<std::array<botw::be<u32>, 5>> params{};
    (*params.ptr())[0] = a1;
    (*params.ptr())[1] = a2;
    (*params.ptr())[2] = a3;
    (*params.ptr())[3] = a4;
    (*params.ptr())[4] = 0x103dab9cu;
    if (callU32(0x04218100u, self + 0x04u, params.ptr()->data()) == 0u) {
        return 0u;
    }
    callVoid(0x042181c0u, self + 0x04u);
    writeU8(self + 0x709u, 1u);
    return 1u;
}

void initScaledRegionView_03c548d8(u8* self, u8* srcView, u8* dstBox, u32 tag, const u8* scaleVec) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1cu);
        if (self == nullptr) {
            return;
        }
    }
    writeU32(self + 0x0cu, toGuestAddr(dstBox));
    writeU32(self + 0x00u, readU32(dstBox + 0x54u));
    writePtr(self + 0x08u, srcView);
    writePtr(self + 0x04u, dstBox + 0x60u);
    writeU32(self + 0x10u, tag);
    const f32 sx = readF32(srcView + 0x3cu) / readF32(scaleVec + 0x00u);
    const f32 sy = readF32(srcView + 0x40u) / readF32(scaleVec + 0x04u);
    writeF32(self + 0x14u, sx * readF32(dstBox + 0x58u));
    writeF32(self + 0x18u, sy * readF32(dstBox + 0x5cu));
}

void computePackedBlockLayout_03c5c268(u8* self) {
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 8u);
    const u32 blockBytes = readU32(self + 0x00u) * 0xcu;
    writeU32(self + 0x0cu, blockBytes);
    if (blockBytes == 0u) {
        return;
    }
    const s32 reqAlign = readS32(self + 0x10u);
    if (reqAlign >= 9) {
        writeS32(self + 0x08u, reqAlign);
    }
    const u32 padBase = readU32(self + 0x04u) + readU32(self + 0x14u);
    writeU32(self + 0x04u, padBase);
    const u32 mask = static_cast<u32>(reqAlign - 1);
    const u32 alignedOff = ((padBase + mask) & ~mask) - readU32(self + 0x14u);
    writeU32(self + 0x18u, alignedOff);
    writeU32(self + 0x04u, alignedOff + readU32(self + 0x0cu));
}

void initTextureSlotView_03c4adc0(u8* self, u8* texInfo, u32 tag) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1cu);
        if (self == nullptr) {
            return;
        }
    }
    writeU32(self + 0x04u, toGuestAddr(texInfo + 0x40u));
    writeU32(self + 0x00u, readU32(texInfo + 0xa8u) + 8u);
    writeU32(self + 0x08u, readU32(texInfo + 0xa0u));
    const u32 alphaVal = readGuestU32(0x103de1a8u);
    writeU32(self + 0x0cu, readU32(texInfo + 0xa4u));
    writeU32(self + 0x10u, alphaVal);
    const u8 flags = readU8(texInfo + 0xc0u);
    writeU8(self + 0x14u, static_cast<u8>((flags >> 7u) & 1u));
    writeU8(self + 0x15u, static_cast<u8>((flags >> 6u) & 1u));
    writeU32(self + 0x18u, tag);
    writeU8(self + 0x17u, 0u);
    writeU8(self + 0x16u, static_cast<u8>((flags >> 5u) & 1u));
}

void registerGlyphTexCoords_03c58fb4(u8* self) {
    callVoid(0x03c59108u, readPtr(self + 0x08u), readU16(self + 0x26u), readU32(self + 0x0cu),
             readU16(self + 0x24u), -1);
    u8* entryA = callPtr(0x03c5949cu, readPtr(self + 0x08u) + 0x18u, readU16(self + 0x26u),
                         readU16(self + 0x0eu), readU16(self + 0x24u));
    writeU8(entryA + 0x1cu, readU8(entryA + 0x1cu) | 0x20u);
    if (readU8(self + 0x23u) == 1u) {
        callVoid(0x03c59108u, readPtr(self + 0x08u), 0x3000u, readU32(self + 0x0cu),
                 readU16(self + 0x24u), -1);
        u8* entryB = callPtr(0x03c5949cu, readPtr(self + 0x08u) + 0x18u, 0x3000u,
                             readU16(self + 0x0eu), readU16(self + 0x24u));
        writeU8(entryB + 0x1cu, readU8(entryB + 0x1cu) | 0x20u);
    }
}

void resetCodecFourCCTable_03c9ba60(u8* self) {
    u8* table = readPtr(self + 0x30u);
    writeU32(table + 0x5cu, 0u);
    writeU32(table + 0x20u, 0u);
    writeU32(table + 0x00u, 0x6d703476u);
    writeU32(table + 0x44u, 0u);
    writeU32(table + 0x74u, 0u);
    writeU32(table + 0x2cu, 0u);
    writeU32(table + 0x68u, 0u);
    writeU32(table + 0x38u, 0u);
    writeU32(table + 0x14u, 0u);
    writeU32(table + 0x48u, 0x8ccdc9ccu);
    writeU32(table + 0x3cu, 0x928fcb9eu);
    writeU32(table + 0x0cu, 0x6d703461u);
    writeU32(table + 0x08u, 0u);
    writeU32(table + 0x54u, 0x8c9e928du);
    writeU32(table + 0x6cu, 0x756c6177u);
    writeU32(table + 0x30u, 0x928fcb89u);
    writeU32(table + 0x18u, 0x73323633u);
    writeU32(table + 0x60u, 0x6a706567u);
    writeU32(table + 0x24u, 0x73616d72u);
    writeU32(table + 0x50u, 0u);
}

u32 growCodecBufferA_03ca6aa4(u8* self) { return growAllocatorBuffer(self, 0x38u, 0x40u); }

u32 growCodecBufferB_03cc4968(u8* self) { return growAllocatorBuffer(self, 0x12cu, 0x134u); }

u32 growCodecBufferC_03cc6d5c(u8* self) { return growAllocatorBuffer(self, 0x34u, 0x3cu); }

u32 growCodecBufferD_03cc789c(u8* self) { return growAllocatorBuffer(self, 0xdcu, 0xe4u); }

void bindEffectObjectNode_039d6d98(u8* self, u8* arg, u8* entry) {
    if (callU32(0x039d3c3cu, self) == 0u) {
        return;
    }
    u8* obj = callPtr(0x03ae4aa0u, readU32(entry + 0x208u));
    if (readGuestU32(0x10485d48u) == 0u) {
        writeGuestU32(0x10485d48u, 1u);
        writeGuestU32(0x10490d34u, 0x10352ba0u);
    }
    if (obj == nullptr || callU32(readGuestU32(readU32(obj + 0x30u) + 0x0cu), obj) == 0u) {
        obj = nullptr;
    }
    callVoid(0x03a23190u, readPtr(self + 0x37cu), arg, readU8(entry), obj,
             readPtr(entry + 0x208u) + 100u);
}

void resolveMaterialHandleA_03a04108(u8* self, u8* table, u32 key) {
    resolveMeshMaterialHandle(self, table, key, 0x1035671cu);
}

void resolveMaterialHandleB_03a10a44(u8* self, u8* table, u32 key) {
    resolveMeshMaterialHandle(self, table, key, 0x10357c40u);
}

void destroyRenderResource_03a161ec(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x64u, 0x10358838u);
    callVoid(0x0308ead0u, self + 0x50u);
    u8* res = readPtr(self + 0x60u);
    if (res != nullptr) {
        u8* mgr = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readGuestU32(readU32(mgr + 0x0cu) + 0x3cu), mgr, res);
        writeU32(self + 0x5cu, 0u);
        writeU32(self + 0x60u, 0u);
    }
    callVoid(0x0420cd64u, self, 2u, 0x28u, 0x0399cc74u, 0u, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void setupTextureHeaderDesc_03a7fe34(u8* self, u8* srcInfo) {
    callVoid(0x03b4ace8u, self + 0x18u);
    writeU16(self + 0x98u, static_cast<u16>(callU32(0x03b48584u, readU32(self + 0x2cu))));
    callVoid(0x03a7e4b8u, self, readU32(self + 0x1cu), readU32(self + 0x20u),
             readU32(self + 0x24u));
    callVoid(0x03a7e5b8u, self, readU32(srcInfo + 0x10u), 1u);
    const u32 swizzle = readU32(srcInfo + 0x84u);
    const u32 s0 = callU32(0x03b485ccu, swizzle >> 24u);
    const u32 s1 = callU32(0x03b485ccu, (swizzle >> 16u) & 0xffu);
    const u32 s2 = callU32(0x03b485ccu, (swizzle >> 8u) & 0xffu);
    const u32 s3 = callU32(0x03b485ccu, swizzle & 0xffu);
    callVoid(0x03a7e824u, self, s0, s1, s2, s3);
    callVoid(0x03a7fd28u);
}

void configureVertexStride_03a84a34(u8* self, const u8* vec3Ptr, u32 stride, u32 totalSize) {
    callVoid(0x03a8490cu, self);
    writeU32(self + 0x140u, readU32(vec3Ptr + 0x00u));
    writeU32(self + 0x144u, readU32(vec3Ptr + 0x04u));
    writeU32(self + 0x148u, readU32(vec3Ptr + 0x08u));
    writeU32(self + 0x14cu, stride);
    if (stride == 0u) {
        writeU32(self + 0x150u, 1u);
        writeU32(self + 0x154u, totalSize);
        callVoid(0x03a849f0u, self, 0u, totalSize);
    } else {
        const u32 count = totalSize / stride;
        const u32 alignedSize = stride * count;
        writeU32(self + 0x150u, count);
        writeU32(self + 0x154u, alignedSize);
        callVoid(0x03a849f0u, self, 0u, alignedSize);
    }
}

void uploadMeshBuffers_03a84f14(u8* self) {
    botw::GuestLocal<std::array<botw::be<u32>, 3>> vtxDesc{};
    (*vtxDesc.ptr())[0] = readU32(self + 0x21cu);
    (*vtxDesc.ptr())[1] = readU32(self + 0x220u);
    (*vtxDesc.ptr())[2] = readU32(self + 0x224u);
    callVoid(0x03a7e6f8u, self + 0x17cu, vtxDesc.ptr()->data(), 0u);
    callVoid(0x03a4d724u, self + 0x21cu, readU32(self + 0x1b4u));
    if (readU32(self + 0x228u) != 0u) {
        botw::GuestLocal<std::array<botw::be<u32>, 3>> idxDesc{};
        (*idxDesc.ptr())[0] = readU32(self + 0x228u);
        (*idxDesc.ptr())[1] = readU32(self + 0x22cu);
        (*idxDesc.ptr())[2] = readU32(self + 0x230u);
        callVoid(0x03a7e764u, self + 0x17cu, idxDesc.ptr()->data());
        callVoid(0x03a4d724u, self + 0x228u, readU32(self + 0x1bcu));
    }
    callVoid(0x03a82dc8u, self, self + 0x17cu);
    writeU8(self + 0x698u, readU8(self + 0x698u) | 1u);
}

void initRenderStageBuffers_03a5c8ac(u8* self, u8* a1, u32 a2, u32 a3, u8* a4) {
    writeU32(self + 0xdd0u, a2);
    writeU32(self + 0xdd4u, a3);
    callVoid(0x03b2841cu, self + 0x380u, a1, 1u, a4);
    callVoid(0x0308eaccu, self + 0xdc4u, readU32(self + 0xdd0u), a4, 4u);
    callVoid(0x0308eaccu, self + 0x125cu, readU32(self + 0xdd0u), a4, 4u);
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = 0x1036001cu;
    str.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x03abd63cu, self + 0x198u, a1, str.ptr(), a4);
}

void initDynamicDrawBuffer_03a9b9b0(u8* self, u8* heap) {
    botw::GuestLocal<std::array<u8, 12>> viewA{};
    botw::GuestLocal<std::array<u8, 12>> viewB{};
    writeU32(self + 0x00u, 0x800u);
    callVoid(0x03a4db98u, self + 0xb8u, 0x6000u, heap, 4u, 0u);
    callVoid(0x03a4d844u, viewA.ptr()->data(), self + 0xb8u, 0u);
    callVoid(0x03a4db98u, self + 0x230u, readU32(self + 0x00u) << 1u, heap, 4u, 0u);
    callVoid(0x03a4d844u, viewB.ptr()->data(), self + 0x230u, 0u);
    callVoid(0x03a8431cu, self + 0x04u, 1u, heap);
    callVoid(0x03a9b720u, self, readU32(self + 0x00u));
}

} // namespace ksys

BOTW_EXPORT(0x035f8d7c, &ksys::acquireEntryRef_035f8d7c);
BOTW_EXPORT(0x03610348, &ksys::applyNodeTint_03610348);
BOTW_EXPORT(0x0362964c, &ksys::dispatchGuardedCallback_0362964c);
BOTW_EXPORT(0x0369d144, &ksys::queryRangeEffect_0369d144);
BOTW_EXPORT(0x036bedbc, &ksys::swapRecord24_036bedbc);
BOTW_EXPORT(0x036eacb4, &ksys::initPrimaryChannelHandles_036eacb4);
BOTW_EXPORT(0x036ee638, &ksys::initSecondaryChannelHandles_036ee638);
BOTW_EXPORT(0x03743cd0, &ksys::decrementActiveCount_03743cd0);
BOTW_EXPORT(0x037b5e8c, &ksys::resolveActorAndDispatch_037b5e8c);
BOTW_EXPORT(0x0380091c, &ksys::allocFromCoreOrRouter_0380091c);
BOTW_EXPORT(0x0385c064, &ksys::pushTimedQueueEntry_0385c064);
BOTW_EXPORT(0x03863a14, &ksys::updateTableNodeMetric_03863a14);
BOTW_EXPORT(0x038f5414, &ksys::formatAndPushDebugEntry_038f5414);
BOTW_EXPORT(0x03917068, &ksys::resetAudioMonitorState_03917068);
BOTW_EXPORT(0x0272794c, &ksys::enterEnableFlagAction_0272794c);
BOTW_EXPORT(0x02784dc4, &ksys::evalClampedRate_02784dc4);
BOTW_EXPORT(0x027d9ff0, &ksys::enterParamU32Action_027d9ff0);
BOTW_EXPORT(0x0287de0c, &ksys::tryApplyOffsetToActor_0287de0c);
BOTW_EXPORT(0x0290c0d8, &ksys::enterParamPtrAction_0290c0d8);
BOTW_EXPORT(0x029c0974, &ksys::trySendMessageToActor_029c0974);
BOTW_EXPORT(0x02ae2cfc, &ksys::updateCooldownTimer_02ae2cfc);
BOTW_EXPORT(0x020078f0, &ksys::constructActorBehaviorA_020078f0);
BOTW_EXPORT(0x0205d31c, &ksys::initActorEffectParams_0205d31c);
BOTW_EXPORT(0x0247d7fc, &ksys::constructActorBehaviorB_0247d7fc);
BOTW_EXPORT(0x0249b270, &ksys::constructTimerNode_0249b270);
BOTW_EXPORT(0x02592eb8, &ksys::triggerRandomTimedAction_02592eb8);
BOTW_EXPORT(0x028b5388, &ksys::updateSmoothedTargetValue_028b5388);
BOTW_EXPORT(0x029a3678, &ksys::findActorBoneWorldPos_029a3678);
BOTW_EXPORT(0x02a2921c, &ksys::dispatchLockedSlotAction_02a2921c);
BOTW_EXPORT(0x02a3e628, &ksys::acquireRefCountedNode_02a3e628);
BOTW_EXPORT(0x03c3cf30, &ksys::openAudioStreamPath_03c3cf30);
BOTW_EXPORT(0x03c2d5dc, &ksys::finishStreamReadIfReady_03c2d5dc);
BOTW_EXPORT(0x03c95914, &ksys::releaseDecoderResources_03c95914);
BOTW_EXPORT(0x03c133d4, &ksys::readSubStreamDescriptor_03c133d4);
BOTW_EXPORT(0x03c2193c, &ksys::openBufferedAudioSource_03c2193c);
BOTW_EXPORT(0x03c548d8, &ksys::initScaledRegionView_03c548d8);
BOTW_EXPORT(0x03c5c268, &ksys::computePackedBlockLayout_03c5c268);
BOTW_EXPORT(0x03c4adc0, &ksys::initTextureSlotView_03c4adc0);
BOTW_EXPORT(0x03c58fb4, &ksys::registerGlyphTexCoords_03c58fb4);
BOTW_EXPORT(0x03c9ba60, &ksys::resetCodecFourCCTable_03c9ba60);
BOTW_EXPORT(0x03ca6aa4, &ksys::growCodecBufferA_03ca6aa4);
BOTW_EXPORT(0x03cc4968, &ksys::growCodecBufferB_03cc4968);
BOTW_EXPORT(0x03cc6d5c, &ksys::growCodecBufferC_03cc6d5c);
BOTW_EXPORT(0x03cc789c, &ksys::growCodecBufferD_03cc789c);
BOTW_EXPORT(0x039d6d98, &ksys::bindEffectObjectNode_039d6d98);
BOTW_EXPORT(0x03a04108, &ksys::resolveMaterialHandleA_03a04108);
BOTW_EXPORT(0x03a10a44, &ksys::resolveMaterialHandleB_03a10a44);
BOTW_EXPORT(0x03a161ec, &ksys::destroyRenderResource_03a161ec);
BOTW_EXPORT(0x03a7fe34, &ksys::setupTextureHeaderDesc_03a7fe34);
BOTW_EXPORT(0x03a84a34, &ksys::configureVertexStride_03a84a34);
BOTW_EXPORT(0x03a84f14, &ksys::uploadMeshBuffers_03a84f14);
BOTW_EXPORT(0x03a5c8ac, &ksys::initRenderStageBuffers_03a5c8ac);
BOTW_EXPORT(0x03a9b9b0, &ksys::initDynamicDrawBuffer_03a9b9b0);
