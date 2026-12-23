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

struct [[maybe_unused]] GuestBufferedSafeString128 {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, 128> data;
};

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    std::array<u8, 2> pad;
    botw::be<u32> overflowArgArea;
    botw::be<u32> regSaveArea;
};

struct [[maybe_unused]] GuestRegSaveArea {
    std::array<botw::be<u32>, 8> gprs;
    std::array<botw::be<f64>, 8> fprs;
};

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

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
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

[[maybe_unused]] inline f32 fselF32(f32 test, f32 a, f32 b) { return test >= 0.0f ? a : b; }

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

[[maybe_unused]] inline u8* initFourVec3Pod(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x00u, 0u);
    writeU8(self + 0x01u, 0u);
    const u32 v0 = readGuestU32(0x10549dd0u);
    const u32 v1 = readGuestU32(0x10549dd4u);
    const u32 v2 = readGuestU32(0x10549dd8u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 base = 0x04u + i * 0x0cu;
        writeU32(self + base + 0x00u, v0);
        writeU32(self + base + 0x04u, v1);
        writeU32(self + base + 0x08u, v2);
    }
    return self;
}

[[maybe_unused]] inline void dispatchWeightedThreshold(u8* self, u32 fieldOff, u32 trueFn,
                                                       u32 falseFn) {
    const u32 randBits = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 unitRand =
        std::bit_cast<f32>((randBits >> 9u) | 0x3f800000u) - readGuestF32(0x102d6b30u);
    const f32 scaled = unitRand * readGuestF32(0x102d6b34u);
    u8* sub = readPtr(self + 0x134u);
    u8* entry = readPtr(sub + 0x1bcu);
    const u32 idx = readU32(self + 0x144u);
    if (idx < readU32(sub + 0x1b8u)) {
        entry += idx * 0x7cu;
    }
    if (scaled < readF32(entry + fieldOff)) {
        callVoid(trueFn, self);
        return;
    }
    callVoid(falseFn, self);
}

[[maybe_unused]] inline s32 worldToGridCoord(f32 coord, const u8* grid, u32 subOff, u32 addOff) {
    const f32 ratio = coord / readGuestF32(0x102e9584u);
    s32 cell = fctiwz(static_cast<f64>(ratio));
    const f32 cellF =
        static_cast<f32>(s32ToF64Sub(static_cast<u32>(cell), readGuestF64(0x102e9318u)));
    if (cellF != ratio && ratio < readGuestF32(0x102e9310u)) {
        cell -= 1;
    }
    return ((cell - readS32(grid + subOff)) + readS32(grid + addOff) + 23) % 47;
}

[[maybe_unused]] inline f32 lookupCurveTable(f32 x, u32 tableAddr) {
    const f32 minX = readGuestF32(0x1033f038u);
    const f32 scale = readGuestF32(0x1033f088u);
    const f32 denom = readGuestF32(0x1033f084u);
    s32 idx = 0;
    if (x < minX) {
        idx = fctiwz(static_cast<f64>(minX * scale));
    } else {
        const f32 maxX = readGuestF32(0x1033f050u);
        const f32 clamped = (x > maxX) ? maxX : x;
        idx = fctiwz(static_cast<f64>(clamped * scale));
    }
    return readGuestF32(tableAddr + static_cast<u32>(idx) * 4u) / denom;
}

} // namespace

namespace ksys {

u32 resolveEntryInfo_0310f0f8(u8* self, u8* outInfo, u8* entry) {
    botw::GuestLocal<std::array<u8, 4>> localA{};
    botw::GuestLocal<std::array<u8, 8>> localB{};
    callVoid(0x0396d1f8u, localA.ptr()->data(), readU32(entry + 0x04u));
    callVoid(0x0396cf14u, localB.ptr()->data());
    if (callS32(0x0396d364u, localA.ptr()->data(), localB.ptr()->data(), readU32(self + 0x40u)) ==
        0) {
        writeU32(outInfo, 0x10280e70u);
        return 0u;
    }
    return callU32(0x0396c300u, entry, outInfo, localB.ptr()->data());
}

void computeGridCellCenter_0312f51c(const u8* self, s32 idx, u8* outVec) {
    const f64 bias = readGuestF64(0x102849c8u);
    const s32 cellX = static_cast<s32>(static_cast<s8>(readU8(self + 0x260u)));
    const s32 xScaled = cellX * 1000 - 5000 + (idx % 2) * 500 + 250;
    writeF32(outVec + 0x00u, static_cast<f32>(s32ToF64Sub(static_cast<u32>(xScaled), bias)));

    const s32 cellZ = static_cast<s32>(static_cast<s8>(readU8(self + 0x261u)));
    const s32 zScaled = cellZ * 1000 - 4000 + (idx / 2) * 500 + 250;
    writeF32(outVec + 0x08u, static_cast<f32>(s32ToF64Sub(static_cast<u32>(zScaled), bias)));
    writeF32(outVec + 0x04u, readGuestF32(0x102846f0u));
}

void applyChannelMask_03177af8(u8* self, const u8* channelPtr, u32 mask) {
    const u32 ch = readU32(channelPtr);
    const u32 shift = ch & 0x3fu;
    const u32 bit = (shift < 32u) ? (1u << shift) : 0u;
    writeU8(self + 0x0cu, static_cast<u8>(readU8(self + 0x0cu) | (bit & 0xffu)));
    if (ch == 2u) {
        callVoid(0x03177428u, self + 0x10u, 2u);
        writeU32(self + 0x44u, readU32(self + 0x44u) | mask);
        writeU32(self + 0x48u, 0xffffffffu);
    } else {
        callVoid(0x03177428u, self + 0x10u, ch);
        writeU16(self + 0x40u, static_cast<u16>(readU16(self + 0x40u) | (mask & 0xffu)));
        writeU32(self + 0x48u, 0xffffffffu);
    }
}

u8* constructDerivedObjectA_032859d0(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x544u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03795650u, self, arg);
    writeU32(self + 0xe8u, 0x102a0a28u);
    writeU32(self + 0xecu, 0x102a0ef0u);
    writeU32(self + 0x00u, 0x102a0ec8u);
    writeU32(self + 0xf0u, 0x102a0ed8u);
    writeU8(self + 0x541u, 0u);
    writeU8(self + 0x542u, 0u);
    writeU8(self + 0x543u, 0u);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x53cu, 0u);
    writeU8(self + 0x540u, 0u);
    writeU32(self + 0x7cu, 0u);
    return self;
}

void initGlobalRenderConfig_0336449c() {
    const u32 valA = readGuestU32(0x102b4f40u);
    const u32 valB = readGuestU32(0x102b5160u);
    const u32 valC = readGuestU32(0x102b5168u);
    writeGuestU32(0x1054f51cu, readGuestU32(0x102b515cu));
    writeGuestU32(0x1054f528u, valA);
    writeGuestU32(0x1054f52cu, valB);
    writeGuestU32(0x1054f530u, valA);
    writeGuestU32(0x1054f524u, 0x008004efu);
    writeGuestU32(0x1054f518u, 0u);
    writeGuestU32(0x1054f54cu, valC);
    writeGuestU32(0x1054f550u, valB);
    writeGuestU32(0x1054f554u, valC);
    writeGuestU32(0x1054f540u, valA);
    writeGuestU32(0x1054f544u, readGuestU32(0x102b4f48u));
    writeGuestU32(0x1054f548u, readGuestU32(0x102b5164u));
    writeGuestU32(0x1054f534u, valA);
    writeGuestU32(0x1054f538u, valA);
    writeGuestU32(0x1054f53cu, valA);
    writeGuestU32(0x1054f520u, readGuestU32(0x102b5020u));
}

void configureViewportRect_034096e8(u8* self) {
    const u32 defaultVal = readGuestU32(0x102c04f4u);
    writeU32(self + 0xc5cu, defaultVal);
    writeU32(self + 0xc60u, defaultVal);
    u8* pair = callPtr(0x03405a9cu);
    const u32 p0 = readU32(pair + 0x00u);
    const u32 p1 = readU32(pair + 0x04u);
    botw::GuestLocal<std::array<botw::be<u32>, 6>> rect{};
    (*rect.ptr())[0] = 0x356u;
    (*rect.ptr())[1] = 0x1e0u;
    (*rect.ptr())[2] = p0;
    (*rect.ptr())[3] = p1;
    if (readU8(self + 0xc1eu) == 1u) {
        (*rect.ptr())[0] = p0;
        (*rect.ptr())[1] = p1;
        (*rect.ptr())[2] = 0x356u;
        (*rect.ptr())[3] = 0x1e0u;
        (*rect.ptr())[4] = p0;
        (*rect.ptr())[5] = p1;
    }
    callVoid(0x034096d0u, 1u, rect.ptr()->data());
    writeU32(self + 0x15cu, readU32(self + 0x15cu) | 1u);
}

u32 reportFatalPanic_0346b1cc() {
    botw::GuestLocal<std::array<u8, 24>> streamHdr{};
    botw::GuestLocal<std::array<u8, 512>> streamBuf{};
    callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
    callVoid(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x102c8de0u));
    const s32 res =
        callS32(0x03f7bebcu, 0x478e0ff8u, streamBuf.ptr()->data(), guestPtr(0x102c8e0cu), 0x699u);
    if (res != 0) {
#if BOTW_GUEST_LAYOUT
        *botw::guest_to_host<volatile u8>(0u) = 0u;
#endif
    }
    callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
    return 0u;
}

void loadFormattedResource_034bf370(u8* self, u8* arg) {
    botw::GuestLocal<GuestBufferedSafeString128> str{};
    str.ptr()->cstr = toGuestAddr(str.ptr()->data.data());
    str.ptr()->vtbl = 0x10263950u;
    str.ptr()->bufSize = 0x80;
    callVoid(0x030b0fbcu, str.ptr());
    writeU8(guestPtr(static_cast<u32>(str.ptr()->cstr)), readGuestU8(0x10263a00u));
    str.ptr()->vtbl = 0x102cc374u;
    u8* node = callPtr(0x03804340u, self + 0x04u, readU32(self + 0x18u), readU32(self + 0x78u),
                       readU32(readPtr(self + 0x0cu) + 0x30u), arg, str.ptr());
    writePtr(self + 0x7cu, node);
    if (node == nullptr) {
        callVoid(0x034bdafcu, self);
    }
}

void acquireOrInsertEntry_03512208(u8* self, const u8* keyPtr, u32 value) {
    const u32 key = readU32(keyPtr);
    u8* mutex = self + 0x20u;
    callVoid(0x030bb668u, mutex);
    botw::GuestLocal<botw::be<u32>> lookupKey{};
    *lookupKey.ptr() = key;
    u8* found = callPtr(0x03512088u, self, lookupKey.ptr());
    if (found == nullptr) {
        botw::GuestLocal<std::array<botw::be<u32>, 3>> insertItem{};
        (*insertItem.ptr())[0] = key;
        (*insertItem.ptr())[1] = 0u;
        (*insertItem.ptr())[2] = value;
        callVoid(0x035120e8u, self, insertItem.ptr()->data());
        callVoid(0x030bb69cu, mutex);
    } else {
        writeS32(found + 0x04u, readS32(found + 0x04u) + 1);
        callVoid(0x030bb69cu, mutex);
    }
}

void dispatchThresholdActionA_0351fb40(u8* self) {
    dispatchWeightedThreshold(self, 0x28u, 0x0351f49cu, 0x0351fa94u);
}

void dispatchThresholdActionB_0351ff1c(u8* self) {
    dispatchWeightedThreshold(self, 0x78u, 0x0351fbe8u, 0x0351fd74u);
}

s32 sumStageUpdateResults_0356bbd8(u8* self) {
    s32 total = 0;
    const u8 stageMode = readU8(readPtr(readGuestPtr(0x1047c390u) + 0x3cu) + 0x06u);
    botw::GuestLocal<u8> flag{};
    *flag.ptr() = 0u;
    if (((readU8(self + 0x13f0u) >> 1u) & 1u) != 0u && readGuestU8(0x1047056fu) != 0u) {
        total = callS32(0x0356b3ecu, self, static_cast<u32>(stageMode), flag.ptr());
    }
    const s32 next = callS32(0x0356b6a0u, self, static_cast<u32>(stageMode), flag.ptr());
    callVoid(0x0356b914u, self, static_cast<u32>(stageMode), flag.ptr());
    return total + next;
}

void bindOptionalActorPair_0358602c(u8* self) {
    writeU32(self + 0x24u, 0u);
    u8* mgr = callPtr(0x03bb14d8u);
    if (mgr != nullptr) {
        botw::GuestLocal<GuestSafeString> str{};
        str.ptr()->cstr = 0x102e591cu;
        str.ptr()->vtbl = kSafeStringVtblAddr;
        u8* first = callPtr(0x03bbffb8u, mgr, str.ptr());
        str.ptr()->cstr = 0x102e5924u;
        str.ptr()->vtbl = kSafeStringVtblAddr;
        u8* second = callPtr(0x03bbffb8u, mgr, str.ptr());
        callVoid(0x0359ccecu, self + 0x24u, second, first);
    }
}

u8 queryFlagStateByIndex_036000d0(u32 idx) {
    botw::GuestLocal<u8> outVal{};
    *outVal.ptr() = 0u;
    u8* holder = readGuestPtr(0x1046d5b0u);
    u8* mgr = readPtr(readPtr(holder + 0x710u));
    const u8 flag = readU8(holder + 0x714u);
    if (idx == 0x13u) {
        botw::GuestLocal<GuestSafeString> str{};
        str.ptr()->cstr = 0x102f7b00u;
        str.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x0320fa14u, mgr, outVal.ptr(), str.ptr(), static_cast<u32>(flag), 1u);
    } else {
        u8* entry = readGuestPtr(0x1055834cu);
        if (idx < readGuestU32(0x10558348u)) {
            entry += idx * 8u;
        }
        callVoid(0x0320fa14u, mgr, outVal.ptr(), entry, static_cast<u32>(flag), 1u);
    }
    return *outVal.ptr();
}

f32 wrapAngleMod_037cd910(f32 angle) {
    const f32 halfPeriod = readGuestF32(0x1031ca1cu);
    const f32 period = readGuestF32(0x1031ca18u);
    const f32 shifted = (angle > halfPeriod) ? (angle + halfPeriod) : (angle - halfPeriod);
    const s32 q = fctiwz(static_cast<f64>(shifted / period));
    const f32 qf = static_cast<f32>(s32ToF64Sub(static_cast<u32>(q), readGuestF64(0x1031ca08u)));
    return -std::fmaf(qf, period, -angle);
}

u8* constructDerivedNodeC_03814e54(u8* self, u32 a1, u32 a2, u8 a3, u32 a4) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x94u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = 0x10321facu;
    str.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x0348f18cu, self, 3u, 0u, a1, str.ptr(), a4, 1u);
    writeU32(self + 0x8cu, a2);
    writeU8(self + 0x90u, a3);
    writeU32(self + 0x10u, 0x10322080u);
    writeU32(self + 0x0cu, 0x10322008u);
    return self;
}

void finalizeDualHandles_0382b2dc(u8* self) {
    writeU32(self + 0x90u, readU32(self + 0x90u) | 0x400u);
    writeU32(readPtr(self + 0x48u) + 0x04u, 0u);
    if (u8* first = readPtr(self + 0x40u); first != nullptr) {
        callVoid(0x03b8844cu, first);
        u8* cur = readPtr(self + 0x40u);
        writeU8(cur + 0x50u, readU8(cur + 0x50u) | 8u);
    }
    u8* second = readPtr(self + 0x44u);
    if (second == nullptr) {
        writeU32(self + 0x90u, readU32(self + 0x90u) | 0x200000u);
        return;
    }
    callVoid(0x03b91308u, second);
    callVoid(0x0382b130u, self);
    u8* curSecond = readPtr(self + 0x44u);
    writeU8(curSecond + 0x50u, readU8(curSecond + 0x50u) | 8u);
}

u32 computeMaxAbsBoundsZ_038697ac(u8* obj, u8* outMaxAbsZ) {
    writeF32(outMaxAbsZ, readGuestF32(0x10329128u));
    botw::GuestLocal<std::array<botw::be<u32>, 3>> vecA{};
    botw::GuestLocal<std::array<botw::be<u32>, 3>> vecB{};
    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);
    (*vecA.ptr())[0] = z0;
    (*vecA.ptr())[1] = z1;
    (*vecA.ptr())[2] = z2;
    (*vecB.ptr())[0] = z0;
    (*vecB.ptr())[1] = z1;
    (*vecB.ptr())[2] = z2;
    if (callS32(0x030e1e64u, obj, vecA.ptr()->data(), vecB.ptr()->data()) == 0) {
        return 0u;
    }
    const f32 absA = std::fabs(std::bit_cast<f32>(static_cast<u32>((*vecA.ptr())[2])));
    const f32 absB = std::fabs(std::bit_cast<f32>(static_cast<u32>((*vecB.ptr())[2])));
    writeF32(outMaxAbsZ, fselF32(absA - absB, absA, absB));
    return 1u;
}

u32 allocateSlotWithLock_038f0248(u8* self, u32 key, u32 argA, u32 argB) {
    u8* mutex = self + 0x320u;
    callVoid(0x030bb668u, mutex);
    u8* slot = callPtr(0x038efe14u, self, key);
    if (slot == nullptr) {
        callVoid(0x030bb69cu, mutex);
        return 0xffffffffu;
    }
    callVoid(0x038f022cu, slot, key, argA);
    const u32 id = readU32(self + 0x35cu);
    writeU32(slot + 0x7cu, id);
    writeU32(self + 0x35cu, id + 1u);
    writeU32(slot + 0x80u, argB);
    callVoid(0x030bb69cu, mutex);
    return id;
}

void packNodeFlags_03975274(u8* self, u32 unusedArg, const u8* src) {
    (void)unusedArg;
    const u16 flagBit = ((readU8(src + 0xbcu) & 7u) == 1u) ? 1u : 0u;
    const u32 slotIdx = (((readU32(src + 0x70u) >> 10u) & 1u) != 0u) ? 2u : 0u;
    botw::GuestLocal<botw::be<u32>> handle{};
    *handle.ptr() = readU32(self + slotIdx * 0x80u + 0x14u);
    if (static_cast<u32>(*handle.ptr()) == 0u) {
        writeU16(self + 0x78cu,
                 static_cast<u16>((readU16(self + 0x78eu) & 0x3fffu) | (flagBit << 15u)));
    } else {
        const u16 val = static_cast<u16>(callU32(0x042166a0u, handle.ptr(), 4u));
        writeU16(self + 0x78cu, static_cast<u16>((readU16(self + 0x78eu) & 7u) |
                                                 ((val & 0xfffu) << 3u) | (flagBit << 15u)));
    }
}

void setupAndDispatchSlot_039788bc(u8* self, u32 a1, u32 a2, u32 a3) {
    callVoid(0x03a75920u, self + 0x78cu);
    writeU32(self + 0x7c8u, 0u);
    writePtr(self + 0x7a8u, self + 0x19d0u);
    if (((readU32(self + 0x788u) >> 2u) & 1u) == 0u) {
        callVoid(0x03976bacu, self, a1, 0u);
        return;
    }
    callVoid(0x03977cccu, self, a1, 0u, a2, a3);
}

u8* constructDerivedObjectB_032822d0(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x574u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03282c50u, self, arg);
    writeU32(self + 0x00u, 0x102a0244u);
    writeU32(self + 0xe8u, 0x1029fd74u);
    writeU32(self + 0xecu, 0x102a026cu);
    writeU32(self + 0xf0u, 0x102a0254u);
    writeU32(self + 0x570u, 0x80000000u);
    botw::GuestLocal<botw::be<u32>> initVal{};
    *initVal.ptr() = 0x22u;
    callVoid(0x034b8d18u, self + 0x570u, initVal.ptr());
    return self;
}

f32 raycastScaledDir_032c5818(u8* unusedObj, u8* worldCtx, const u8* dirVec) {
    (void)unusedObj;
    const f32 scale = readGuestF32(0x102a786cu);
    botw::GuestLocal<std::array<botw::be<f32>, 3>> scaledDir{};
    (*scaledDir.ptr())[0] = readF32(dirVec + 0x00u) * scale;
    (*scaledDir.ptr())[1] = readF32(dirVec + 0x04u) * scale;
    (*scaledDir.ptr())[2] = readF32(dirVec + 0x08u) * scale;
    botw::GuestLocal<std::array<botw::be<u32>, 3>> origin{};
    (*origin.ptr())[0] = readGuestU32(0x10549de8u);
    (*origin.ptr())[1] = readGuestU32(0x10549decu);
    (*origin.ptr())[2] = readGuestU32(0x10549df0u);
    botw::GuestLocal<botw::be<f32>> outDist{};
    botw::GuestLocal<std::array<u8, 52>> xform{};
    callVoid(0x020225b4u, xform.ptr()->data(), scaledDir.ptr()->data());
    callVoid(0x037cee90u, origin.ptr()->data(), outDist.ptr(), worldCtx, xform.ptr()->data(),
             guestPtr(0x10549de8u));
    return static_cast<f32>(*outDist.ptr());
}

u8* initFourVec3PodA_03332a20(u8* self) { return initFourVec3Pod(self); }

u8* initFourVec3PodB_0333b0f4(u8* self) { return initFourVec3Pod(self); }

u32 resolveLinkedValue_0337b5a0(u8* self, u8* outStr, u8* node) {
    if (node == nullptr || callS32(0x03458d44u, node) != 0) {
        callVoid(0x031f9dc0u, outStr, 0u);
        return 0u;
    }
    botw::GuestLocal<botw::be<u32>> flag{};
    *flag.ptr() = 1u;
    u8* resolved = callPtr(0x03458d18u, node, flag.ptr());
    return callU32(0x0337b4d0u, self, outStr, resolved);
}

void bindSlotAndNotify_033bce10(u8* self, u32 idx, u32 target) {
    u8* slot = (idx < 6u) ? (self + idx * 0x10u) : self;
    callVoid(0x0378dce8u, slot, target, 0u);
    botw::GuestLocal<std::array<u8, 12>> handle{};
    writeU8(handle.ptr()->data() + 0x00u, 0u);
    writeU32(handle.ptr()->data() + 0x04u, 0u);
    callVoid(0x031f9dc0u, handle.ptr()->data(), target);
    writeU8(handle.ptr()->data() + 0x08u, 0u);
    callVoid(0x030e895cu, handle.ptr()->data(), readU32(self + 0x60u));
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
}

u8* constructMatrixArrayNode_03463028(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102c8b98u);
    writeU32(self + 0x08u, readGuestU32(0x10549de8u));
    writeU32(self + 0x0cu, readGuestU32(0x10549decu));
    writeU32(self + 0x10u, readGuestU32(0x10549df0u));
    writeU32(self + 0x14u, readGuestU32(0x10549df4u));
    writeU32(self + 0x18u, readGuestU32(0x10549df8u));
    writeU32(self + 0x20u, readGuestU32(0x102c8b70u));
    writeU32(self + 0x1cu, readGuestU32(0x10549dfcu));
    callVoid(0x04211384u, self + 0x24u, 0x10u);
    return self;
}

u8* constructDebugNode_034d1570(u8* self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x44u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x034d1090u, self, a1, 0u, a3);
    writeU32(self + 0x40u, 1u);
    writeU32(self + 0x3cu, 0x102cd310u);
    u8* resolved = callPtr(0x03800f24u, readGuestPtr(0x1047c3d8u), a5);
    u8* child = callPtr(0x034c97f0u, resolved, a2, a4, 0u, 0u);
    writePtr(self + 0x04u, child);
    return self;
}

void drawColoredPrimitive_0350c4cc(u8* unusedObj, u8* drawer, u32 arg, u32 unusedArg,
                                   const u8* scalePtr, s32 altColor) {
    (void)unusedObj;
    (void)unusedArg;
    const u32 savedState = readU32(drawer + 0x00u);
    const u32 baseAddr = (altColor != 0) ? 0x1054a55cu : 0x1054a54cu;
    botw::GuestLocal<std::array<botw::be<u32>, 4>> color{};
    (*color.ptr())[0] = readGuestU32(baseAddr + 0x00u);
    (*color.ptr())[1] = readGuestU32(baseAddr + 0x04u);
    (*color.ptr())[2] = readGuestU32(baseAddr + 0x08u);
    (*color.ptr())[3] = readGuestU32(baseAddr + 0x0cu);
    callVoid(0x030a5818u, readF32(scalePtr), drawer, arg, color.ptr()->data());
    callVoid(0x030a51c4u, drawer, savedState);
}

void markFlagsAndAddTags_0351fbe8(u8* self) {
    if ((readU8(self + 0x6cu) & 1u) != 0u) {
        botw::GuestLocal<GuestSafeString> str{};
        str.ptr()->cstr = 0x102d6b40u;
        str.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x0354ed84u, self + 0x0cu, str.ptr());
        str.ptr()->cstr = 0x102d6b38u;
        str.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x0354ed84u, self + 0x0cu, str.ptr());
        str.ptr()->cstr = 0x102d6b44u;
        str.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x0354ed84u, self + 0x0cu, str.ptr());
    }
    writeU8(self + 0x14cu, readU8(self + 0x14cu) | 7u);
}

void resetEffectEmitterState_0352a080(u8* self) {
    writeU32(self + 0x184u, 0u);
    writeU32(self + 0x19cu, 0u);
    writeU32(self + 0x1a0u, 0u);
    writeU32(self + 0x1a4u, 0u);
    writeU8(self + 0x18cu, 0u);
    writeU32(self + 0x1acu, 0xffffffffu);
    writeU32(self + 0x1b0u, 0u);
    writeU8(self + 0x1a8u, 0u);
    writeU32(self + 0x188u, readGuestU32(0x102d8ae8u));
    callVoid(0x0352a038u, self);
    const u32 count = readU32(readPtr(self + 0x134u) + 0x1bcu);
    const f32 countF = static_cast<f32>(u32ToF64Sub(count, readGuestF64(0x102d8af0u)));
    writeF32(self + 0x180u, (readGuestF32(0x102d8aecu) / countF) * readGuestF32(0x102d8af8u));
    callVoid(0x03539c2cu, readPtr(self + 0x1c4u));
}

void destroyDerivedObjectA_03595e68(u8* self, u32 deleteFlags) {
    if (self != nullptr) {
        writeU32(self + 0xe8u, 0x102e72d0u);
        writeU32(self + 0x00u, 0x102e7770u);
        writeU32(self + 0xf0u, 0x102e7780u);
        writeU32(self + 0xecu, 0x102e7798u);
        callVoid(0x0359699cu, readPtr(readGuestPtr(0x1047c390u) + 0x50u), self);
        callVoid(0x030bb614u, self + 0x568u, 2u);
        callVoid(0x03796418u, self, 0u);
        if ((deleteFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

s32 worldToGridCoordX_035b788c(f32 coord, const u8* grid) {
    return worldToGridCoord(coord, grid, 0xdf88u, 0xdf80u);
}

s32 worldToGridCoordZ_035b7930(f32 coord, const u8* grid) {
    return worldToGridCoord(coord, grid, 0xdf8cu, 0xdf84u);
}

void formatAndDispatchSlotMsg_03618b5c(u8* self, u32 idx, const u8* fmt, u32 a3, u32 a4, u32 a5,
                                       u32 a6, u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5,
                                       f64 f6, f64 f7, f64 f8) {
    botw::GuestLocal<GuestRegSaveArea> regSave{};
    (*regSave.ptr()).gprs[0] = toGuestAddr(self);
    (*regSave.ptr()).gprs[1] = idx;
    (*regSave.ptr()).gprs[2] = toGuestAddr(fmt);
    (*regSave.ptr()).gprs[3] = a3;
    (*regSave.ptr()).gprs[4] = a4;
    (*regSave.ptr()).gprs[5] = a5;
    (*regSave.ptr()).gprs[6] = a6;
    (*regSave.ptr()).gprs[7] = a7;
    (*regSave.ptr()).fprs[0] = f1;
    (*regSave.ptr()).fprs[1] = f2;
    (*regSave.ptr()).fprs[2] = f3;
    (*regSave.ptr()).fprs[3] = f4;
    (*regSave.ptr()).fprs[4] = f5;
    (*regSave.ptr()).fprs[5] = f6;
    (*regSave.ptr()).fprs[6] = f7;
    (*regSave.ptr()).fprs[7] = f8;

    botw::GuestLocal<std::array<botw::be<u32>, 8>> overflowArea{};
    botw::GuestLocal<GuestVaList> vaList{};
    vaList.ptr()->gpr = 3u;
    vaList.ptr()->fpr = 0u;
    vaList.ptr()->pad = {0u, 0u};
    vaList.ptr()->overflowArgArea = toGuestAddr(overflowArea.ptr());
    vaList.ptr()->regSaveArea = toGuestAddr(regSave.ptr());

    u8* entry = readPtr(self + 0x38u);
    if (idx < readU32(self + 0x34u)) {
        entry += idx * 0x9cu;
    }
    callVoid(0x030b0e98u, entry, fmt, vaList.ptr());
}

s32 sumThreeComponentChecks_036c2880(u32 a0, u32 a1, u32 a2, const u8* node, u32 a4) {
    const s32 s0 =
        callS32(0x036c2710u, a0, a1, a2, readU32(node + 0x08u), a4, guestPtr(0x10306044u), 2u);
    const s32 s1 =
        callS32(0x036c2710u, a0, a1, a2, readU32(node + 0x0cu), a4, guestPtr(0x1030604cu), 2u);
    const s32 s2 =
        callS32(0x036c2710u, a0, a1, a2, readU32(node + 0x24u), a4, guestPtr(0x10306054u), 1u);
    return s0 + s1 + s2;
}

bool hasParameterEntry_0376cef4(u8* unusedObj, const u8* nameCstr, const u8* holderPtr) {
    (void)unusedObj;
    const u32 base = readU32(holderPtr);
    const u32 tableAddr = base + readGuestU32(base + 0x14u) + 0x30u;
    if (tableAddr == 0u) {
        return false;
    }
    botw::GuestLocal<botw::be<u32>> tableAddrLocal{};
    *tableAddrLocal.ptr() = tableAddr;
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = toGuestAddr(nameCstr);
    str.ptr()->vtbl = kSafeStringVtblAddr;
    const u32 hash = callU32(0x03acfdbcu, str.ptr());
    const s32 idx = callS32(0x03adf2c8u, tableAddrLocal.ptr(), hash);
    if (idx == -1) {
        return false;
    }
    const u32 resolved = static_cast<u32>(*tableAddrLocal.ptr());
    return (resolved + static_cast<u32>(readU16(guestPtr(resolved) + 0x0au)) * 4u +
            static_cast<u32>(idx) * 8u) != 0u;
}

void dispatchLockedEvent_0378fac4(u8* self, u32 a1, const u8* srcPtr) {
    const u32 val = readU32(srcPtr);
    u8* mutex = self + 0x18u;
    callVoid(0x030bb668u, mutex);
    botw::GuestLocal<std::array<botw::be<u32>, 3>> msgHeader{};
    botw::GuestLocal<std::array<botw::be<u32>, 2>> tagPair{};
    botw::GuestLocal<std::array<u8, 20>> outMsg{};
    (*msgHeader.ptr())[1] = val;
    (*msgHeader.ptr())[2] = a1;
    (*msgHeader.ptr())[0] = toGuestAddr(&(*msgHeader.ptr())[1]);
    (*tagPair.ptr())[0] = readGuestU32(0x10319c3cu);
    (*tagPair.ptr())[1] = readGuestU32(0x10319c40u);
    callVoid(0x03791100u, outMsg.ptr()->data(), msgHeader.ptr()->data(), tagPair.ptr()->data());
    if (u8* listener = readPtr(self + 0x6cu); listener != nullptr) {
        callVoid(0x037911a8u, listener, outMsg.ptr()->data());
    }
    callVoid(0x030bb69cu, mutex);
}

void applyVec3ToTargets_03828858(u8* self, const u8* vec) {
    if (readPtr(self + 0x40u) != nullptr) {
        botw::GuestLocal<std::array<botw::be<u32>, 3>> tmpA{};
        callVoid(0x03ba0cc0u, tmpA.ptr()->data());
        (*tmpA.ptr())[2] = readU32(vec + 0x08u);
        (*tmpA.ptr())[1] = readU32(vec + 0x04u);
        (*tmpA.ptr())[0] = readU32(vec + 0x00u);
        callVoid(0x03b9f7f8u, readPtr(self + 0x40u), tmpA.ptr()->data());
    }
    if (readPtr(self + 0x44u) != nullptr) {
        botw::GuestLocal<std::array<botw::be<u32>, 3>> tmpB{};
        callVoid(0x03ba0cc0u, tmpB.ptr()->data());
        (*tmpB.ptr())[2] = readU32(vec + 0x08u);
        (*tmpB.ptr())[1] = readU32(vec + 0x04u);
        (*tmpB.ptr())[0] = readU32(vec + 0x00u);
        callVoid(0x03b9f7f8u, readPtr(self + 0x44u), tmpB.ptr()->data());
    }
}

u8* initGlobalSoundState_0388baa8(u8* self, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x1032d73cu);
    writeGuestU32(0x1058d078u, 0xffffffffu);
    writeGuestU32(0x1058cfbcu, 0u);
    writeGuestU32(0x1058d06cu, 0u);
    writeGuestU32(0x1058cfb8u, 0xffffffffu);
    writeGuestU32(0x1058d070u, 0u);
    writeGuestU32(0x1058d080u, arg);
    writeGuestU32(0x1058d074u, 0u);
    writeGuestU32(0x1058d07cu, 0xffffffffu);
    writeGuestU32(0x1058cfc0u, 0u);
    writeGuestU32(0x1058cfc4u, 0u);
    return self;
}

bool createTeraMeshBody_038dbba4(u8* self, u32 unusedA, u32 unusedB, u32 heap) {
    (void)unusedA;
    (void)unusedB;
    botw::GuestLocal<botw::be<u32>> outSize{};
    *outSize.ptr() = 0u;
    u8* meshData =
        callPtr(0x041ce4acu, readPtr(self + 0x04u), readPtr(self + 0x08u), 0u, outSize.ptr());
    u8* gPtr = callPtr(0x0407f1ecu);
    const u32 typeId = callU32(0x03f787e0u, gPtr);
    u8* shape = callPtr(0x041cf084u, meshData, typeId, 0u);
    writePtr(self + 0x20u, shape);
    u8* mem = callPtr(0x0308e5a0u, 0x8cu, heap, 4u);
    u8* body = nullptr;
    if (mem != nullptr) {
        body = callPtr(0x0396b384u, mem, readPtr(self + 0x20u), heap);
    }
    writePtr(self + 0x24u, body);
    return body != nullptr;
}

f32 lookupCurveTableA_03940ccc(f32 x) { return lookupCurveTable(x, 0x10595454u); }

f32 lookupCurveTableB_03940d70(f32 x) { return lookupCurveTable(x, 0x10595554u); }

u32 resolveEntryByName_0310f1a0(u8* self, u8* outInfo, const u8* name) {
    botw::GuestLocal<std::array<u8, 12>> entry{};
    callVoid(0x0396bd98u, entry.ptr()->data());
    if (callS32(0x0310e564u, self, entry.ptr()->data(), name, 1u) == 0) {
        writeU32(outInfo, 0x10280e78u);
        return 0u;
    }
    return resolveEntryInfo_0310f0f8(self, outInfo, entry.ptr()->data());
}

void applyNamedEntryTag_0310f5d8(u8* self, const u8* name) {
    botw::GuestLocal<std::array<u8, 8>> entry{};
    callVoid(0x0396bd98u, entry.ptr()->data());
    if (callS32(0x0310e564u, self, entry.ptr()->data(), name, 1u) == 0) {
        return;
    }
    botw::GuestLocal<GuestSafeString> str{};
    str.ptr()->cstr = 0x10280ed4u;
    str.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x0310f56cu, entry.ptr()->data(), guestPtr(0x10280eccu), str.ptr(), 1u);
}

u32 findNamedSubEntry_032842bc(u8* self, const u8* name, u32 arg) {
    if (name == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> handle{};
    writeU8(handle.ptr()->data() + 0x00u, 0u);
    writeU32(handle.ptr()->data() + 0x04u, 0u);
    callVoid(0x031f9dc0u, handle.ptr()->data(), name);
    writeU8(handle.ptr()->data() + 0x08u, 0u);
    const u32 res = callU32(0x03284228u, self, handle.ptr()->data(), arg);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return res;
}

void dispatchBoundsCallback_03284498(u8* self) {
    u8* target = callPtr(0x0328447cu, self);
    if (target != nullptr && callS32(0x03284480u, self, 1u) != 0) {
        botw::GuestLocal<std::array<botw::be<u32>, 8>> bounds{};
        (*bounds.ptr())[0] = readGuestU32(0x102a049cu);
        (*bounds.ptr())[1] = readGuestU32(0x102a049cu);
        (*bounds.ptr())[2] = readGuestU32(0x102a049cu);
        (*bounds.ptr())[3] = readGuestU32(0x102a04a4u);
        (*bounds.ptr())[4] = readGuestU32(0x1054a52cu);
        (*bounds.ptr())[5] = readGuestU32(0x1054a530u);
        (*bounds.ptr())[6] = readGuestU32(0x1054a534u);
        (*bounds.ptr())[7] = readGuestU32(0x1054a538u);
        callVoid(0x03490c8cu, target, bounds.ptr()->data() + 0x10u, bounds.ptr()->data(), 1u);
    }
}

u8 bindActorAndSyncTransform_032bd53c(u8* self, u8* actor) {
    callVoid(0x032bd490u, self);
    if (actor == nullptr) {
        return 1u;
    }
    u8* mutex = self + 0x24u;
    callVoid(0x030bb668u, mutex);
    const u8 ok = static_cast<u8>(callU32(0x0378dce8u, self, actor, 0u) & 0xffu);
    if (ok != 0u) {
        callVoid(0x032bd308u, self);
    }
    callVoid(0x030bb69cu, mutex);
    return ok;
}

u8* constructDerivedObjectC_033697e4(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x53cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03795650u, self, arg);
    writeU32(self + 0xe8u, 0x102b56c4u);
    writeU32(self + 0xecu, 0x102b5b94u);
    writeU32(self + 0x00u, 0x102b5b6cu);
    writeU32(self + 0xf0u, 0x102b5b7cu);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x10cu, 2u);
    writeU32(self + 0x7cu, 0u);
    writeU32(self + 0x80u, 0u);
    return self;
}

void destroyDerivedObjectB_0338b8ac(u8* self, u32 deleteFlags) {
    if (self != nullptr) {
        writeU32(self + 0x00u, 0x102b7928u);
        writeU32(self + 0xecu, 0x102b7950u);
        writeU32(self + 0xf0u, 0x102b7938u);
        callVoid(0x0378c734u, self + 0x664u);
        callVoid(0x0420cd64u, self + 0x57cu, 2u, 0xcu, 0x0338b85cu, 0u, 0u);
        callVoid(0x03796418u, self, 0u);
        if ((deleteFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

void initGlobalSingletonString_033e96d8() {
    writeGuestU32(0x10553040u, 0x1055304cu);
    writeGuestU32(0x10553044u, 0x10263950u);
    writeGuestU32(0x10553048u, 0x40u);
    callVoid(0x030b0fbcu, guestPtr(0x10553040u));
    writeGuestU8(readGuestU32(0x10553040u), readGuestU8(0x10263a00u));
    writeGuestU32(0x10553044u, 0x102be250u);
    callVoid(0x0420ce6cu, guestPtr(0x1046f370u));
    writeGuestU32(0x1055303cu, 0x10263910u);
    writeGuestU32(0x10553038u, 0x102be504u);
}

u32 setSlotAndMarkFlag_03458970(u8* self, u32 value, const u8* idxPtr) {
    const u32 idx = readU32(idxPtr);
    if (callS32(0x03458964u, self) != 0) {
        return 0u;
    }
    u8* mutex = self + 0x28u;
    callVoid(0x030bb668u, mutex);
    u8* slot = self + 0x1cu;
    if (idx < 2u) {
        slot += idx * 4u;
    }
    writeU32(slot, value);
    callVoid(0x0345838cu, self, 8u);
    callVoid(0x030bb69cu, mutex);
    return 1u;
}

} // namespace ksys

BOTW_EXPORT(0x0310f0f8, &ksys::resolveEntryInfo_0310f0f8);
BOTW_EXPORT(0x0312f51c, &ksys::computeGridCellCenter_0312f51c);
BOTW_EXPORT(0x03177af8, &ksys::applyChannelMask_03177af8);
BOTW_EXPORT(0x032859d0, &ksys::constructDerivedObjectA_032859d0);
BOTW_EXPORT(0x0336449c, &ksys::initGlobalRenderConfig_0336449c);
BOTW_EXPORT(0x034096e8, &ksys::configureViewportRect_034096e8);
BOTW_EXPORT(0x0346b1cc, &ksys::reportFatalPanic_0346b1cc);
BOTW_EXPORT(0x034bf370, &ksys::loadFormattedResource_034bf370);
BOTW_EXPORT(0x03512208, &ksys::acquireOrInsertEntry_03512208);
BOTW_EXPORT(0x0351fb40, &ksys::dispatchThresholdActionA_0351fb40);
BOTW_EXPORT(0x0351ff1c, &ksys::dispatchThresholdActionB_0351ff1c);
BOTW_EXPORT(0x0356bbd8, &ksys::sumStageUpdateResults_0356bbd8);
BOTW_EXPORT(0x0358602c, &ksys::bindOptionalActorPair_0358602c);
BOTW_EXPORT(0x036000d0, &ksys::queryFlagStateByIndex_036000d0);
BOTW_EXPORT(0x037cd910, &ksys::wrapAngleMod_037cd910);
BOTW_EXPORT(0x03814e54, &ksys::constructDerivedNodeC_03814e54);
BOTW_EXPORT(0x0382b2dc, &ksys::finalizeDualHandles_0382b2dc);
BOTW_EXPORT(0x038697ac, &ksys::computeMaxAbsBoundsZ_038697ac);
BOTW_EXPORT(0x038f0248, &ksys::allocateSlotWithLock_038f0248);
BOTW_EXPORT(0x03975274, &ksys::packNodeFlags_03975274);
BOTW_EXPORT(0x039788bc, &ksys::setupAndDispatchSlot_039788bc);
BOTW_EXPORT(0x032822d0, &ksys::constructDerivedObjectB_032822d0);
BOTW_EXPORT(0x032c5818, &ksys::raycastScaledDir_032c5818);
BOTW_EXPORT(0x03332a20, &ksys::initFourVec3PodA_03332a20);
BOTW_EXPORT(0x0333b0f4, &ksys::initFourVec3PodB_0333b0f4);
BOTW_EXPORT(0x0337b5a0, &ksys::resolveLinkedValue_0337b5a0);
BOTW_EXPORT(0x033bce10, &ksys::bindSlotAndNotify_033bce10);
BOTW_EXPORT(0x03463028, &ksys::constructMatrixArrayNode_03463028);
BOTW_EXPORT(0x034d1570, &ksys::constructDebugNode_034d1570);
BOTW_EXPORT(0x0350c4cc, &ksys::drawColoredPrimitive_0350c4cc);
BOTW_EXPORT(0x0351fbe8, &ksys::markFlagsAndAddTags_0351fbe8);
BOTW_EXPORT(0x0352a080, &ksys::resetEffectEmitterState_0352a080);
BOTW_EXPORT(0x03595e68, &ksys::destroyDerivedObjectA_03595e68);
BOTW_EXPORT(0x035b788c, &ksys::worldToGridCoordX_035b788c);
BOTW_EXPORT(0x035b7930, &ksys::worldToGridCoordZ_035b7930);
BOTW_EXPORT(0x03618b5c, &ksys::formatAndDispatchSlotMsg_03618b5c);
BOTW_EXPORT(0x036c2880, &ksys::sumThreeComponentChecks_036c2880);
BOTW_EXPORT(0x0376cef4, &ksys::hasParameterEntry_0376cef4);
BOTW_EXPORT(0x0378fac4, &ksys::dispatchLockedEvent_0378fac4);
BOTW_EXPORT(0x03828858, &ksys::applyVec3ToTargets_03828858);
BOTW_EXPORT(0x0388baa8, &ksys::initGlobalSoundState_0388baa8);
BOTW_EXPORT(0x038dbba4, &ksys::createTeraMeshBody_038dbba4);
BOTW_EXPORT(0x03940ccc, &ksys::lookupCurveTableA_03940ccc);
BOTW_EXPORT(0x03940d70, &ksys::lookupCurveTableB_03940d70);
BOTW_EXPORT(0x0310f1a0, &ksys::resolveEntryByName_0310f1a0);
BOTW_EXPORT(0x0310f5d8, &ksys::applyNamedEntryTag_0310f5d8);
BOTW_EXPORT(0x032842bc, &ksys::findNamedSubEntry_032842bc);
BOTW_EXPORT(0x03284498, &ksys::dispatchBoundsCallback_03284498);
BOTW_EXPORT(0x032bd53c, &ksys::bindActorAndSyncTransform_032bd53c);
BOTW_EXPORT(0x033697e4, &ksys::constructDerivedObjectC_033697e4);
BOTW_EXPORT(0x0338b8ac, &ksys::destroyDerivedObjectB_0338b8ac);
BOTW_EXPORT(0x033e96d8, &ksys::initGlobalSingletonString_033e96d8);
BOTW_EXPORT(0x03458970, &ksys::setSlotAndMarkFlag_03458970);
