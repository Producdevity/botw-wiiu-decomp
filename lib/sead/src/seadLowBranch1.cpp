#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kGX2InvalidateAddr = 0x040046d0u;
[[maybe_unused]] constexpr u32 kMEMAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kMEMFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;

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
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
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

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const void* ptr) { writeU32(p, toGuestAddr(ptr)); }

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

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 strAddr) {
    writeU32(buf + 0x00u, strAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initFixedString(u8* buf, u32 strBufSize, u32 vtableAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, strBufSize);
    callVoid(0x030b0fbcu, buf);
    writeU32(buf + 0x04u, vtableAddr);
    writeU8(readPtr(buf + 0x00u), readGuestU8(0x10263a00u));
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    return amt < 32u ? (val << amt) : 0u;
}

[[maybe_unused]] inline s32 ppcSraw(s32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    if (amt < 32u) {
        return val >> amt;
    }
    return val < 0 ? -1 : 0;
}

[[maybe_unused]] inline s32 saturateShift6(u32 val) {
    const u32 sh25 = val << 25u;
    u32 sh26 = sh25 << 1u;
    if (static_cast<s32>(sh26 ^ sh25) < 0) {
        const u32 signMask = static_cast<u32>(static_cast<s32>(sh25) >> 31);
        sh26 = ~(0x80000000u ^ signMask);
    }
    return static_cast<s32>(sh26) >> 26;
}

} // namespace

namespace sead {

u8* initColorParamObj03a981d8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03a90cccu, self);
    writeU32(self + 0x18u, 0x10365674u);
    writeU32(self + 0x1cu, 0x1036555cu);

    botw::GuestLocal<std::array<u8, 0x30>> stackStrs{};
    u8* const base = stackStrs.ptr()->data();
    u8* const nameStrA = base + 0x00u;
    u8* const labelStrA = base + 0x08u;
    u8* const nameStrB = base + 0x10u;
    u8* const labelStrB = base + 0x18u;
    u8* const typeStrB = base + 0x20u;
    u8* const typeStrA = base + 0x28u;

    initSafeString(nameStrA, 0x103650d0u);
    initSafeString(labelStrA, 0x103650d8u);
    u8* const paramA = self + 0xacu;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 0x08u, 0x10364facu);
    const u32 fillVal = readGuestU32(0x1027b338u);
    writeU32(paramA + 0x0cu, fillVal);
    writeU32(paramA + 0x10u, fillVal);
    writeU32(paramA + 0x14u, fillVal);
    writeU32(paramA + 0x18u, readGuestU32(0x1027b334u));
    initSafeString(typeStrA, 0x10364ddbu);
    callVoid(0x03acfdfcu, paramA, nameStrA, labelStrA, typeStrA, self);
    writeU32(paramA + 0x0cu, readGuestU32(0x1054a4fcu));
    writeU32(paramA + 0x10u, readGuestU32(0x1054a500u));
    writeU32(paramA + 0x14u, readGuestU32(0x1054a504u));
    writeU32(paramA + 0x18u, readGuestU32(0x1054a508u));

    initSafeString(nameStrB, 0x10365100u);
    initSafeString(labelStrB, 0x1036510cu);
    initSafeString(typeStrB, 0x103650f4u);
    u8* const paramB = self + 0xc8u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 0x08u, 0x10364e8cu);
    callVoid(0x03acfdfcu, paramB, nameStrB, labelStrB, typeStrB, self);
    writeF32(paramB + 0x0cu, readGuestF32(0x103650ccu));
    return self;
}

void enqueueNodeWork03a8a358(u8* self, u8* target, [[maybe_unused]] u32 unusedParam, s32 slotIdx) {
    callVoid(0x030bb668u, self + 0x62cu);
    u8* node = callPtr(0x0308e924u, self + 0x1c4u);
    if (node != nullptr) {
        node -= readS32(self + 0x1d0u);
    }
    u32 activeIdx = readU32(node + 0x158cu);
    if (activeIdx == 0u) {
        activeIdx = readU32(node + 0x1588u);
        writeU32(node + 0x158cu, activeIdx);
    }
    if (readU32(node + 0x1588u) == activeIdx && ((readU32(node + 0x1890u) >> 2u) & 1u) != 0u) {
        writeU32(node + 0x190u, readU32(self + 0x378u));
        writeU32(node + 0x194u, readU32(self + 0x37cu));
        writeU32(node + 0x198u, readU32(self + 0x380u));
    }
    writeU32(node + 0x1594u, readU32(self + 0x36cu));
    writeU32(node + 0x1598u, readU32(self + 0x370u));
    writeU32(node + 0x159cu, readU32(self + 0x374u));
    const u32 resolvedIdx = (slotIdx == -1) ? readU32(target + 0x160u) : static_cast<u32>(slotIdx);
    callVoid(0x03a8a238u, target, readU32(self + 0x1d4u), readU32(self + 0x1d8u), node, resolvedIdx,
             self);
    const u32 updatedIdx = readU32(node + 0x158cu);
    if (updatedIdx > 1u || ((readU32(node + 0x1890u) >> 3u) & 1u) != 0u) {
        callVoid(0x03a8a2b0u, self, node);
    }
    callVoid(0x030bb69cu, self + 0x62cu);
}

u8* initParameterContainer03a96470(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1acu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    botw::GuestLocal<std::array<u8, 0x10>> stackStrs{};
    u8* const nameStr = stackStrs.ptr()->data() + 0x00u;
    u8* const regStr = stackStrs.ptr()->data() + 0x08u;

    initSafeString(nameStr, 0x103648dcu);
    callVoid(0x03ad3140u, self, nameStr, 2u);
    writeU32(self + 0x20u, 0x1036493cu);
    writeU32(self + 0x18cu, 0x103649a4u);
    writeU32(self + 0x194u, 0u);
    writeU32(self + 0x198u, 0u);
    writeU32(self + 0x19cu, 0u);
    writeU32(self + 0x1a0u, 0u);
    writeU32(self + 0x1a4u, 0u);
    writeU32(self + 0x1a8u, 0u);
    initSafeString(regStr, 0x103648e8u);
    callVoid(0x03b3f408u, self + 0x18cu, regStr);
    return self;
}

u32 isAnimAtEnd03a28a9c(u8* self) {
    u32 res = callU32(0x03a26d04u);
    if (readU8(self + 0x3du) != 0u && readPtr(self + 0x40u) != nullptr &&
        callU32(0x03a268f0u, self) == 0u) {
        if (readU8(self + 0x3cu) != 0u) {
            if (res != 0u) {
                u8* const animObj = readPtr(self + 0x40u);
                const u32 endFrameInt = callU32(0x03c457dcu, animObj);
                const f32 endFrame =
                    static_cast<f32>(u32ToF64Sub(endFrameInt, readGuestF64(0x1035b418u)));
                return (readF32(animObj + 0x0cu) == endFrame) ? 1u : 0u;
            }
            return 0u;
        }
        const bool hasRes = res != 0u;
        res = 0u;
        if (hasRes && readF32(readPtr(self + 0x40u) + 0x0cu) == readGuestF32(0x1035b420u)) {
            res = 1u;
        }
    }
    return res;
}

u8* initParamHostObj03a5e7c4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3c4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x103601f4u);

    botw::GuestLocal<std::array<u8, 0x40>> stackStrs{};
    u8* const base = stackStrs.ptr()->data();
    u8* const ioNameStr = base + 0x00u;
    u8* const paramAName = base + 0x08u;
    u8* const paramALabel = base + 0x10u;
    u8* const paramBName = base + 0x18u;
    u8* const paramBLabel = base + 0x20u;
    u8* const paramAType = base + 0x28u;
    u8* const paramBType = base + 0x30u;

    initSafeString(ioNameStr, 0x10360394u);
    callVoid(0x03ad3140u, self + 0x04u, ioNameStr, 0u);
    writeU32(self + 0x00u, 0x10360428u);
    writeU32(self + 0x24u, 0x10360440u);
    writeU32(self + 0x190u, 0u);
    writeU32(self + 0x194u, 0u);
    writeU32(self + 0x198u, 0u);
    writeU32(self + 0x19cu, 0u);
    callVoid(0x03abd324u, self + 0x1a0u);
    callVoid(0x03ad4ed0u, self + 0x388u);
    writeU32(self + 0x3a0u, 0x10360344u);

    initSafeString(paramAName, 0x103603b0u);
    initSafeString(paramALabel, 0x1036039cu);
    u8* const paramA = self + 0x3a4u;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 0x08u, 0x10360224u);
    initSafeString(paramAType, 0x103601e0u);
    callVoid(0x03acfdfcu, paramA, paramAName, paramALabel, paramAType, self + 0x388u);
    writeU8(paramA + 0x0cu, 1u);

    initSafeString(paramBName, 0x103603d4u);
    initSafeString(paramBLabel, 0x103603bcu);
    u8* const paramB = self + 0x3b4u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 0x08u, 0x103602b4u);
    initSafeString(paramBType, 0x103601e1u);
    callVoid(0x03acfdfcu, paramB, paramBName, paramBLabel, paramBType, self + 0x388u);
    writeU32(paramB + 0x0cu, 0u);

    initSafeString(ioNameStr, 0x103603e4u);
    callVoid(0x03ad425cu, self + 0x04u, self + 0x388u, ioNameStr);
    initSafeString(ioNameStr, 0x103603a4u);
    callVoid(0x03b3f408u, self, ioNameStr);
    writeU8(self + 0x3b0u, 1u);
    writeU32(self + 0x198u, readU32(self + 0x198u) | 1u);
    return self;
}

u8* initRenderEffectA039f70e8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x208u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x039a4430u, self);
    writeU32(self + 0x18u, 0x101c2f1cu);
    writeU32(self + 0x1cu, 0x101c2ffcu);

    u8* const listNode = self + 0x1b4u;
    writePtr(listNode + 0x00u, listNode);
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writeU32(self + 0x1c0u, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 0x48>> stackStrs{};
    u8* const base = stackStrs.ptr()->data();
    u8* const nameA = base + 0x00u;
    u8* const labelA = base + 0x08u;
    u8* const nameB = base + 0x10u;
    u8* const labelB = base + 0x18u;
    u8* const nameC = base + 0x20u;
    u8* const labelC = base + 0x28u;
    u8* const typeA = base + 0x30u;
    u8* const typeB = base + 0x38u;
    u8* const typeC = base + 0x40u;

    initSafeString(nameA, 0x10354e1cu);
    initSafeString(labelA, 0x10354e28u);
    u8* const paramA = self + 0x1c4u;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 0x08u, 0x1035459cu);
    initSafeString(typeA, 0x103543c8u);
    callVoid(0x03acfdfcu, paramA, nameA, labelA, typeA, self);
    writeU32(paramA + 0x0cu, 0xffffffffu);

    initSafeString(nameB, 0x10354e40u);
    initSafeString(labelB, 0x10354e48u);
    u8* const paramB = self + 0x1d4u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 0x08u, 0x1035462cu);
    initSafeString(typeB, 0x103543c9u);
    callVoid(0x03acfdfcu, paramB, nameB, labelB, typeB, self);
    writeU32(paramB + 0x0cu, readGuestU32(0x10549dd0u));
    writeU32(paramB + 0x10u, readGuestU32(0x10549dd4u));
    writeU32(paramB + 0x14u, readGuestU32(0x10549dd8u));

    initSafeString(nameC, 0x10354e58u);
    initSafeString(labelC, 0x10354e64u);
    u8* const paramC = self + 0x1ecu;
    callVoid(0x03acfe58u, paramC);
    writeU32(paramC + 0x08u, 0x1035462cu);
    initSafeString(typeC, 0x103543c9u);
    callVoid(0x03acfdfcu, paramC, nameC, labelC, typeC, self);
    writeU32(paramC + 0x0cu, readGuestU32(0x10549df4u));
    writeU32(paramC + 0x10u, readGuestU32(0x10549df8u));
    writeU32(paramC + 0x14u, readGuestU32(0x10549dfcu));

    writeU32(self + 0x204u, 0u);
    return self;
}

u8* initRenderEffectB039f7314(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x208u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x039a4430u, self);
    writeU32(self + 0x18u, 0x101c3034u);
    writeU32(self + 0x1cu, 0x101c3114u);

    u8* const listNode = self + 0x1b4u;
    writePtr(listNode + 0x00u, listNode);
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writeU32(self + 0x1c0u, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 0x48>> stackStrs{};
    u8* const base = stackStrs.ptr()->data();
    u8* const nameA = base + 0x00u;
    u8* const labelA = base + 0x08u;
    u8* const nameB = base + 0x10u;
    u8* const labelB = base + 0x18u;
    u8* const nameC = base + 0x20u;
    u8* const labelC = base + 0x28u;
    u8* const typeA = base + 0x30u;
    u8* const typeB = base + 0x38u;
    u8* const typeC = base + 0x40u;

    initSafeString(nameA, 0x10354e6cu);
    initSafeString(labelA, 0x10354e78u);
    u8* const paramA = self + 0x1c4u;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 0x08u, 0x1035459cu);
    initSafeString(typeA, 0x103543c8u);
    callVoid(0x03acfdfcu, paramA, nameA, labelA, typeA, self);
    writeU32(paramA + 0x0cu, 0xffffffffu);

    initSafeString(nameB, 0x10354e90u);
    initSafeString(labelB, 0x10354e98u);
    u8* const paramB = self + 0x1d4u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 0x08u, 0x1035462cu);
    initSafeString(typeB, 0x103543c9u);
    callVoid(0x03acfdfcu, paramB, nameB, labelB, typeB, self);
    writeU32(paramB + 0x0cu, readGuestU32(0x10549dd0u));
    writeU32(paramB + 0x10u, readGuestU32(0x10549dd4u));
    writeU32(paramB + 0x14u, readGuestU32(0x10549dd8u));

    initSafeString(nameC, 0x10354ea8u);
    initSafeString(labelC, 0x10354eb4u);
    u8* const paramC = self + 0x1ecu;
    callVoid(0x03acfe58u, paramC);
    writeU32(paramC + 0x08u, 0x1035462cu);
    initSafeString(typeC, 0x103543c9u);
    callVoid(0x03acfdfcu, paramC, nameC, labelC, typeC, self);
    writeU32(paramC + 0x0cu, readGuestU32(0x10549df4u));
    writeU32(paramC + 0x10u, readGuestU32(0x10549df8u));
    writeU32(paramC + 0x14u, readGuestU32(0x10549dfcu));

    writeU32(self + 0x204u, 0u);
    return self;
}

void setupPassTarget039b1008(u8* self, u32 passArg, u8* entry, u32 param4, s32 flagA, s32 flagB,
                             s32 updatePtrs, u32 param8) {
    callVoid(0x03b489ecu, self + 0x1f4u, passArg, static_cast<u32>(readU8(entry)), param4,
             readU32(entry + 0x1b4u));
    const u32 idx = static_cast<u32>(readU8(entry));
    u8* slot = readPtr(self + 0x1fcu);
    if (idx < readU32(self + 0x1f8u)) {
        slot += idx * 0x31cu;
    }
    if (readU8(slot + 0x318u) == 1u) {
        return;
    }

    const u32 baseBit = static_cast<u32>(readU8(readPtr(self + 0x04u) + 0x6d0u));
    u32 bit1 = 0u;
    if (callU32(0x039b0f70u, self, entry, baseBit, 0u) != 0u) {
        bit1 = 2u;
    }
    const u32 bit2 = (flagA != 0) ? 4u : 0u;
    u8* const entrySub = readPtr(entry + 0x0cu);
    const u32 bit3 = (flagB != 0) ? 8u : 0u;
    const u32 mask = baseBit | bit1 | bit2 | bit3;

    botw::GuestLocal<std::array<u8, 0x30>> stackData{};
    u8* const passInfo = stackData.ptr()->data() + 0x00u;
    u8* const tmpBuf = stackData.ptr()->data() + 0x18u;

    u8* const entryNode = readPtr(entry + 0x208u);
    if (readU32(entryNode + 0x1a0u) == 0u) {
        u8* const src = readPtr(entry + 0x1b4u);
        writeU32(passInfo + 0x00u, readU32(src + 0x00u));
        writeU32(passInfo + 0x04u, readU32(src + 0x04u));
        writeU32(passInfo + 0x08u, readU32(src + 0x08u));
        writeU32(passInfo + 0x0cu, readU32(src + 0x0cu));
        writeU32(passInfo + 0x10u, readU32(src + 0x10u));
        writeU32(passInfo + 0x14u, 0x1034c634u);
        callVoid(0x03a05de0u, readPtr(self + 0x1f0u), idx, param4, passInfo, entrySub + 0x60u, mask,
                 param8);
    } else {
        u8* const src = callPtr(0x030c4190u, tmpBuf, entryNode + 0x37cu);
        writeU32(passInfo + 0x00u, readU32(src + 0x00u));
        writeU32(passInfo + 0x04u, readU32(src + 0x04u));
        writeU32(passInfo + 0x08u, readU32(src + 0x08u));
        writeU32(passInfo + 0x0cu, readU32(src + 0x0cu));
        writeU32(passInfo + 0x10u, readU32(src + 0x10u));
        writeU32(passInfo + 0x14u, 0x1034c634u);
        callVoid(0x03a05de0u, readPtr(self + 0x1f0u), static_cast<u32>(readU8(entry)), param4,
                 passInfo, entrySub + 0x60u, mask, param8);
    }

    if (updatePtrs != 0) {
        u8* const mgr = readPtr(self + 0x1f0u);
        const u32 curIdx = static_cast<u32>(readU8(entry));
        u8* arrA = readPtr(mgr + 0x08u);
        if (curIdx < readU32(mgr + 0x04u)) {
            arrA += curIdx * 0x3444u;
        }
        writePtr(entry + 0x1b0u, arrA + 0x3e0u);

        u8* const mgrB = readPtr(self + 0x1f0u);
        const u32 curIdxB = static_cast<u32>(readU8(entry));
        u8* arrB = readPtr(mgrB + 0x08u);
        if (curIdxB < readU32(mgrB + 0x04u)) {
            arrB += curIdxB * 0x3444u;
        }
        writePtr(entry + 0x1b4u, arrB + 0xf98u);
    }
}

void bindPassRenderBuffers039b1f60(u8* self, u32 passArg, u8* entry, u8* extraObj) {
    u8* const mgrInit = readPtr(self + 0x1f0u);
    const u32 idxInit = static_cast<u32>(readU8(entry));
    u8* arrInit = readPtr(mgrInit + 0x08u);
    if (idxInit < readU32(mgrInit + 0x04u)) {
        arrInit += idxInit * 0x3444u;
    }
    u8* const subObj = readPtr(arrInit + 0x2e5cu);
    callVoid(0x039781a8u, subObj, passArg,
             static_cast<u32>(readU8(readPtr(self + 0x04u) + 0xf84u)));
    callVoid(0x03a779a4u, subObj + 0x7ccu, passArg);

    u32 idx = static_cast<u32>(readU8(entry));
    u8* mgr = readPtr(self + 0x1f0u);
    u8* arr = readPtr(mgr + 0x08u);
    if (idx < readU32(mgr + 0x04u)) {
        arr += idx * 0x3444u;
    }
    if ((readU32(arr + 0x08u) & 1u) == 0u) {
        u32 mode = 9u;
        if (((readU8(self + 0x1094u) >> 4u) & 1u) != 0u) {
            mode = 0x14u;
        }
        callVoid(0x03a086d0u, mgr, passArg, idx, mode, 0u);
        idx = static_cast<u32>(readU8(entry));
        u8* const mgr2 = readPtr(self + 0x1f0u);
        u8* arr2 = readPtr(mgr2 + 0x08u);
        if (idx < readU32(mgr2 + 0x04u)) {
            arr2 += idx * 0x3444u;
        }
        writePtr(entry + 0x5cu, arr2 + 0xc94u);
        mgr = readPtr(self + 0x1f0u);
    }

    callVoid(0x03a080b0u, mgr, passArg, idx, 0x1800u, 0u, 0u);

    u8* const mgr3 = readPtr(self + 0x1f0u);
    const u8 flags = readU8(self + 0x1094u);
    const u32 subIdx = (flags >> 5u) & 1u;
    const u32 curIdx = static_cast<u32>(readU8(entry));
    u8* arrA = readPtr(mgr3 + 0x08u);
    if (curIdx < readU32(mgr3 + 0x04u)) {
        arrA += curIdx * 0x3444u;
    }
    u8* arrB = readPtr(mgr3 + 0x08u);
    if (curIdx < readU32(mgr3 + 0x04u)) {
        arrB += curIdx * 0x3444u;
    }
    u8* targetBuf = arrA + 0x1864u + subIdx * 0x17cu;
    if (((flags >> 6u) & 1u) == 0u) {
        targetBuf = arrB + 0xc94u + subIdx * 0x17cu;
    }
    writePtr(entry + 0x60u, targetBuf);

    if (readU8(readPtr(self + 0x04u) + 0xf84u) == 0u) {
        u32 val = 0u;
        if (callU32(0x039d3bbcu, extraObj) != 0u) {
            val = readU32(extraObj + 0x394u);
        }
        callVoid(0x03978418u, subObj, passArg, static_cast<u32>(readU8(entry)), val);
    }
    callVoid(0x03976bacu, subObj, passArg, 0u);
    callVoid(0x039b1e08u, self, passArg, entry, subObj + 0x78cu, 0u, readU32(subObj + 0x1e00u),
             readU32(subObj + 0x1e08u));
}

u8* initParamStringEntry03a94f5c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xccu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03a92040u, self);
    writeU32(self + 0x1cu, 0x10364388u);
    callVoid(0x03ad417cu, self + 0x20u);
    writeU32(self + 0x18u, 0x103645c8u);
    writeU32(self + 0x1cu, 0x10364610u);
    writeU32(self + 0x44u, 0x10364670u);
    writeU32(self + 0x40u, 0x10364628u);

    u8* const paramObj = self + 0x48u;
    callVoid(0x03acfe58u, paramObj);
    writeU32(paramObj + 0x08u, 0x10364440u);
    u8* const strObj = paramObj + 0x0cu;
    initFixedString(strObj, 0x20u, 0x10364320u);
    writeU32(paramObj + 0x10u, 0x10364350u);

    callVoid(0x03ad417cu, self + 0x80u);
    writeU32(self + 0xa0u, 0x10364518u);
    writeU32(self + 0xa4u, 0u);
    callVoid(0x03ad4ed0u, self + 0xa8u);
    writeU32(self + 0xc0u, 0x103644d0u);
    writeU32(self + 0xc4u, 0u);
    writeU32(self + 0xc8u, 0u);

    botw::GuestLocal<std::array<u8, 8>> regStr{};
    initSafeString(regStr.ptr()->data(), 0x10364560u);
    callVoid(0x03b3f408u, self + 0x44u, regStr.ptr()->data());
    return self;
}

void dispatchCoreRenderCmd039e0d3c(u8* self, const u8* cmdInfo) {
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slot = readPtr(self + 0x454u);
    if (slotIdx < readU32(self + 0x450u)) {
        slot += slotIdx * 20u;
    }
    const u32 cmdIdx = readU32(cmdInfo);
    const u32 baseId = readU32(slot + 0x00u);

    botw::GuestLocal<std::array<u8, 0x48>> stackData{};
    u8* const base = stackData.ptr()->data();
    u8* const maskPtr = base + 0x00u;
    u8* const nameStr = base + 0x04u;
    u8* const packetBuf = base + 0x0cu;

    u16 flags16 = 0u;
    u32 maskVal = 0u;
    if (readU8(slot + 0x10u) == 0u) {
        flags16 = readU16(self + 0x390u);
        if (readU8(readPtr(self + 0x04u) + 0xeb4u) == 0u) {
            maskVal = 0xfu;
        } else {
            maskVal = 0xfu;
            if (((flags16 >> 9u) & 1u) != 1u) {
                maskVal = 1u << (cmdIdx & 0x3fu);
            }
        }
    } else {
        flags16 = readU16(self + 0x390u);
        maskVal = 0x20u;
    }
    writeU32(maskPtr, maskVal);

    const u32 optBitA = (((flags16 >> 14u) & 1u) != 0u) ? 0u : 0x200000u;
    const u32 optBitB = (((flags16 >> 12u) & 1u) != 0u) ? 4u : 0u;
    u8* const target = readPtr(slot + 0x08u);
    writeU8(target + 0x03u, static_cast<u8>(cmdIdx));
    initSafeString(nameStr, 0x103534e8u);
    const u32 token = callU32(0x039bd5ccu, target, 2u);
    callVoid(0x0399c408u, packetBuf, nameStr, token, maskPtr, 8u, baseId + cmdIdx,
             optBitA | 0x10u | optBitB, 0xffffu);
    writeU32(packetBuf + 0x34u, readU32(cmdInfo) + 9u);
    writeU32(packetBuf + 0x38u, 3u);
    callVoid(0x0399be9cu, target, readU32(cmdInfo + 0x08u), packetBuf);
}

u8* initDisplayConfig03a14b00(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x88u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x84u, 0x10357d9cu);
    writeU32(self + 0x00u, 0u);

    writeU32(self + 0x0cu, 0x500u);
    writeU32(self + 0x10u, 0x2d0u);
    writeU32(self + 0x14u, 0x500u);
    writeU32(self + 0x18u, 0x2d0u);
    writeU32(self + 0x1cu, 0x500u);
    writeU32(self + 0x20u, 0x2d0u);
    writeU32(self + 0x24u, 0x356u);
    writeU32(self + 0x28u, 0x1e0u);

    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x6cu, 0u);
    writeU8(self + 0x4du, 1u);
    writeU32(self + 0x64u, 0x10000u);
    writeU32(self + 0x34u, 0x2000000u);
    writeU32(self + 0x5cu, 0x100000u);
    writeU32(self + 0x38u, 0x100000u);
    writeU32(self + 0x2cu, 0x800000u);
    writeU32(self + 0x58u, 0xffffffffu);
    writeU32(self + 0x44u, 0x10000u);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x3cu, 0x400000u);
    writeU32(self + 0x60u, 0x20000u);
    writeU32(self + 0x30u, 0x4000000u);
    writeU8(self + 0x80u, 1u);
    writeU32(self + 0x78u, 0x30000u);
    writeU32(self + 0x40u, 0x200000u);
    writeU8(self + 0x49u, 1u);
    writeU8(self + 0x68u, 0u);
    writeU8(self + 0x4bu, 0u);
    writeU8(self + 0x4cu, 1u);
    writeU8(self + 0x54u, 0u);
    writeU8(self + 0x4au, 0u);
    writeU8(self + 0x48u, 1u);
    return self;
}

u8* initParamGroupObj03a96674(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x28cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03ad417cu, self);
    writeU32(self + 0x20u, 0x103649b4u);
    writeU32(self + 0x24u, 0x103649fcu);
    callVoid(0x03ad4ed0u, self + 0x28u);
    writeU32(self + 0x40u, 0x10364894u);

    u8* const paramObj = self + 0x44u;
    callVoid(0x03acfe58u, paramObj);
    writeU32(paramObj + 0x08u, 0x10364804u);
    initFixedString(paramObj + 0x0cu, 0x20u, 0x103646ecu);
    writeU32(paramObj + 0x10u, 0x1036471cu);

    callVoid(0x03a92870u, self + 0x7cu);
    writeU32(self + 0x284u, 0u);
    writeU32(self + 0x288u, 0u);

    botw::GuestLocal<std::array<u8, 8>> regStr{};
    initSafeString(regStr.ptr()->data(), 0x103648fcu);
    callVoid(0x03b3f408u, self + 0x24u, regStr.ptr()->data());
    return self;
}

void incrementPairRefCounts0419a140(u8* self, const u8* pairNode) {
    const u32 flags = readU32(pairNode + 0x10u);
    if (static_cast<s32>(flags | (flags - 1u)) >= 0) {
        return;
    }

    const u32 keyA = readU32(pairNode + 0x04u);
    s32 idx = callS32(0x03e727d0u, self + 0x34u, keyA);
    if (idx > readS32(self + 0x3cu)) {
        callVoid(0x03e5b960u, self + 0x34u, guestPtr(0x105baf54u), keyA, 0x01000001u);
        callVoid(0x0406f070u, keyA, self + 0x30u);
        const u32 keyB = readU32(pairNode + 0x08u);
        idx = callS32(0x03e727d0u, self + 0x34u, keyB);
        if (idx > readS32(self + 0x3cu)) {
            callVoid(0x03e5b960u, self + 0x34u, guestPtr(0x105baf54u), keyB, 0x01000001u);
            callVoid(0x0406f070u, keyB, self + 0x30u);
            return;
        }
    } else {
        u8* const slotA = readPtr(self + 0x34u) + idx * 8;
        const u32 packedA = readU32(slotA + 0x04u);
        u32 hiA = (packedA >> 24u) + 1u;
        u32 loA = (packedA & 0xffffffu) + 1u;
        if (hiA > 0xffu) {
            hiA = 0xffu;
        }
        if (loA > 0xffffffu) {
            loA = 0xffffffu;
        }
        writeU32(slotA + 0x04u, (hiA << 24u) | loA);

        const u32 keyB = readU32(pairNode + 0x08u);
        idx = callS32(0x03e727d0u, self + 0x34u, keyB);
        if (idx > readS32(self + 0x3cu)) {
            callVoid(0x03e5b960u, self + 0x34u, guestPtr(0x105baf54u), keyB, 0x01000001u);
            callVoid(0x0406f070u, keyB, self + 0x30u);
            return;
        }
    }

    u8* const slotB = readPtr(self + 0x34u) + idx * 8;
    const u32 packedB = readU32(slotB + 0x04u);
    u32 hiB = (packedB >> 24u) + 1u;
    u32 loB = (packedB & 0xffffffu) + 1u;
    if (hiB > 0xffu) {
        hiB = 0xffu;
    }
    if (loB > 0xffffffu) {
        loB = 0xffffffu;
    }
    writeU32(slotB + 0x04u, (hiB << 24u) | loB);
}

u32 insertGraphEdge04271864(u8* self, u8* edgePair, const u8* keyPtr, const u8* valAPtr,
                            const u8* valBPtr, u8* outPrev, u8* outCur) {
    const u32 valA = readU32(valAPtr);
    const u32 key = readU32(keyPtr);
    const u32 valB = readU32(valBPtr);

    const s32 needed = readS32(self + 0xd8u) + 1;
    const u32 cap = readU32(self + 0xdcu) & 0x3fffffffu;
    if (static_cast<s32>(cap) < needed) {
        s32 newCap = static_cast<s32>(cap << 1u);
        if (newCap < needed) {
            newCap = needed;
        }
        callVoid(0x03f7657cu, guestPtr(0x105baf54u), self + 0xd4u, newCap, 8u);
    }

    s32 nodeIdx = readS32(self + 0xe4u);
    s16 idxA = 0;
    s16 idxB = 0;
    u8* entryB = nullptr;
    bool matchedA = false;
    if (nodeIdx == 0 || readU32(readPtr(self + 0xe0u) + nodeIdx * 4 - 4) != key) {
        botw::GuestLocal<std::array<u8, 4>> keyLocal{};
        writeU32(keyLocal.ptr()->data(), key);
        nodeIdx = callS32(0x0426cd80u, self, keyLocal.ptr()->data());
        idxA = readS16(edgePair + 0x00u);
        idxB = readS16(edgePair + 0x02u);
        u8* const table = readPtr(self + 0xd4u);
        entryB = table + static_cast<s32>(idxB) * 8;
        matchedA = (static_cast<s32>(readS16(table + static_cast<s32>(idxA) * 8)) == nodeIdx);
    } else {
        idxA = readS16(edgePair + 0x00u);
        idxB = readS16(edgePair + 0x02u);
        nodeIdx = static_cast<s32>(static_cast<s16>(static_cast<s16>(nodeIdx) - 1));
        u8* const table = readPtr(self + 0xd4u);
        entryB = table + static_cast<s32>(idxB) * 8;
        matchedA = (static_cast<s32>(readS16(table + static_cast<s32>(idxA) * 8)) == nodeIdx);
    }

    if (!matchedA) {
        if (static_cast<s32>(readS16(entryB)) == nodeIdx) {
            writeS16(entryB + 0x02u, idxA);
            writeU32(entryB + 0x04u, valB);
            writeS16(edgePair + 0x00u, idxB);
            writeS16(outPrev, -1);
            writeS16(outCur, idxB);
            return 1u;
        }
        const s16 newIdx = static_cast<s16>(readU32(self + 0xd8u));
        if (readU32(self + 0xd8u) == (readU32(self + 0xdcu) & 0x3fffffffu)) {
            callVoid(0x03f76650u, guestPtr(0x105baf54u), self + 0xd4u, 8u);
        }
        u8* const table = readPtr(self + 0xd4u);
        writeU32(self + 0xd8u, readU32(self + 0xd8u) + 1u);
        writeS16(entryB + 0x02u, newIdx);
        writeU32(entryB + 0x04u, valA);
        u8* const newEntry = table + static_cast<s32>(newIdx) * 8;
        writeS16(newEntry + 0x00u, static_cast<s16>(nodeIdx));
        writeS16(newEntry + 0x02u, idxA);
        writeU32(newEntry + 0x04u, valB);
        writeS16(edgePair + 0x00u, newIdx);
        writeS16(edgePair + 0x02u, newIdx);
        writeS16(outPrev, idxB);
        writeS16(outCur, newIdx);
        return 1u;
    }

    writeS16(entryB + 0x02u, idxA);
    writeU32(entryB + 0x04u, valA);
    writeS16(edgePair + 0x02u, idxA);
    writeS16(outPrev, idxB);
    writeS16(outCur, -1);
    return 1u;
}

void mergePendingFlags042587b4([[maybe_unused]] u32 unused0, [[maybe_unused]] u32 unused1,
                               const u8* stateRef, const u8* srcFlags) {
    u8* const basePtr = readPtr(stateRef + 0x00u);
    const s32 slotIdx = readS32(stateRef + 0x04u);
    u32 linkVal = 0u;
    if (readU8(srcFlags + 0x00u) == 0u) {
        linkVal = readU32(basePtr + slotIdx * 4 + 0x14);
    } else {
        u8* const slot = basePtr + slotIdx * 12;
        if (readU8(slot + 0x20u) == 0u) {
            writeU32(slot + 0x28u, 0u);
            writeU32(slot + 0x24u, 0xcdcdcdcdu);
            writeU8(slot + 0x20u, 1u);
        }
        u32 mask = readU32(slot + 0x28u);
        if (mask == 0u) {
            writeU32(slot + 0x24u, readU32(srcFlags + 0x04u));
        }
        writeU32(slot + 0x28u, mask | readU32(srcFlags + 0x08u));
        linkVal = readU32(basePtr + slotIdx * 4 + 0x14);
    }

    if ((linkVal & 0xfffffffcu) != 0u) {
        linkVal = readU32(basePtr + slotIdx * 4 + 0x14);
        if (readU8(srcFlags + 0x0cu) != 0u) {
            u8* const subSlot = guestPtr(linkVal & 0xfffffffcu) + (linkVal & 3u) * 12;
            if (readU8(subSlot + 0x20u) == 0u) {
                writeU32(subSlot + 0x28u, 0u);
                writeU32(subSlot + 0x24u, 0xcdcdcdcdu);
                writeU8(subSlot + 0x20u, 1u);
            }
            u32 subMask = readU32(subSlot + 0x28u);
            if (subMask == 0u) {
                writeU32(subSlot + 0x24u, readU32(srcFlags + 0x10u));
            }
            writeU32(subSlot + 0x28u, subMask | readU32(srcFlags + 0x14u));
        }
    }
}

u32 ppcVaArg04211eec(u8* vaList, s32 argKind) {
    if (argKind == 1) {
        const u8 gprIdx = readU8(vaList + 0x00u);
        if (gprIdx < 8u) {
            writeU8(vaList + 0x00u, static_cast<u8>(gprIdx + 1u));
            return readU32(vaList + 0x08u) + static_cast<u32>(gprIdx) * 4u;
        }
        const u32 addr = readU32(vaList + 0x04u);
        writeU32(vaList + 0x04u, addr + 4u);
        return addr;
    }

    u32 addr = 0u;
    if (argKind == 2) {
        u32 gprIdx = static_cast<u32>(readU8(vaList + 0x00u));
        if ((gprIdx & 1u) != 0u) {
            gprIdx = (gprIdx + 1u) & 0xffu;
            writeU8(vaList + 0x00u, static_cast<u8>(gprIdx));
        }
        if (gprIdx < 8u) {
            writeU8(vaList + 0x00u, static_cast<u8>(gprIdx + 2u));
            return readU32(vaList + 0x08u) + gprIdx * 4u;
        }
    } else if (argKind == 3) {
        const u8 fprIdx = readU8(vaList + 0x01u);
        if (fprIdx < 8u) {
            writeU8(vaList + 0x01u, static_cast<u8>(fprIdx + 1u));
            return readU32(vaList + 0x08u) + 0x20u + static_cast<u32>(fprIdx) * 8u;
        }
    } else {
        const u8 gprIdx = readU8(vaList + 0x00u);
        if (gprIdx < 8u) {
            writeU8(vaList + 0x00u, static_cast<u8>(gprIdx + 1u));
            return readU32(readPtr(vaList + 0x08u) + static_cast<u32>(gprIdx) * 4u);
        }
        u8* const overflowPtr = readPtr(vaList + 0x04u);
        const u32 val = readU32(overflowPtr);
        writePtr(vaList + 0x04u, overflowPtr + 4);
        return val;
    }

    addr = (readU32(vaList + 0x04u) + 7u) & 0xfffffff8u;
    writeU32(vaList + 0x04u, addr + 8u);
    return addr;
}

void consumePendingFlags04258628([[maybe_unused]] u32 unused0, [[maybe_unused]] u32 unused1,
                                 const u8* stateRef, u8* outFlags) {
    const s32 slotIdx = readS32(stateRef + 0x04u);
    u8* const basePtr = readPtr(stateRef + 0x00u);
    writeU8(outFlags + 0x0cu, 0u);
    writeU8(outFlags + 0x00u, 0u);

    u8* const slot = basePtr + 0x20 + slotIdx * 12;
    u32 linkVal = 0u;
    if (basePtr == nullptr || readU8(slot) == 0u) {
        linkVal = readU32(basePtr + slotIdx * 4 + 0x14);
    } else {
        writeU32(outFlags + 0x04u, readU32(slot + 0x04u));
        const u32 mask = readU32(slot + 0x08u);
        writeU8(outFlags + 0x00u, 1u);
        writeU32(outFlags + 0x08u, mask);
        writeU8(slot, 0u);
        linkVal = readU32(basePtr + slotIdx * 4 + 0x14);
    }

    if ((linkVal & 0xfffffffcu) != 0u) {
        linkVal = readU32(basePtr + slotIdx * 4 + 0x14);
        const u32 subBase = linkVal & 0xfffffffcu;
        const u32 subIdx = linkVal & 3u;
        u8* const subSlot = guestPtr(subBase + 0x20u) + subIdx * 12u;
        if (subBase == 0u || readU8(subSlot) == 0u) {
            return;
        }
        writeU32(outFlags + 0x10u, readU32(subSlot + 0x04u));
        const u32 subMask = readU32(subSlot + 0x08u);
        writeU8(outFlags + 0x0cu, 1u);
        writeU32(outFlags + 0x14u, subMask);
        writeU8(subSlot, 0u);
    }
}

u8* initTripletParamObj03acab08(u8* self, u32 initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03aca5a8u, self, 2u, initArg);
    writeU32(self + 0x94u, 0x1036aebcu);
    writeU32(self + 0x10u, 0x1036af04u);
    writeU32(self + 0x34u, 0x1036af14u);

    botw::GuestLocal<std::array<u8, 0x48>> stackStrs{};
    u8* const base = stackStrs.ptr()->data();
    u8* const nameA = base + 0x00u;
    u8* const labelA = base + 0x08u;
    u8* const nameB = base + 0x10u;
    u8* const labelB = base + 0x18u;
    u8* const nameC = base + 0x20u;
    u8* const labelC = base + 0x28u;
    u8* const typeA = base + 0x30u;
    u8* const typeB = base + 0x38u;
    u8* const typeC = base + 0x40u;

    initSafeString(nameA, 0x1036abccu);
    initSafeString(labelA, 0x1036abf0u);
    u8* const paramA = self + 0x98u;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 0x08u, 0x1036a91cu);
    initSafeString(typeA, 0x1036a7c9u);
    callVoid(0x03acfdfcu, paramA, nameA, labelA, typeA, self + 0x38u);
    writeU32(paramA + 0x0cu, 4u);

    initSafeString(nameB, 0x1036ac04u);
    initSafeString(labelB, 0x1036abd8u);
    u8* const paramB = self + 0xa8u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 0x08u, 0x1036a91cu);
    initSafeString(typeB, 0x1036a7c9u);
    callVoid(0x03acfdfcu, paramB, nameB, labelB, typeB, self + 0x38u);
    writeU32(paramB + 0x0cu, 1u);

    initSafeString(nameC, 0x1036aba0u);
    initSafeString(labelC, 0x1036abb0u);
    u8* const paramC = self + 0xb8u;
    callVoid(0x03acfe58u, paramC);
    writeU32(paramC + 0x08u, 0x1036a91cu);
    initSafeString(typeC, 0x1036a7c9u);
    callVoid(0x03acfdfcu, paramC, nameC, labelC, typeC, self + 0x38u);
    writeU32(paramC + 0x0cu, 9u);
    return self;
}

u8* initShaderParamMgr03ab4dfc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5e8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03ab6f1cu, self);

    botw::GuestLocal<std::array<u8, 0x10>> stackStrs{};
    u8* const ioName = stackStrs.ptr()->data() + 0x00u;
    u8* const regName = stackStrs.ptr()->data() + 0x08u;

    initSafeString(ioName, 0x1036925cu);
    callVoid(0x03ad3140u, self + 0x124u, ioName, 1u);
    writeU32(self + 0x1cu, 0x10369300u);
    writeU32(self + 0x144u, 0x10369330u);
    writeU32(self + 0x108u, 0x10369320u);
    writeU32(self + 0x2b0u, 0x10369398u);

    u8* const paramBase = self + 0x2b4u;
    callVoid(0x03acfe58u, paramBase);
    writeU32(paramBase + 0x08u, 0x10368d68u);
    writeU32(self + 0x2c4u, 0u);
    writeU32(self + 0x2c8u, 0u);
    writeU32(self + 0x2ccu, 0u);

    callVoid(0x030c0928u, self + 0x2d0u);
    callVoid(0x030c0928u, self + 0x368u);
    callVoid(0x03abd324u, self + 0x400u);
    initSafeString(regName, 0x10369264u);
    callVoid(0x03b3f408u, self + 0x2b0u, regName);
    return self;
}

u8* initParamConfigObj03abb488(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x208u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x10369b74u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);
    const f32 defaultVal = readGuestF32(0x10369b48u);
    writeF32(self + 0x14u, defaultVal);
    writeF32(self + 0x18u, defaultVal);
    writeU32(self + 0x1cu, 0x20u);
    callVoid(0x03abd324u, self + 0x20u);

    botw::GuestLocal<std::array<u8, 8>> regStr{};
    initSafeString(regStr.ptr()->data(), 0x10369b4cu);
    callVoid(0x03b3f408u, self, regStr.ptr()->data());
    return self;
}

u32 queryMediaTrackInfo03c961bc(u8* self, u32 trackIdx, u8* outInfo) {
    u8* const mgr = readPtr(readPtr(self + 0x34u));
    if (outInfo == nullptr) {
        return 0xff676984u;
    }
    const u32 activeIdx = callU32(0x03ca9244u, mgr, 2u);
    u8* track = nullptr;
    if (trackIdx != activeIdx || (track = callPtr(0x03ca2fc4u, 2u, mgr), track == nullptr) ||
        readU32(track + 0x3c8u) == 0u) {
        return 0xff67698au;
    }

    const u16 val16 = readU16(readPtr(mgr + 0x4cu) + 0xb4u);
    writeU32(outInfo + 0x00u, readU32(track + 0x08u));
    writeU32(outInfo + 0x04u, static_cast<u32>(val16));
    u8* const codec = track + 0x128u;
    writeU32(outInfo + 0x08u, callU32(0x03c9b0acu, codec));
    writeU32(outInfo + 0x0cu, callU32(0x03c9b10cu, codec));
    writeU32(outInfo + 0x10u, callU32(0x03c9b15cu, codec));
    writeU32(outInfo + 0x14u, callU32(0x03c9adccu, codec));
    writeU32(outInfo + 0x18u, callU32(0x03c9aeb4u, codec));
    writeU32(outInfo + 0x1cu, readU32(track + 0x180u));
    writeU32(outInfo + 0x2cu, callU32(0x03c9405cu, codec));
    writeU32(outInfo + 0x20u, callU32(0x03c9b534u, codec));
    writeU32(outInfo + 0x28u, callU32(0x03c9b578u, codec));

    u8* const timing = track + 0xd8u;
    const u32 sampleRateLo = static_cast<u32>(callU64(0x03c9bd08u, timing));
    writeU32(outInfo + 0x34u, sampleRateLo);
    const s32 channels = callS32(0x03c9bd80u, timing);
    writeS32(outInfo + 0x38u, channels);

    if (readS32(outInfo + 0x34u) == -1 && channels == -1) {
        botw::GuestLocal<std::array<u8, 8>> fallbackPair{};
        u8* const fallbackA = fallbackPair.ptr()->data() + 0x00u;
        u8* const fallbackB = fallbackPair.ptr()->data() + 0x04u;
        writeU32(fallbackA, 0u);
        writeU32(fallbackB, 0u);
        callVoid(0x03cab8e8u, mgr, fallbackA, fallbackB);
        const s32 fbA = readS32(fallbackA);
        writeS32(outInfo + 0x34u, fbA != 0 ? fbA : -1);
        const s32 fbB = readS32(fallbackB);
        writeS32(outInfo + 0x38u, fbB != 0 ? fbB : -1);
    }

    writeU32(outInfo + 0x24u, callU32(0x03c9b5bcu, codec));
    writeU32(outInfo + 0x30u, callU32(0x03c9407cu, codec));
    return 0u;
}

s32 readChunkPayload03cb7d18(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -1;
    }
    const u32 savedPos = readU32(stream + 0x0cu);
    s32 res = callS32(0x03c933c0u, self, stream);
    if (res == 0) {
        if (callS32(0x03cb7b80u, self, readS32(self + 0x08u) - 8, stream) != 0) {
            callU64(0x03cb7a50u, stream, savedPos, 1u);
            return -0x80;
        }
        if (readU32(self + 0x30u) == 0u) {
            if (callS32(0x03c936bcu, readU32(self + 0x08u), 0u, 0x500000u) != 0) {
                return -0x989678;
            }
            u8* const allocMem =
                callPtr(kMEMAllocFromAllocatorAddr, readU32(self + 0x04u), readU32(self + 0x08u));
            writePtr(self + 0x30u, allocMem);
            if (allocMem == nullptr) {
                return -9999999;
            }
        }
        callU64(0x03cb7a50u, stream, savedPos, 1u);
        res = callS32(0x03cb7c24u, self, readPtr(self + 0x30u), readU32(self + 0x08u), stream);
        if (res == 0) {
            callU64(0x03cb7a50u, stream, savedPos, 1u);
            writeU8(self + 0x10u, 1u);
            const u64 seekRes =
                callU64(0x03cb7a50u, stream, readU32(self + 0x14u) + readU32(self + 0x08u), 1u);
            if (static_cast<s32>(static_cast<u32>(seekRes)) == -1) {
                callU64(0x03cb7a50u, stream, 0u, 3u);
            }
            res = 0;
        }
    }
    return res;
}

u8* initVideoDecoderState03c33b58(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x304u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x08u, 0x103dbfa8u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x08u, 0x103dd928u);

    callVoid(0x03c33adcu, self + 0x10u);
    callVoid(0x0420cbd8u, self + 0x2cu, 4u, 0x20u, 0x03c4456cu);
    writeU8(self + 0xb0u, 0u);
    writeU8(self + 0xb1u, 0u);
    writeU8(self + 0xb2u, 0u);
    callVoid(0x0420cbd8u, self + 0xd4u, 2u, 0x18u, 0x03c44478u);
    callVoid(0x0420cbd8u, self + 0x11cu, 2u, 0x50u, 0x03c444ccu);

    writeU8(self + 0x209u, 0u);
    writeU16(self + 0x20au, 0u);
    writeU8(self + 0x208u, 0u);
    writeU16(self + 0x20cu, 0u);

    writeU32(self + 0x238u, 0u);
    callVoid(0x0420cbd8u, self + 0x240u, 4u, 0x20u, 0x03c445ccu);
    writeU32(self + 0x2e8u, 0u);
    writeU32(self + 0x2fcu, 0u);
    writeU32(self + 0x300u, 0u);
    writePtr(self + 0x0cu, self);

    u8* const registry = callPtr(0x03c1d670u);
    callVoid(0x03c1d760u, registry, self);
    return self;
}

u8* initAudioDecoderState03c3ad10(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5eb8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03c39888u, self);
    writeU32(self + 0x17cu, 0u);
    writeU32(self + 0x178u, 0u);
    writeU32(self + 0x180u, 0x103dbfc0u);
    writeU8(self + 0x18cu, 0u);
    writeU32(self + 0x4a0u, 0u);
    writeU32(self + 0x198u, 0u);
    writeU32(self + 0x288u, 0u);
    writeU32(self + 0x49cu, 0u);
    writeU32(self + 0x19cu, 0u);
    writeU32(self + 0x174u, 0x103dd9d8u);
    writeU8(self + 0x184u, 0u);
    writeU32(self + 0x180u, 0x103dda28u);

    callVoid(0x0420cbd8u, self + 0x4a4u, 0x10u, 0x4ccu, 0x03c44a18u);
    callVoid(0x0420cbd8u, self + 0x5164u, 8u, 0x110u, 0x03c44a70u);

    u8* const subObj = self + 0x5b68u;
    writeU32(subObj + 0x2a8u, 0u);
    writeU32(subObj + 0x10u, 0u);
    writeU32(subObj + 0x04u, 0u);
    writeU32(subObj + 0x2a0u, 0u);
    writeU32(subObj + 0x00u, 0u);
    writeU32(subObj + 0x14u, 0u);
    writeU32(subObj + 0x29cu, 0u);
    writeU32(subObj + 0x0cu, 0u);
    writeU32(subObj + 0x2a4u, 0u);
    writeU32(subObj + 0x18u, 0u);
    writeU32(subObj + 0x08u, 0u);
    callVoid(kMemsetAddr, subObj + 0x1cu, 0u, 0x27fu);
    writeU32(subObj + 0x2bcu, 0u);
    writeU32(subObj + 0x2b8u, 0u);

    writeU8(self + 0x5e28u, 0u);
    return self;
}

u32 setupMediaBufferView03c04918(u8* self, u8* desc, u8* basePtr, u32 minVersion) {
    u8* const tableHolder = desc + 0x18u;
    if (readU32(tableHolder) == 0u) {
        callVoid(0x03c04818u, tableHolder, desc);
    }
    if (minVersion < readU32(desc + 0x1cu)) {
        return 0u;
    }

    const s32 countA = readS32(desc + 0x00u);
    const s32 countB = readS32(desc + 0x04u);
    const s32 chosenCount = (countB <= countA) ? countA : countB;
    const u32 auxCount = readU32(desc + 0x0cu);

    writeU32(self + 0x44u, 0u);
    writePtr(self + 0x30u, basePtr);

    u8* const table = readPtr(tableHolder);
    u8* ptrA = nullptr;
    if (readU32(table + 0x08u) != 0u) {
        ptrA = basePtr + readU32(table + 0x0cu);
    }
    callVoid(0x03bf6c90u, self + 0x38u, ptrA, chosenCount);

    u8* const table2 = readPtr(tableHolder);
    u8* ptrB = nullptr;
    if (readU32(table2 + 0x18u) != 0u) {
        ptrB = basePtr + readU32(table2 + 0x1cu);
    }
    callVoid(0x03bf6cecu, self + 0x1cu, ptrB, auxCount);

    u8* const table3 = readPtr(tableHolder);
    u8* ptrC = nullptr;
    if (readU32(table3 + 0x00u) != 0u) {
        ptrC = basePtr + readU32(table3 + 0x04u);
    }
    writePtr(self + 0x2cu, ptrC);
    writeU32(self + 0x4cu, readU32(desc + 0x04u));
    writeU32(self + 0x50u, readU32(desc + 0x08u));
    writeU32(self + 0x54u, readU32(desc + 0x10u));

    u8* const table4 = readPtr(tableHolder);
    u8* ptrD = nullptr;
    if (readU32(table4 + 0x10u) != 0u) {
        ptrD = basePtr + readU32(table4 + 0x14u);
    }
    writePtr(self + 0x58u, ptrD);

    u8* const table5 = readPtr(tableHolder);
    u8* ptrE = nullptr;
    if (readU32(table5 + 0x20u) != 0u) {
        ptrE = basePtr + readU32(table5 + 0x24u);
    }
    writePtr(self + 0x5cu, ptrE);
    return 1u;
}

s32 parseAtomHeaderA03caf2f4(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -0x98967c;
    }
    s32 res = callS32(0x03caeec4u, self, readS32(self + 0x08u) - 8, stream);
    if (res != 0) {
        callU64(0x03caed94u, stream, readU32(self + 0x14u), 1u);
        return -0x80;
    }
    if (static_cast<s32>(static_cast<u32>(callU64(0x03caed94u, stream, 6u, 2u))) == -1) {
        return -0x80;
    }
    res = callS32(0x03caefe4u, self, self + 0x48u, 2u, stream);
    if (res == 0) {
        if (static_cast<s32>(static_cast<u32>(callU64(0x03caed94u, stream, 0x10u, 2u))) == -1) {
            return -0x80;
        }
        res = callS32(0x03caefe4u, self, self + 0x4au, 2u, stream);
        if (res == 0) {
            res = callS32(0x03caefe4u, self, self + 0x4cu, 2u, stream);
            if (res == 0) {
                if (static_cast<s32>(static_cast<u32>(callU64(0x03caed94u, stream, 0x32u, 2u))) ==
                    -1) {
                    return -0x80;
                }
                res = 0;
            }
        }
    }
    return res;
}

s32 parseAtomHeaderB03cc5b28(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -0x98967c;
    }
    s32 res = callS32(0x03cc584cu, self, readS32(self + 0x08u) - 8, stream);
    if (res != 0) {
        callU64(0x03cc571cu, stream, readU32(self + 0x14u), 1u);
        return -0x80;
    }
    if (static_cast<s32>(static_cast<u32>(callU64(0x03cc571cu, stream, 6u, 2u))) == -1) {
        return -0x80;
    }
    res = callS32(0x03cc596cu, self, self + 0x48u, 2u, stream);
    if (res == 0) {
        if (static_cast<s32>(static_cast<u32>(callU64(0x03cc571cu, stream, 0x10u, 2u))) == -1) {
            return -0x80;
        }
        res = callS32(0x03cc596cu, self, self + 0x4au, 2u, stream);
        if (res == 0) {
            res = callS32(0x03cc596cu, self, self + 0x4cu, 2u, stream);
            if (res == 0) {
                if (static_cast<s32>(static_cast<u32>(callU64(0x03cc571cu, stream, 0x32u, 2u))) ==
                    -1) {
                    return -0x80;
                }
                res = 0;
            }
        }
    }
    return res;
}

s32 parseVisualBoxA03c9f3a8(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -0x98967c;
    }
    s32 res = callS32(0x03c9f0b0u, self, readS32(self + 0x08u) - 8, stream);
    if (res != 0 ||
        static_cast<s32>(static_cast<u32>(callU64(0x03c9ef80u, stream, 6u, 2u))) == -1) {
        return -0x80;
    }
    res = callS32(0x03c9f1d0u, self, self + 0x48u, 2u, stream);
    if (res == 0) {
        callU64(0x03c9ef80u, stream, 8u, 2u);
        res = callS32(0x03c9f1d0u, self, self + 0x4cu, 2u, stream);
        if (res == 0) {
            res = callS32(0x03c9f1d0u, self, self + 0x4eu, 2u, stream);
            if (res == 0) {
                callU64(0x03c9ef80u, stream, 4u, 2u);
                res = callS32(0x03c9f1d0u, self, self + 0x4au, 2u, stream);
                if (res == 0) {
                    if (static_cast<s32>(static_cast<u32>(callU64(0x03c9ef80u, stream, 2u, 2u))) ==
                        -1) {
                        return -0x80;
                    }
                    res = 0;
                }
            }
        }
    }
    return res;
}

s32 parseVisualBoxB03ca01bc(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -0x98967c;
    }
    s32 res = callS32(0x03c9fe90u, self, readS32(self + 0x08u) - 8, stream);
    if (res != 0 ||
        static_cast<s32>(static_cast<u32>(callU64(0x03c9fd60u, stream, 6u, 2u))) == -1) {
        return -0x80;
    }
    res = callS32(0x03c9ffb0u, self, self + 0x88u, 2u, stream);
    if (res == 0) {
        callU64(0x03c9fd60u, stream, 8u, 2u);
        res = callS32(0x03c9ffb0u, self, self + 0x8cu, 2u, stream);
        if (res == 0) {
            res = callS32(0x03c9ffb0u, self, self + 0x8eu, 2u, stream);
            if (res == 0) {
                callU64(0x03c9fd60u, stream, 4u, 2u);
                res = callS32(0x03c9ffb0u, self, self + 0x8au, 2u, stream);
                if (res == 0) {
                    if (static_cast<s32>(static_cast<u32>(callU64(0x03c9fd60u, stream, 2u, 2u))) ==
                        -1) {
                        return -0x80;
                    }
                    res = 0;
                }
            }
        }
    }
    return res;
}

s32 updateDecoderSession03ca9118(u8* self) {
    u8* decoder = readPtr(self + 0x50u);
    if (readU8(readPtr(self + 0x60u) + 0x43bu) == 0u) {
        if (decoder == nullptr) {
            u8* const allocMem = callPtr(kMEMAllocFromAllocatorAddr, readU32(self + 0x04u), 0xa8u);
            if (allocMem == nullptr) {
                return -9999999;
            }
            u8* const ctorMem = callPtr(0x03cb28fcu, 0xa8u, allocMem);
            decoder = (ctorMem != nullptr) ? callPtr(0x03cb0190u, ctorMem, readPtr(self + 0x60u))
                                           : nullptr;
            writePtr(self + 0x50u, decoder);
            writePtr(readPtr(self + 0x30u) + 0x38u, decoder);
            if (decoder == nullptr) {
                callVoid(kMEMFreeToAllocatorAddr, readU32(self + 0x04u), allocMem);
                return -9999999;
            }
        }
        u8* const cfg = readPtr(self + 0x60u);
        writeU8(decoder + 0x24u, 1u);
        writeU32(decoder + 0x04u, readU32(self + 0x04u));
        const s32 res = callS32(0x03cb273cu, decoder, cfg + 0x08u);
        return res;
    }

    if (decoder == nullptr) {
        return 0;
    }
    u8* const cfg = readPtr(self + 0x60u);
    writeU32(decoder + 0x04u, readU32(self + 0x04u));
    const s32 res = callS32(0x03cb273cu, decoder, cfg + 0x08u);
    return res;
}

void fixedPointMulScaleA03cd9ac0(u32 lhs, u32 rhs, u8* outRawProd, s32 inExp, u8* outScaled,
                                 s32 zeroOut) {
    bool neg = static_cast<s32>(lhs) < 0;
    if (neg) {
        lhs = 0u - lhs;
    }
    if (static_cast<s32>(rhs) < 0) {
        neg = !neg;
        rhs = 0u - rhs;
    }

    const u32 loProd = (lhs & 0xffffu) * (rhs & 0xffffu);
    const u32 midSum = (lhs >> 16u) * (rhs & 0xffffu) + (lhs & 0xffffu) * (rhs >> 16u);
    u32 hiProd = (lhs >> 16u) * (rhs >> 16u) + ((midSum + (loProd >> 16u)) >> 16u);
    const u32 loFull = (midSum << 16u) + loProd;

    u32 scaledRaw = 0u;
    if (neg) {
        if (loFull == 0u) {
            hiProd = 0u - hiProd;
            scaledRaw = hiProd << 1u;
        } else {
            hiProd = ~hiProd;
            scaledRaw = hiProd << 1u;
        }
    } else {
        scaledRaw = hiProd << 1u;
    }
    writeU32(outRawProd, scaledRaw);

    if (zeroOut == 0) {
        botw::GuestLocal<std::array<u8, 4>> expLocal{};
        writeS32(expLocal.ptr()->data(), inExp);
        const s32 norm = callS32(0x03ccc114u, scaledRaw, inExp, expLocal.ptr()->data());
        const s32 diff = 0x19 - readS32(expLocal.ptr()->data());
        if (diff < 0) {
            const u32 shifted = ppcSlw(static_cast<u32>(norm), static_cast<u32>(-diff));
            writeU32(outScaled, shifted);
        } else {
            const s32 satShift = saturateShift6(static_cast<u32>(diff));
            const s32 shifted = ppcSraw(norm, static_cast<u32>(satShift));
            writeS32(outScaled, shifted);
        }
    } else {
        writeS32(outScaled, 0);
    }
}

u32 createTextureResourceA03c51f40([[maybe_unused]] u32 unused0, u8* outObj, u32 idx, u8* src) {
    if (src != nullptr && outObj != nullptr && idx < callU32(0x03c6ee3cu, src)) {
        u8* const descA = callPtr(0x03c6ef34u, idx, src);
        u8* const descB = callPtr(0x03c6ef54u, idx, src);
        if (descA != nullptr && descB != nullptr) {
            u8* const objA = callPtr(0x03c540d4u, descA, 0x40u);
            u8* const objB = callPtr(0x03c540d4u, descB, 0x100u);
            const u32 ok = callU32(0x03c6f040u, objA, objB, idx, src);
            if (ok == 0u) {
                if (objA != nullptr) {
                    callVoid(0x03c540f4u, objA);
                }
                if (objB != nullptr) {
                    callVoid(0x03c540f4u, objB);
                }
                return 0u;
            }
            callVoid(kGX2InvalidateAddr, 0x40u, readU32(objA + 0xd4u), readU32(objA + 0xd0u));
            writePtr(outObj, objA);
            return 1u;
        }
    }
    return 0u;
}

u32 createTextureResourceB03c52058([[maybe_unused]] u32 unused0, u8* outObj, u32 idx, u8* src) {
    if (src != nullptr && outObj != nullptr && idx < callU32(0x03c6ee48u, src)) {
        u8* const descA = callPtr(0x03c6ef44u, idx, src);
        u8* const descB = callPtr(0x03c6ef64u, idx, src);
        if (descA != nullptr && descB != nullptr) {
            u8* const objA = callPtr(0x03c540d4u, descA, 0x40u);
            u8* const objB = callPtr(0x03c540d4u, descB, 0x100u);
            const u32 ok = callU32(0x03c6f1f4u, objA, objB, idx, src);
            if (ok == 0u) {
                if (objA != nullptr) {
                    callVoid(0x03c540f4u, objA);
                }
                if (objB != nullptr) {
                    callVoid(0x03c540f4u, objB);
                }
                return 0u;
            }
            callVoid(kGX2InvalidateAddr, 0x40u, readU32(objA + 0xa8u), readU32(objA + 0xa4u));
            writePtr(outObj, objA);
            return 1u;
        }
    }
    return 0u;
}

void updateTimestampGate03c970f8(u32 ctx, s32 mode, u8* entry, u8* refEntry, u8* outReady) {
    botw::GuestLocal<std::array<u8, 1>> localFlag{};
    u8* const flagPtr = localFlag.ptr()->data();
    u8 ready = 1u;
    writeU8(flagPtr, 1u);

    if (entry != nullptr && outReady != nullptr) {
        if (refEntry == nullptr) {
            writeU8(outReady, 0u);
            return;
        }
        const s64 entryPts =
            (static_cast<s64>(readS32(entry + 0x10u)) << 32) | readU32(entry + 0x14u);
        const s64 refPts =
            (static_cast<s64>(readS32(refEntry + 0x10u)) << 32) | readU32(refEntry + 0x14u);
        if (entryPts <= refPts) {
            ready = 0u;
            writeU8(flagPtr, 0u);
        }
        writeU8(outReady, ready);
        callVoid(0x03c96d88u, ctx, mode, readU32(entry + 0x10u), readU32(entry + 0x14u), 0u,
                 readU32(entry + 0x18u), mode, flagPtr);
        writeU8(outReady, readU8(flagPtr));
        if (mode == 1 && readU8(flagPtr) != 0u) {
            callVoid(0x03c96fb0u, ctx, entry);
        }
        callVoid(0x03c970d4u, ctx, mode, static_cast<u32>(readU8(outReady)));
    }
}

s32 openMediaStreams03c98bf4(u8* self, u32 mode, u8* extraArg) {
    writeU32(self + 0x0cu, mode);
    u8* const node = readPtr(self + 0x18u);
    u8* const ctx = readPtr(node);
    if (callU32(0x03ca2428u, node, 1u) != 0u && readU32(self + 0x00u) == 0u) {
        u8* const trackA = callPtr(0x03ca2fc4u, 1u, ctx);
        const s32 res = callS32(0x03c9861cu, self, trackA, extraArg);
        if (res < 0) {
            return res;
        }
    }
    if (callU32(0x03ca2428u, readPtr(self + 0x18u), 2u) != 0u && readU32(self + 0x04u) == 0u) {
        u8* const trackB = callPtr(0x03ca2fc4u, 2u, ctx);
        const s32 res = callS32(0x03c989bcu, self, trackB, extraArg);
        if (res < 0) {
            return res;
        }
    }
    callVoid(0x03ca2428u, readPtr(self + 0x18u), 3u);
    if (extraArg != nullptr) {
        const s32 res = callS32(0x03c98ae4u, self, extraArg);
        if (res < 0) {
            return res;
        }
    }
    return 0;
}

u32 checkTimestampLimit03c94d0c(u8* self, u32 streamId, u32 reqHi, u32 reqLo) {
    u8* const hdr = readPtr(readPtr(readPtr(self + 0x34u)) + 0x4cu);
    u32 maxHi = readU32(hdr + 0xa8u);
    u32 maxLo = readU32(hdr + 0xacu);
    u8* const sub = readPtr(hdr + 0x48u);
    if (sub != nullptr) {
        u8* const node = readPtr(sub + 0x48u);
        if (node != nullptr) {
            const u32 nodeHi = readU32(node + 0x38u);
            const u32 nodeLo = readU32(node + 0x3cu);
            if ((static_cast<u64>(maxHi) << 32u | maxLo) <
                (static_cast<u64>(nodeHi) << 32u | nodeLo)) {
                maxHi = nodeHi;
                maxLo = nodeLo;
            }
            botw::GuestLocal<std::array<u8, 8>> outPair{};
            u8* const pairPtr = outPair.ptr()->data();
            writeU32(pairPtr + 0x00u, maxHi);
            writeU32(pairPtr + 0x04u, maxLo);
            callVoid(0x03cab0b0u, readPtr(readPtr(self + 0x34u)), streamId, maxHi, maxLo, pairPtr,
                     0u, 0xffffffffu, 0u);
            const u64 limit =
                ((static_cast<u64>(readU32(pairPtr + 0x00u)) << 32u) | readU32(pairPtr + 0x04u)) +
                1ull;
            const u64 req = (static_cast<u64>(reqHi) << 32u) | reqLo;
            if (req > limit) {
                return 0xff676989u;
            }
        }
    }
    return 0u;
}

s32 parseMp4aSampleEntry03cb54f8(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -0x98967c;
    }
    s32 res = callS32(0x03cb5064u, self, readS32(self + 0x08u) - 8, stream);
    if (res != 0) {
        callU64(0x03cb4f34u, stream, readU32(self + 0x14u), 1u);
        return -0x80;
    }
    callVoid(0x03cc4070u, self + 0x48u, 0x6d703461u);
    if (static_cast<s32>(static_cast<u32>(callU64(0x03cb4f34u, stream, 6u, 2u))) == -1) {
        return -0x80;
    }
    res = callS32(0x03cb5184u, self, self + 0x218u, 2u, stream);
    if (res == 0) {
        if (static_cast<s32>(static_cast<u32>(callU64(0x03cb4f34u, stream, 8u, 2u))) == -1) {
            return -0x80;
        }
        res = callS32(0x03cb5184u, self, self + 0x21au, 2u, stream);
        if (res == 0) {
            res = callS32(0x03cb5184u, self, self + 0x21cu, 2u, stream);
            if (res == 0) {
                res = callS32(0x03cb5184u, self, self + 0x21eu, 2u, stream);
                if (res == 0) {
                    botw::GuestLocal<std::array<u8, 2>> dummy16{};
                    writeU16(dummy16.ptr()->data(), 0u);
                    res = callS32(0x03cb5184u, self, dummy16.ptr()->data(), 2u, stream);
                    if (res == 0) {
                        res = callS32(0x03cb5264u, self, self + 0x220u, 4u, stream);
                    }
                }
            }
        }
    }
    return res;
}

void fixedPointMulScaleB03cd9bec(u32 lhs, s32 baseShift, u32 rhsPacked, s32 expBias, u8* outVal,
                                 u8* outMaxExp) {
    botw::GuestLocal<std::array<u8, 4>> expLocal{};
    u8* const expPtr = expLocal.ptr()->data();
    u32 unpacked = callU32(0x03ccc2b0u, rhsPacked, expPtr);
    bool neg = static_cast<s32>(unpacked) < 0;
    s32 exp = (readS32(expPtr) - expBias) + 0x1f;
    if (neg) {
        unpacked = 0u - unpacked;
    }
    if (static_cast<s32>(lhs) < 0) {
        neg = !neg;
        lhs = 0u - lhs;
    }

    const u32 loProd = (unpacked & 0xffffu) * (lhs & 0xffffu);
    const u32 midSum = (unpacked >> 16u) * (lhs & 0xffffu) + (unpacked & 0xffffu) * (lhs >> 16u);
    u32 hiProd = (unpacked >> 16u) * (lhs >> 16u) + ((midSum + (loProd >> 16u)) >> 16u);
    const u32 loFull = (midSum << 16u) + loProd;

    if (neg) {
        if (loFull == 0u) {
            hiProd = 0u - hiProd;
        } else {
            hiProd = ~hiProd;
        }
    }

    exp += baseShift;
    writeS32(expPtr, exp);
    const s32 norm = callS32(0x03ccc114u, hiProd << 1u, exp, expPtr);
    const s32 newExp = readS32(expPtr);
    const s32 prevMax = readS32(outMaxExp);
    writeS32(outMaxExp, (prevMax < newExp) ? newExp : prevMax);

    const s32 diff = 0x11 - newExp;
    if (diff < 0) {
        const s32 satShift = saturateShift6(static_cast<u32>(-diff));
        const u32 shifted = ppcSlw(static_cast<u32>(norm), static_cast<u32>(satShift));
        writeU32(outVal, shifted);
    } else {
        const s32 satShift = saturateShift6(static_cast<u32>(diff));
        const s32 shifted = ppcSraw(norm, static_cast<u32>(satShift));
        writeS32(outVal, shifted);
    }
}

BOTW_EXPORT(0x03a981d8, &sead::initColorParamObj03a981d8);
BOTW_EXPORT(0x03a8a358, &sead::enqueueNodeWork03a8a358);
BOTW_EXPORT(0x03a96470, &sead::initParameterContainer03a96470);
BOTW_EXPORT(0x03a28a9c, &sead::isAnimAtEnd03a28a9c);
BOTW_EXPORT(0x03a5e7c4, &sead::initParamHostObj03a5e7c4);
BOTW_EXPORT(0x039f70e8, &sead::initRenderEffectA039f70e8);
BOTW_EXPORT(0x039f7314, &sead::initRenderEffectB039f7314);
BOTW_EXPORT(0x039b1008, &sead::setupPassTarget039b1008);
BOTW_EXPORT(0x039b1f60, &sead::bindPassRenderBuffers039b1f60);
BOTW_EXPORT(0x03a94f5c, &sead::initParamStringEntry03a94f5c);
BOTW_EXPORT(0x039e0d3c, &sead::dispatchCoreRenderCmd039e0d3c);
BOTW_EXPORT(0x03a14b00, &sead::initDisplayConfig03a14b00);
BOTW_EXPORT(0x03a96674, &sead::initParamGroupObj03a96674);
BOTW_EXPORT(0x0419a140, &sead::incrementPairRefCounts0419a140);
BOTW_EXPORT(0x04271864, &sead::insertGraphEdge04271864);
BOTW_EXPORT(0x042587b4, &sead::mergePendingFlags042587b4);
BOTW_EXPORT(0x04211eec, &sead::ppcVaArg04211eec);
BOTW_EXPORT(0x04258628, &sead::consumePendingFlags04258628);
BOTW_EXPORT(0x03acab08, &sead::initTripletParamObj03acab08);
BOTW_EXPORT(0x03ab4dfc, &sead::initShaderParamMgr03ab4dfc);
BOTW_EXPORT(0x03abb488, &sead::initParamConfigObj03abb488);
BOTW_EXPORT(0x03c961bc, &sead::queryMediaTrackInfo03c961bc);
BOTW_EXPORT(0x03cb7d18, &sead::readChunkPayload03cb7d18);
BOTW_EXPORT(0x03c33b58, &sead::initVideoDecoderState03c33b58);
BOTW_EXPORT(0x03c3ad10, &sead::initAudioDecoderState03c3ad10);
BOTW_EXPORT(0x03c04918, &sead::setupMediaBufferView03c04918);
BOTW_EXPORT(0x03caf2f4, &sead::parseAtomHeaderA03caf2f4);
BOTW_EXPORT(0x03cc5b28, &sead::parseAtomHeaderB03cc5b28);
BOTW_EXPORT(0x03c9f3a8, &sead::parseVisualBoxA03c9f3a8);
BOTW_EXPORT(0x03ca01bc, &sead::parseVisualBoxB03ca01bc);
BOTW_EXPORT(0x03ca9118, &sead::updateDecoderSession03ca9118);
BOTW_EXPORT(0x03cd9ac0, &sead::fixedPointMulScaleA03cd9ac0);
BOTW_EXPORT(0x03c51f40, &sead::createTextureResourceA03c51f40);
BOTW_EXPORT(0x03c52058, &sead::createTextureResourceB03c52058);
BOTW_EXPORT(0x03c970f8, &sead::updateTimestampGate03c970f8);
BOTW_EXPORT(0x03c98bf4, &sead::openMediaStreams03c98bf4);
BOTW_EXPORT(0x03c94d0c, &sead::checkTimestampLimit03c94d0c);
BOTW_EXPORT(0x03cb54f8, &sead::parseMp4aSampleEntry03cb54f8);
BOTW_EXPORT(0x03cd9bec, &sead::fixedPointMulScaleB03cd9bec);

} // namespace sead
