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
[[maybe_unused]] constexpr u32 kOSMemoryBarrierAddr = 0x04005140u;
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

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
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

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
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

[[maybe_unused]] inline f32 u32RandToUnitF32(u32 randVal, u32 biasAddr, u32 scaleAddr) {
    const u32 mantissaBits = (randVal >> 9u) | 0x3f800000u;
    return (std::bit_cast<f32>(mantissaBits) - readGuestF32(biasAddr)) * readGuestF32(scaleAddr);
}

[[maybe_unused]] inline void initGuestFixedString30(GuestFixedSafeString<0x30>& strBuf) {
    strBuf.cstr = toGuestAddr(strBuf.buffer.data());
    strBuf.vtbl = kFixedSafeStringVtblAddr;
    strBuf.capacity = 0x30u;
    callVoid(0x030b0fbcu, &strBuf);
    strBuf.buffer[0] = readGuestU8(0x10263a00u);
    strBuf.vtbl = 0x10335bd0u;
}

[[maybe_unused]] inline void applyConfigPreset(u8* self, u8* cfgDesc, u32 setupFnAddr,
                                               u32 applyFnAddr) {
    botw::GuestLocal<GuestFixedSafeString<0x30>> strBuf;
    initGuestFixedString30(*strBuf.ptr());
    callVoid(setupFnAddr, self, strBuf.ptr(), cfgDesc);
    const u32 targetId = callU32(0x038f2f94u, guestPtr(0x10594b78u), cfgDesc);
    const f32 weight = callF32(0x038f3378u, self, cfgDesc);
    callVoid(applyFnAddr, self, targetId, strBuf.ptr(), weight);
}

[[maybe_unused]] inline void notifyEventAndResetHandle(u8* self, u32 keyStrAddr) {
    u8* handle = readPtr(self + 0x58u);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(self + 0x5cu)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(0x102e571cu), readU32(readPtr(handle + 0x14u)));
        u8* curHandle = readPtr(self + 0x58u);
        callVoid(0x03ba12a8u, owner, curHandle, guestPtr(0x102e571cu),
                 readU32(readPtr(curHandle + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x58u), 0xffffffffu);
    }
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = keyStrAddr;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03586eecu, self, keyStr.ptr());
}

[[maybe_unused]] inline void computeHorizDistAndRadius(u8* self, u8* actor, u32 useGlobal,
                                                       f32& outDistSq, f32& outRadius) {
    const f32 ax = readF32(actor + 0x204u);
    const f32 az = readF32(actor + 0x224u);
    outRadius = callF32(0x031529fcu, self, actor);
    f32 sx = readF32(self + 0x58u);
    f32 sz = readF32(self + 0x60u);
    if (useGlobal != 0u) {
        const u32 globalObj = readGuestU32(0x1047c318u);
        sx = readGuestF32(globalObj + 0xc0u);
        sz = readGuestF32(globalObj + 0xc8u);
    }
    const f32 dx = ax - sx;
    const f32 dz = az - sz;
    outDistSq = dx * dx + dz * dz;
}

} // namespace

namespace ksys {

void submitModelSlotRequests_03164130(u8* self) {
    if (readPtr(self + 0x4a4u) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x50>> reqBuf;
    callVoid(0x037e5bfcu, reqBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x10289388u;
    labelStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, reqBuf.ptr()->data() + 0x08u, labelStr.ptr());

    writeU8(reqBuf.ptr()->data() + 0x1au, 0u);

    botw::GuestLocal<GuestSafeString> slotKeyA;
    slotKeyA->cstr = 0x10289374u;
    slotKeyA->vtbl = kSafeStringVtblAddr;
    callVoid(0x037e63a4u, self + 0x4a8u, slotKeyA.ptr(), reqBuf.ptr()->data(), 0u);

    writeU32(reqBuf.ptr()->data() + 0x34u, readU32(self + 0x4a4u));

    botw::GuestLocal<GuestSafeString> slotKeyB;
    slotKeyB->cstr = 0x10289394u;
    slotKeyB->vtbl = kSafeStringVtblAddr;
    callVoid(0x037e63a4u, self + 0x4f4u, slotKeyB.ptr(), reqBuf.ptr()->data(), 0u);

    callVoid(0x037e5be8u, reqBuf.ptr()->data(), 0u);
}

void interpTransformToTarget_0335a56c(u8* self, u8* targetMtx) {
    if (readF32(self + 0x158u) < readGuestF32(0x102b4c68u)) {
        callVoid(0x037924b4u, self + 0x158u);
        callVoid(0x02054accu, self + 0x80u, self + 0x128u, targetMtx,
                 static_cast<f64>(readF32(self + 0x158u)));

        const f32 tx = readF32(targetMtx + 0x0cu);
        const f32 ty = readF32(targetMtx + 0x1cu);
        const f32 tz = readF32(targetMtx + 0x2cu);
        const f32 t = readF32(self + 0x158u);
        const f32 sx = readF32(self + 0x134u);
        const f32 sy = readF32(self + 0x144u);
        const f32 sz = readF32(self + 0x154u);

        writeF32(self + 0x8cu, (tx - sx) * t + sx);
        writeF32(self + 0xacu, (tz - sz) * t + sz);
        writeF32(self + 0x9cu, (ty - sy) * t + sy);
        return;
    }

    callVoid(0x03c6fe5cu, targetMtx, self + 0x80u);
}

u32 resolveResourceEntry_0339a630(u8* path, u32 keyVal, u32 modeFlags, u8* outResult) {
    if (path != nullptr) {
        botw::GuestLocal<std::array<u8, 0x0c>> handleBuf;
        writeU8(handleBuf.ptr()->data() + 0x00u, 0u);
        writeU32(handleBuf.ptr()->data() + 0x04u, 0u);
        callVoid(0x031f9dc0u, handleBuf.ptr()->data(), path);
        writeU8(handleBuf.ptr()->data() + 0x08u, 0u);
        const u32 result =
            callU32(0x0339a394u, handleBuf.ptr()->data(), keyVal, modeFlags, outResult);
        callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
        return result;
    }

    if (outResult != nullptr) {
        writeU32(outResult, 0xffffffffu);
    }
    return 0u;
}

u8* createChannelMetrics_0343fe78(u8* self, u32 ctx, u8* src) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x14u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeF32(self + 0x00u, callF32(0x03441954u, ctx, 0u, 3u, readF32(src + 0x678u)));
    writeF32(self + 0x04u, callF32(0x03441954u, ctx, 0u, 4u, readF32(src + 0x688u)));
    writeF32(self + 0x08u, callF32(0x03441954u, ctx, 0u, 1u, readF32(src + 0x648u)));
    writeF32(self + 0x0cu, callF32(0x03441954u, ctx, 0u, 0u, readF32(src + 0x658u)));
    writeF32(self + 0x10u, callF32(0x03441b00u, ctx, src));
    return self;
}

void triggerRandomDualEffect_03520ea8(u8* self) {
    if ((readU8(self + 0x6cu) & 1u) != 0u) {
        const u32 r1 = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        const u32 r2 = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        const u32 idxA = r1 >> 29u;
        u32 idxB = static_cast<u32>((static_cast<u64>(r2) * 7ull) >> 32u);
        if (idxA == idxB) {
            idxB += 1u;
        }

        botw::GuestLocal<std::array<u8, 0x2c>> nameBufA;
        botw::GuestLocal<std::array<u8, 0x2c>> nameBufB;
        callVoid(0x03521690u, nameBufA.ptr()->data(), guestPtr(0x102d6f14u), idxA);
        callVoid(0x0354ed84u, self + 0x0cu, nameBufA.ptr()->data());
        callVoid(0x03521690u, nameBufB.ptr()->data(), guestPtr(0x102d6f14u), idxB);
        callVoid(0x0354ed84u, self + 0x0cu, nameBufB.ptr()->data());
    }

    writeU8(self + 0x154u, static_cast<u8>(readU8(self + 0x154u) | 1u));
}

void updateChanceEffectFlag_03520f70(u8* self) {
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 prob = u32RandToUnitF32(randVal, 0x102d6f20u, 0x102d6f24u);
    if (prob < readF32(readPtr(self + 0x134u) + 0x1bcu)) {
        if ((readU8(self + 0x6cu) & 1u) != 0u) {
            botw::GuestLocal<GuestSafeString> effectStr;
            effectStr->cstr = 0x102d6f28u;
            effectStr->vtbl = kSafeStringVtblAddr;
            callVoid(0x0354ed84u, self + 0x0cu, effectStr.ptr());
        }
        writeU8(self + 0x154u, static_cast<u8>(readU8(self + 0x154u) | 2u));
        return;
    }

    writeU8(self + 0x154u, static_cast<u8>(readU8(self + 0x154u) & 0xfdu));
}

u8* createTaskActionNode_03629f94(u8* self, const u8* tagSrc, u32 parentArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 4>> localOut;
    callVoid(0x0329df04u, self, localOut.ptr()->data(), parentArg, 1u);
    writeU32(self + 0x08u, 0x102fdda4u);
    writeU32(self + 0x30u, readU32(tagSrc));

    botw::GuestLocal<std::array<u8, 0x28>> actionBuf;
    callVoid(0x03192504u, actionBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> tagStr;
    tagStr->cstr = 0x102fd590u;
    tagStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, actionBuf.ptr()->data(), tagStr.ptr());

    u8* ctx = callPtr(0x0367a1a0u, readGuestPtr(0x1047be88u));
    callVoid(0x031947c4u, self, actionBuf.ptr()->data(), ctx);
    return self;
}

void drawDebugSphereMarker_038a41fc(u8* self, u8* drawCtx) {
    if ((readU32(self + 0x04u) & 1u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x9cu>> stateBuf;
    callVoid(0x030c0928u, stateBuf.ptr()->data());
    writeU32(stateBuf.ptr()->data() + 0x04u, readU32(stateBuf.ptr()->data() + 0x04u) & 0xfffffff9u);
    callVoid(0x030c0a80u, stateBuf.ptr()->data(), drawCtx);

    botw::GuestLocal<std::array<u8, 0x0c>> vecBuf;
    writeU32(vecBuf.ptr()->data() + 0x00u, readGuestU32(0x1032ff30u));
    writeU32(vecBuf.ptr()->data() + 0x04u, readGuestU32(0x1032fbe8u));
    writeU32(vecBuf.ptr()->data() + 0x08u, readGuestU32(0x1032fbe8u));

    botw::GuestLocal<std::array<u8, 0x30>> mtxBuf;
    callVoid(0x020225b4u, mtxBuf.ptr()->data(), vecBuf.ptr()->data());
    callVoid(0x03abe12cu, drawCtx, mtxBuf.ptr()->data(), guestPtr(0x105498d4u));

    const f32 radius = readGuestF32(0x1032ff34u);
    const f32 alpha = readGuestF32(0x1032fd00u);
    callVoid(0x03ac1fb8u, drawCtx, readU32(self + 0x1fcu), readU32(self + 0x200u),
             guestPtr(0x1054a51cu), radius, radius, alpha);
}

void initDefaultAudioParams_03306bfc() {
    const u32 valA = readGuestU32(0x102ad7bcu);
    const u32 valB = readGuestU32(0x102ad7b8u);
    const u32 valC = readGuestU32(0x102ad778u);
    writeGuestU32(0x1054dd90u, valA);
    const u32 valD = readGuestU32(0x102ad774u);
    const u32 valE = readGuestU32(0x102ad7c0u);
    writeGuestU32(0x1054dd98u, valD);
    writeGuestU32(0x1054dd80u, 0u);
    writeGuestU32(0x1054ddb8u, valD);
    writeGuestU32(0x1054dda0u, valC);
    writeGuestU32(0x1054ddacu, valC);
    writeGuestU32(0x1054dd9cu, valC);
    writeGuestU32(0x1054ddb4u, valC);
    writeGuestU32(0x1054dda4u, valC);
    writeGuestU32(0x1054ddc4u, valC);
    writeGuestU32(0x1054ddb0u, valC);
    writeGuestU32(0x1054ddc8u, valC);
    const u32 valF = readGuestU32(0x102ad7c4u);
    writeGuestU32(0x1054dd84u, valE);
    writeGuestU32(0x1054ddc0u, valC);
    writeGuestU32(0x1054ddd8u, valC);
    writeGuestU32(0x1054dd8cu, valB);
    writeGuestU32(0x1054dd94u, 0x008004efu);
    writeGuestU32(0x1054dda8u, valD);
    writeGuestU32(0x1054ddbcu, valF);
    writeGuestU32(0x1054ddd4u, valC);
    writeGuestU32(0x1054ddccu, valF);
    writeGuestU32(0x1054dddcu, valF);
    writeGuestU32(0x1054ddd0u, valC);
    writeGuestU32(0x1054dd88u, readGuestU32(0x102ad7c8u));
}

void initDefaultTagTable_03536f10() {
    const u32 valC = readGuestU32(0x102da60cu);
    const u32 valB = readGuestU32(0x102da608u);
    writeGuestU32(0x10556010u, 0u);
    const u32 valA = readGuestU32(0x102da604u);
    const u32 val0 = readGuestU32(0x102da600u);
    writeGuestU32(0x10556020u, valB);
    writeGuestU32(0x10555ff4u, kSafeStringVtblAddr);
    writeGuestU32(0x10556004u, kSafeStringVtblAddr);
    writeGuestU32(0x10556000u, 0x102da610u);
    writeGuestU32(0x1055601cu, 0x008004efu);
    writeGuestU32(0x1055600cu, kSafeStringVtblAddr);
    writeGuestU32(0x10556024u, valC);
    writeGuestU32(0x10556008u, 0x102da614u);
    writeGuestU32(0x10555ff0u, 0x102da624u);
    writeGuestU32(0x10556014u, val0);
    writeGuestU32(0x10555ffcu, kSafeStringVtblAddr);
    writeGuestU32(0x10555ff8u, 0x102da61cu);
    writeGuestU32(0x10556018u, valA);
}

void resetParamHolderState_035c8434(u8* self) {
    if ((readU32(self + 0x1c4u) & 1u) == 0u) {
        return;
    }

    callVoid(0x035c81bcu, self, 0u);
    writeU32(self + 0x1c4u, readU32(self + 0x1c4u) & 0xfffffffau);
    if (toGuestAddr(self) + 0x1b4u != 0u) {
        writeU32(self + 0x1b8u, 1u);
        writeU32(self + 0x1b4u, 0x102eaaf0u);
    }

    writeU32(self + 0x38u, readGuestU32(0x10305a04u));
    writeU32(self + 0x18cu, readGuestU32(0x10549e5cu));
    writeU32(self + 0x190u, readGuestU32(0x10549e60u));
    writeU32(self + 0x194u, readGuestU32(0x10549e64u));
    writeU32(self + 0x198u, readGuestU32(0x10549e68u));

    const u32 defaultA = readGuestU32(0x102eab08u);
    const u32 defaultB = readGuestU32(0x102eab0cu);
    writeU32(self + 0x17cu, defaultA);
    writeU32(self + 0x188u, defaultB);
    writeU32(self + 0x180u, defaultA);
    writeU32(self + 0x184u, defaultB);

    callVoid(0x035c8230u, self);
}

u32 registerSlotEntry_036d5f8c(u8* self, u8* entry) {
    u8* lockA = self + 0x14u;
    callVoid(0x030bb668u, lockA);
    u8* lockB = self + 0x50u;
    callVoid(0x030bb668u, lockB);
    callVoid(kOSMemoryBarrierAddr);

    const u32 slotOff = (static_cast<u32>(readU8(entry + 0x11acu)) & 7u) * 4u;
    if (readPtr(self + 0x4238u + slotOff) == nullptr) {
        writePtr(self + 0x4238u + slotOff, entry);
        callVoid(0x030bb69cu, lockB);
        callVoid(0x030bb69cu, lockA);
        return 1u;
    }

    callVoid(0x030bb69cu, lockB);
    callVoid(0x030bb69cu, lockA);
    return 0u;
}

u8* createStringParam_038993e8(u8* self, u8* valueStr, u8* keyName, u8* parentObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x14u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03acfe58u, self);
    writeU32(self + 0x10u, kSafeStringVtblAddr);
    writeU32(self + 0x0cu, 0x10263a00u);
    writeU32(self + 0x08u, 0x1032e710u);

    botw::GuestLocal<GuestSafeString> descStr;
    descStr->cstr = 0x1032e325u;
    descStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03acfdfcu, self, keyName, keyName, descStr.ptr(), parentObj);
    callVoid(0x030b0cb8u, self + 0x0cu, valueStr);
    return self;
}

void applyConfigConditional_038f40d4(u8* self, const u8* cfgDesc) {
    if (readU8(self + 0x54u) == 0u || readU32(cfgDesc) != 0u) {
        botw::GuestLocal<GuestFixedSafeString<0x30>> strBuf;
        initGuestFixedString30(*strBuf.ptr());
        callVoid(0x038f3fa0u, self, strBuf.ptr(), cfgDesc);
        const u32 targetId = callU32(0x038f3024u, guestPtr(0x10594b78u), cfgDesc);
        callVoid(0x038f3b00u, self, targetId, strBuf.ptr(), readGuestF32(0x10335d04u));
    }
}

void initRenderStageBuffers_03993570(u8* self, u8* heapA, u8* heapB) {
    callVoid(0x0308eaccu, self + 0x18u, 8u, heapA, 4u);
    callVoid(0x0308eaccu, self + 0x24u, 8u, heapA, 4u);
    callVoid(0x0308eaccu, self + 0x30u, 8u, heapA, 4u);
    callVoid(0x03a1e000u, self + 0x44u, heapA);
    if (heapB != nullptr) {
        callVoid(0x0308eaccu, self + 0x178u, 0x800u, heapB, 4u);
    }
    callVoid(0x03a1be50u, self, 6u, heapB);
    callVoid(0x03a1be50u, self + 0x174u, 3u, heapB);
}

u8* createModelPipelineNode_039a85f0(u8* unusedCtx, const u8* desc, u8* heap) {
    (void)unusedCtx;
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = readU32(desc + 0x04u);
    keyStr->vtbl = kSafeStringVtblAddr;

    const u32 resKey = callU32(0x03a17470u, readGuestPtr(0x1047e414u), keyStr.ptr());
    u8* mem = callPtr(0x0308e5a0u, 0x4840u, heap, 4u);
    u8* node = nullptr;
    if (mem != nullptr) {
        node = callPtr(0x039a5c5cu, mem, resKey);
    }

    const u32 mgrArg = readGuestU32(readGuestU32(0x1047ed30u) + 0x3cu);
    const u32 globalBase = readGuestU32(0x1047dc04u);
    writeU32(node + 0x47a0u, globalBase + 0x44u);
    writeU32(node + 0x46d8u, readU32(desc + 0x0cu));
    callVoid(0x039a608cu, node, desc, heap, mgrArg);
    callVoid(0x03994a14u, guestPtr(globalBase), node, heap, mgrArg);
    return node;
}

void logVec3WithLabel_03194270(u8* self, u32 label) {
    botw::GuestLocal<GuestFixedSafeString<0x400>> strBuf;
    strBuf->cstr = toGuestAddr(strBuf.ptr()->buffer.data());
    strBuf->vtbl = kFixedSafeStringVtblAddr;
    strBuf->capacity = 0x400u;
    callVoid(0x030b0fbcu, strBuf.ptr());
    strBuf->buffer[0] = readGuestU8(0x10263a00u);
    strBuf->vtbl = 0x1028c130u;

    callVoid(0x030b0f34u, strBuf.ptr(), guestPtr(0x1028c284u), label);
    const u8* vec = callPtr(0x03193370u, self);
    callVoid(0x030b0f34u, strBuf.ptr(), guestPtr(0x1028c28cu), readF32(vec + 0x00u),
             readF32(vec + 0x04u), readF32(vec + 0x08u));
    callVoid(0x03193c8cu, self, strBuf.ptr());
}

void bindGlobalStageTables_0325133c(u8* self) {
    const u32 tblAddr = readGuestU32(readGuestU32(0x1046d5b0u) + 0x724u);
    writeU32(self + 0xa84u, tblAddr);
    callVoid(0x03250540u, self, guestPtr(tblAddr + 0x0f4u));
    callVoid(0x032506ccu, self, guestPtr(readU32(self + 0xa84u) + 0x108u));
    callVoid(0x03250858u, self, guestPtr(readU32(self + 0xa84u) + 0x11cu));
    callVoid(0x032509e4u, self, guestPtr(readU32(self + 0xa84u) + 0x130u));
    callVoid(0x03250b70u, self, guestPtr(readU32(self + 0xa84u) + 0x144u));
    callVoid(0x03250d0cu, self, guestPtr(readU32(self + 0xa84u) + 0x158u));
    callVoid(0x03250e98u, self, guestPtr(readU32(self + 0xa84u) + 0x16cu));
    callVoid(0x03251024u, self, guestPtr(readU32(self + 0xa84u) + 0x180u));
    callVoid(0x032511b0u, self, guestPtr(readU32(self + 0xa84u) + 0x194u));
}

void enqueueCommandSlot_032a20b0(u8* self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    u8* lock = self + 0x04u;
    callVoid(0x030bb668u, lock);

    const u32 cur = readU32(self + 0x60u);
    const u32 cap = readU32(self + 0x58u);
    if (cur != cap) {
        u8* slot = nullptr;
        if (cur < cap) {
            slot = readPtr(self + 0x5cu) + cur * 0x24cu;
        }
        writeU32(self + 0x60u, cur + 1u);
        callVoid(0x032a512cu, slot, a1, readU32(self + 0x44u), a2, a3, a6, 0u);
        callVoid(0x032a1334u, self, readU32(self + 0x54u));
        callVoid(0x03196444u, slot + 0x28u, a4);
        writeU32(slot + 0x78u, a5);
    }

    callVoid(0x030bb69cu, lock);
}

u32 requestLoadSlot_033ca304(u8* self, u32 slotArg) {
    const u32 flags = readU32(self);
    if ((flags & 1u) != 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x30>> req;
    writeU8(req.ptr()->data() + 0x00u, 0u);
    writeU32(req.ptr()->data() + 0x04u, 1u);
    writeU32(req.ptr()->data() + 0x08u, 6u);
    writeU32(req.ptr()->data() + 0x0cu, slotArg);
    writeU32(req.ptr()->data() + 0x10u, 0u);
    writeU32(req.ptr()->data() + 0x14u, 0u);
    writeU32(req.ptr()->data() + 0x18u, toGuestAddr(self + 0x04u));
    writeU32(req.ptr()->data() + 0x1cu, 0u);
    writeU32(req.ptr()->data() + 0x20u, 0u);
    writeU32(req.ptr()->data() + 0x24u, 0u);
    writeU32(req.ptr()->data() + 0x28u, 0x10263a00u);
    writeU32(req.ptr()->data() + 0x2cu, kSafeStringVtblAddr);

    writeU32(self, flags | 1u);
    const u32 result = callU32(0x031fb278u, req.ptr()->data());
    if (result == 0u) {
        writeU32(self, readU32(self) & 0xfffffffeu);
    }
    return result;
}

void emitActionCodePairA_03517d08(u8* self, u32 streamArg) {
    callVoid(0x03511d6cu, self + 0x04u, 3u, streamArg);
    writePtr(self + 0x1cu, self + 0x6cu);

    const u32 idx = readU32(self + 0x68u);
    botw::GuestLocal<std::array<botw::be<u32>, 2>> codePair;
    if (idx < 4u) {
        codePair.ptr()->at(0) = static_cast<u32>(readGuestU8(0x102d5318u + idx));
    } else {
        codePair.ptr()->at(0) = 0u;
    }
    callVoid(0x03512208u, self + 0x04u, &codePair.ptr()->at(0), streamArg);
    codePair.ptr()->at(1) = 0x1au;
    callVoid(0x03512208u, self + 0x04u, &codePair.ptr()->at(1), streamArg);
}

void triggerQuadEffects_0351fd74(u8* self) {
    if ((readU8(self + 0x6cu) & 1u) != 0u) {
        static constexpr std::array<u32, 4> kKeyAddrs = {
            0x102d6b54u,
            0x102d6b4cu,
            0x102d6b58u,
            0x102d6b60u,
        };
        for (const u32 addr : kKeyAddrs) {
            botw::GuestLocal<GuestSafeString> keyStr;
            keyStr->cstr = addr;
            keyStr->vtbl = kSafeStringVtblAddr;
            callVoid(0x0354ed84u, self + 0x0cu, keyStr.ptr());
        }
    }

    writeU8(self + 0x14cu, static_cast<u8>(readU8(self + 0x14cu) | 0x0fu));
}

void selectWeightedTier_0352d704(u8* self) {
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 sample = u32RandToUnitF32(randVal, 0x102d8afcu, 0x102d8b24u);

    botw::GuestLocal<botw::be<u32>> tierOut;
    if (sample < readF32(readPtr(self + 0x10u) + 0x0cu)) {
        *tierOut.ptr() = 0u;
    } else if (sample < readF32(readPtr(self + 0x14u) + 0x0cu)) {
        *tierOut.ptr() = 1u;
    } else {
        *tierOut.ptr() = 2u;
    }
    callVoid(0x0352cd9cu, readPtr(self + 0x08u), tierOut.ptr());
}

void notifyEventAndResetA_0358747c(u8* self) { notifyEventAndResetHandle(self, 0x102e5970u); }

void notifyEventAndResetB_0358759c(u8* self) { notifyEventAndResetHandle(self, 0x102e5984u); }

void logSampleRecord_0364f158(u8* self) {
    if (callU32(0x0364f02cu) == 0u) {
        return;
    }

    botw::GuestLocal<botw::be<u32>> zeroOut(0u);
    botw::GuestLocal<std::array<u8, 0xc8>> streamBuf;
    writeU32(streamBuf.ptr()->data() + 0xc4u, 0x10300838u);
    callVoid(0x031f9818u, streamBuf.ptr()->data());

    botw::GuestLocal<std::array<u8, 0x0c>> payloadBuf;
    callVoid(0x0364f0e8u, self, payloadBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> tagStr;
    tagStr->cstr = 0x103008e8u;
    tagStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x031f9870u, streamBuf.ptr()->data(), payloadBuf.ptr()->data(), tagStr.ptr(), 0x0cu,
             4u);

    u8* val = callPtr(0x03792364u, readGuestPtr(0x1047c250u));
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), guestPtr(0x103008ecu), val, 0u, zeroOut.ptr(),
             0u, 1u);
}

u32 dispatchConditionalPose_0369da88(u32 a0, u32 a1, u32 a2, u8* poseOwner) {
    if (readPtr(poseOwner + 0x04u) != nullptr) {
        const u32 mgrAddr = readGuestU32(0x1047bf14u);
        if ((readGuestU32(mgrAddr + 0x944u) & 6u) == 6u) {
            u8* ptr = callPtr(0x036b6824u, poseOwner);
            return callU32(0x0369d1f0u, a0, a1, a2, ptr + 0x18u, readGuestF32(0x1030461cu),
                           readGuestF32(mgrAddr + 0x310u));
        }
    }
    return 0u;
}

u8 queryFormattedFlag_036f5304(u8* self, u32 a1, u32 a2, u32 a3) {
    botw::GuestLocal<GuestFixedSafeString<0x100>> strBuf;
    strBuf->cstr = toGuestAddr(strBuf.ptr()->buffer.data());
    strBuf->vtbl = kFixedSafeStringVtblAddr;
    strBuf->capacity = 0x100u;
    callVoid(0x030b0fbcu, strBuf.ptr());
    strBuf->buffer[0] = readGuestU8(0x10263a00u);
    strBuf->vtbl = 0x10309c0cu;

    callVoid(0x036dbb34u, readPtr(self + 0x2c4u), strBuf.ptr(), a1, a2, a3);

    botw::GuestLocal<u8> outFlag(0u);
    callVoid(0x03097234u, readPtr(self + 0x364u), outFlag.ptr(), strBuf.ptr());
    return *outFlag.ptr();
}

f32 updateCoreSlotFlags_0379341c(u8* self, u8* outU32, u32 setBits, u32 clearBits) {
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    const u32 ptrOff = (slotIdx < 3u) ? (slotIdx * 4u) : 0u;

    writeU32(outU32, readU32(readPtr(self + 0xb4u + ptrOff)));
    const f32 result = readF32(readPtr(self + 0xc0u + ptrOff));

    botw::GuestLocal<botw::be<u32>> flagsOut((readU32(self + 0x50u) | setBits) & ~clearBits);
    callVoid(0x03792a44u, self, slotIdx, flagsOut.ptr());
    return result;
}

u32 initParamGroupNode_0392cf78(u8* self) {
    botw::GuestLocal<GuestSafeString> groupStr;
    groupStr->cstr = readGuestU32(0x1047d080u);
    groupStr->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = 0x1033ad70u;
    nameStr->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<GuestSafeString> descStr;
    descStr->cstr = 0x1033a0aau;
    descStr->vtbl = kSafeStringVtblAddr;

    callVoid(0x03acfdfcu, self + 0x74u, groupStr.ptr(), nameStr.ptr(), descStr.ptr(), self + 0x58u);

    botw::GuestLocal<GuestSafeString> valStr;
    valStr->cstr = 0x1033ad6cu;
    valStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, self + 0x80u, valStr.ptr());

    botw::GuestLocal<GuestSafeString> regStr;
    regStr->cstr = readGuestU32(0x1047d064u);
    regStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03ad425cu, self + 0x04u, self + 0x58u, regStr.ptr());
    return 1u;
}

u32 dispatchTaggedEntry_0396c764(u8* self, u32 a1, u32 a2) {
    if (callU32(0x0396bf98u, self) != 0u) {
        botw::GuestLocal<std::array<u8, 4>> localA;
        callVoid(0x0396d0ecu, localA.ptr()->data(), readU32(self + 0x04u));
        return callU32(0x0396d184u, localA.ptr()->data(), a1, a2);
    }
    if (callU32(0x0396bf70u, self) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 4>> localB;
    callVoid(0x0396d1f8u, localB.ptr()->data(), readU32(self + 0x04u));
    return callU32(0x0396d270u, localB.ptr()->data(), a1, a2);
}

bool isActorOutsideRadius_03152a74(u8* self, u8* actor, u32 useGlobal) {
    f32 distSq = 0.0f;
    f32 radius = 0.0f;
    computeHorizDistAndRadius(self, actor, useGlobal, distSq, radius);
    const f32 thr = radius + readGuestF32(0x1028732cu);
    return !(distSq < thr * thr);
}

bool isActorInsideRadius_03154310(u8* self, u8* actor, u32 useGlobal) {
    f32 distSq = 0.0f;
    f32 radius = 0.0f;
    computeHorizDistAndRadius(self, actor, useGlobal, distSq, radius);
    const f32 thr = radius - readGuestF32(0x1028732cu);
    return !(distSq > thr * thr);
}

void initStaticSafeStrings_0338c92c() {
    writeGuestU32(0x1054f634u, 0u);
    writeGuestU32(0x1054f638u, 0x1054f644u);
    writeGuestU32(0x1054f63cu, kFixedSafeStringVtblAddr);
    writeGuestU32(0x1054f640u, 0x20u);
    callVoid(0x030b0fbcu, guestPtr(0x1054f638u));

    const u8 nulByte = readGuestU8(0x10263a00u);
    writeGuestU8(readGuestU32(0x1054f638u), nulByte);
    writeGuestU32(0x1054f63cu, 0x102b7e78u);
    callVoid(0x0420ce6cu, guestPtr(0x1046e0e0u));

    writeGuestU32(0x1054f664u, 0x1054f670u);
    writeGuestU32(0x1054f668u, kFixedSafeStringVtblAddr);
    writeGuestU32(0x1054f66cu, 0x20u);
    callVoid(0x030b0fbcu, guestPtr(0x1054f664u));

    writeGuestU8(readGuestU32(0x1054f664u), nulByte);
    writeGuestU32(0x1054f668u, 0x102b7e78u);
    callVoid(0x0420ce6cu, guestPtr(0x1046e0ecu));
}

u32 setupNodeEntry_034920a8(u8* self, u8* entryDesc, u32 nodeCtx) {
    if (callU32(0x0348fbbcu, self, entryDesc, nodeCtx, 1u) == 0u) {
        return 0u;
    }

    callVoid(0x0348c528u, self, static_cast<u32>(readU8(entryDesc + 0x5du)));
    u8* node = readPtr(self + 0x5cu);
    writeU32(node + 0x18u, toGuestAddr(node) + 0xf0u);

    u8* sub = readPtr(readPtr(self + 0x5cu) + 0x10u);
    if (sub != nullptr) {
        botw::GuestLocal<std::array<u8, 0x14>> localBuf;
        callVoid(0x0407c528u, readPtr(self + 0x5cu), sub, localBuf.ptr()->data());
    }
    return 1u;
}

void emitActionCodePairB_035157e0(u8* self, u32 streamArg) {
    callVoid(0x03511d6cu, self + 0x04u, 2u, streamArg);
    writePtr(self + 0x1cu, self + 0x68u);

    botw::GuestLocal<std::array<botw::be<u32>, 2>> codePair;
    codePair.ptr()->at(0) = (readU8(self + 0x65u) == 0u) ? 0x13u : 0x14u;
    callVoid(0x03512208u, self + 0x04u, &codePair.ptr()->at(0), streamArg);
    codePair.ptr()->at(1) = 0x12u;
    callVoid(0x03512208u, self + 0x04u, &codePair.ptr()->at(1), streamArg);
}

u32 resolveTaggedIndex_03560e54(u32 unusedArg, u8* outIdx, u32 keyArg, u8* outIsSeven, u32 tagArgA,
                                u32 tagArgB) {
    (void)unusedArg;
    botw::GuestLocal<botw::be<u32>> tagOut;
    const u32 res = callU32(0x0369e974u, tagOut.ptr(), tagArgA, tagArgB);
    if (res != 0u) {
        const u32 shifted = static_cast<u32>(*tagOut.ptr()) >> 8u;
        writeU8(outIsSeven, shifted == 7u ? 1u : 0u);
        callVoid(0x0369ea04u, outIdx, keyArg);
        if (readS32(outIdx) != -1) {
            return res;
        }
    }
    return 0u;
}

void initSystemLogGlobals_037e42c0() {
    writeGuestU64(0x10580618u, callU64(kOSGetSystemTimeAddr));
    writeGuestU64(0x10580620u, 0ull);
    writeGuestU32(0x10580604u, kSafeStringVtblAddr);
    writeGuestU32(0x10580600u, 0x1031ed9cu);
    writeGuestU32(0x1058060cu, kSafeStringVtblAddr);
    writeGuestU32(0x10580608u, 0x1031ed84u);
    writeGuestU32(0x10580610u, 0x1031ed90u);
    writeGuestU32(0x10580614u, kSafeStringVtblAddr);
    writeGuestU64(0x10580628u, 0ull);
    callVoid(0x03626c30u, guestPtr(0x10580630u));
    callVoid(0x0420ce6cu, guestPtr(0x1047c3a4u));
    writeGuestU32(0x10580670u, 0x1031e900u);
}

void applyConfigPresetA_038f3ee4(u8* self, u8* cfgDesc) {
    applyConfigPreset(self, cfgDesc, 0x038f39f0u, 0x038f3b00u);
}

void applyConfigPresetB_038f503c(u8* self, u8* cfgDesc) {
    applyConfigPreset(self, cfgDesc, 0x038f4918u, 0x038f4c34u);
}

u8 classifyGridBounds_0312e884(const u8* self, const u8* pos) {
    if (readU8(readPtr(self + 0x2a4u) + 0x7cu) != 0u) {
        return 0u;
    }

    const s32 bx = static_cast<s32>(static_cast<s8>(readU8(self + 0x260u)));
    const s32 bz = static_cast<s32>(static_cast<s8>(readU8(self + 0x261u)));
    const f64 bias = readGuestF64(0x102849c8u);
    const f32 centerX = static_cast<f32>(s32ToF64Sub(static_cast<u32>(bx * 1000 - 5000), bias));
    const f32 centerZ = static_cast<f32>(s32ToF64Sub(static_cast<u32>(bz * 1000 - 4000), bias));
    const f32 limit = readGuestF32(0x102849d0u);

    const u32 hi = (limit < (readF32(pos + 0x08u) - centerZ)) ? 2u : 0u;
    const u32 lo = (limit < (readF32(pos + 0x00u) - centerX)) ? 1u : 0u;
    return static_cast<u8>(hi + lo);
}

} // namespace ksys

BOTW_EXPORT(0x03164130, &ksys::submitModelSlotRequests_03164130);
BOTW_EXPORT(0x0335a56c, &ksys::interpTransformToTarget_0335a56c);
BOTW_EXPORT(0x0339a630, &ksys::resolveResourceEntry_0339a630);
BOTW_EXPORT(0x0343fe78, &ksys::createChannelMetrics_0343fe78);
BOTW_EXPORT(0x03520ea8, &ksys::triggerRandomDualEffect_03520ea8);
BOTW_EXPORT(0x03520f70, &ksys::updateChanceEffectFlag_03520f70);
BOTW_EXPORT(0x03629f94, &ksys::createTaskActionNode_03629f94);
BOTW_EXPORT(0x038a41fc, &ksys::drawDebugSphereMarker_038a41fc);
BOTW_EXPORT(0x03306bfc, &ksys::initDefaultAudioParams_03306bfc);
BOTW_EXPORT(0x03536f10, &ksys::initDefaultTagTable_03536f10);
BOTW_EXPORT(0x035c8434, &ksys::resetParamHolderState_035c8434);
BOTW_EXPORT(0x036d5f8c, &ksys::registerSlotEntry_036d5f8c);
BOTW_EXPORT(0x038993e8, &ksys::createStringParam_038993e8);
BOTW_EXPORT(0x038f40d4, &ksys::applyConfigConditional_038f40d4);
BOTW_EXPORT(0x03993570, &ksys::initRenderStageBuffers_03993570);
BOTW_EXPORT(0x039a85f0, &ksys::createModelPipelineNode_039a85f0);
BOTW_EXPORT(0x03194270, &ksys::logVec3WithLabel_03194270);
BOTW_EXPORT(0x0325133c, &ksys::bindGlobalStageTables_0325133c);
BOTW_EXPORT(0x032a20b0, &ksys::enqueueCommandSlot_032a20b0);
BOTW_EXPORT(0x033ca304, &ksys::requestLoadSlot_033ca304);
BOTW_EXPORT(0x03517d08, &ksys::emitActionCodePairA_03517d08);
BOTW_EXPORT(0x0351fd74, &ksys::triggerQuadEffects_0351fd74);
BOTW_EXPORT(0x0352d704, &ksys::selectWeightedTier_0352d704);
BOTW_EXPORT(0x0358747c, &ksys::notifyEventAndResetA_0358747c);
BOTW_EXPORT(0x0358759c, &ksys::notifyEventAndResetB_0358759c);
BOTW_EXPORT(0x0364f158, &ksys::logSampleRecord_0364f158);
BOTW_EXPORT(0x0369da88, &ksys::dispatchConditionalPose_0369da88);
BOTW_EXPORT(0x036f5304, &ksys::queryFormattedFlag_036f5304);
BOTW_EXPORT(0x0379341c, &ksys::updateCoreSlotFlags_0379341c);
BOTW_EXPORT(0x0392cf78, &ksys::initParamGroupNode_0392cf78);
BOTW_EXPORT(0x0396c764, &ksys::dispatchTaggedEntry_0396c764);
BOTW_EXPORT(0x03152a74, &ksys::isActorOutsideRadius_03152a74);
BOTW_EXPORT(0x03154310, &ksys::isActorInsideRadius_03154310);
BOTW_EXPORT(0x0338c92c, &ksys::initStaticSafeStrings_0338c92c);
BOTW_EXPORT(0x034920a8, &ksys::setupNodeEntry_034920a8);
BOTW_EXPORT(0x035157e0, &ksys::emitActionCodePairB_035157e0);
BOTW_EXPORT(0x03560e54, &ksys::resolveTaggedIndex_03560e54);
BOTW_EXPORT(0x037e42c0, &ksys::initSystemLogGlobals_037e42c0);
BOTW_EXPORT(0x038f3ee4, &ksys::applyConfigPresetA_038f3ee4);
BOTW_EXPORT(0x038f503c, &ksys::applyConfigPresetB_038f503c);
BOTW_EXPORT(0x0312e884, &ksys::classifyGridBounds_0312e884);
