#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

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

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kOsGetTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kOsGetThreadSpecificAddr = 0x040050c0u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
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

[[maybe_unused]] inline void writeGuestPtr(u32 addr, u8* val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::gptr<u8>>(addr) = val;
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

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
}

[[maybe_unused]] inline s64 readS64(const u8* p) {
    return static_cast<s64>(*reinterpret_cast<const botw::be<s64>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeS64(u8* p, s64 v) { *reinterpret_cast<botw::be<s64>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

[[maybe_unused]] inline void writeConstPtr(u8* p, const u8* v) {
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

template <typename... Args> [[maybe_unused]] inline s64 callS64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ll;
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

[[maybe_unused]] inline s64 updateTimerElapsedMicros(u8* self) {
    const u64 now = callU64(kOsGetTimeAddr);
    const u64 start = readU64(self + 0x18u);
    const s64 diff = static_cast<s64>(now - start);
    const u64 timerFreq = readGuestU64(0x1054ab18u);
    constexpr s64 kMinSafeDiff = static_cast<s64>(0xffdf3b645a1cac09ull);
    constexpr s64 kMaxSafeDiff = static_cast<s64>(0x0020c49ba5e353f7ull);

    s64 elapsedMicros = 0ll;
    if (diff < kMinSafeDiff || diff >= kMaxSafeDiff) {
        const s64 secs = callS64(0x04211df0u, diff, timerFreq);
        elapsedMicros = static_cast<s64>(static_cast<u64>(secs) * 1000ull);
    } else {
        const s64 scaled = static_cast<s64>(static_cast<u64>(diff) * 1000ull);
        elapsedMicros = callS64(0x04211df0u, scaled, timerFreq);
    }
    writeS64(self + 0x10u, elapsedMicros);
    return elapsedMicros;
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u32 quantizeGridCoord(f32 coord, f32 cellSize, f64 biasDouble,
                                              f32 zeroThresh) {
    const f32 scaled = coord / cellSize;
    u32 truncated = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled)));
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(truncated ^ 0x80000000u);
    const f32 roundTrip = static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
    if (roundTrip != scaled && scaled < zeroThresh) {
        truncated -= 1u;
    }
    return truncated;
}

template <u32 NodeVtbl, u32 BaseVtbl, u32 SubVtbl>
[[maybe_unused]] inline void initAudioObjectBase(u8* self, const u8* desc) {
    writeU32(self + 0x08u, readU32(desc + 0x00u));
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, NodeVtbl);
    botw::GuestLocal<botw::be<u32>> initParam(readU32(desc + 0x04u));
    callVoid(0x03548524u, self + 0x0cu, initParam.ptr());
    writeU32(self + 0x00u, BaseVtbl);
    writeU32(self + 0x0cu, SubVtbl);
}

template <u32 Vtbl1C, u32 Vtbl1E4, u32 Vtbl290, u32 Vtbl278, u32 SubDestroyAddr,
          u32 SubDestroyArgCount>
[[maybe_unused]] inline void destroyUiScreenBase(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x1cu, Vtbl1C);
    u8* sub = self + 0x58u;
    writeU32(sub + 0x18cu, Vtbl1E4);
    writeU32(sub + 0x238u, Vtbl290);
    writeU32(sub + 0x220u, Vtbl278);
    if constexpr (SubDestroyArgCount == 6u) {
        callVoid(SubDestroyAddr, sub + 0x240u, 0x1au, 0x14u, 0x037212f4u, 0u, 0u);
    } else {
        callVoid(SubDestroyAddr, sub + 0x240u, 2u);
    }
    callVoid(0x037e58bcu, sub + 0x220u, 0u);
    writeU32(sub + 0x18cu, 0x1030beb8u);
    writeU32(self + 0x4cu, 0x1030c608u);
    writeU32(self + 0x1cu, 0x1027a664u);
    callVoid(0x030b6ff0u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

} // namespace

namespace ksys {

s64 getElapsedMicros03622dd8(u8* self) {
    if (readU8(self + 0x0cu) == 0u) {
        return readS64(self + 0x10u);
    }
    return updateTimerElapsedMicros(self);
}

u8* constructTimer037cb36c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1d8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writePtr(self + 0x10u, self + 0x2cu);
    writeU32(self + 0x18u, 0x1031c770u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x14u, (readU32(self + 0x14u) & 0xfffffff7u) | 5u);
    writeU32(self + 0x18u, 0x1031c900u);

    botw::GuestLocal<botw::be<u32>> initFlag(0x0bu);
    callVoid(0x031a762cu, self + 0x2cu, initFlag.ptr());

    writeU32(self + 0x28u, 0u);
    const u32 defaultValA = readGuestU32(0x1031c8f0u);
    const u32 defaultValB = readGuestU32(0x1031c8f4u);
    writeU32(self + 0x1cu, defaultValA);
    writeU32(self + 0x24u, defaultValB);
    writeU32(self + 0x20u, defaultValA);
    writeU32(self + 0x14u, readU32(self + 0x14u) & 0xfffffff7u);
    return self;
}

u32 dispatchStateNode03830dbc(u8* self, u8* argObj, u8* stateOut, const u8* cfg) {
    if (stateOut != nullptr && callS32(0x03830a2cu, self) != 0) {
        const u32 maskedSlot = readU32(cfg + 0x18u) & 0x3fu;
        callVoid(0x038289c0u, stateOut, 0u, maskedSlot, 1u);
        const u32 mappedSlot =
            callU32(0x0383a3a0u, readGuestU32(0x1047c6e0u), maskedSlot, readU32(cfg + 0x24u));
        callVoid(0x038289c0u, stateOut, 1u, mappedSlot, 1u);
    }

    const u8 kind = readU8(self + 0x08u);
    if (kind == 2u || readS32(self + 0x24u) == 15) {
        return callU32(0x03830accu, self, argObj, stateOut);
    }
    if (kind == 4u) {
        return callU32(0x03830b7cu, self, argObj, stateOut);
    }
    return 0u;
}

u32 tryUpdateSlotValue038e4520(u8* self, u32 value) {
    const u32 slotHandle = readU32(self + 0x00u);
    if (slotHandle == 0u) {
        writeU32(self + 0x04u, value);
        return 1u;
    }

    const u32 baseAddr = readU32(self + 0x08u) & 0xfffffffcu;
    u8* basePtr = guestPtr(baseAddr);
    u8* lockPtr = basePtr + 0x2f38u;
    callVoid(0x030bb668u, lockPtr);

    const u32 curHandle = readU32(self + 0x00u);
    if (readU32(basePtr + 0x2f30u) <= curHandle && curHandle < readU32(basePtr + 0x2f34u) + 0x20u) {
        u8* entry = callPtr(0x038e36e8u, curHandle);
        if (entry == nullptr || readU32(entry + 0x00u) != 0xad000d1eu) {
            callVoid(0x038e0780u, readU32(self + 0x08u), readU32(self + 0x08u) + 0x2ff4u);
            callVoid(0x038e0b44u, readU32(self + 0x08u), readU32(self + 0x08u) + 0x2ff4u, 1u);
        }
        if (readU8(entry + 0x1cu) == 0u) {
            writeU32(self + 0x04u, value);
            writeU32(entry + 0x14u, value);
            callVoid(0x030bb69cu, lockPtr);
            return 1u;
        }
    }

    callVoid(0x030bb69cu, lockPtr);
    return 0u;
}

u32 findNamedEntry031d8b50(u8* self, u8* keyArg, u8* outStr) {
    u8* idxPtr = self + 0x184u;
    const u32 idxOff = readU32(self + 0x18cu);
    if (idxOff < 8u) {
        idxPtr += idxOff;
    }

    const s32 subIdx = static_cast<s8>(readU8(idxPtr));
    u8* slot = nullptr;
    if (static_cast<u32>(subIdx) < readU32(self + 0x04u)) {
        slot = readPtr(readPtr(self + 0x0cu) + static_cast<ptrdiff_t>(subIdx) * 4);
    }

    u8* target = readPtr(slot + 0xe8u);
    if (target == nullptr) {
        return 0u;
    }

    const s32 found = callS32(0x031b14dcu, target, keyArg, outStr);
    if (found == 0 && readU8(readPtr(outStr)) == readGuestU8(kNullCharAddr)) {
        botw::GuestLocal<GuestSafeString> fallback{};
        fallback->cstr = 0x102921dcu;
        fallback->vtbl = kSafeStringVtblAddr;
        return callU32(0x031b14dcu, target, keyArg, fallback.ptr());
    }
    return static_cast<u32>(found);
}

u8* constructAudioNodeA0351aea8(u8* self, const u8* desc) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x168u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initAudioObjectBase<0x102d5994u, 0x102d5a0cu, 0x102d5a84u>(self, desc);

    const f32 fadeTarget = readGuestF32(0x102d5b0cu);
    const u32 defaultParam = readGuestU32(0x102d5b10u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x13cu, defaultParam);
    writeU32(self + 0x0cu, 0x102d5bc4u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x00u, 0x102d5b3cu);

    botw::GuestLocal<botw::be<u32>> zeroArg(0u);
    callVoid(0x03bb5df0u, self + 0x140u, zeroArg.ptr(), fadeTarget);
    writeU32(self + 0x164u, 0u);
    callVoid(0x0351ae48u, self, desc);
    return self;
}

u8* constructAudioNodeB038eb134(u8* self, const u8* desc) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x168u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initAudioObjectBase<0x10334ce8u, 0x10334d60u, 0x10334dd8u>(self, desc);

    const f32 fadeTarget = readGuestF32(0x10334e60u);
    const u32 defaultParam = readGuestU32(0x10334e64u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x13cu, defaultParam);
    writeU32(self + 0x0cu, 0x10334f18u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x00u, 0x10334e90u);

    botw::GuestLocal<botw::be<u32>> zeroArg(0u);
    callVoid(0x03bb5df0u, self + 0x140u, zeroArg.ptr(), fadeTarget);
    writeU32(self + 0x164u, 0u);
    callVoid(0x038eb0d4u, self, desc);
    return self;
}

void updateStickDirection036782d0(u8* self) {
    const f32 axisX = readF32(self + 0x518u);
    const f32 threshX = readGuestF32(0x10303bd4u);
    const f32 posScale = readGuestF32(0x10303bd8u);
    const f32 negScale = readGuestF32(0x10303460u);

    bool active = false;
    f32 mag = readGuestF32(0x10303380u);
    if (axisX > threshX) {
        writeU32(self + 0x608u, 2u);
        mag = (axisX - threshX) / posScale;
        active = true;
    } else if (axisX < readGuestF32(0x10303bdcu)) {
        writeU32(self + 0x608u, 6u);
        mag = (axisX + threshX) / negScale;
        active = true;
    }

    const f32 axisY = readF32(self + 0x520u);
    const f32 threshY = readGuestF32(0x10303be0u);
    if (axisY > threshY) {
        writeU32(self + 0x608u, 4u);
        mag = (axisY - threshY) / posScale;
        active = true;
    } else if (axisY < readGuestF32(0x10303be4u)) {
        writeU32(self + 0x608u, 0u);
        mag = (axisY + threshY) / negScale;
        active = true;
    }

    writeU8(self + 0x64cu, 0u);
    if (!active) {
        return;
    }

    const f32 oneVal = readGuestF32(0x10303390u);
    if (mag > oneVal) {
        mag = oneVal;
    }
    const f32 result = std::fmaf(readGuestF32(0x10303be8u), mag, oneVal);
    writeU8(self + 0x64cu, 1u);
    writeF32(self + 0x5d0u, result);
}

void renderEnvSlot036ac3f4(u8* self, u32 slotIdx, u8* ctx) {
    if (readPtr(self + 0x04u) == nullptr) {
        return;
    }

    callVoid(0x030bc45cu, self + 0xec4u);

    u8* slot = readPtr(self + 0xbcu);
    if (slotIdx < readU32(self + 0xb8u)) {
        slot += static_cast<ptrdiff_t>(slotIdx) * 0x38;
    }
    writeU8(slot + 0x34u, 1u);

    u32 drawFlag = 1u;
    if (((readU32(self + 0x11b0u) >> 1u) & 1u) == 0u &&
        ((readU32(readPtr(readGuestPtr(0x1047bf14u) + 0x940u) + 0x10u) >> 0x0cu) & 1u) == 0u) {
        drawFlag = 0u;
    }
    callVoid(0x0368bfd8u, readPtr(slot + 0x00u), self, ctx, drawFlag);

    if (readU8(ctx + 0x144u) != 0u) {
        u8* sub = readPtr(readGuestPtr(0x1047bf14u) + 0x940u);
        if (sub == nullptr || ((readU32(sub + 0x0cu) >> 7u) & 1u) == 0u) {
            callVoid(0x036abe9cu, readF32(self + 0x1cu), self, readPtr(ctx + 0x00u),
                     readPtr(self + 0x04u), self + 0x14u);
        }
    }

    callVoid(0x036ac380u, self, ctx);
    callVoid(0x030bc4c4u, self + 0xec4u);
}

f32 getChannelFloat03441ea4(u8* self, u8* obj, u32 idx) {
    if (readS32(obj + 0x390u) == 2) {
        u8* slot = obj + 0x3a4u;
        if (idx < 4u) {
            slot += static_cast<ptrdiff_t>(idx) * 0x10;
        }
        return readF32(slot + 0x0cu);
    }

    u8* sub = readPtr(obj + 0x240u);
    const u32 subIdx = callU32(0x0342fc14u, obj);
    if (sub != nullptr) {
        return callF32(0x03441e54u, self, sub, subIdx, idx);
    }

    if (readS32(obj + 0x250u) != 4) {
        const u32 mode = callU32(0x0342fba0u, obj);
        return callF32(0x03441d14u, self, subIdx, idx, mode);
    }

    u8* entry = self + 0x1de4u;
    if (subIdx < 4u) {
        entry += static_cast<ptrdiff_t>(subIdx) * 0x180;
    }
    if (idx < 4u) {
        entry += static_cast<ptrdiff_t>(idx) * 0x60;
    }
    return readF32(entry + 0x1cu);
}

void appendWorkNode034c4744(u8* self, u8* item, u8* heap, const u8* cfg) {
    if (item == nullptr) {
        return;
    }

    if (cfg != nullptr && readS32(cfg + 0x6cu) == 0) {
        callVoid(0x034874dcu, item, readU32(self + (readU32(item + 0x50u) & 1u) * 4u + 0xd8u));
    }

    writeU32(item + 0x60u, readU32(self + 0x20u));
    u8* node = callPtr(0x0308e5a0u, 0x10u, heap, 4u);
    if (node == nullptr) {
        u8* nullLink = guestPtr(0x0cu);
        u8* prevList = readPtr(nullLink);
        if (prevList != nullptr) {
            writeU32(nullLink, 0u);
            callVoid(0x0308e808u, 0u);
            writeS32(prevList + 0x08u, readS32(prevList + 0x08u) - 1);
        }
        writePtr(nullLink, self + 0xb8u);
        callVoid(0x0308e7e8u, readPtr(nullLink), 0u);
        writeS32(self + 0xc0u, readS32(self + 0xc0u) + 1);
    } else {
        writeU32(node + 0x04u, 0u);
        writePtr(node + 0x08u, item);
        writeU32(node + 0x0cu, 0u);
        writeU32(node + 0x00u, 0u);
        writePtr(node + 0x0cu, self + 0xb8u);
        callVoid(0x0308e7e8u, self + 0xb8u, node);
        writeS32(self + 0xc0u, readS32(self + 0xc0u) + 1);
    }
}

void enqueueAudioCommand03587924(u8* self, const u8* cmdData) {
    if (readU8(readGuestPtr(0x1047f05cu) + 0x14u) == 0u) {
        return;
    }

    u8* lockPtr = self + 0x7cu;
    callVoid(0x030bb668u, lockPtr);
    if (readS32(self + 0x6cu) < readS32(self + 0x78u)) {
        u8* node = readPtr(self + 0x70u);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, self + 0x64u, guestPtr(8u));
            writeS32(self + 0x6cu, readS32(self + 0x6cu) + 1);
        } else {
            writePtr(self + 0x70u, readPtr(node + 0x00u));
            writeU32(node + 0x00u, readU32(cmdData + 0x00u));
            writeU32(node + 0x04u, readU32(cmdData + 0x04u));
            writeU32(node + 0x08u, 0u);
            writeU32(node + 0x0cu, 0u);
            callVoid(0x0308e7e8u, self + 0x64u, node + 0x08u);
            writeS32(self + 0x6cu, readS32(self + 0x6cu) + 1);
        }
        if (node != nullptr && readS32(self + 0x18u) != 2) {
            callVoid(0x03586580u, self, node);
        }
    }
    callVoid(0x030bb69cu, lockPtr);
}

void stopTimer03622ccc(u8* self) {
    if (readU8(self + 0x0cu) != 0u) {
        updateTimerElapsedMicros(self);
    }
    writeU8(self + 0x0cu, 0u);
}

void updateGridSector033ca54c(u8* self, const u8* pos) {
    const f32 cellSize = readGuestF32(0x102bc474u);
    const f64 biasDouble = readGuestF64(0x102bc478u);
    const f32 zeroThresh = readGuestF32(0x102bc1ecu);
    const f32 posX = readF32(pos + 0x00u);
    const f32 posZ = readF32(pos + 0x08u);

    const u32 sectorX = quantizeGridCoord(posX, cellSize, biasDouble, zeroThresh);
    writeU8(self + 0x01u, static_cast<u8>(sectorX + 5u));

    const u32 sectorZ = quantizeGridCoord(posZ, cellSize, biasDouble, zeroThresh);
    writeU8(self + 0x02u, static_cast<u8>(sectorZ + 4u));

    u8 sectorFlag = 0xffu;
    if ((readU8(self + 0x00u) & 1u) == 0u) {
        sectorFlag = static_cast<u8>(callS32(0x033ca3c4u, self, posX, posZ));
    }
    writeU8(self + 0x03u, sectorFlag);
}

u32 trySelectSlot034a6644(u8* self, u32 idx, u8* arg) {
    u8* base = self + 0x04u;
    u8* slot = (idx < 2u) ? (base + static_cast<ptrdiff_t>(idx) * 0x10) : base;
    callVoid(0x034a9418u, slot);

    if (arg == nullptr) {
        return 0u;
    }

    if (callS32(0x034a9428u, slot, arg) != 0) {
        return 1u;
    }

    callVoid(0x034a9494u, slot);
    return 0u;
}

void ensureHeapInit034ed27c(u8* self) {
    callVoid(0x037fbff0u);
    if (readPtr(self + 0x4cu) == nullptr && readPtr(self + 0x18u) != nullptr) {
        u8* mem = callPtr(0x0308e5c8u, 0xb0u, readPtr(self + 0x18u), guestPtr(0x102cf834u));
        u8* heapObj = (mem != nullptr) ? callPtr(0x037ddbf0u, mem) : nullptr;
        writePtr(self + 0x4cu, heapObj);
        if (heapObj != nullptr) {
            botw::GuestLocal<std::array<u8, 0x2cu>> optsBuf{};
            u8* opts = optsBuf.ptr()->data();
            writeU8(opts + 0x05u, 0u);
            writeU8(opts + 0x06u, 1u);
            writeU8(opts + 0x04u, 1u);
            writeU8(opts + 0x00u, 0u);
            writeU32(opts + 0x08u, 4u);
            writeU32(opts + 0x14u, 0u);
            writeU8(opts + 0x02u, 0u);
            writeU32(opts + 0x10u, readGuestU32(0x102cf8b8u));
            writeU32(opts + 0x0cu, 0x01700000u);
            writeU8(opts + 0x03u, 0u);
            writeU32(opts + 0x18u, 0u);
            writeU32(opts + 0x1cu, kNullCharAddr);
            writeU8(opts + 0x01u, 0u);
            writeU32(opts + 0x24u, 0x102cf8ecu);
            writeU32(opts + 0x20u, kSafeStringVtblAddr);
            writeU32(opts + 0x28u, kSafeStringVtblAddr);
            callVoid(0x030b0cb8u, opts + 0x1cu, opts + 0x24u);
            writeU32(opts + 0x14u, readU32(self + 0x18u));
            if (callS32(0x037de078u, readPtr(self + 0x4cu), opts) != 0) {
                callVoid(0x037fbff0u);
            }
        }
    }
}

void applyPendingAudioState03586f40(u8* self, const u8* statePtr) {
    const u32 nextState = readU32(statePtr);
    if (readS32(self + 0x18u) != 2) {
        return;
    }

    botw::GuestLocal<GuestSafeString> tagStr{};
    tagStr->cstr = 0x102e594cu;
    tagStr->vtbl = kSafeStringVtblAddr;
    const u64 stateToken = callU64(0x03586eecu, self, tagStr.ptr());
    writeU64(self + 0x1cu, stateToken);

    u8* sub = readPtr(readGuestPtr(0x1047c390u) + 0x40u);
    botw::GuestLocal<botw::be<u32>> oneArg(1u);
    callVoid(0x03579e04u, sub, oneArg.ptr());

    if (callS32(0x03519850u) == 0) {
        u8* active = callPtr(0x0351a08cu);
        if (active == nullptr || readPtr(active + 0xecu) == nullptr) {
            botw::GuestLocal<botw::be<u32>> zeroArg(0u);
            callVoid(0x03579e04u, sub, zeroArg.ptr());
        }
    }

    u8* mgrSub = readPtr(readGuestPtr(0x1047c390u) + 0x28u);
    if (mgrSub != nullptr) {
        callVoid(0x03589ed8u, mgrSub);
    }

    writeU32(self + 0x18u, nextState);
    writeU8(self + 0x18cu, static_cast<u8>(readU8(self + 0x18cu) | 1u));
    callVoid(0x035867b0u, self);
}

void handleActorEvent037a3ecc(u8* self, s32 eventId) {
    if (eventId == 0) {
        callVoid(0x037a3dd4u, self);
        u8* sub = callPtr(0x0379e270u, self);
        if (callS32(0x0378bd54u, sub, 0u) != 0) {
            callVoid(0x037977dcu, self, 1u);
            callVoid(0x037a335cu, self);
        }
    } else if (eventId == 1) {
        callVoid(0x0378bd54u, self, 1u);
    } else if (eventId == 4) {
        u8* node = readPtr(self + 0x398u);
        if (node != nullptr) {
            const u32 active = callU32(0x03797790u, self, 0x18u) & 0xffu;
            const u32 curFlags = readU32(node + 0x90u);
            writeU32(node + 0x90u, (active != 1u) ? (curFlags | 8u) : (curFlags & 0xfffffff7u));
        }
    }
}

void initWeatherData0397d880(u8* self, const u8* cfgPtr, u8* heapA, u8* heapB) {
    u8* memA = callPtr(0x0308e5a0u, 800u, heapA, 4u);
    u8* objA = (memA != nullptr) ? callPtr(0x0397c150u, memA) : nullptr;
    writePtr(self + 0x1d0u, objA);

    botw::GuestLocal<std::array<u8, 48>> scratchBuf{};
    if (heapB == nullptr) {
        writeU32(self + 0x1d4u, 0u);
        callVoid(0x0397c67cu, scratchBuf.ptr()->data());
        callVoid(0x0397d30cu, readPtr(self + 0x1d0u), scratchBuf.ptr()->data(), heapA, nullptr,
                 self);
    } else {
        u8* memB = callPtr(0x0308e5a0u, 0x8298u, heapB, 4u);
        u8* objB = (memB != nullptr) ? callPtr(0x0397c500u, memB) : nullptr;
        writePtr(self + 0x1d4u, objB);
        callVoid(0x0397c67cu, scratchBuf.ptr()->data());
        callVoid(0x0397d30cu, readPtr(self + 0x1d0u), scratchBuf.ptr()->data(), heapA, heapB, self);
    }

    u8* finalObj = readPtr(self + 0x1d4u);
    if (finalObj != nullptr) {
        callVoid(0x0397d794u, finalObj, readU32(cfgPtr), heapB);
    }
}

u8* constructAudioNodeC03533ecc(u8* self, const u8* desc) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x150u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initAudioObjectBase<0x102d9a9cu, 0x102d9b14u, 0x102d9b8cu>(self, desc);

    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x144u, 0u);
    writeU32(self + 0x148u, 0u);
    writeU32(self + 0x0cu, 0x102d9cc8u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x14cu, 0x0bu);
    writeU32(self + 0x00u, 0x102d9c40u);
    writeU32(self + 0x13cu, readGuestU32(0x102d9c30u));
    callVoid(0x03533e40u, self, desc);
    return self;
}

void resetListEntry03624e58(u8* self) {
    if (readS32(self + 0x50u) == 1) {
        u8* node = self + 0xc4u;
        writeU32(node + 0x0cu, 0u);
        writeU32(node + 0x00u, 0u);
        writeU16(node + 0x08u, 0u);
        writeU16(node + 0x0au, 0u);
        writeU32(node + 0x04u, 0u);
        writeU32(self + 0xd0u, readU32(self + 0x20u) - 0xd4u);
        callVoid(0x030a6140u, self, node);
        return;
    }

    u8* node = readPtr(self + 0x1cu);
    if (node != nullptr) {
        writeU32(node + 0x0cu, 0u);
        writeU32(node + 0x00u, 0u);
        writeU16(node + 0x08u, 0u);
        writeU16(node + 0x0au, 0u);
        writeU32(node + 0x04u, 0u);
        writeU32(node + 0x0cu, readU32(self + 0x20u) - 0xd4u);
        callVoid(0x030a6140u, self, node);
        return;
    }

    writeU32(guestPtr(0x0cu), readU32(self + 0x20u) - 0xd4u);
    callVoid(0x030a6140u, self, nullptr);
}

u32 getHoldOffsetVec0328b324(u8* self, u8* outVec) {
    if (callS32(0x032893bcu, self) == 0) {
        writeU32(outVec + 0x00u, readGuestU32(0x10549dd0u));
        writeU32(outVec + 0x04u, readGuestU32(0x10549dd4u));
        writeU32(outVec + 0x08u, readGuestU32(0x10549dd8u));
        return 0u;
    }

    u8* holder = readPtr(self + 0x39cu);
    if (readPtr(holder + 0x78u) != nullptr) {
        u8* subA = readPtr(holder + 0x78u);
        u8* slotA = readPtr(subA + 0x244u);
        if (0x1cu < readU32(subA + 0x240u)) {
            slotA += 0x70u;
        }
        if (readPtr(slotA) != nullptr) {
            u8* subB = readPtr(holder + 0x78u);
            u8* slotB = readPtr(subB + 0x244u);
            if (0x1cu < readU32(subB + 0x240u)) {
                slotB += 0x70u;
            }
            u8* entry = readPtr(slotB);
            writeU32(outVec + 0x00u, readU32(entry + 0x84u));
            writeU32(outVec + 0x04u, readU32(entry + 0x88u));
            writeU32(outVec + 0x08u, readU32(entry + 0x8cu));
            return 1u;
        }
    }
    return 0u;
}

void destroyActorModel033ef5e8(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x102bebd0u);
    callVoid(0x03a836f0u, self + 0x350u);
    writeU32(self + 0x5f0u, 0x102bea78u);
    writeU32(self + 0x5f4u, 0x102bea88u);
    callVoid(0x03abdcd4u, self + 0x5e4u);
    callVoid(0x030a5ab4u, self + 0x5e4u, 0u);
    callVoid(0x03a842bcu, self + 0x530u, 2u);
    callVoid(0x03a757e4u, self + 0x510u, 2u);
    callVoid(0x03a84994u, self + 0x3b4u, 2u);
    callVoid(0x03a4da8cu, self + 0x398u, 0u);
    callVoid(0x03a4da8cu, self + 0x37cu, 0u);
    callVoid(0x03a83798u, self + 0x350u, 2u);
    callVoid(0x03a774c4u, self + 0x1dcu, 2u);
    callVoid(0x03a75b14u, self + 0x19cu, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* constructAudioNodeD0351c4e8(u8* self, const u8* desc) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x148u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initAudioObjectBase<0x102d5f3cu, 0x102d5fb4u, 0x102d602cu>(self, desc);

    writeU32(self + 0x140u, 0u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x00u, 0x102d60f0u);
    writeU32(self + 0x144u, readGuestU32(0x102d60b4u));
    writeU32(self + 0x13cu, 10u);
    writeU32(self + 0x0cu, 0x102d6178u);
    callVoid(0x0351c434u, self, desc);
    return self;
}

void updateAudioChannelState0352f5d0(u8* self, f32 targetVal) {
    const u32 state = readU32(self + 0x138u);
    if (state == 0u) {
        return;
    }

    if (state == 1u) {
        writeU32(self + 0x138u, 0u);
        return;
    }

    if (state < 3u) {
        const s32 mode = readS32(self + 0xecu);
        if (mode == 3 || mode == 4) {
            callVoid(0x03bb60c8u, self + 0x144u, readGuestF32(0x102d8fbcu), targetVal);
            writeU32(self + 0x138u, 3u);
            return;
        }
    } else if (state == 3u) {
        callVoid(0x03bb60c8u, self + 0x144u, readGuestF32(0x102d8fbcu), targetVal);
        return;
    } else if (state != 6u) {
        return;
    }

    callVoid(0x03548860u, self + 0x0cu);
    writeU32(self + 0x138u, 0u);
}

void destroyUiScreenB03721750(u8* self, u32 flags) {
    destroyUiScreenBase<0x1030bf98u, 0x10318a3cu, 0x10318a4cu, 0x10318a5cu, 0x034c8f20u, 2u>(self,
                                                                                             flags);
}

void destroyUiScreenC03721850(u8* self, u32 flags) {
    destroyUiScreenBase<0x1030bfa8u, 0x1033d974u, 0x1033d984u, 0x1033d994u, 0x032aa2f4u, 2u>(self,
                                                                                             flags);
}

u8* getOrCreateSingleton037b7778(u8* heap) {
    if (readGuestPtr(0x1047c2c0u) == nullptr) {
        u8* obj = callPtr(0x0308e5b4u, 0x20u, heap, 4u);
        u8* tracked = obj;
        if (obj != nullptr) {
            callVoid(0x030a59d4u, obj, heap, 3u);
            writeU32(obj + 0x0cu, 0x1031b580u);
            writeGuestPtr(0x1047c2c4u, obj);
            u8* slot = obj + 0x10u;
            writePtr(slot + 0x04u, obj);
            writeU16(slot + 0x08u, 0u);
            writeU16(slot + 0x0au, 0xffffu);
            writeU32(slot + 0x0cu, 0x037b7878u);
            writeU32(slot + 0x00u, 0x1031b3f4u);
            tracked = readGuestPtr(0x1047c2c4u);
        }
        writeGuestPtr(0x1047c2c4u, tracked);
        writeGuestPtr(0x1047c2c0u, obj);
    }
    return readGuestPtr(0x1047c2c0u);
}

f32 selectRandomRate038f3378(u8* self, const u8* modePtr) {
    (void)self;
    const u32 rng = callU32(0x030c499cu, readGuestU32(0x1046c948u));
    const f32 unit = std::bit_cast<f32>((rng >> 9u) | 0x3f800000u) - readGuestF32(0x10335cf0u);
    if (unit < readGuestF32(0x1047ccb8u)) {
        const u32 mode = readU32(modePtr);
        if (mode == 0u) {
            return readGuestF32(0x10335cf4u);
        }
        if (mode == 1u) {
            return readGuestF32(0x10335cf8u);
        }
        if (mode < 3u) {
            return readGuestF32(0x10335cfcu);
        }
        if (mode == 3u) {
            return readGuestF32(0x10335d00u);
        }
    }
    return readGuestF32(0x10335d04u);
}

bool matchKnownRtti0325a794(const u8* self, const u8* rtti) {
    (void)self;
    if (readGuestU32(0x104928f0u) == 0u) {
        writeGuestU32(0x104928f0u, 1u);
        writeGuestU32(0x104928f4u, 0x102992f0u);
    }
    if (rtti == guestPtr(0x104928f4u)) {
        return true;
    }
    if (readGuestU32(0x10485f00u) == 0u) {
        writeGuestU32(0x10485f00u, 1u);
        writeGuestU32(0x10491374u, 0x102990a0u);
    }
    if (rtti == guestPtr(0x10491374u)) {
        return true;
    }
    if (readGuestU32(0x10485ef8u) == 0u) {
        writeGuestU32(0x10485ef8u, 1u);
        writeGuestU32(0x10491370u, 0x10299020u);
    }
    if (rtti == guestPtr(0x10491370u)) {
        return true;
    }
    if (readGuestU32(0x10485ef4u) == 0u) {
        writeGuestU32(0x10485ef4u, 1u);
        writeGuestU32(0x10491324u, 0x10298f00u);
    }
    return rtti == guestPtr(0x10491324u);
}

} // namespace ksys

BOTW_EXPORT(0x03622dd8, &ksys::getElapsedMicros03622dd8);
BOTW_EXPORT(0x037cb36c, &ksys::constructTimer037cb36c);
BOTW_EXPORT(0x03830dbc, &ksys::dispatchStateNode03830dbc);
BOTW_EXPORT(0x038e4520, &ksys::tryUpdateSlotValue038e4520);
BOTW_EXPORT(0x031d8b50, &ksys::findNamedEntry031d8b50);
BOTW_EXPORT(0x0351aea8, &ksys::constructAudioNodeA0351aea8);
BOTW_EXPORT(0x038eb134, &ksys::constructAudioNodeB038eb134);
BOTW_EXPORT(0x036782d0, &ksys::updateStickDirection036782d0);
BOTW_EXPORT(0x036ac3f4, &ksys::renderEnvSlot036ac3f4);
BOTW_EXPORT(0x03441ea4, &ksys::getChannelFloat03441ea4);
BOTW_EXPORT(0x034c4744, &ksys::appendWorkNode034c4744);
BOTW_EXPORT(0x03587924, &ksys::enqueueAudioCommand03587924);
BOTW_EXPORT(0x03622ccc, &ksys::stopTimer03622ccc);
BOTW_EXPORT(0x033ca54c, &ksys::updateGridSector033ca54c);
BOTW_EXPORT(0x034a6644, &ksys::trySelectSlot034a6644);
BOTW_EXPORT(0x034ed27c, &ksys::ensureHeapInit034ed27c);
BOTW_EXPORT(0x03586f40, &ksys::applyPendingAudioState03586f40);
BOTW_EXPORT(0x037a3ecc, &ksys::handleActorEvent037a3ecc);
BOTW_EXPORT(0x0397d880, &ksys::initWeatherData0397d880);
BOTW_EXPORT(0x03533ecc, &ksys::constructAudioNodeC03533ecc);
BOTW_EXPORT(0x03624e58, &ksys::resetListEntry03624e58);
BOTW_EXPORT(0x0328b324, &ksys::getHoldOffsetVec0328b324);
BOTW_EXPORT(0x033ef5e8, &ksys::destroyActorModel033ef5e8);
BOTW_EXPORT(0x0351c4e8, &ksys::constructAudioNodeD0351c4e8);
BOTW_EXPORT(0x0352f5d0, &ksys::updateAudioChannelState0352f5d0);
BOTW_EXPORT(0x03721750, &ksys::destroyUiScreenB03721750);
BOTW_EXPORT(0x03721850, &ksys::destroyUiScreenC03721850);
BOTW_EXPORT(0x037b7778, &ksys::getOrCreateSingleton037b7778);
BOTW_EXPORT(0x038f3378, &ksys::selectRandomRate038f3378);
BOTW_EXPORT(0x0325a794, &ksys::matchKnownRtti0325a794);
