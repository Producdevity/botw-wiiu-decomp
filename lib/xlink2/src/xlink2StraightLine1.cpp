#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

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
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline u16 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(static_cast<u16>(*reinterpret_cast<const be<u16>*>(p)));
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline u64 readU64(const u8* p) { return *reinterpret_cast<const be<u64>*>(p); }

[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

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

[[maybe_unused]] inline f32 uint32ToF32ViaBias(u32 val, u32 biasAddr) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(val);
    f64 d = 0.0;
    std::memcpy(&d, &bits, sizeof(d));
    return static_cast<f32>(d - readGuestF64(biasAddr));
}

[[maybe_unused]] inline f32 int32ToF32ViaBias(s32 val, u32 biasAddr) {
    const u32 flipped = static_cast<u32>(val) ^ 0x80000000u;
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(flipped);
    f64 d = 0.0;
    std::memcpy(&d, &bits, sizeof(d));
    return static_cast<f32>(d - readGuestF64(biasAddr));
}

[[maybe_unused]] inline u32 doubleLowBits(f64 val) {
    u64 bits = 0ull;
    std::memcpy(&bits, &val, sizeof(bits));
    return static_cast<u32>(bits & 0xffffffffull);
}

[[maybe_unused]] inline void initBufferedFixedSafeString(u8* buf, u32 bufSize, u32 derivedVtbl) {
    writeU32(buf + 0x00u, toGuestAddr(buf + 0x0cu));
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, bufSize);
    callVoid(0x030b0fbcu, buf);
    writeU8(guestPtr(readU32(buf)), readGuestU8(0x10263a00u));
    writeU32(buf + 0x04u, derivedVtbl);
}

struct GuestVaList {
    u8 gpr;
    u8 fpr;
    u8 pad[2];
    be<u32> overflow_arg_area;
    be<u32> reg_save_area;
};

[[maybe_unused]] inline void computeLookupSinCos(u32 idxBits, u32 biasAddr, u32 fracScaleAddr,
                                                 u32 tableBaseAddr, u8* outSin, u8* outCos) {
    const u32 tableAddr = tableBaseAddr + ((idxBits >> 20) & 0xff0u);
    const f32 frac =
        uint32ToF32ViaBias(idxBits & 0x00ffffffu, biasAddr) * readGuestF32(fracScaleAddr);
    writeF32(outCos,
             std::fmaf(readGuestF32(tableAddr + 0x04u), frac, readGuestF32(tableAddr + 0x00u)));
    writeF32(outSin,
             std::fmaf(readGuestF32(tableAddr + 0x0cu), frac, readGuestF32(tableAddr + 0x08u)));
}

[[maybe_unused]] inline u32 roundAngleToIdx(f32 angle, u32 scaleAddr, u32 limitAddr) {
    const f32 scaled = readGuestF32(scaleAddr) * angle;
    const f32 limit = readGuestF32(limitAddr);
    if (!(scaled < limit)) {
        return static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled - limit))) + 0x80000000u;
    }
    return static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled)));
}

[[maybe_unused]] inline u8* allocSoundEventNode(u32 lockGlobalAddr, u32 nodeSize, u32 initFnAddr,
                                                u8* mgr, u8* desc, u8* heap, u32 flag) {
    u8* const lockObj = readGuestPtr(lockGlobalAddr);
    callVoid(readGuestU32(readU32(lockObj) + 0x14u), lockObj);

    u8* const group = callPtr(0x03b9be40u, mgr, desc, heap, flag);
    if (group == nullptr) {
        callVoid(readGuestU32(readU32(lockObj) + 0x1cu), lockObj);
        return nullptr;
    }

    u8* const rawMem = callPtr(0x0308e5a0u, nodeSize, heap, 4u);
    u8* node = nullptr;
    if (rawMem != nullptr) {
        node = callPtr(initFnAddr, rawMem, desc, mgr, group, heap);
    }

    callVoid(0x0308e7e8u, group + 0x10u, guestPtr(toGuestAddr(node) + readU32(group + 0x1cu)));
    writeU32(group + 0x18u, readU32(group + 0x18u) + 1u);
    callVoid(readGuestU32(readU32(lockObj) + 0x1cu), lockObj);
    return node;
}

} // namespace

namespace xlink2 {

void logFormattedSystemError(u8* self, u8* fmt) {
    botw::GuestLocal<std::array<u8, 272>> msgBuf;
    u8* const msg = msgBuf.ptr()->data();
    initBufferedFixedSafeString(msg, 0x100u, 0x103c67c0u);

    botw::GuestLocal<GuestVaList> vaList;
    vaList->gpr = 2u;
    vaList->fpr = 0u;
    callVoid(0x030b0df8u, msg, fmt, vaList.ptr());

    const u8* const userPtr = readPtr(self + 0x04u);
    const u32 errUser = userPtr != nullptr ? readU32(userPtr) : 0u;
    callVoid(readGuestU32(readU32(msg + 0x04u) + 0x1cu), msg);
    callVoid(0x03b9cb08u, readPtr(self + 0x08u), 0x10u, errUser, guestPtr(0x103c67f8u),
             readPtr(msg));
}

void drawEffectSpriteRect(u8* emitter, u8* drawCtx, const u8* basePos, const u8* bounds) {
    botw::GuestLocal<std::array<u8, 16>> rectBuf;
    u8* const minCorner = rectBuf.ptr()->data() + 0x00u;
    u8* const maxCorner = rectBuf.ptr()->data() + 0x08u;

    f32 minX = readF32(basePos + 0x00u) + readF32(bounds + 0x00u);
    f32 minY = readF32(basePos + 0x04u) - readF32(bounds + 0x08u);
    f32 maxX = (readF32(emitter + 0x3cu) - readF32(bounds + 0x00u)) - readF32(bounds + 0x04u);
    f32 maxY = (readF32(emitter + 0x40u) - readF32(bounds + 0x08u)) - readF32(bounds + 0x0cu);

    if ((readU8(emitter + 0xceu) & 8u) != 0u) {
        const f32 scale = readGuestF32(0x103de480u);
        const f32 padLeft = static_cast<f32>(static_cast<s32>(readS16(emitter + 0xa4u)));
        const f32 padRight = static_cast<f32>(static_cast<s32>(readS16(emitter + 0xa6u)));
        const f32 padTop = static_cast<f32>(static_cast<s32>(readS16(emitter + 0xa8u)));
        const f32 padBottom = static_cast<f32>(static_cast<s32>(readS16(emitter + 0xaau)));

        const f32 dxLeft = padLeft * scale;
        const f32 dyTop = padTop * scale;
        minX -= dxLeft;
        minY += dyTop;
        maxX += std::fmaf(padRight, scale, dxLeft);
        maxY += std::fmaf(padBottom, scale, dyTop);
    }

    writeF32(minCorner + 0x00u, minX);
    writeF32(minCorner + 0x04u, minY);
    writeF32(maxCorner + 0x00u, maxX);
    writeF32(maxCorner + 0x04u, maxY);

    callVoid(0x03c55bacu, drawCtx, minCorner, maxCorner, static_cast<u32>(readU8(emitter + 0xc5u)),
             readU32(emitter + 0xc8u));
}

void buildEffectTexMatrix2x3(u8* outMtx, const u8* srtd) {
    const f32 period = uint32ToF32ViaBias(readGuestU32(0x103d3370u), 0x103dfae0u);
    const f32 angle = readF32(srtd + 0x08u) * (period / readGuestF32(0x103dfae8u));
    const u64 convRes = callU64(0x0421184cu, angle);
    const u32 lowBits = static_cast<u32>(convRes & 0xffffffffull);
    const u32 tableAddr = 0x103d3794u + ((lowBits >> 20) & 0xff0u);
    const f32 frac =
        uint32ToF32ViaBias(lowBits & 0x00ffffffu, 0x103dfae0u) * readGuestF32(0x103dfaecu);

    const f32 cosVal =
        std::fmaf(readGuestF32(tableAddr + 0x04u), frac, readGuestF32(tableAddr + 0x00u));
    const f32 sinVal =
        std::fmaf(readGuestF32(tableAddr + 0x0cu), frac, readGuestF32(tableAddr + 0x08u));

    const f32 sx = readF32(srtd + 0x0cu);
    const f32 sy = readF32(srtd + 0x10u);
    const f32 offset = readGuestF32(0x103dfaf4u);
    const f32 factor = readGuestF32(0x103dfaf0u);

    const f32 m00 = sinVal * sx;
    const f32 m01 = -(cosVal * sy);
    const f32 tx0 = readF32(srtd + 0x00u) + offset;
    const f32 tx1 = std::fmaf(m00, factor, tx0);
    const f32 tx = std::fmaf(m01, factor, tx1);

    writeF32(outMtx + 0x00u, m00);
    writeF32(outMtx + 0x04u, m01);
    writeF32(outMtx + 0x08u, tx);

    const f32 tmp10 = cosVal * sx;
    const f32 tmp11 = sinVal * sy;
    const f32 ty0 = readF32(srtd + 0x04u) + offset;
    const f32 ty1 = std::fmaf(tmp10, factor, ty0);
    const f32 tySum = std::fmaf(tmp11, factor, ty1);
    const f32 ty = readGuestF32(0x103dfad0u) - tySum;

    writeF32(outMtx + 0x0cu, -tmp10);
    writeF32(outMtx + 0x10u, -tmp11);
    writeF32(outMtx + 0x14u, ty);
}

u32 checkAndReportError03ba0284(u8* self, u8* fmt) {
    if (callU32(0x03ba01e8u, self, fmt) != 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 272>> msgBuf;
    u8* const msg = msgBuf.ptr()->data();
    initBufferedFixedSafeString(msg, 0x100u, 0x103c6f0cu);

    botw::GuestLocal<GuestVaList> vaList;
    vaList->gpr = 2u;
    vaList->fpr = 0u;
    callVoid(0x030b0df8u, msg, fmt, vaList.ptr());

    u8* const errUser = readPtr(self + 0x18u);
    u8* const sysPtr = callPtr(0x03b9e7e0u, errUser);
    callVoid(readGuestU32(readU32(msg + 0x04u) + 0x1cu), msg);
    callVoid(0x03b9cb08u, sysPtr, 0x19u, errUser, guestPtr(0x103c70dcu), readPtr(msg));
    return 0u;
}

void buildAudioMixParams(u8* unusedCtx, u8* self, const u8* params) {
    (void)unusedCtx;
    botw::GuestLocal<std::array<u8, 60>> builderBuf;
    u8* const builder = builderBuf.ptr()->data();

    botw::GuestLocal<std::array<u8, 24>> idxBuf;
    u8* const idxSlots = idxBuf.ptr()->data();

    callVoid(0x03bab8d8u, builder, self + 0x60u);
    callVoid(0x03bab93cu, builder, readF32(params + 0x00u));
    callVoid(0x03bab99cu, builder, readF32(params + 0x04u));
    callVoid(0x03bab9b4u, builder, readF32(params + 0x08u));
    callVoid(0x03bab9bcu, builder, readF32(params + 0x0cu));
    callVoid(0x03bab9d4u, builder, readU32(params + 0x10u), readF32(params + 0x14u));
    callVoid(0x03bab9f8u, builder, readU32(params + 0x18u));
    callVoid(0x03baba40u, builder, readF32(params + 0x1cu));

    writeU32(idxSlots + 0x00u, 0u);
    callVoid(0x03bab954u, builder, idxSlots + 0x00u, readF32(params + 0x20u));
    writeU32(idxSlots + 0x04u, 1u);
    callVoid(0x03bab954u, builder, idxSlots + 0x04u, readF32(params + 0x24u));

    writeU32(idxSlots + 0x08u, 0u);
    callVoid(0x03bab978u, builder, idxSlots + 0x08u, readF32(params + 0x38u));
    writeU32(idxSlots + 0x0cu, 1u);
    callVoid(0x03bab978u, builder, idxSlots + 0x0cu, readF32(params + 0x3cu));
    writeU32(idxSlots + 0x10u, 2u);
    callVoid(0x03bab978u, builder, idxSlots + 0x10u, readF32(params + 0x40u));
    writeU32(idxSlots + 0x14u, 3u);
    callVoid(0x03bab978u, builder, idxSlots + 0x14u, readF32(params + 0x44u));

    callVoid(0x03bbe884u, self, builder);
}

void getLocatorWorldPos(u8* outPos, const u8* locator) {
    u8* const boneHolder = readPtr(locator + 0x1cu);
    const s32 count =
        static_cast<s32>(callU32(readGuestU32(readU32(boneHolder) + 0x44u), boneHolder));
    if (count > 0) {
        u8* const holder = readPtr(locator + 0x1cu);
        const u32 idx = callU32(readGuestU32(readU32(holder) + 0x4cu), holder, 0u);
        botw::GuestLocal<std::array<u8, 48>> mtxBuf;
        u8* const mtx = mtxBuf.ptr()->data();
        callVoid(0x03b96380u, holder, idx, mtx);
        writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
        writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
        writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
        return;
    }

    const u8* const vecPtr = readPtr(locator + 0x24u);
    if (vecPtr != nullptr) {
        writeU32(outPos + 0x00u, readU32(vecPtr + 0x00u));
        writeU32(outPos + 0x04u, readU32(vecPtr + 0x04u));
        writeU32(outPos + 0x08u, readU32(vecPtr + 0x08u));
        return;
    }

    const u8* const mtxPtr = readPtr(locator + 0x20u);
    writeU32(outPos + 0x00u, readU32(mtxPtr + 0x0cu));
    writeU32(outPos + 0x04u, readU32(mtxPtr + 0x1cu));
    writeU32(outPos + 0x08u, readU32(mtxPtr + 0x2cu));
}

void initStaticAudioSystemGlobals() {
    callVoid(0x0420cbd8u, guestPtr(0x1059e7c4u), 0x200u, 0x28u, 0x03c2e3c4u);
    callVoid(0x0420ce6cu, guestPtr(0x1047f180u));
    callVoid(0x0420cbd8u, guestPtr(0x105a37c4u), 0x30u, 0x28u, 0x03c2e3c4u);
    callVoid(0x0420ce6cu, guestPtr(0x1047f18cu));

    writeGuestU32(0x105a632cu, 0u);
    writeGuestU32(0x105a6330u, 0x105a6330u);
    writeGuestU32(0x105a6334u, 0x105a6330u);
    callVoid(0x0420cbd8u, guestPtr(0x105a6338u), 0x60u, 0x2f4u, 0x03c29908u);

    writeGuestU8(0x105a52d4u, 1u);
    callVoid(0x040050e0u, guestPtr(0x105a52a8u));
    callVoid(0x0420ce6cu, guestPtr(0x1047f198u));

    writeGuestU8(0x105a630cu, 1u);
    callVoid(0x040050e0u, guestPtr(0x105a62e0u));
    callVoid(0x0420ce6cu, guestPtr(0x1047f1a4u));

    writeGuestU32(0x105a6318u, 0x103dd8b0u);
    writeGuestU32(0x105a631cu, 0x103dd8c8u);
    writeGuestU32(0x105a6320u, 0x103dd8e0u);
    writeGuestU32(0x105a6324u, 0x103dd8f8u);
    writeGuestU32(0x105a6328u, 0x103dd910u);
}

void startSoundDecodeTask(u8* self, const u8* headerParams, const u8* streamParams) {
    u8* const allocCtx = callPtr(0x03c14d70u);
    u8* const cmd = callPtr(0x03c14f18u, allocCtx, 0x48u);
    if (cmd == nullptr) {
        return;
    }

    writeU32(cmd + 0x04u, 0x2fu);
    writeU32(cmd + 0x10u, toGuestAddr(self + 0x2b0u));
    for (u32 i = 0u; i < 6u; ++i) {
        writeU32(cmd + 0x14u + i * 4u, readU32(headerParams + i * 4u));
    }
    for (u32 i = 0u; i < 7u; ++i) {
        writeU32(cmd + 0x2cu + i * 4u, readU32(streamParams + i * 4u));
    }
    callVoid(0x03c15034u, allocCtx);

    writeU8(self + 0x2a8u, readU8(streamParams + 0x08u));
    writeU8(self + 0x2aau, 1u);
    writeU32(self + 0x2a4u, readU32(streamParams + 0x04u));

    botw::GuestLocal<std::array<u8, 20>> iterBuf;
    botw::GuestLocal<std::array<u8, 12>> entryBuf;
    callVoid(0x03c336c4u, iterBuf.ptr()->data());
    if (callU32(0x03c33854u, iterBuf.ptr()->data(), entryBuf.ptr()->data(), 0u) != 0u) {
        s32 val = static_cast<s32>(readU32(entryBuf.ptr()->data() + 0x08u));
        if (val > 2) {
            val = 2;
        }
        writeU32(self + 0x2acu, static_cast<u32>(val));
    }
}

void buildEffectScaleRotMatrix2x3(u8* outMtx, const u8* scaleVec, f32 angleRad) {
    const f32 period = uint32ToF32ViaBias(readGuestU32(0x103d3370u), 0x103dfae0u);
    const f32 angle = angleRad * (period / readGuestF32(0x103dfae8u));
    const u64 convRes = callU64(0x0421184cu, angle);
    const u32 lowBits = static_cast<u32>(convRes & 0xffffffffull);
    const u32 tableAddr = 0x103d3794u + ((lowBits >> 20) & 0xff0u);
    const f32 frac =
        uint32ToF32ViaBias(lowBits & 0x00ffffffu, 0x103dfae0u) * readGuestF32(0x103dfaecu);

    const f32 cosVal =
        std::fmaf(readGuestF32(tableAddr + 0x04u), frac, readGuestF32(tableAddr + 0x00u));
    const f32 sinVal =
        std::fmaf(readGuestF32(tableAddr + 0x0cu), frac, readGuestF32(tableAddr + 0x08u));

    const f32 sx = readF32(scaleVec + 0x00u);
    const f32 sy = readF32(scaleVec + 0x04u);
    const f32 factor = readGuestF32(0x103dfaf0u);

    const f32 m00 = (sinVal * sx) * 2.0f;
    const f32 m01 = -((cosVal * sy) * 2.0f);
    writeF32(outMtx + 0x00u, m00);
    writeF32(outMtx + 0x04u, m01);
    writeF32(outMtx + 0x08u, std::fmaf(m00, factor, m01 * factor));

    const f32 m10 = (cosVal * sx) * 2.0f;
    const f32 m11 = (sinVal * sy) * 2.0f;
    writeF32(outMtx + 0x0cu, m10);
    writeF32(outMtx + 0x10u, m11);
    writeF32(outMtx + 0x14u, std::fmaf(m10, factor, m11 * factor));
}

void appendFormattedLine(u8* outStr, u8* fmt) {
    botw::GuestLocal<std::array<u8, 272>> lineBuf;
    u8* const line = lineBuf.ptr()->data();
    initBufferedFixedSafeString(line, 0x100u, 0x103c7440u);

    botw::GuestLocal<GuestVaList> vaList;
    vaList->gpr = 2u;
    vaList->fpr = 0u;
    callVoid(0x030b0df8u, line, fmt, vaList.ptr());

    if (outStr != nullptr) {
        callVoid(readGuestU32(readU32(line + 0x04u) + 0x1cu), line);
        callVoid(0x030b0f34u, outStr, guestPtr(0x103c74e0u), readPtr(line));
    }
}

void shutdownAudioSubsystems() {
    if (readGuestU8(0x1047f1dcu) == 0u) {
        return;
    }

    u8* const inst = callPtr(0x03c216b0u);
    u8* const instAfter = callPtr(0x03c21a74u, inst);
    callVoid(0x03c218e8u, instAfter);
    callVoid(0x03c24318u, callPtr(0x03c216b0u));
    callVoid(0x03c24320u, callPtr(0x03c17f78u));
    callVoid(0x03c24338u, callPtr(0x03c1ca68u));
    callVoid(0x03c411d4u, callPtr(0x03c33dfcu));
    callVoid(0x03c2448cu, callPtr(0x03c1e2e4u));

    if (readGuestU32(0x1048a8dcu) == 0u) {
        writeGuestU32(0x1048a8dcu, 1u);
        callVoid(0x03c1d184u, guestPtr(0x10485740u));
        callVoid(0x0420ce6cu, guestPtr(0x1047f110u));
    }

    callVoid(0x03c24514u, guestPtr(0x10485740u));

    if (readGuestU8(0x1047f1e0u) != 0u) {
        u8* const mgr = callPtr(0x03c17f78u);
        writeU32(mgr + 0x980u, 0u);
        callVoid(0x03c246b4u, readGuestPtr(0x1047f1c4u));
        writeGuestU8(0x1047f1e0u, 0u);
    }

    callVoid(0x03c247a8u, callPtr(0x03c17f78u));
    callVoid(0x03c24828u, callPtr(0x03c14d70u));
    callVoid(0x03c24828u, callPtr(0x03c1f97cu));
    callVoid(0x03c24828u, callPtr(0x03c1e350u));
    callVoid(0x03c24828u, callPtr(0x03c1e3a8u));
    callVoid(0x03c24828u, callPtr(0x03c20a08u));

    writeGuestU8(0x1047f1dcu, 0u);
    writeGuestU8(0x1047f1dfu, 0u);
}

void calcSinCos03bc7f90(u8* outSin, u8* outCos, f32 angle) {
    const u32 idxBits = roundAngleToIdx(angle, 0x103cdfe0u, 0x103cdfe4u);
    computeLookupSinCos(idxBits, 0x103cdfe8u, 0x103cdff0u, 0x10261368u, outSin, outCos);
}

u32 loadEffectShaderFromArchive(u8* archiveRes, u8* shaderObj, u8* shaderName) {
    botw::GuestLocal<std::array<u8, 276>> localBuf;
    u8* const outSizePtr = localBuf.ptr()->data() + 0x00u;
    u8* const pathStr = localBuf.ptr()->data() + 0x04u;
    u8* const strBuf = localBuf.ptr()->data() + 0x10u;

    writeU32(outSizePtr, 0u);
    writeU32(pathStr + 0x00u, toGuestAddr(strBuf));
    writeU32(pathStr + 0x04u, 0x103de050u);
    writeU32(pathStr + 0x08u, 0x100u);
    callVoid(0x03c48cf4u, pathStr);
    writeU8(readPtr(pathStr), 0u);
    callVoid(0x04217ed4u, pathStr, guestPtr(0x103de068u), shaderName);

    callVoid(readGuestU32(readU32(pathStr + 0x04u) + 0x14u), pathStr);
    u8* const fileData = callPtr(readGuestU32(readU32(archiveRes) + 0x1cu), archiveRes, 0x62677368u,
                                 readPtr(pathStr), outSizePtr);
    if (fileData == nullptr || readU32(outSizePtr) == 0u) {
        return 0u;
    }
    return callU32(0x03c53648u, shaderObj, fileData, readU32(outSizePtr), shaderName);
}

void calcSinCos03bdb838(u8* unusedCtx, u8* outSin, u8* outCos, f32 angle) {
    (void)unusedCtx;
    const u32 idxBits = roundAngleToIdx(angle, 0x103cf0b0u, 0x103cf0b4u);
    computeLookupSinCos(idxBits, 0x103cf0b8u, 0x103cf0c0u, 0x10261368u, outSin, outCos);
}

void sampleNoiseLut5(const u8* lutTables, u8* outFloats, u32 colIdx, const u8* rowIdxPtr,
                     s32 blockIdx, f32 timeVal) {
    const u32 rowTableIdx = readU32(rowIdxPtr);
    u32 byteAddr =
        readU32(readPtr(lutTables) + rowTableIdx * 4u) + static_cast<u32>(blockIdx * 0x3c00);
    const s32 rowIdx = ppcFctiwz(static_cast<f64>(readGuestF32(0x103cf0d8u) * timeVal));
    if (static_cast<u32>(rowIdx) < 0x30u) {
        byteAddr += static_cast<u32>(rowIdx) * 0x140u;
    }
    if (colIdx < 0x40u) {
        byteAddr += colIdx * 5u;
    }

    const u8* const src = guestPtr(byteAddr);
    const f32 denom = readGuestF32(0x103cf0d4u);
    for (u32 i = 0u; i < 5u; ++i) {
        writeF32(outFloats + i * 4u,
                 uint32ToF32ViaBias(static_cast<u32>(readU8(src + i)), 0x103cf0b8u) / denom);
    }
}

u32 buildQuadTransform2x3(u8* outMtx, const u8* params) {
    const f64 scaled = std::fma(static_cast<f64>(readF32(params + 0x0cu)),
                                readGuestF64(0x103d3248u), readGuestF64(0x103d3250u));
    const u32 idxBits = doubleLowBits(scaled);
    const u32 tableAddr = 0x103d2140u + ((idxBits >> 20) & 0xff0u);
    const f32 frac =
        uint32ToF32ViaBias(idxBits & 0x00ffffffu, 0x103d3258u) * readGuestF32(0x103d3260u);

    const f32 cosVal =
        std::fmaf(readGuestF32(tableAddr + 0x0cu), frac, readGuestF32(tableAddr + 0x04u));
    const f32 sinVal =
        std::fmaf(readGuestF32(tableAddr + 0x08u), frac, readGuestF32(tableAddr + 0x00u));

    const f32 sx = readF32(params + 0x04u);
    const f32 sy = readF32(params + 0x08u);
    const f32 pivot = readGuestF32(0x103d3294u);
    const f32 bias = readGuestF32(0x103d3298u);

    const f32 halfSin = bias * cosVal;
    const f32 halfCosMinus = std::fmaf(pivot, sinVal, -pivot);

    writeF32(outMtx + 0x00u, sx * cosVal);
    writeF32(outMtx + 0x04u, -(sy * sinVal));
    writeF32(outMtx + 0x08u, sx * sinVal);
    writeF32(outMtx + 0x0cu, sy * cosVal);
    writeF32(outMtx + 0x10u, sx * ((halfSin - halfCosMinus) - readF32(params + 0x10u)));
    writeF32(outMtx + 0x14u,
             sy * (halfSin + halfCosMinus + readF32(params + 0x14u)) + readGuestF32(0x103d3290u));
    return 0x18u;
}

u8* findAvailableAudioSlot(u8* self) {
    u8* const mutex = self + 0x2cu;
    callVoid(0x04005138u, mutex);

    constexpr std::array<u32, 3> kPriorities = {2u, 1u, 0u};
    for (const u32 prio : kPriorities) {
        u8* const slot = callPtr(0x03c2c47cu, self, prio, 1u);
        if (slot != nullptr) {
            callVoid(0x040051e0u, mutex);
            return slot;
        }
    }

    callVoid(0x040051e0u, mutex);
    return nullptr;
}

u8* createAudioStreamPlayer(u32 streamCfg, u32 streamInfo, u32 openParamA, u32 openParamB,
                            u32 openFlags) {
    u8* const mgr = callPtr(0x03c33dfcu);
    u8* const player = callPtr(0x03c33cbcu, mgr);
    if (player == nullptr) {
        if (readGuestU32(0x1049804cu) == 0u) {
            writeGuestU32(0x10498858u, 0x10498050u);
            writeGuestU32(0x10498854u, 0u);
            writeGuestU32(0x1049804cu, 1u);
            writeGuestU32(0x10498450u, 0u);
        }
        callVoid(0x03c298f8u, guestPtr(0x10498050u), 0u, 0u, 0u);
        return nullptr;
    }

    writeU8(player + 0xb2u, 1u);
    u8* const ctx = callPtr(0x03c1e2e4u);
    const u32 handle =
        callU32(0x03c2d698u, ctx, streamCfg, streamInfo, 0x03c33e98u, player, openFlags);
    if (handle == 0u) {
        callVoid(0x03c33fe8u, callPtr(0x03c33dfcu), player);
        return nullptr;
    }

    writeU32(player + 0x238u, handle);
    callVoid(0x03c340d0u, player, openParamA, openParamB);
    return player;
}

void setupAudioChannelParams(u8* self, const u8* channelCfg, const u8* streamCfg) {
    if (readU8(self + 0x24u) != 0u) {
        callVoid(0x03c32ad4u, self);
    }

    writeU32(self + 0x1a0u, readU32(channelCfg + 0x00u));
    writeU32(self + 0x1a4u, readU32(channelCfg + 0x04u));
    writeU32(self + 0x1a8u, readU32(channelCfg + 0x08u));

    u32 sampleCount = readU32(channelCfg + 0x10u);
    if (sampleCount == 0u) {
        sampleCount = readU32(channelCfg + 0x0cu) / 3u;
    }
    writeU32(self + 0x1acu, sampleCount);
    writeU32(self + 0x1d8u, readU32(channelCfg + 0x14u));

    writeU32(self + 0x198u, readU32(streamCfg + 0x00u));
    writeU32(self + 0x19cu, readU32(streamCfg + 0x04u));
    writeU8(self + 0x193u, readU8(streamCfg + 0x08u));
    const u8 hasExtra = readU8(streamCfg + 0x09u);
    writeU8(self + 0x1dfu, hasExtra);
    if (hasExtra != 0u) {
        writeU32(self + 0x1e0u, readU32(streamCfg + 0x0cu));
        writeU32(self + 0x1e4u, readU32(streamCfg + 0x10u));
        writeU32(self + 0x1e8u, readU32(streamCfg + 0x14u));
        writeU32(self + 0x1ecu, readU32(streamCfg + 0x18u));
    }

    writeU8(self + 0x1dcu, 3u);
    writeU8(self + 0x24u, 1u);

    callVoid(0x03c1d760u, callPtr(0x03c1d670u), self + 0x178u);
    callVoid(0x03c2cbe0u, callPtr(0x03c17f78u), self + 0x184u);
    writeU8(self + 0x1deu, 1u);
}

void submitEffectDrawQuad(u8* self, u8* drawCtx) {
    const f32 subVal = uint32ToF32ViaBias(static_cast<u32>(readU16(self + 0xaeu)), 0x103de478u);
    botw::GuestLocal<std::array<u8, 16>> rectBuf;
    u8* const rect = rectBuf.ptr()->data();
    const f32 zeroVal = readGuestF32(0x103de490u);

    writeF32(rect + 0x00u, readF32(self + 0x3cu) - subVal);
    writeF32(rect + 0x04u, subVal);
    writeF32(rect + 0x08u, zeroVal);
    writeF32(rect + 0x0cu, zeroVal);

    const u64 pair = callU64(0x03c49becu);
    botw::GuestLocal<std::array<u8, 8>> pairBuf;
    writeU32(pairBuf.ptr()->data() + 0x00u, static_cast<u32>(pair >> 32));
    writeU32(pairBuf.ptr()->data() + 0x04u, static_cast<u32>(pair & 0xffffffffull));

    const u8 mode = readU8(self + 0xcdu);
    if (mode == 1u) {
        callVoid(0x03c50cb8u, self, drawCtx, pairBuf.ptr()->data(), readU32(self + 0xd0u), rect,
                 static_cast<u32>(readU8(self + 0x46u)));
    } else if (mode == 2u || mode == 4u) {
        callVoid(0x03c511f0u, self, drawCtx, pairBuf.ptr()->data(), readU32(self + 0xd0u), rect,
                 static_cast<u32>(readU8(self + 0x46u)));
    }
}

void configureAudioVoice(u8* self, u32 voiceId, u32 trackId, const u8* voiceCfg) {
    if (readU32(self + 0x2d0u) != 0u) {
        const u32 mixerBits = callU32(0x03c21bb4u, readPtr(self + 0x2d0u));
        callVoid(0x04004af8u, readPtr(self + 0x08u), mixerBits);
    }

    callVoid(0x03c21c6cu, self, trackId, voiceId);
    callVoid(0x03c21d44u, self, trackId, voiceId);
    callVoid(0x03c22150u, self, voiceId, readU32(voiceCfg + 0x00u));
    callVoid(0x03c22454u, self, voiceId, readU32(voiceCfg + 0x04u));
    callVoid(0x03c224f0u, self, voiceId);
    callVoid(0x03c22660u, self, voiceId, 1u);
    callVoid(0x03c226f8u, self, voiceId, 1u);
    callVoid(0x03c22a08u, self, voiceId, 1u);
    callVoid(0x03c22accu, self, voiceId, 1u);
    callVoid(0x03c22c14u, self, voiceId, 1u);
}

u8* createSoundEffectHandle(u8* mgr, u8* desc, u8* heap, u32 flag) {
    return allocSoundEventNode(0x1047f01cu, 0x78u, 0x03b88518u, mgr, desc, heap, flag);
}

u8* createSoundStreamHandle(u8* mgr, u8* desc, u8* heap, u32 flag) {
    return allocSoundEventNode(0x1047f02cu, 0x88u, 0x03b917b4u, mgr, desc, heap, flag);
}

u8* allocAudioBufferSlot(u8* self, u32 key, u32 paramA, u32 paramB) {
    if (readU32(self + 0x0cu) == 0u) {
        if (readU32(self + 0x00u) == 0u || key < readU32(readPtr(self + 0x08u) - 0x10u)) {
            return nullptr;
        }
        callVoid(0x03c20314u, readPtr(self + 0x08u) - 0x204u);
    }

    u8* const slotEnd = readPtr(self + 0x14u);
    u8* const item = slotEnd - 0x204u;
    botw::GuestLocal<std::array<u8, 4>> endPtrLocal;
    writeU32(endPtrLocal.ptr()->data(), toGuestAddr(slotEnd));
    callVoid(0x03c0e708u, self + 0x0cu, endPtrLocal.ptr()->data());
    callVoid(0x03c20388u, item, paramA, paramB);
    writeU32(slotEnd - 0x10u, key);
    writeU32(slotEnd - 0x1fcu, toGuestAddr(self));
    callVoid(0x03c203c0u, self, item);
    return item;
}

u32 loadWaveArchiveEntry(u8* self, u32 waveInfo, u32 entryId, u8* allocObj, u32 loadFlags) {
    const u32 waveId = callU32(0x03c12e2cu, readU32(self + 0x00u));
    u8* const existing = callPtr(readGuestU32(readU32(self + 0x208u) + 0x24u), self, waveId);
    u8* entryInfo = existing;
    if (entryInfo == nullptr) {
        entryInfo = callPtr(0x03c2a7b4u, self, waveInfo, allocObj, loadFlags);
        if (entryInfo == nullptr) {
            return 0u;
        }
    }

    botw::GuestLocal<std::array<u8, 16>> queryBuf;
    u8* const query = queryBuf.ptr()->data();
    callVoid(0x03c36678u, query, entryInfo, 1u);
    if (readU8(query + 0x0cu) != 0u && callU32(0x03c36840u, query, entryId) != 0u) {
        return 1u;
    }

    const u32 dataSize = callU32(0x03c367b4u, query, entryId);
    const u32 rawAddr =
        callU32(readGuestU32(readU32(allocObj) + 0x14u), allocObj, dataSize + 0x80u);
    if (rawAddr == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> hdrBuf;
    u8* const hdr = hdrBuf.ptr()->data();
    writeU32(hdr + 0x00u, 0x46495756u);
    writeU32(hdr + 0x04u, waveId);
    writeU32(hdr + 0x08u, entryId);

    const u32 alignedAddr = (rawAddr + 0x3fu) & 0xffffffc0u;
    callVoid(0x04005298u, guestPtr(alignedAddr), hdr, 0x40u);

    u8* const payloadDst = guestPtr(alignedAddr + 0x40u);
    const u32 offset = callU32(0x03c367dcu, query, entryId);
    const u32 bytesRead =
        callU32(0x03c2a474u, self, waveId, payloadDst, dataSize, offset, loadFlags);
    if (bytesRead == dataSize) {
        callVoid(0x03c368d4u, query, entryId, payloadDst);
        callVoid(0x03c2a644u, payloadDst, dataSize);
        return 1u;
    }
    return 0u;
}

void updateAudioPerfTimer(u8* self, s32 resetFlag) {
    u8* const perf = readPtr(self + 0xacu);
    if (resetFlag != 0 || readU8(self + 0x20u) == 0u || readU8(self + 0xb1u) != 0u) {
        writeU32(perf + 0x3cu, 0u);
        writeU32(perf + 0x38u, 0u);
        return;
    }

    const u64 startTick = callU64(0x040050a8u);
    writeU64(perf + 0x30u, startTick);

    const u32 mode = readU32(self + 0x28u);
    if (mode == 2u) {
        callVoid(0x03bb2d5cu, self);
    } else if (mode == 4u) {
        callVoid(0x03bb2e2cu, self);
    } else if (mode == 6u) {
        callVoid(0x03bb2f14u, self);
    }

    const u64 endTick = callU64(0x040050a8u);
    writeU64(perf + 0x38u, endTick - startTick);
}

s32 readAudioFileStream(u8* self, u8* dstBuf, u32 byteCount) {
    u8* const mgr = readPtr(self + 0x80u);
    u8* const mutex = mgr + 0x0cu;
    callVoid(0x04005138u, mutex);

    u8* const cmdBlock = callPtr(0x03c15948u, mgr);
    s32 bytesRead = 0;
    if (cmdBlock == nullptr) {
        callVoid(0x04004ed8u, nullptr);
        callVoid(0x040051e0u, mutex);
        callVoid(0x04004f10u, nullptr, readU32(self + 0x84u));
        bytesRead = static_cast<s32>(callU32(0x04004f00u, readPtr(self + 0x14u), nullptr, dstBuf,
                                             1u, byteCount, readU32(self + 0x18u), 0u, 0u));
        u8* const mutexAfter = readPtr(self + 0x80u) + 0x0cu;
        callVoid(0x04005138u, mutexAfter);
        callVoid(0x040051e0u, mutexAfter);
    } else {
        callVoid(0x04211384u, cmdBlock, 0xa80u);
        callVoid(0x04004ed8u, cmdBlock);
        callVoid(0x040051e0u, mutex);
        callVoid(0x04004f10u, cmdBlock, readU32(self + 0x84u));
        bytesRead = static_cast<s32>(callU32(0x04004f00u, readPtr(self + 0x14u), cmdBlock, dstBuf,
                                             1u, byteCount, readU32(self + 0x18u), 0u, 0u));
        u8* const mgrAfter = readPtr(self + 0x80u);
        u8* const mutexAfter = mgrAfter + 0x0cu;
        callVoid(0x04005138u, mutexAfter);
        callVoid(0x03c1596cu, mgrAfter, cmdBlock);
        callVoid(0x040051e0u, mutexAfter);
    }

    if (bytesRead >= 0) {
        writeU32(self + 0x88u, readU32(self + 0x88u) + static_cast<u32>(bytesRead));
    }
    return bytesRead;
}

void prepareStreamSoundSource(u8* self) {
    botw::GuestLocal<std::array<u8, 616>> workBuf;
    u8* const lockScope = workBuf.ptr()->data() + 0x00u;
    u8* const loader = workBuf.ptr()->data() + 0x0cu;

    callVoid(0x03c2bd54u, lockScope);
    callVoid(0x03c2bdf8u, lockScope, readPtr(self + 0x38u));

    u8* srcObj = readPtr(self + 0x48u);
    if (srcObj == nullptr) {
        const s32 resId = static_cast<s32>(readU32(self + 0x44u));
        if (resId != -1) {
            if (callU32(0x03c2b8e4u, loader, resId, readPtr(self + 0x58u), 2u, 0u) == 0u) {
                writeU8(readPtr(self + 0x58u) + 0x14u, 2u);
                writeU8(self + 0x5cu, 0u);
                callVoid(0x03c1225cu, lockScope, 2u);
                return;
            }
            srcObj = callPtr(0x03c19950u, loader, resId);
            writeU32(self + 0x48u, toGuestAddr(srcObj));
        }
    }

    u8* infoPtr = readPtr(self + 0x3cu);
    if (infoPtr != nullptr) {
        infoPtr += 0x0cu;
    }

    u8* loaded =
        callPtr(0x03c1a9d4u, srcObj, readPtr(self + 0x4cu), readPtr(self + 0x38u), infoPtr);
    if (loaded == nullptr) {
        if (callU32(0x03c2bc8cu, loader, readPtr(self + 0x48u), readPtr(self + 0x4cu),
                    readPtr(self + 0x58u)) == 0u) {
            writeU8(readPtr(self + 0x58u) + 0x14u, 2u);
            writeU8(self + 0x5cu, 0u);
            callVoid(0x03c1225cu, lockScope, 2u);
            return;
        }
        loaded = callPtr(0x03c1a9d4u, readPtr(self + 0x48u), readPtr(self + 0x4cu),
                         readPtr(self + 0x38u), loader);
    }

    writeU32(self + 0x54u, toGuestAddr(loaded));
    writeU32(self + 0x50u, readU32(self + 0x48u));
    writeU8(readPtr(self + 0x58u) + 0x14u, 2u);
    callVoid(0x03c12234u, lockScope);
    writeU8(self + 0x5cu, 1u);
    callVoid(0x03c1225cu, lockScope, 2u);
}

u8* constructSoundPlayer03bb3138(u8* self, const u8* paramPtr0, const u8* paramPtr1) {
    const u32 p0 = readU32(paramPtr0);
    const u32 p1 = readU32(paramPtr1);
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xb4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x10u, 0x103dbec0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0u);

    writeU32(self + 0x18u, 0x103c8d90u);
    writeU32(self + 0x14u, 0u);

    const f32 initFloat = readGuestF32(0x103c8e10u);
    writeU32(self + 0x10u, 0x103c8e2cu);
    writeU32(self + 0x18u, 0x103c8e6cu);
    writeU32(self + 0x1cu, 0x103c8e84u);

    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x34u, 0u);
    writeF32(self + 0x54u, initFloat);
    writeU32(self + 0x28u, 0u);
    writeU8(self + 0x2cu, 0u);
    writeU32(self + 0x58u, p0);
    writeU8(self + 0x68u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU8(self + 0x20u, 0u);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x5cu, p1);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x50u, 0x60u);
    writeU32(self + 0x40u, 0u);

    callVoid(0x030bb6a4u, self + 0x70u);
    writeU32(self + 0xacu, 0u);
    writeU8(self + 0xb1u, 0u);
    writeU8(self + 0xb0u, 0u);
    return self;
}

void closeAudioFileStream(u8* self) {
    if (readU8(self + 0x11u) == 0u) {
        u8* const mgr = readPtr(self + 0x80u);
        u8* const mutex = mgr + 0x0cu;
        callVoid(0x04005138u, mutex);

        u8* const cmdBlock = callPtr(0x03c15948u, mgr);
        if (cmdBlock == nullptr) {
            callVoid(0x04004ed8u, nullptr);
            callVoid(0x040051e0u, mutex);
            callVoid(0x04004f10u, nullptr, readU32(self + 0x84u));
            callVoid(0x04004e88u, readPtr(self + 0x14u), nullptr, readU32(self + 0x18u), 0u);
            u8* const mutexAfter = readPtr(self + 0x80u) + 0x0cu;
            callVoid(0x04005138u, mutexAfter);
            callVoid(0x040051e0u, mutexAfter);
        } else {
            callVoid(0x04211384u, cmdBlock, 0xa80u);
            callVoid(0x04004ed8u, cmdBlock);
            callVoid(0x040051e0u, mutex);
            callVoid(0x04004f10u, cmdBlock, readU32(self + 0x84u));
            callVoid(0x04004e88u, readPtr(self + 0x14u), cmdBlock, readU32(self + 0x18u), 0u);
            u8* const mgrAfter = readPtr(self + 0x80u);
            u8* const mutexAfter = mgrAfter + 0x0cu;
            callVoid(0x04005138u, mutexAfter);
            callVoid(0x03c1596cu, mgrAfter, cmdBlock);
            callVoid(0x040051e0u, mutexAfter);
        }

        writeU32(self + 0x14u, 0u);
        writeU32(self + 0x88u, 0u);
        writeU32(self + 0x80u, 0u);
        writeU32(self + 0x8cu, 0u);
    }

    writeU8(self + 0x10u, 0u);
}

void computeStreamChunkSpan(const u8* self, u8* outChunk) {
    const u8* const fmtInfo = readPtr(self + 0x18u);
    if (readU32(self + 0x2dcu) != readU32(self + 0x2e0u)) {
        writeU32(outChunk + 0x00u, readU32(fmtInfo + 0x20u));
        writeU32(outChunk + 0x04u, readU32(fmtInfo + 0x1cu));
    } else {
        writeU32(outChunk + 0x00u, readU32(fmtInfo + 0x24u));
        writeU32(outChunk + 0x04u, readU32(fmtInfo + 0x28u));
    }

    const u32 blockSize = readU32(readPtr(self + 0x18u) + 0x1cu);
    const u32 curPos = readU32(self + 0x2fcu);
    const u32 rem = curPos - (curPos / blockSize) * blockSize;
    writeU32(outChunk + 0x08u, rem);
    writeU32(outChunk + 0x0cu, rem);

    s32 codec = static_cast<s32>(readU32(self + 0x159cu));
    u32 alignedRem = rem;
    if (codec == 2) {
        alignedRem = (rem / 14u) * 14u;
        writeU32(outChunk + 0x0cu, alignedRem);
        codec = static_cast<s32>(readU32(self + 0x159cu));
    }

    const u32 frameOff = callU32(0x03c29818u, alignedRem, codec);
    const u32 chunkSize = readU32(outChunk + 0x04u);
    writeU32(outChunk + 0x10u, frameOff);
    writeU32(outChunk + 0x14u, readU32(outChunk + 0x00u) - frameOff);
    const u32 readLen = chunkSize - readU32(outChunk + 0x08u);
    writeU32(outChunk + 0x04u, readLen);

    const u32 totalPos = readU32(self + 0x2fcu);
    const u32 endPos = readU32(self + 0x304u);
    if (endPos < totalPos + readLen) {
        const u32 clamped = endPos - totalPos;
        writeU32(outChunk + 0x04u, clamped);
        if (clamped < 0x480u) {
            writeU32(outChunk + 0x14u, 0x900u);
        }
    }
}

u32 startStreamSoundPlayback(u8* self, u32 desc, u32 prio) {
    callVoid(0x03c1e808u);
    const s32 channelIdx = static_cast<s32>(callU32(0x03c29eecu));
    writeU32(self + 0x190u, static_cast<u32>(channelIdx));
    if (channelIdx == -1) {
        return 0u;
    }

    if (prio < 3u) {
        u8* const allocCtx = callPtr(0x03c1e350u);
        u8* const cmd = callPtr(0x03c14f18u, allocCtx, 0x24u);
        if (cmd != nullptr) {
            writeU32(cmd + 0x04u, 0u);
            writeU32(cmd + 0x10u, readU32(self + 0x190u));
            writeU32(cmd + 0x14u, prio);
            writeU32(cmd + 0x18u, desc);
            writeU32(cmd + 0x1cu, toGuestAddr(self));
            const u32 token = callU32(0x03c15034u, allocCtx);
            writeU32(self + 0x1a0u, token);
            writeU8(self + 0x194u, 1u);
            callVoid(0x03c29fbcu, self, desc);
            return 1u;
        }
    } else if (prio == 3u) {
        const u32 extraCtx = readGuestU32(0x1047f1d8u);
        if (extraCtx != 0u) {
            u8* const allocCtx = callPtr(0x03c1e3a8u);
            u8* const cmd = callPtr(0x03c14f18u, allocCtx, 0x24u);
            if (cmd != nullptr) {
                writeU32(cmd + 0x04u, 0u);
                writeU32(cmd + 0x10u, readU32(self + 0x190u));
                writeU32(cmd + 0x14u, 3u);
                writeU32(cmd + 0x18u, desc);
                writeU32(cmd + 0x1cu, toGuestAddr(self));
                writeU32(cmd + 0x20u, extraCtx);
                const u32 token = callU32(0x03c15034u, allocCtx);
                writeU32(self + 0x1a0u, token);
                writeU8(self + 0x194u, 0u);
                callVoid(0x03c29fbcu, self, desc);
                return 1u;
            }
        }
    }
    return 0u;
}

void configureAudioFilterChain(u8* unusedCtx, u8* self, const u8* cfg, u32 auxParam) {
    (void)unusedCtx;
    u8* const filterState = readPtr(self + 0xf4u);
    if (filterState == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 40>> workBuf;
    u8* const base = workBuf.ptr()->data();
    u8* const eqCfg = base + 0x00u;
    u8* const biquadId = base + 0x08u;
    u8* const lpfCfg = base + 0x0cu;
    u8* const sendCfg = base + 0x10u;

    writeU32(lpfCfg, readU32(cfg + 0x00u));
    u8* const lpfNode = callPtr(0x03bc0910u, self, lpfCfg, auxParam);
    if (lpfNode != nullptr) {
        writeU32(eqCfg + 0x00u, readU32(cfg + 0x04u));
        writeU8(eqCfg + 0x04u, readU32(cfg + 0x08u) != 0u ? 1u : 0u);
        writeU8(eqCfg + 0x05u, 0u);
        callVoid(0x03bc34c0u, lpfNode, eqCfg);
    }
    writeU32(filterState + 0x28u, readU32(cfg + 0x00u));

    u32 biquadEnable = 0u;
    if (readU32(cfg + 0x0cu) != 0u) {
        u8* const biquadNode = callPtr(0x03bc0a20u, self, auxParam);
        if (biquadNode != nullptr) {
            writeU32(sendCfg + 0x00u, readU32(cfg + 0x10u));
            writeU32(sendCfg + 0x04u, readU32(cfg + 0x14u));
            writeU32(sendCfg + 0x08u, readU32(cfg + 0x18u));
            writeU32(sendCfg + 0x0cu, readU32(cfg + 0x1cu));
            writeU32(sendCfg + 0x10u, readU32(cfg + 0x20u));
            writeU8(sendCfg + 0x14u, 0u);
            callVoid(0x03bc3b74u, biquadNode, sendCfg);
        }
        biquadEnable = readU32(cfg + 0x0cu);
    }
    writeU8(filterState + 0x2cu, biquadEnable != 0u ? 1u : 0u);

    u32 auxEnable = 0u;
    if (readU32(cfg + 0x24u) != 0u) {
        u8* const auxNode = callPtr(0x03bc0b34u, self, auxParam);
        if (auxNode != nullptr) {
            writeU32(biquadId, readU32(cfg + 0x28u));
            callVoid(0x03bc3984u, auxNode, biquadId);
        }
        auxEnable = readU32(cfg + 0x24u);
    }
    writeU8(filterState + 0x2du, auxEnable != 0u ? 1u : 0u);
}

BOTW_EXPORT(0x03b9779c, &logFormattedSystemError);
BOTW_EXPORT(0x03c4f59c, &drawEffectSpriteRect);
BOTW_EXPORT(0x03c5750c, &buildEffectTexMatrix2x3);
BOTW_EXPORT(0x03ba0284, &checkAndReportError03ba0284);
BOTW_EXPORT(0x03bc07d8, &buildAudioMixParams);
BOTW_EXPORT(0x03ba0844, &getLocatorWorldPos);
BOTW_EXPORT(0x03c2d75c, &initStaticAudioSystemGlobals);
BOTW_EXPORT(0x03c3a6a8, &startSoundDecodeTask);
BOTW_EXPORT(0x03c58218, &buildEffectScaleRotMatrix2x3);
BOTW_EXPORT(0x03ba4950, &appendFormattedLine);
BOTW_EXPORT(0x03c24868, &shutdownAudioSubsystems);
BOTW_EXPORT(0x03bc7f90, &calcSinCos03bc7f90);
BOTW_EXPORT(0x03c48be4, &loadEffectShaderFromArchive);
BOTW_EXPORT(0x03bdb838, &calcSinCos03bdb838);
BOTW_EXPORT(0x03bdc980, &sampleNoiseLut5);
BOTW_EXPORT(0x03c081b0, &buildQuadTransform2x3);
BOTW_EXPORT(0x03c2c534, &findAvailableAudioSlot);
BOTW_EXPORT(0x03c342b0, &createAudioStreamPlayer);
BOTW_EXPORT(0x03c40efc, &setupAudioChannelParams);
BOTW_EXPORT(0x03c51740, &submitEffectDrawQuad);
BOTW_EXPORT(0x03c22d14, &configureAudioVoice);
BOTW_EXPORT(0x03b877c4, &createSoundEffectHandle);
BOTW_EXPORT(0x03b9092c, &createSoundStreamHandle);
BOTW_EXPORT(0x03c20468, &allocAudioBufferSlot);
BOTW_EXPORT(0x03c2a940, &loadWaveArchiveEntry);
BOTW_EXPORT(0x03bb2fd0, &updateAudioPerfTimer);
BOTW_EXPORT(0x03c15db8, &readAudioFileStream);
BOTW_EXPORT(0x03c40cec, &prepareStreamSoundSource);
BOTW_EXPORT(0x03bb3138, &constructSoundPlayer03bb3138);
BOTW_EXPORT(0x03c1597c, &closeAudioFileStream);
BOTW_EXPORT(0x03c3d764, &computeStreamChunkSpan);
BOTW_EXPORT(0x03c2a01c, &startStreamSoundPlayback);
BOTW_EXPORT(0x03bc0bb4, &configureAudioFilterChain);

} // namespace xlink2
