#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsGx2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kCafeOsWencGetEncodeDataAddr = 0x04004de8u;
[[maybe_unused]] constexpr u32 kCafeOsWpadCanSendStreamDataAddr = 0x04004df0u;
[[maybe_unused]] constexpr u32 kCafeOsWpadSendStreamDataAddr = 0x04004e18u;
[[maybe_unused]] constexpr u32 kCafeOsMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kCafeOsMemFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kCafeOsCancelAlarmAddr = 0x04004fe8u;
[[maybe_unused]] constexpr u32 kCafeOsGetSystemInfoAddr = 0x040050a0u;
[[maybe_unused]] constexpr u32 kCafeOsGetTimeAddr = 0x040050c8u;
[[maybe_unused]] constexpr u32 kCafeOsSetAlarmAddr = 0x04005188u;
[[maybe_unused]] constexpr u32 kCafeOsSetErrnoAddr = 0x04005238u;
[[maybe_unused]] constexpr u32 kCafeOsMemcpyAddr = 0x04005298u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readGuestS16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*botw::guest_to_host<botw::be<s16>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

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

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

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

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline f64 s32ToF64Sub(s32 val, f64 bias) {
    const u32 flipped = static_cast<u32>(val) ^ 0x80000000u;
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(flipped);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 s = shift & 0x3fu;
    return s >= 32u ? 0u : (val << s);
}

[[maybe_unused]] inline u32 ppcSrw(u32 val, u32 shift) {
    const u32 s = shift & 0x3fu;
    return s >= 32u ? 0u : (val >> s);
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 v) {
    if (std::isnan(v)) {
        return std::numeric_limits<s32>::min();
    }
    if (v >= 2147483647.0) {
        return std::numeric_limits<s32>::max();
    }
    if (v <= -2147483648.0) {
        return std::numeric_limits<s32>::min();
    }
    return static_cast<s32>(v);
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 strAddr) {
    writeU32(buf + 0x00u, strAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initListHeaderZero(u8* node) {
    writeU32(node + 0x00u, 0u);
    writeU32(node + 0x04u, 0u);
    writeU32(node + 0x08u, 0u);
}

[[maybe_unused]] inline void initSelfLinkedList(u8* node) {
    writeU32(node + 0x00u, 0u);
    writePtr(node + 0x04u, node + 0x04u);
    writePtr(node + 0x08u, node + 0x04u);
}

[[maybe_unused]] inline void initFixedString(u8* buf, u32 strBufSize, u32 subVtableAddr,
                                             u32 outerVtableAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263910u);
    writeU32(buf + 0x08u, strBufSize);
    writeU32(buf + 0x04u, 0x10263950u);
    callVoid(0x030b0fbcu, buf);
    writeU32(buf + 0x04u, subVtableAddr);
    writeU8(readPtr(buf + 0x00u), readGuestU8(0x10263a00u));
    writeU32(buf + 0x04u, outerVtableAddr);
}

[[maybe_unused]] inline void initAglScalarParam(u8* owner, u8* param, u32 nameAddr, u32 labelAddr,
                                                u32 typeAddr, u32 initValBits) {
    botw::GuestLocal<std::array<u8, 8>> nameStr;
    botw::GuestLocal<std::array<u8, 8>> labelStr;
    botw::GuestLocal<std::array<u8, 8>> typeStr;
    initSafeString(nameStr.ptr()->data(), nameAddr);
    initSafeString(labelStr.ptr()->data(), labelAddr);
    initSafeString(typeStr.ptr()->data(), typeAddr);

    callVoid(0x03acfe58u, param);
    writeU32(param + 0x08u, 0x10364a30u);
    callVoid(0x03acfdfcu, param, nameStr.ptr()->data(), labelStr.ptr()->data(),
             typeStr.ptr()->data(), owner);
    writeU32(param + 0x0cu, initValBits);
}

[[maybe_unused]] inline void bindUniformBlockTriplet(const u8* blockDesc, u32 bufPtr, u32 bufSize) {
    if (readS32(blockDesc) == -1) {
        return;
    }
    const s32 pixelSlot = static_cast<s32>(readS8(blockDesc + 0x01u));
    if (pixelSlot != -1) {
        callVoid(kCafeOsGx2SetPixelUniformBlockAddr, pixelSlot, bufSize, bufPtr);
    }
    const s32 vertexSlot = static_cast<s32>(readS8(blockDesc + 0x00u));
    if (vertexSlot != -1) {
        callVoid(kCafeOsGx2SetVertexUniformBlockAddr, vertexSlot, bufSize, bufPtr);
    }
    const s32 geometrySlot = static_cast<s32>(readS8(blockDesc + 0x02u));
    if (geometrySlot != -1) {
        callVoid(kCafeOsGx2SetGeometryUniformBlockAddr, geometrySlot, bufSize, bufPtr);
    }
}

[[maybe_unused]] inline u32 wrapEdgeCrossPos(s32 px, s32 py, const u8* tri, u32 edgeIdx) {
    const u32 nextIdx = (edgeIdx != 2u) ? (edgeIdx + 1u) : 0u;
    const u32 thirdIdx = (nextIdx != 2u) ? (nextIdx + 1u) : 0u;
    const u8* const vA = readPtr(tri + nextIdx * 4u + 0x08u);
    const u8* const vB = readPtr(tri + thirdIdx * 4u + 0x08u);
    const u32 ax = readU32(vA + 0x08u);
    const u32 ay = readU32(vA + 0x0cu);
    const u32 bx = readU32(vB + 0x08u);
    const u32 by = readU32(vB + 0x0cu);
    const u32 dy = by - ay;
    const u32 dx = bx - ax;
    const u32 cross = dy * (static_cast<u32>(px) - ax) - dx * (static_cast<u32>(py) - ay);
    return static_cast<s32>(0u - cross) > 0 ? 1u : 0u;
}

[[maybe_unused]] inline u32 wrapEdgeCrossPrev(s32 px, s32 py, const u8* tri, u32 edgeIdx) {
    const u32 prevIdx = (edgeIdx != 0u) ? (edgeIdx - 1u) : 2u;
    return wrapEdgeCrossPos(px, py, tri, prevIdx);
}

[[maybe_unused]] inline void initZeroedEventBase(u8* obj) {
    for (u32 off = 0u; off < 0x34u; off += 4u) {
        writeU32(obj + off, 0u);
    }
    writeU32(obj + 0x34u, 0u);
    writeU32(obj + 0x38u, 0u);
    writeU32(obj + 0x3cu, 0u);
    writeU32(obj + 0x40u, 0u);
    writeU32(obj + 0x44u, 0u);
    writeU32(obj + 0x48u, 0u);
    writeU32(obj + 0x50u, 0u);
    writeU32(obj + 0x54u, 0u);
    writeU32(obj + 0x58u, 0u);
    writeU8(obj + 0x5cu, 0u);
}

[[maybe_unused]] inline void initSoundSlot6(u8* slot) {
    writeU8(slot + 0x01u, 0u);
    writeU16(slot + 0x02u, 0u);
    writeU8(slot + 0x00u, 0u);
    writeU16(slot + 0x04u, 0u);
}

[[maybe_unused]] inline f32 ppcAudioInvSqrt(f32 x) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * 0.5);
    const f32 corr =
        static_cast<f32>(-std::fma(static_cast<f64>(estSq), static_cast<f64>(x), -3.0));
    return corr * halfEst;
}

[[maybe_unused]] inline u32 ppcFloatToAudioTicks(f32 val) {
    const s32 ticks = static_cast<s32>(val);
    return static_cast<u32>(ticks < 1 ? 1 : ticks);
}

[[maybe_unused]] inline void ensureShaderBufCap(u8* bufDesc, u32 fieldOff, u32 capOff,
                                                s32 reqSize) {
    const s32 curCap = static_cast<s32>(readU32(bufDesc + capOff) & 0x3fffffffu);
    if (curCap < reqSize) {
        s32 nextCap = curCap * 2;
        if (nextCap < reqSize) {
            nextCap = reqSize;
        }
        callVoid(0x03f7657cu, guestPtr(0x105baf50u), bufDesc + fieldOff, nextCap, 1u);
    }
}

} // namespace

namespace sead {

u8* initAglShaderParamObj03a97844(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x110u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03a90cccu, self);
    writeU32(self + 0x1cu, 0x10364da0u);
    writeU32(self + 0x18u, 0x10364ce8u);

    initAglScalarParam(self, self + 0xacu, 0x10364c88u, 0x10364c98u, 0x10364a0cu, 0x447a0000u);
    initAglScalarParam(self, self + 0xbcu, 0x10364c84u, 0x10364ca0u, 0x10364a0cu, 0x461c4000u);
    initAglScalarParam(self, self + 0xccu, 0x10364ca8u, 0x10364cb0u, 0x10364a0cu, 0x3f800000u);

    u8* const vecParam = self + 0xdcu;
    callVoid(0x03acfe58u, vecParam);
    writeU32(vecParam + 0x08u, 0x10364b50u);
    writeU32(vecParam + 0x0cu, 0u);
    writeU32(vecParam + 0x10u, 0u);
    writeU32(vecParam + 0x14u, 0u);
    writeU32(vecParam + 0x18u, 0x3f800000u);

    botw::GuestLocal<std::array<u8, 8>> vecNameStr;
    botw::GuestLocal<std::array<u8, 8>> vecLabelStr;
    botw::GuestLocal<std::array<u8, 8>> vecTypeStr;
    initSafeString(vecNameStr.ptr()->data(), 0x10364c90u);
    initSafeString(vecLabelStr.ptr()->data(), 0x10364cc0u);
    initSafeString(vecTypeStr.ptr()->data(), 0x10364a0eu);
    callVoid(0x03acfdfcu, vecParam, vecNameStr.ptr()->data(), vecLabelStr.ptr()->data(),
             vecTypeStr.ptr()->data(), self);
    writeU32(vecParam + 0x0cu, readGuestU32(0x1054a51cu));
    writeU32(vecParam + 0x10u, readGuestU32(0x1054a520u));
    writeU32(vecParam + 0x14u, readGuestU32(0x1054a524u));
    writeU32(vecParam + 0x18u, readGuestU32(0x1054a528u));

    u8* const pairParam = self + 0xf8u;
    callVoid(0x03acfe58u, pairParam);
    writeU32(pairParam + 0x08u, 0x10364ac0u);
    botw::GuestLocal<std::array<u8, 8>> pairNameStr;
    botw::GuestLocal<std::array<u8, 8>> pairLabelStr;
    botw::GuestLocal<std::array<u8, 8>> pairTypeStr;
    initSafeString(pairNameStr.ptr()->data(), 0x10364cccu);
    initSafeString(pairLabelStr.ptr()->data(), 0x10364cb8u);
    initSafeString(pairTypeStr.ptr()->data(), 0x10364a0du);
    callVoid(0x03acfdfcu, pairParam, pairNameStr.ptr()->data(), pairLabelStr.ptr()->data(),
             pairTypeStr.ptr()->data(), self);
    writeU32(pairParam + 0x14u, 0xbf800000u);
    writeU32(pairParam + 0x10u, 0u);
    writeU32(pairParam + 0x0cu, 0u);

    writeU32(self + 0x100u, 0x10364be0u);
    return self;
}

u8* initAglRenderTargetObj039b0598(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x10a8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x039b329cu, self);
    writeU32(self + 0x1f0u, 0u);
    writeU32(self + 0x00u, 0x1034c7a4u);
    callVoid(0x03b48600u, self + 0x1f4u);
    callVoid(0x03aac72cu, self + 0x3f0u);

    u8* const cfg = self + 0x1068u;
    writeU32(cfg + 0x00u, 0u);
    writeU32(cfg + 0x04u, 1u);
    writeU32(cfg + 0x08u, 0x3e19999au);
    writeU32(cfg + 0x14u, 0x3d23d70au);
    writeU32(cfg + 0x24u, 0x3f800000u);
    writeU32(cfg + 0x0cu, 0x40400000u);
    writeU8(cfg + 0x18u, 1u);
    writeU32(cfg + 0x1cu, 0x41000000u);
    writeU32(cfg + 0x10u, 0x3f800000u);
    writeU32(cfg + 0x20u, 7u);

    writeU32(self + 0x1090u, 0u);
    writeU8(self + 0x1094u, 0x7eu);
    writeU8(self + 0x1095u, 0u);
    writeU8(self + 0x1096u, 0x0cu);
    initListHeaderZero(self + 0x1098u);
    return self;
}

u8* initAglParamPack03aa24a8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03acfe58u, self);
    writeU32(self + 0x08u, 0x103664ecu);

    callVoid(0x03acfe58u, self + 0x10u);
    writeU32(self + 0x18u, 0x103664ecu);

    callVoid(0x03acfe58u, self + 0x20u);
    writeU32(self + 0x28u, 0x103664ecu);

    u8* const vecParam = self + 0x30u;
    callVoid(0x03acfe58u, vecParam);
    writeU32(vecParam + 0x08u, 0x1036657cu);
    writeU32(vecParam + 0x0cu, 0u);
    writeU32(vecParam + 0x10u, 0u);
    writeU32(vecParam + 0x14u, 0u);
    writeU32(vecParam + 0x18u, 0x3f800000u);

    callVoid(0x03acfe58u, self + 0x4cu);
    writeU32(self + 0x54u, 0x103664ecu);
    return self;
}

u8* initAglNodeWithLists03a331f4(u8* self, u32 field4, u32 field8) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03c48b18u, self);
    writeU32(self + 0x04u, field4);
    writeU32(self + 0x08u, field8);
    writeU32(self + 0x00u, 0x1035c6dcu);

    initSelfLinkedList(self + 0x0cu);
    initSelfLinkedList(self + 0x18u);
    initSelfLinkedList(self + 0x24u);
    return self;
}

u8* initAglTriListObj03a68958(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU8(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x2cu, 0x10362320u);
    initListHeaderZero(self + 0x08u);
    initListHeaderZero(self + 0x14u);
    initListHeaderZero(self + 0x20u);
    return self;
}

void resolveShaderModeEntry03af8c7c(u8* outEntry, s32 mode, s32 flagA, s32 flagB, s32 flagC,
                                    s32 flagD, s32 strideA, s32 strideB, u8 selector) {
    const u32 sel = static_cast<u32>(selector);
    const u32 tableAddr = 0x1047ecacu + static_cast<u32>(mode) * 0x14u;
    const u32 entryIdx = readGuestU32(tableAddr);
    const u8* const globalMgr = readGuestPtr(0x1047ed58u);
    u8* entryPtr = nullptr;
    if (entryIdx < readU32(globalMgr + 0x14u)) {
        entryPtr = readPtr(readPtr(globalMgr + 0x1cu) + entryIdx * 4u);
    }
    writePtr(outEntry, entryPtr);

    s32 variantIdx = 0;
    const u8* arrayInfo = nullptr;
    if (mode == 0) {
        const u8* const weights = readGuestPtr(0x1047ecb0u);
        if (flagA == 0) {
            variantIdx = static_cast<s32>(readU32(weights + 0x00u) * sel);
        } else if (flagB != 0) {
            variantIdx =
                static_cast<s32>(readU32(weights + 0x00u) * sel + readU32(weights + 0x04u) * 2u);
        } else {
            variantIdx =
                static_cast<s32>(readU32(weights + 0x00u) * sel + readU32(weights + 0x04u));
        }
        arrayInfo = readPtr(entryPtr) + 0x08u;
    } else if (mode == 1) {
        const u8* const weights = readGuestPtr(0x1047ecc4u);
        variantIdx = static_cast<s32>(readU32(weights + 0x00u) * sel) +
                     readS32(weights + 0x04u) * strideA + readS32(weights + 0x08u) * flagA;
        arrayInfo = readPtr(entryPtr) + 0x08u;
    } else if (mode == 2) {
        const u8* const weights = readGuestPtr(0x1047ecd8u);
        s32 term = 0;
        if (flagC != 0) {
            term = (flagD != 0) ? 2 : 1;
        }
        variantIdx = readS32(weights + 0x00u) * strideB + readS32(weights + 0x04u) * term +
                     static_cast<s32>(readU32(weights + 0x08u) * sel) +
                     readS32(weights + 0x0cu) * strideA + readS32(weights + 0x10u) * flagA;
        arrayInfo = readPtr(entryPtr) + 0x08u;
    } else {
        writePtr(outEntry, readPtr(readPtr(entryPtr) + 0x08u));
        return;
    }

    if (variantIdx > 0) {
        u8* elemPtr = readPtr(arrayInfo + 0x08u);
        if (static_cast<u32>(variantIdx - 1) < readU32(arrayInfo + 0x04u)) {
            elemPtr = elemPtr + static_cast<s32>(variantIdx * 0xac) - 0xac;
        }
        writePtr(outEntry, elemPtr);
        return;
    }
    writePtr(outEntry, readPtr(arrayInfo));
}

void finishShaderPass03b162f0(u8* self, u32 passCtx, u32 passIdx) {
    if (readU8(self + 0xccu) == 0u && readU8(self + 0x6cu) != 0u) {
        if (readU8(self + 0xbcu) != 0u) {
            callVoid(0x03a77cbcu, self + 0x748u, passCtx, readU32(self + 0x148u),
                     readU16(self + 0x7ecu), readU8(self + 0x7eeu));
        } else {
            callVoid(0x03a779a4u, self + 0x748u, passCtx);
        }
    }
    callVoid(0x03a77f4cu, self + 0x748u, passCtx);

    const s32 countA = callS32(0x03a7e48cu, self + 0x1f4u);
    s32 maxCount = readS32(self + 0x218u);
    if (maxCount < countA) {
        maxCount = countA;
    }

    if (passIdx == static_cast<u32>(maxCount - 1)) {
        u8* const targetPtr = self + 0x14cu;
        if (readU8(self + 0xccu) == 0u) {
            if (readU8(self + 0xbcu) != 0u && readU8(self + 0x6cu) != 0u) {
                callVoid(0x03b162b4u, self);
            }
        } else if (readU8(self + 0x6cu) != 0u) {
            if (readU8(self + 0xbcu) == 0u) {
                if (passIdx == 0u) {
                    callVoid(0x03a779a4u, self + 0x748u, passCtx);
                } else {
                    callVoid(0x03a77b14u, self + 0x748u, passCtx);
                }
                writePtr(self + 0x140u, targetPtr);
                return;
            }
            if (passIdx == 0u) {
                callVoid(0x03a77cbcu, self + 0x748u, passCtx, readU32(self + 0x148u),
                         readU16(self + 0x7ecu), readU8(self + 0x7eeu));
                callVoid(0x03b162b4u, self);
            } else {
                callVoid(0x03a77df4u, self + 0x748u, passCtx, readU32(self + 0x148u));
                callVoid(0x03b162b4u, self);
            }
        }
        writePtr(self + 0x140u, targetPtr);
    }
}

void updateAudioFade03c37dd4(u8* self, s32 targetDir, u32 duration) {
    constexpr f64 kIntBias = 4503601774854144.0;
    const u8 state = readU8(self + 0xf5u);
    if (targetDir == 0) {
        if (state != 0u && state < 4u) {
            const s32 elapsed = readS32(self + 0xd4u);
            const s32 total = readS32(self + 0xd0u);
            f32 endLevel = readF32(self + 0xccu);
            const f32 startLevel = readF32(self + 0xc8u);
            const f32 durF = static_cast<f32>(s32ToF64Sub(static_cast<s32>(duration), kIntBias));
            f32 curLevel = endLevel;
            if (elapsed < total) {
                const f32 elF = static_cast<f32>(s32ToF64Sub(elapsed, kIntBias));
                const f32 totF = static_cast<f32>(s32ToF64Sub(total, kIntBias));
                curLevel = startLevel + ((endLevel - startLevel) * elF) / totF;
            }
            const u32 scaledTicks = ppcFloatToAudioTicks(durF * (1.0f - curLevel));
            if (elapsed < total) {
                const f32 elF = static_cast<f32>(s32ToF64Sub(elapsed, kIntBias));
                const f32 totF = static_cast<f32>(s32ToF64Sub(total, kIntBias));
                endLevel = startLevel + ((endLevel - startLevel) * elF) / totF;
            }
            writeF32(self + 0xc8u, endLevel);
            writeF32(self + 0xccu, 1.0f);
            writeU32(self + 0xd0u, scaledTicks);
            writeU32(self + 0xd4u, 0u);
            writeU8(self + 0xf5u, 3u);
            writeU8(self + 0xedu, 1u);
        }
    } else if (state < 2u || state == 3u) {
        const s32 elapsed = readS32(self + 0xd4u);
        const s32 total = readS32(self + 0xd0u);
        f32 endLevel = readF32(self + 0xccu);
        const f32 startLevel = readF32(self + 0xc8u);
        const f32 durF = static_cast<f32>(s32ToF64Sub(static_cast<s32>(duration), kIntBias));
        f32 curLevel = endLevel;
        if (elapsed < total) {
            const f32 elF = static_cast<f32>(s32ToF64Sub(elapsed, kIntBias));
            const f32 totF = static_cast<f32>(s32ToF64Sub(total, kIntBias));
            curLevel = startLevel + ((endLevel - startLevel) * elF) / totF;
        }
        const u32 scaledTicks = ppcFloatToAudioTicks(durF * curLevel);
        if (elapsed < total) {
            const f32 elF = static_cast<f32>(s32ToF64Sub(elapsed, kIntBias));
            const f32 totF = static_cast<f32>(s32ToF64Sub(total, kIntBias));
            endLevel = startLevel + ((endLevel - startLevel) * elF) / totF;
        }
        writeF32(self + 0xc8u, endLevel);
        writeU8(self + 0xf5u, 1u);
        writeU8(self + 0xedu, 0u);
        writeU32(self + 0xd0u, scaledTicks);
        writeU32(self + 0xd4u, 0u);
        writeF32(self + 0xccu, 0.0f);
    }
}

void computeAudioGainPair03cdf854(s32 enable, u32 pan, s32 signFlag, u8* outPair) {
    writeU32(outPair + 0x04u, 0u);
    if (signFlag >= 0) {
        return;
    }

    const s32 panSigned = static_cast<s32>(pan);
    if (panSigned < 0) {
        writeU32(outPair + 0x04u, 0x40000000u);
        if (enable < 1) {
            return;
        }
        const u32 absPan = 0u - pan;
        const u32 lo16 = absPan & 0xffffu;
        const u32 hi16 = absPan >> 16u;
        const u32 sqHi = hi16 * hi16 + ((hi16 * lo16 * 2u + ((lo16 * lo16) >> 16u)) >> 16u);
        const u32 scaledSigned = 0u - (sqHi << 2u);
        u32 mag = scaledSigned;
        if (static_cast<s32>(scaledSigned) < 0) {
            mag = sqHi << 2u;
        }
        const u32 prodLo = (mag & 0xffffu) * 0x7fffu;
        u32 accLo = (mag >> 16u) * 0x7fff0000u + prodLo;
        u32 accHi = ((mag >> 16u) * 0x7fffu + (prodLo >> 16u)) >> 16u;
        if (static_cast<s32>(scaledSigned) < 0) {
            if (accLo == 0u) {
                const u32 resHi = 0x1fffu - accHi;
                writeU32(outPair + 0x00u, (0xc0000000u >> 16u | resHi << 16u) << 1u);
                return;
            }
            accLo = 0u - accLo;
            accHi = ~accHi;
        }
        const u32 sumLo = accLo + 0xc0000000u;
        u32 sumHi = accHi + 0x1fffu;
        if (sumLo < 0xc0000000u) {
            sumHi = accHi + 0x2000u;
        }
        writeU32(outPair + 0x00u, ((sumLo >> 16u) | (sumHi << 16u)) << 1u);
        return;
    }

    if (enable < 1) {
        return;
    }
    const u32 hi16 = pan >> 16u;
    const u32 lo16 = pan & 0xffffu;
    const u32 sqHi = hi16 * hi16 + ((hi16 * lo16 * 2u + ((lo16 * lo16) >> 16u)) >> 16u);
    const u32 scaledSigned = 0u - (sqHi << 2u);
    u32 mag = scaledSigned;
    if (static_cast<s32>(scaledSigned) < 0) {
        mag = sqHi << 2u;
    }
    const u32 prodLo = (mag & 0xffffu) * 0x7fffu;
    u32 accLo = (mag >> 16u) * 0x7fff0000u + prodLo;
    u32 accHi = ((mag >> 16u) * 0x7fffu + (prodLo >> 16u)) >> 16u;
    if (static_cast<s32>(scaledSigned) < 0) {
        if (accLo == 0u) {
            const u32 resHi = 0x1fffu - accHi;
            writeU32(outPair + 0x04u, (0xc0000000u >> 16u | resHi << 16u) << 1u);
            return;
        }
        accLo = 0u - accLo;
        accHi = ~accHi;
    }
    const u32 sumLo = accLo + 0xc0000000u;
    u32 sumHi = accHi + 0x1fffu;
    if (sumLo < 0xc0000000u) {
        sumHi = accHi + 0x2000u;
    }
    writeU32(outPair + 0x04u, ((sumLo >> 16u) | (sumHi << 16u)) << 1u);
}

s32 readMediaChunkHeader03cb3074(u8* self, u8* stream) {
    botw::GuestLocal<std::array<u8, 2>> flagsBuf;
    writeU16(flagsBuf.ptr()->data(), 0u);
    if (stream == nullptr) {
        return -1;
    }

    s32 err = callS32(0x03cb5c84u, self, stream);
    if (err == 0) {
        if (readU8(self + 0x10u) == 0u) {
            if (readU8(self + 0x30u) == 1u) {
                return -129;
            }
            if (callS32(0x03cb2bb8u, self, readS32(self + 0x08u) - 12, stream) != 0) {
                return -128;
            }
            err = callS32(0x03cb2ef8u, self, self + 0x38u, 4u, stream);
            if (err != 0) {
                return err;
            }
            err = callS32(0x03cb2ef8u, self, self + 0x40u, 4u, stream);
            if (err != 0) {
                return err;
            }
            err = callS32(0x03cb2db8u, self, self + 0x48u, 4u, stream);
            if (err != 0) {
                return err;
            }
            err = callS32(0x03cb2ef8u, self, self + 0x50u, 4u, stream);
            if (err != 0) {
                return err;
            }
            err = callS32(0x03cb2cd8u, self, flagsBuf.ptr()->data(), 2u, stream);
            if (err != 0) {
                return err;
            }
            err = callS32(0x03cb2cd8u, self, self + 0x5cu, 2u, stream);
            if (err != 0) {
                return err;
            }
            if (readU8(self + 0x10u) == 0u) {
                const u16 packed = readU16(flagsBuf.ptr()->data());
                writeU8(self + 0x58u, static_cast<u8>((packed >> 15u) & 0xffu));
                writeU8(self + 0x59u, static_cast<u8>((packed >> 10u) & 0x1fu));
                writeU8(self + 0x5au, static_cast<u8>((packed >> 5u) & 0x1fu));
                writeU8(self + 0x5bu, static_cast<u8>(packed & 0x1fu));
            }
            writeU8(self + 0x10u, 1u);
            const s64 seekRes =
                callS64(0x03cb2a88u, stream, readS32(self + 0x14u) + readS32(self + 0x08u), 1u);
            if (static_cast<u32>(static_cast<u64>(seekRes) & 0xffffffffu) == 0xffffffffu) {
                callS64(0x03cb2a88u, stream, 0, 3u);
            }
        }
        err = 0;
    }
    return err;
}

u32 checkMediaSampleReady03cae128(u8* self, u32 trackIdx, u8* timePair) {
    if (timePair == nullptr) {
        return 0xff676984u;
    }

    if (readU32(timePair + 0x00u) == 0xffffffffu && readU32(timePair + 0x04u) == 0xffffffffu) {
        writeU32(timePair + 0x00u, 0u);
        writeU32(timePair + 0x04u, 0u);
    }

    if (callS32(0x03ca2428u, readU32(self + 0x1cu), trackIdx) != 0) {
        const u8* const sampleRec = callPtr(0x03cabca0u, self, trackIdx, readU32(self + 0x18u));
        if (sampleRec != nullptr) {
            if (callS32(0x03ca2d78u, readU32(self + 0x1cu)) == 0) {
                if (readU32(sampleRec + 0x08u) != 0u || readU32(sampleRec + 0x0cu) != 0u) {
                    return 1u;
                }
            } else {
                const u64 endTime = ((static_cast<u64>(readU32(sampleRec + 0x00u)) << 32u) |
                                     static_cast<u64>(readU32(sampleRec + 0x04u))) +
                                    ((static_cast<u64>(readU32(sampleRec + 0x08u)) << 32u) |
                                     static_cast<u64>(readU32(sampleRec + 0x0cu)));
                const u64 targetTime = (static_cast<u64>(readU32(timePair + 0x00u)) << 32u) |
                                       static_cast<u64>(readU32(timePair + 0x04u));
                if (targetTime < endTime) {
                    return 1u;
                }
                if (readS32(self + 0x14u) == 1) {
                    const u8* const trackInfo =
                        readPtr(readPtr(readPtr(readPtr(self + 0x1cu)) + 0x4cu) + 0x48u);
                    if (trackInfo == nullptr || readU32(trackInfo + 0x48u) == 0u) {
                        callVoid(0x03cadbc4u, self, trackIdx, readU32(self + 0x18u), timePair);
                        return 1u;
                    }
                }
            }
        }
    }
    return 0u;
}

u8* initSoundSystemObj03c41b9c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x220u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x21cu, 0x103ddca8u);
    writeU8(self + 0x01u, 0u);
    callVoid(0x0420cbd8u, self + 0x18u, 2u, 0x18u, 0x03c44478u);
    callVoid(0x0420cbd8u, self + 0x60u, 2u, 0x50u, 0x03c444ccu);

    u8* const sub = self + 0x100u;
    initSoundSlot6(sub + 0x70u);
    initSoundSlot6(sub + 0x76u);
    initSoundSlot6(sub + 0x7cu);
    initSoundSlot6(sub + 0x82u);
    initSoundSlot6(sub + 0x88u);
    callVoid(0x0420cbd8u, sub + 0x90u, 4u, 0x10u, 0x03c446b0u);

    writeU32(self + 0x214u, 0u);
    writeU32(self + 0x218u, 0u);
    callVoid(0x03c418d4u, self);
    return self;
}

u8* initAudioChannelObj03bbe8bc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x114u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0x10263910u);
    writeU32(self + 0x00u, 0x103cd2c0u);
    writeU32(self + 0x08u, 0x103cd334u);
    initFixedString(self + 0x0cu, 0x20u, 0x103cd34cu, 0x103cd37cu);
    writeU32(self + 0x10u, 0x103cd37cu);

    writeU32(self + 0x38u, 0x103cd30cu);
    callVoid(0x0308ed04u, self + 0x3cu);
    writePtr(self + 0x4cu, self);

    writeU32(self + 0x08u, 0x103cd3bcu);
    writeU32(self + 0x38u, 0x103cd49cu);
    writeU32(self + 0x50u, 0x103cd4c4u);
    writeU32(self + 0x5cu, 0u);
    writeU8(self + 0x54u, 0u);
    writeU32(self + 0x58u, 0u);

    callVoid(0x03bab888u, self + 0x60u);
    callVoid(0x03bab888u, self + 0x9cu);

    writeU32(self + 0x10cu, 0u);
    writeU32(self + 0xdcu, 0u);
    writeU32(self + 0x104u, 0u);
    writeU32(self + 0xe4u, 0u);
    writeU32(self + 0xfcu, 0u);
    writeU32(self + 0xe0u, 0x3f800000u);
    writeU32(self + 0xf8u, 0u);
    writeU32(self + 0x110u, 0u);
    writeU32(self + 0x100u, 0u);
    writeU8(self + 0xf0u, 1u);
    writeU32(self + 0xd8u, 0u);
    writeU32(self + 0xe8u, 1u);
    writeU32(self + 0x108u, 0u);
    writeU32(self + 0xecu, 0u);
    writeU32(self + 0xf4u, 0u);
    return self;
}

u8* initAudioEffectObj03be4ca4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x70u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0x10263910u);
    writeU32(self + 0x00u, 0x103cf8c4u);
    writeU32(self + 0x08u, 0x103cf8f0u);
    initFixedString(self + 0x0cu, 0x20u, 0x103cf908u, 0x103cf938u);
    writeU32(self + 0x10u, 0x103cf938u);

    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x08u, 0x103cf970u);

    u8* const sub = self + 0x40u;
    const u32 gX = readGuestU32(0x10549dd0u);
    const u32 gY = readGuestU32(0x10549dd4u);
    const u32 gZ = readGuestU32(0x10549dd8u);
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x04u, gX);
    writeU32(sub + 0x08u, gY);
    writeU32(sub + 0x0cu, gZ);
    writeU32(sub + 0x10u, gX);
    writeU32(sub + 0x14u, gY);
    writeU32(sub + 0x18u, gZ);
    writeU32(sub + 0x1cu, gX);
    writeU32(sub + 0x20u, gY);
    writeU32(sub + 0x24u, gZ);
    writeU8(sub + 0x2cu, 1u);
    writeU8(sub + 0x2eu, 0u);
    writeU32(sub + 0x28u, 0u);
    writeU8(sub + 0x2du, 1u);
    return self;
}

u8* allocXlinkEventA03b94300(u8* owner, u32 heap) {
    u8* const obj = callPtr(0x0308e5a0u, 0x88u, heap, 4u);
    if (obj != nullptr) {
        initZeroedEventBase(obj);
        u8* const ext = obj + 0x60u;
        writeU32(ext + 0x04u, 0u);
        writeU32(ext + 0x1cu, 0u);
        writeU32(ext + 0x08u, 0u);
        writeF32(ext + 0x10u, 1.0f);
        writeU32(ext + 0x20u, 0u);
        writeU32(ext + 0x0cu, 0xffffffffu);
        writeF32(ext + 0x18u, -1.0f);
        writeU32(ext + 0x00u, 0u);
        writeU8(ext + 0x14u, 0u);
    }
    writePtr(obj + 0x58u, owner + 0x14u);
    return obj;
}

u8* initXlinkNamePair03ba3b54(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x264u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    initFixedString(self + 0x08u, 0x140u, 0x103c7308u, 0x103c7338u);
    initFixedString(self + 0x154u, 0x100u, 0x103c7370u, 0x103c73a0u);
    writeU32(self + 0x260u, 0u);
    return self;
}

u8* allocXlinkEventB03b86db0(u8* owner, u32 heap) {
    u8* const obj = callPtr(0x0308e5a0u, 0x68u, heap, 4u);
    if (obj != nullptr) {
        initZeroedEventBase(obj);
        writeU32(obj + 0x64u, 0u);
        writeU32(obj + 0x60u, 0u);
    }
    writePtr(obj + 0x58u, owner + 0x18u);
    return obj;
}

void resizeShaderWorkBuffers03ed9fe8(u8* self, u8* bufA, u8* bufB) {
    s32 sizeA0 = readS32(self + 0x84u);
    s32 sizeA1 = readS32(self + 0x88u);
    if (sizeA0 < 1) {
        sizeA0 = 0x20000;
    }
    if (sizeA1 < 1) {
        sizeA1 = 0x90200;
    }

    ensureShaderBufCap(bufA, 0x10u, 0x18u, sizeA0);
    writeS32(bufA + 0x14u, sizeA0);

    ensureShaderBufCap(bufA, 0x1cu, 0x24u, sizeA1);
    writeS32(bufA + 0x20u, sizeA1);

    writeU32(bufA + 0x04u, readU32(bufA + 0x1cu));
    writeU32(bufA + 0x08u, readU32(bufA + 0x18u) & 0x3fffffffu);
    writeU32(bufA + 0x00u, readU32(bufA + 0x10u));
    writeU32(bufA + 0x0cu, readU32(bufA + 0x24u) & 0x3fffffffu);
    writeU32(self + 0xa0u, readU32(bufA + 0x10u));
    writeU32(self + 0xa4u, readU32(bufA + 0x04u));

    s32 sizeB0 = readS32(self + 0x8cu);
    s32 sizeB1 = readS32(self + 0x90u);
    if (sizeB0 < 1) {
        sizeB0 = 0x8000;
    }
    if (sizeB1 < 1) {
        sizeB1 = 0x24200;
    }

    ensureShaderBufCap(bufB, 0x10u, 0x18u, sizeB0);
    writeS32(bufB + 0x14u, sizeB0);

    ensureShaderBufCap(bufB, 0x1cu, 0x24u, sizeB1);
    writeS32(bufB + 0x20u, sizeB1);

    writeU32(bufB + 0x04u, readU32(bufB + 0x1cu));
    writeU32(bufB + 0x08u, readU32(bufB + 0x18u) & 0x3fffffffu);
    writeU32(bufB + 0x00u, readU32(bufB + 0x10u));
    writeU32(bufB + 0x0cu, readU32(bufB + 0x24u) & 0x3fffffffu);
    writeU32(self + 0xa8u, readU32(bufB + 0x10u));
    writeU32(self + 0xacu, readU32(bufB + 0x04u));
}

s32 getFieldTypeByteSize03f79c44(u8* fieldDesc) {
    const u32 typeCode = static_cast<u32>(readU8(fieldDesc + 0x0cu));
    s32 repeatCount = 1;
    const s16 rawCount = readS16(fieldDesc + 0x0eu);
    if (rawCount != 0) {
        repeatCount = static_cast<s32>(rawCount);
    }

    if (typeCode < 0x19u) {
        if (typeCode == 0u) {
            return -1;
        }
        if (typeCode > 0x12u) {
            if (typeCode < 0x14u) {
                return -1;
            }
            if (typeCode > 0x16u) {
                if (typeCode != 0x18u) {
                    return -1;
                }
                const u32 subCode = static_cast<u32>(readU8(fieldDesc + 0x0du));
                return static_cast<s32>(readGuestS16(0x1047fd9cu + subCode * 0x0cu)) * repeatCount;
            }
        }
    } else {
        if (typeCode == 0x19u) {
            return callS32(0x03f78c10u, readU32(fieldDesc + 0x04u)) * repeatCount;
        }
        if (typeCode > 0x1eu) {
            if (typeCode == 0x1fu) {
                const u32 subCode = static_cast<u32>(readU8(fieldDesc + 0x0du));
                return static_cast<s32>(readGuestS16(0x1047fd9cu + subCode * 0x0cu)) * repeatCount;
            }
            if (typeCode > 0x22u) {
                return -1;
            }
        }
    }
    return static_cast<s32>(readGuestS16(0x1047fd9cu + typeCode * 0x0cu)) * repeatCount;
}

BOTW_EXPORT(0x03a97844, &sead::initAglShaderParamObj03a97844);
BOTW_EXPORT(0x039b0598, &sead::initAglRenderTargetObj039b0598);
BOTW_EXPORT(0x03aa24a8, &sead::initAglParamPack03aa24a8);
BOTW_EXPORT(0x03a331f4, &sead::initAglNodeWithLists03a331f4);
BOTW_EXPORT(0x03a68958, &sead::initAglTriListObj03a68958);
BOTW_EXPORT(0x03af8c7c, &sead::resolveShaderModeEntry03af8c7c);
BOTW_EXPORT(0x03b162f0, &sead::finishShaderPass03b162f0);
BOTW_EXPORT(0x03c37dd4, &sead::updateAudioFade03c37dd4);
BOTW_EXPORT(0x03cdf854, &sead::computeAudioGainPair03cdf854);
BOTW_EXPORT(0x03cb3074, &sead::readMediaChunkHeader03cb3074);
BOTW_EXPORT(0x03cae128, &sead::checkMediaSampleReady03cae128);
BOTW_EXPORT(0x03c41b9c, &sead::initSoundSystemObj03c41b9c);
BOTW_EXPORT(0x03bbe8bc, &sead::initAudioChannelObj03bbe8bc);
BOTW_EXPORT(0x03be4ca4, &sead::initAudioEffectObj03be4ca4);
BOTW_EXPORT(0x03b94300, &sead::allocXlinkEventA03b94300);
BOTW_EXPORT(0x03ba3b54, &sead::initXlinkNamePair03ba3b54);
BOTW_EXPORT(0x03b86db0, &sead::allocXlinkEventB03b86db0);
BOTW_EXPORT(0x03ed9fe8, &sead::resizeShaderWorkBuffers03ed9fe8);
BOTW_EXPORT(0x03f79c44, &sead::getFieldTypeByteSize03f79c44);

} // namespace sead
