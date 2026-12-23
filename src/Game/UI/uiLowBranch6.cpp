#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;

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

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<s32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) { writeU32(p, guestAddrOf(val)); }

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

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

[[maybe_unused]] inline s32 ppcFctiwz(f32 val) {
    if (val >= 2147483648.0f) {
        return 0x7fffffff;
    }
    if (val < -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 u32ToF32ViaBias(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

[[maybe_unused]] inline f32 s32ToF32ViaBias(s32 val, f64 bias) {
    return u32ToF32ViaBias(static_cast<u32>(val) ^ 0x80000000u, bias);
}

[[maybe_unused]] inline bool checkRttiEntry(u32 addr, u32 guardAddr, u32 slotAddr, u32 strAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, strAddr);
    }
    return addr == slotAddr;
}

struct [[maybe_unused]] ScrollRangePageConfig {
    u32 maxCountAddr;
    u32 zeroFloatAddr;
    u32 biasDoubleAddr;
    u32 baseTimeOffset;
    u32 startIdxOffset;
    u32 endIdxOffset;
    u32 bucketOffset;
    u32 zeroFieldOffset;
    u32 resetTargetOffset;
    u32 resetFnAddr;
    u32 applyFnAddr;
};

[[maybe_unused]] inline void selectScrollRangePageImpl(u8* self, s32 startIdx, s32 endIdx,
                                                       f32 targetTime,
                                                       const ScrollRangePageConfig& cfg) {
    const f32 zeroVal = readGuestF32(cfg.zeroFloatAddr);
    const s32 maxIdx = readGuestS32(cfg.maxCountAddr) - 1;
    if (startIdx < 0) {
        startIdx = 0;
    } else if (maxIdx < startIdx) {
        startIdx = maxIdx;
    }

    s32 span = 0;
    if (endIdx < 0) {
        endIdx = 0;
        span = 1 - startIdx;
    } else {
        if (maxIdx < endIdx) {
            endIdx = maxIdx;
        }
        span = (endIdx + 1) - startIdx;
    }
    if (span < 1) {
        span = 1;
        endIdx = startIdx;
    }

    const f32 delta = targetTime - readF32(self + cfg.baseTimeOffset);
    const f32 clamped = (delta >= 0.0f) ? delta : zeroVal;
    const f64 bias = readGuestF64(cfg.biasDoubleAddr);
    const f32 ratio = clamped / s32ToF32ViaBias(span, bias);
    s32 bucket = ppcFctiwz(ratio);
    const f32 bucketF = s32ToF32ViaBias(bucket, bias);
    if (bucketF != ratio && ratio < zeroVal) {
        bucket -= 1;
    }
    const f32 finalBucketF = s32ToF32ViaBias(bucket, bias);

    writeS32(self + cfg.startIdxOffset, startIdx);
    writeS32(self + cfg.endIdxOffset, endIdx);
    writeF32(self + cfg.bucketOffset, finalBucketF);
    writeF32(self + cfg.zeroFieldOffset, zeroVal);
    callVoid(cfg.resetFnAddr, self + cfg.resetTargetOffset);
    callVoid(cfg.applyFnAddr, self, readS32(self + cfg.startIdxOffset),
             readF32(self + cfg.bucketOffset));
}

[[maybe_unused]] inline u8 packColorChannel(f32 channel, f32 minVal, f32 maxVal, f32 scale) {
    if (channel < minVal) {
        return static_cast<u8>(ppcFctiwz(scale * minVal));
    }
    if (maxVal < channel) {
        channel = maxVal;
    }
    return static_cast<u8>(ppcFctiwz(scale * channel));
}

} // namespace

namespace uking::ui {

void selectScrollRangePageA_03026c60(u8* self, s32 startIdx, s32 endIdx, f32 targetTime) {
    static constexpr ScrollRangePageConfig kCfg{0x10546570u, 0x10254860u, 0x10254a18u, 0x1e74u,
                                                0x1c2cu,     0x1c30u,     0x1c40u,     0x1c44u,
                                                0x1c48u,     0x03024d64u, 0x03026738u};
    selectScrollRangePageImpl(self, startIdx, endIdx, targetTime, kCfg);
}

void selectScrollRangePageB_0302d198(u8* self, s32 startIdx, s32 endIdx, f32 targetTime) {
    static constexpr ScrollRangePageConfig kCfg{0x1054672cu, 0x102556d0u, 0x10255810u, 0x1e50u,
                                                0x1c08u,     0x1c0cu,     0x1c1cu,     0x1c20u,
                                                0x1c24u,     0x0302b6ccu, 0x0302cc44u};
    selectScrollRangePageImpl(self, startIdx, endIdx, targetTime, kCfg);
}

u32 appendSaveDebugStep_03065f54(u8* outStr, u8* state) {
    u8* mgr = readGuestPtr(0x1046fefcu);
    if (mgr != nullptr && readPtr(mgr + 0x14u) != nullptr) {
        u8* pair = callPtr(0x034dd414u, readPtr(mgr + 0x14u));
        const u32 lo = readU32(pair + 0x00u);
        const u32 hi = readU32(pair + 0x04u);
        if (readU32(state + 0x00u) != lo || readU32(state + 0x04u) != hi) {
            writeU32(state + 0x00u, lo);
            writeU32(state + 0x04u, hi);
            writeU32(state + 0x08u, 0u);
            callVoid(0x030b0f34u, outStr, guestPtr(0x1025b71cu));
            const u32 nextStep = readU32(state + 0x08u) + 1u;
            writeU32(state + 0x08u, nextStep);
            if (nextStep < (readU32(state + 0x0cu) >> 1u)) {
                return 1u;
            }
            u8* curMgr = readGuestPtr(0x1046fefcu);
            if (curMgr != nullptr && readPtr(curMgr + 0x14u) != nullptr) {
                callVoid(0x034dc994u, readPtr(curMgr + 0x14u));
            }
            return 1u;
        }
    }

    if (readU32(state + 0x0cu) - 1u < readU32(state + 0x08u)) {
        return 0u;
    }

    callVoid(0x030b0f34u, outStr, guestPtr(0x1025b71cu));
    const u32 nextStep = readU32(state + 0x08u) + 1u;
    writeU32(state + 0x08u, nextStep);
    if (nextStep >= (readU32(state + 0x0cu) >> 1u)) {
        u8* curMgr = readGuestPtr(0x1046fefcu);
        if (curMgr != nullptr && readPtr(curMgr + 0x14u) != nullptr) {
            callVoid(0x034dc994u, readPtr(curMgr + 0x14u));
        }
    }
    return 1u;
}

bool isActUiInfoRttiA_02ba616c(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x1048fbfcu, 0x1049055cu, 0x101b40a0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbf8u, 0x10490558u, 0x101b4090u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbdcu, 0x10490534u, 0x101b4080u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed4u, 0x10486d3cu, 0x101b3ff8u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101b3fe8u);
}

bool isActUiInfoRttiB_02bae94c(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x1048fc24u, 0x10490588u, 0x101b60f0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbf8u, 0x10490558u, 0x101b60e0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbdcu, 0x10490534u, 0x101b60d0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed4u, 0x10486d3cu, 0x101b60c0u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101b60b0u);
}

bool isActUiInfoRttiC_02bbaf80(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x1048fc34u, 0x10490598u, 0x101b6dc0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbf8u, 0x10490558u, 0x101b6db0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbdcu, 0x10490534u, 0x101b6da0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed4u, 0x10486d3cu, 0x101b6d18u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101b6ca0u);
}

bool isActUiInfoRttiD_02bcc0d8(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x1048fc70u, 0x104905d4u, 0x101b931cu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbf8u, 0x10490558u, 0x101b930cu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbdcu, 0x10490534u, 0x101b92fcu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed4u, 0x10486d3cu, 0x101b92ecu)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101b92dcu);
}

bool isActUiInfoRttiE_02bfe6d0(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x10490170u, 0x1049064cu, 0x101bdfacu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1049016cu, 0x10490644u, 0x101bdf9cu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10490160u, 0x10490638u, 0x101bdf8cu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed8u, 0x10486e88u, 0x101bdf7cu)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101bdf6cu);
}

void stepGaugeAnimState_02b99ec8(u8* self) {
    const u8 mode = readU8(self + 0x1e3u);
    if (mode == 0u) {
        callVoid(0x02b97cb0u, self);
    } else if (mode == 1u) {
        callVoid(0x02b98280u, self);
    } else if (mode == 2u) {
        callVoid(0x02b98b94u, self);
    } else if (mode == 4u) {
        callVoid(0x02b99204u, self);
    } else {
        callVoid(0x02b997c0u, self);
    }

    callVoid(0x02c11390u, self + 0x40u, readF32(self + 0x58u));
    if (callS32(0x02b9781cu, self + 0x1e0u, 1u) != 0) {
        callVoid(0x02c114b8u, self + 0x28u, self + 0x40u);
    }
    writeU32(self + 0x58u, readGuestU32(0x101b324cu));
    callVoid(0x02b96850u, self + 0x1e0u, 1u);
    callVoid(0x02b99eb8u, self + 0x1e0u, 8u);
}

bool isMapMarkerInZone_030f682c(u8* self, const u8* idxPtr, const u8* slotPtr) {
    const u32 slot = readU32(slotPtr);
    u8* zone = self + 0x29aa4u;
    if (slot < 0x1au) {
        zone += slot * 0x10u;
    }
    const u32 idx = readU32(idxPtr);
    u8* const base = self + 0x08u;

    if (slot != 5u) {
        u8* entry = base;
        if (idx < 0x200u) {
            entry += idx * 0x14cu;
        }
        const f32 distSq = callF32(0x03c6fcc8u, entry + 0x120u, zone);
        const f32 rad = readF32(zone + 0x0cu);
        return distSq < (rad * rad);
    }

    u8* entryA = (idx < 0x200u) ? (base + idx * 0x14cu) : base;
    const f32 distSqA = callF32(0x03c6fcc8u, entryA + 0x120u, zone);
    const f32 radA = readF32(zone + 0x0cu);
    if (!(distSqA < (radA * radA))) {
        return false;
    }

    const u32 idx2 = readU32(idxPtr);
    u8* entryB = base;
    if (idx2 < 0x200u) {
        entryB += idx2 * 0x14cu;
    }
    const f32 distSqB = callF32(0x03c6fcc8u, entryB + 0x120u, self + 0x29b04u);
    const f32 radB = readF32(self + 0x29b10u);
    return !(distSqB < (radB * radB));
}

u8* allocSmallPoolNode_0305d548(u8* pool) {
    if (readS32(pool + 0x14u) <= readS32(pool + 0x08u)) {
        return nullptr;
    }

    u8* node = readPtr(pool + 0x0cu);
    if (node == nullptr) {
        callVoid(0x0308e7e8u, pool, 0x14u);
        writeS32(pool + 0x08u, readS32(pool + 0x08u) + 1);
        return nullptr;
    }

    writePtr(pool + 0x0cu, readPtr(node));
    writeU32(node + 0x00u, 0u);
    writeS32(node + 0x04u, -1);

    u8* vec = (guestAddrOf(node) + 0x08u != 0u) ? (node + 0x08u) : callPtr(0x0308e578u, 0x0cu);
    if (vec != nullptr) {
        const u32 initBits = readGuestU32(0x1025a66cu);
        writeU32(vec + 0x00u, initBits);
        writeU32(vec + 0x08u, initBits);
        writeU32(vec + 0x04u, initBits);
    }

    writeU32(node + 0x14u, 0u);
    writeU32(node + 0x18u, 0u);
    callVoid(0x0308e7e8u, pool, node + 0x14u);
    writeS32(pool + 0x08u, readS32(pool + 0x08u) + 1);
    return node;
}

void destroySaveArchiveWork_030db760(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x20u, 0x1027cd64u);
    if (guestAddrOf(self) + 0x190u != 0u) {
        writeU32(self + 0x1e0u, 0x1027cb9cu);
        writeU32(self + 0x1b8u, 0x1027cbbcu);
        callVoid(0x0309f8ccu, self + 0x190u);
        callVoid(0x030a5ab4u, self + 0x1acu, 0u);
    }
    if (guestAddrOf(self) + 0x13cu != 0u) {
        writeU32(self + 0x18cu, 0x1027cb9cu);
        writeU32(self + 0x164u, 0x1027cbbcu);
        callVoid(0x0309f8ccu, self + 0x13cu);
        callVoid(0x030a5ab4u, self + 0x158u, 0u);
    }
    if (guestAddrOf(self) + 0x100u != 0u) {
        writeU32(self + 0x10cu, 0x1027cbfcu);
        if (readU8(self + 0x138u) != 0u) {
            u8* const handle = readPtr(self + 0x11cu);
            if (handle != nullptr) {
                writeU32(self + 0x11cu, 0u);
                callVoid(0x0308e808u, self + 0x110u);
                writeS32(handle + 0x08u, readS32(handle + 0x08u) - 1);
            }
            writeU8(self + 0x138u, 0u);
        }
        callVoid(0x030a5ab4u, self + 0x100u, 0u);
    }
    callVoid(0x030a05e8u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* initUiBaseWidget_02de3da8(u8* self, const u8* argPtr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x240u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x101ee3e0u);
    botw::GuestLocal<std::array<u8, 4>> argBuf;
    writeU32(argBuf.ptr()->data(), readU32(argPtr));
    callVoid(0x02de66acu, self + 0x04u, argBuf.ptr()->data());
    writeU32(self + 0x00u, 0x101ee44cu);
    writeU32(self + 0x134u, 0x101ee474u);

    u8* const byteSlot =
        (guestAddrOf(self) + 0x1b8u != 0u) ? (self + 0x1b8u) : callPtr(0x0308e578u, 1u);
    if (byteSlot != nullptr) {
        writeU8(byteSlot, 0u);
    }

    callVoid(0x02de59fcu, self + 0x1bcu);
    callVoid(0x02de59fcu, self + 0x1c8u);
    writeU32(self + 0x1d4u, readGuestU32(0x101ee420u));

    u8* const strObj =
        (guestAddrOf(self) + 0x1d8u != 0u) ? (self + 0x1d8u) : callPtr(0x0308e578u, 0x68u);
    if (strObj == nullptr) {
        return self;
    }

    writeU32(strObj + 0x04u, 0u);
    writeU32(strObj + 0x08u, 0u);
    writeU32(strObj + 0x00u, 0u);
    writeU32(strObj + 0x0cu, 0u);

    if (guestAddrOf(strObj) + 0x10u != 0u) {
        writePtr(strObj + 0x00u, strObj + 0x10u);
        writeU32(strObj + 0x08u, 0u);
        writeU32(strObj + 0x04u, 0x0bu);
        writeU32(strObj + 0x0cu, 0u);
    }
    return self;
}

s32 comparePorchCategoryEntry_02ec0eac(u8* entryA, u8* entryB, u32 key) {
    if (callS32(0x02e1abccu, 0u) == 0) {
        const s32 catA = readS32(entryA + 0x08u);
        const s32 catB = readS32(entryB + 0x08u);
        if (catA < catB) {
            return -1;
        }
        if (catB < catA) {
            return 1;
        }
        const s32 cmp = callS32(0x02ec09e8u, entryA, entryB, key);
        if (cmp != 0) {
            return cmp;
        }
    } else {
        const s32 cmp = callS32(0x02ec09e8u, entryA, entryB, key);
        if (cmp != 0) {
            return cmp;
        }
        const s32 catA = readS32(entryA + 0x08u);
        const s32 catB = readS32(entryB + 0x08u);
        if (catA < catB) {
            return -1;
        }
        if (catB < catA) {
            return 1;
        }
    }

    const s32 subA = readS32(entryA + 0x10u);
    const s32 subB = readS32(entryB + 0x10u);
    if (subB < subA) {
        return 1;
    }
    if (subA < subB) {
        return -1;
    }
    return 0;
}

void clampAndNormGaugeValue_02bde820(u8* self, u8* valuePtr) {
    const u8 mode = readU8(self + 0x3a0u);
    if (mode == 0u) {
        callVoid(0x02bde6b0u, self, valuePtr);
    } else if (mode == 1u || mode == 3u) {
        callVoid(0x02bde734u, self, valuePtr);
    } else if (mode < 3u) {
        callVoid(0x02bde79cu, self, valuePtr);
    }

    f32 val = readF32(valuePtr);
    const f32 minVal = readF32(readPtr(self + 0x30u));
    const f32 maxVal = readF32(readPtr(self + 0x34u));
    if (val < minVal) {
        val = minVal;
    } else if (maxVal < val) {
        val = maxVal;
    }
    writeF32(valuePtr, callF32(0x02e5527cu, static_cast<f64>(val)));
}

void updateGaugePartState_02e7021c(u8* self, s32 flag) {
    callVoid(0x02e89974u, readPtr(readPtr(self + 0x04u) + 0x18u));
    callVoid(0x02e6faacu, readPtr(self + 0x00u));

    if (flag == 0 || ((readU16(readPtr(self + 0x04u) + 0x24u) >> 11u) & 1u) != 0u) {
        callVoid(0x02e6faecu, readPtr(self + 0x00u), readF32(readPtr(self + 0x00u) + 0x5a0u));
    }

    if (readU8(self + 0x09u) == 0u) {
        const u32 val = callU32(0x02e898f0u, readU32(readPtr(self + 0x04u) + 0x20u));
        callVoid(0x02e6fb4cu, readPtr(self + 0x00u), val);
    }

    if (readU8(self + 0x08u) == 0u) {
        u8* data = readPtr(self + 0x04u);
        u8* const target = readPtr(self + 0x00u);
        if (((readU16(data + 0x24u) >> 2u) & 1u) != 0u) {
            writeU8(target + 0x5b4u, 1u);
            data = readPtr(self + 0x04u);
        } else if (readU8(target + 0x5b4u) != 0u && callS32(0x02e701f0u, self) == 0) {
            writeU8(target + 0x5b4u, 0u);
            callVoid(0x02e8b618u, readPtr(self + 0x04u));
            data = readPtr(self + 0x04u);
        }

        if (((readU16(data + 0x24u) >> 10u) & 1u) != 0u &&
            readU8(readPtr(self + 0x00u) + 0x5b4u) == 0u) {
            callVoid(0x02e8b618u, data);
        }
    }
}

void updateArrowButtonPanes_02fedd94(u8* self) {
    if (readPtr(self + 0x1dccu) == nullptr || readPtr(self + 0x1dd0u) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 2>> flags;
    writeU8(flags.ptr()->data() + 0x00u, 0u);
    writeU8(flags.ptr()->data() + 0x01u, 0u);
    callVoid(0x02fedcd0u, self, flags.ptr()->data() + 0x00u, flags.ptr()->data() + 0x01u);

    const u8 flagA = readU8(flags.ptr()->data() + 0x00u);
    u8* const paneA = readPtr(self + 0x1dccu);
    if (flagA == 0u) {
        const u8 stateA = readU8(paneA + 0x55u);
        if (stateA == 2u || stateA == 1u) {
            callVoid(0x03a31b10u, paneA, 0u, 0u);
        }
    } else {
        callVoid(0x03082394u, paneA, readPtr(self + 0x1dd0u), 1u);
    }

    const u8 flagB = readU8(flags.ptr()->data() + 0x01u);
    u8* const paneB = readPtr(self + 0x1dd0u);
    if (flagB == 0u) {
        const u8 stateB = readU8(paneB + 0x55u);
        if (stateB == 2u || stateB == 1u) {
            callVoid(0x03a31b10u, paneB, 0u, 0u);
        }
    } else {
        callVoid(0x03082394u, paneB, readPtr(self + 0x1dccu), 1u);
    }

    callVoid(0x02fedd6cu, self, readU8(flags.ptr()->data() + 0x00u),
             readU8(flags.ptr()->data() + 0x01u));
}

u8* resolveActorBoneOffset_02b662a0(u8* param) {
    struct BoneSlotEntry {
        u32 slotIdx;
        u32 byteOffset;
    };
    static constexpr std::array<BoneSlotEntry, 5> kBoneTable{{
        {0x0cu, 0x220u},
        {0x0eu, 0x220u},
        {0x0fu, 0x280u},
        {0x11u, 0x2d4u},
        {0x10u, 0x19cu},
    }};

    botw::GuestLocal<std::array<u8, 0x0cu>> actorBuf;
    u8* const buf = actorBuf.ptr()->data();
    writeU8(buf + 0x00u, 0u);
    writeU32(buf + 0x04u, 0u);
    writeU8(buf + 0x08u, 0u);
    callVoid(0x030dffc0u, buf, param);

    const u32 type = callU32(0x024b3850u, buf);
    u8* res = nullptr;
    if (type < kBoneTable.size()) {
        u8* const obj = callPtr(0x030e15b8u, param);
        u8* slotPtr = readPtr(obj + 0x244u);
        const auto& entry = kBoneTable[type];
        if (entry.slotIdx < readU32(obj + 0x240u)) {
            slotPtr += entry.slotIdx * 4u;
        }
        res = readPtr(slotPtr) + entry.byteOffset;
    } else {
        res = guestPtr(0x10549fecu);
    }

    callVoid(0x031f9d70u, buf, 2u);
    return res;
}

u8* initScreenOverlayBox_03044e80(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x468u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 4>> argBuf;
    writeU32(argBuf.ptr()->data(), 2u);
    callVoid(0x02de66acu, self, argBuf.ptr()->data());
    writeU32(self + 0x130u, 0x10259980u);

    u8* const byteSlot =
        (guestAddrOf(self) + 0x1b4u != 0u) ? (self + 0x1b4u) : callPtr(0x0308e578u, 1u);
    if (byteSlot != nullptr) {
        writeU8(byteSlot, 0u);
    }
    if (guestAddrOf(self) + 0x1b8u == 0u) {
        (void)callPtr(0x0308e578u, 8u);
    }

    writeU32(self + 0x1c0u, readGuestU32(0x1054a4ecu));
    writeU32(self + 0x1c4u, readGuestU32(0x1054a4f0u));

    u8* const strObj =
        (guestAddrOf(self) + 0x1c8u != 0u) ? (self + 0x1c8u) : callPtr(0x0308e578u, 0x1f0u);
    if (strObj != nullptr) {
        writeU32(strObj + 0x04u, 0u);
        writeU32(strObj + 0x08u, 0u);
        writeU32(strObj + 0x0cu, 0u);
        writeU32(strObj + 0x00u, 0u);
        if (guestAddrOf(strObj) + 0x10u != 0u) {
            writePtr(strObj + 0x00u, strObj + 0x10u);
            writeU32(strObj + 0x0cu, 0u);
            writeU32(strObj + 0x08u, 0u);
            writeU32(strObj + 0x04u, 0x3cu);
        }
    }

    callVoid(0x030460a0u, self + 0x3b8u);
    callVoid(0x030461acu, self + 0x3f0u);
    callVoid(0x03046284u, self + 0x410u);
    writeU32(self + 0x460u, readGuestU32(0x10259958u));
    writeU32(self + 0x464u, readGuestU32(0x1025995cu));

    u8* const dispMgr = readGuestPtr(0x1046419cu);
    if (dispMgr != nullptr) {
        u8* const dims = callPtr(0x02de6510u, dispMgr);
        const f64 bias = readGuestF64(0x10259960u);
        const s32 width = readS32(dims + 0x00u);
        const s32 height = readS32(dims + 0x04u);
        writeF32(self + 0x1b8u, s32ToF32ViaBias(width / 2, bias));
        writeF32(self + 0x1bcu, s32ToF32ViaBias(height / 2, bias));
    }
    return self;
}

u8* allocLargePoolNode_0305d308(u8* pool) {
    if (readS32(pool + 0x14u) <= readS32(pool + 0x08u)) {
        return nullptr;
    }

    u8* node = readPtr(pool + 0x0cu);
    if (node == nullptr) {
        callVoid(0x0308e7e8u, pool, 0x30u);
        writeS32(pool + 0x08u, readS32(pool + 0x08u) + 1);
        return nullptr;
    }

    writePtr(pool + 0x0cu, readPtr(node));
    writeS32(node + 0x08u, 0);
    writeS32(node + 0x04u, -1);
    writeU32(node + 0x18u, 0x10259e98u);
    writeS32(node + 0x00u, -1);

    u8* vec = (guestAddrOf(node) + 0x0cu != 0u) ? (node + 0x0cu) : callPtr(0x0308e578u, 0x0cu);
    if (vec != nullptr) {
        const u32 initBits = readGuestU32(0x1025a66cu);
        writeU32(vec + 0x00u, initBits);
        writeU32(vec + 0x08u, initBits);
        writeU32(vec + 0x04u, initBits);
    }

    writeU32(node + 0x24u, 0u);
    writeU32(node + 0x1cu, 0u);
    writeU8(node + 0x28u, 0u);
    writeU32(node + 0x18u, 0x10259eb8u);
    writeS32(node + 0x20u, -1);
    writeS32(node + 0x2cu, -1);
    writeU32(node + 0x30u, 0u);
    writeU32(node + 0x34u, 0u);
    callVoid(0x0308e7e8u, pool, node + 0x30u);
    writeS32(pool + 0x08u, readS32(pool + 0x08u) + 1);
    return node;
}

bool isActUiInfoRttiF_02ba7e5c(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x1048fc04u, 0x10490568u, 0x101b4bdcu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbfcu, 0x1049055cu, 0x101b4bccu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbf8u, 0x10490558u, 0x101b4bbcu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbdcu, 0x10490534u, 0x101b4bacu)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed4u, 0x10486d3cu, 0x101b4b9cu)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101b4b8cu);
}

bool isActUiInfoRttiG_02bc3684(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x1048fc5cu, 0x104905c0u, 0x101b8164u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fc58u, 0x104905bcu, 0x101b8154u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbf8u, 0x10490558u, 0x101b8144u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbdcu, 0x10490534u, 0x101b8134u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed4u, 0x10486d3cu, 0x101b8114u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101b8104u);
}

bool isScreenBaseRtti_02d79b08(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x10487008u, 0x10487214u, 0x101e4f68u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10486320u, 0x10486324u, 0x101e4f00u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10486330u, 0x10486334u, 0x101e4ee0u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ce0u, 0x10485ce4u, 0x101e4e40u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485cd8u, 0x10485cdcu, 0x101e4e08u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485cd0u, 0x10485cd4u, 0x101e4d18u);
}

u8* initUiTextController_02c40a10(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x230u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x101c45fcu);
    writeU32(self + 0x04u, 0x101c4694u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x08u, 0x101c46acu);
    writeU8(self + 0x14u, 0u);
    writeU32(self + 0x10u, 0u);

    u8* const strBox =
        (guestAddrOf(self) + 0x20u != 0u) ? (self + 0x20u) : callPtr(0x0308e578u, 0x10cu);
    if (strBox != nullptr) {
        writePtr(strBox + 0x00u, strBox + 0x0cu);
        writeU32(strBox + 0x04u, kBufferedSafeStringVtblAddr);
        writeU32(strBox + 0x08u, 0xffu);
        callVoid(0x030b0fbcu, strBox);
        writeU32(strBox + 0x04u, 0x101c43a0u);
        writeU8(readPtr(strBox + 0x00u), readGuestU8(0x10263a00u));
        writeU32(strBox + 0x04u, 0x101c43d0u);
    }

    writeU32(self + 0x130u, 0u);
    writeU8(self + 0x12eu, 0u);
    writeU8(self + 0x12cu, 0u);
    writeU8(self + 0x12du, 0u);

    botw::GuestLocal<GuestSafeString> str;
    str->cstr = 0x101c442cu;
    str->vtable = kSafeStringVtblAddr;
    callVoid(0x0362291cu, self + 0x138u, str.ptr(), 2u);
    return self;
}

u8* initSaveFileWork_030a0970(u8* self, const u8* desc, const u8* nameCStr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x74u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0308ed04u, self);
    writePtr(self + 0x10u, self);
    callVoid(0x030a594cu, self + 0x14u);

    u8* const strSlot =
        (guestAddrOf(self) + 0x24u != 0u) ? (self + 0x24u) : callPtr(0x0308e578u, 8u);
    if (strSlot != nullptr) {
        writeU32(strSlot + 0x04u, kSafeStringVtblAddr);
        writeU32(strSlot + 0x00u, 0x10260690u);
    }

    writeU32(self + 0x70u, 0x10260694u);
    writeU32(self + 0x20u, 0x10260744u);
    writeU32(self + 0x2cu, readU32(desc + 0x08u));

    u8* const tailPtr =
        (guestAddrOf(self) + 0x30u != 0u) ? (self + 0x30u) : callPtr(0x0308e578u, 4u);
    if (tailPtr != nullptr) {
        writeU32(tailPtr, 0u);
    }

    u8* const listNode =
        (guestAddrOf(self) + 0x34u != 0u) ? (self + 0x34u) : callPtr(0x0308e578u, 0x10u);
    if (listNode != nullptr) {
        writeU32(listNode + 0x04u, 0u);
        writePtr(listNode + 0x08u, self);
        writeU32(listNode + 0x00u, 0u);
        writeU32(listNode + 0x0cu, 0u);
    }

    const u8* const info = readPtr(desc + 0x00u);
    for (u32 i = 0u; i < 6u; ++i) {
        writeU32(self + 0x44u + i * 4u, readU32(info + i * 4u));
    }

    writeU32(self + 0x5cu, readU32(desc + 0x04u));
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x64u, 1u);

    botw::GuestLocal<GuestSafeString> argStr;
    argStr->cstr = guestAddrOf(nameCStr);
    argStr->vtable = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, self + 0x24u, argStr.ptr());
    return self;
}

void packRgbaColorU8_030bfa3c(f32 r, f32 g, f32 b, f32 a, u8* outRgba) {
    const f32 scale = readGuestF32(0x1027b318u);
    const f32 minVal = readGuestF32(0x1027b314u);
    const f32 maxVal = readGuestF32(0x1027b310u);

    writeU8(outRgba + 0x00u, packColorChannel(r, minVal, maxVal, scale));
    writeU8(outRgba + 0x01u, packColorChannel(g, minVal, maxVal, scale));
    writeU8(outRgba + 0x02u, packColorChannel(b, minVal, maxVal, scale));
    writeU8(outRgba + 0x03u, packColorChannel(a, minVal, maxVal, scale));
}

BOTW_EXPORT(0x03026c60, &uking::ui::selectScrollRangePageA_03026c60);
BOTW_EXPORT(0x0302d198, &uking::ui::selectScrollRangePageB_0302d198);
BOTW_EXPORT(0x03065f54, &uking::ui::appendSaveDebugStep_03065f54);
BOTW_EXPORT(0x02ba616c, &uking::ui::isActUiInfoRttiA_02ba616c);
BOTW_EXPORT(0x02bae94c, &uking::ui::isActUiInfoRttiB_02bae94c);
BOTW_EXPORT(0x02bbaf80, &uking::ui::isActUiInfoRttiC_02bbaf80);
BOTW_EXPORT(0x02bcc0d8, &uking::ui::isActUiInfoRttiD_02bcc0d8);
BOTW_EXPORT(0x02bfe6d0, &uking::ui::isActUiInfoRttiE_02bfe6d0);
BOTW_EXPORT(0x02b99ec8, &uking::ui::stepGaugeAnimState_02b99ec8);
BOTW_EXPORT(0x030f682c, &uking::ui::isMapMarkerInZone_030f682c);
BOTW_EXPORT(0x0305d548, &uking::ui::allocSmallPoolNode_0305d548);
BOTW_EXPORT(0x030db760, &uking::ui::destroySaveArchiveWork_030db760);
BOTW_EXPORT(0x02de3da8, &uking::ui::initUiBaseWidget_02de3da8);
BOTW_EXPORT(0x02ec0eac, &uking::ui::comparePorchCategoryEntry_02ec0eac);
BOTW_EXPORT(0x02bde820, &uking::ui::clampAndNormGaugeValue_02bde820);
BOTW_EXPORT(0x02e7021c, &uking::ui::updateGaugePartState_02e7021c);
BOTW_EXPORT(0x02fedd94, &uking::ui::updateArrowButtonPanes_02fedd94);
BOTW_EXPORT(0x02b662a0, &uking::ui::resolveActorBoneOffset_02b662a0);
BOTW_EXPORT(0x03044e80, &uking::ui::initScreenOverlayBox_03044e80);
BOTW_EXPORT(0x0305d308, &uking::ui::allocLargePoolNode_0305d308);
BOTW_EXPORT(0x02ba7e5c, &uking::ui::isActUiInfoRttiF_02ba7e5c);
BOTW_EXPORT(0x02bc3684, &uking::ui::isActUiInfoRttiG_02bc3684);
BOTW_EXPORT(0x02d79b08, &uking::ui::isScreenBaseRtti_02d79b08);
BOTW_EXPORT(0x02c40a10, &uking::ui::initUiTextController_02c40a10);
BOTW_EXPORT(0x030a0970, &uking::ui::initSaveFileWork_030a0970);
BOTW_EXPORT(0x030bfa3c, &uking::ui::packRgbaColorU8_030bfa3c);

} // namespace uking::ui
