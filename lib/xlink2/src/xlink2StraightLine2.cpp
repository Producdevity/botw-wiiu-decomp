#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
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

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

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
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasAddr));
}

[[maybe_unused]] inline f32 int32ToF32ViaBias(s32 val, u32 biasAddr) {
    const u32 flipped = static_cast<u32>(val) ^ 0x80000000u;
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(flipped);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasAddr));
}

[[maybe_unused]] inline u32 doubleLowBits(f64 val) {
    return static_cast<u32>(std::bit_cast<u64>(val) & 0xffffffffull);
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline void lookupSinCosAlt(f32 angle, u32 scaleAddr, u32 biasAddAddr,
                                             u32 biasSubAddr, u32 fracScaleAddr, u32 tableBaseAddr,
                                             f32& outCos, f32& outSin) {
    const f64 packed =
        std::fma(static_cast<f64>(angle), readGuestF64(scaleAddr), readGuestF64(biasAddAddr));
    const u32 idxBits = doubleLowBits(packed);
    const u32 tableAddr = tableBaseAddr + ((idxBits >> 20) & 0xff0u);
    const f32 frac =
        uint32ToF32ViaBias(idxBits & 0x00ffffffu, biasSubAddr) * readGuestF32(fracScaleAddr);
    outCos = std::fmaf(readGuestF32(tableAddr + 0x08u), frac, readGuestF32(tableAddr + 0x00u));
    outSin = std::fmaf(readGuestF32(tableAddr + 0x0cu), frac, readGuestF32(tableAddr + 0x04u));
}

} // namespace

namespace xlink2 {

u32 buildTransformMatrixA_03c082bc(u8* dst, const u8* src) {
    f32 cosVal = 0.0f;
    f32 sinVal = 0.0f;
    lookupSinCosAlt(readF32(src + 0x0cu), 0x103d3248u, 0x103d3250u, 0x103d3258u, 0x103d3260u,
                    0x103d2140u, cosVal, sinVal);

    const f32 sx = readF32(src + 0x04u);
    const f32 sy = readF32(src + 0x08u);
    const f32 syCos = sy * cosVal;
    const f32 sxCos = sx * cosVal;
    const f32 sxSin = sx * sinVal;
    const f32 sySin = sy * sinVal;

    writeF32(dst + 0x04u, -syCos);
    writeF32(dst + 0x00u, sxSin);
    writeF32(dst + 0x08u, sxCos);
    writeF32(dst + 0x0cu, sySin);

    const f32 center = readGuestF32(0x103d3294u);
    const f32 txPlus = readF32(src + 0x10u) + center;
    const f32 tyMinus = readF32(src + 0x14u) - center;
    const f32 xProd = sxSin * txPlus;
    writeF32(dst + 0x10u, std::fmaf(sxCos, tyMinus, -xProd) + center);

    const f32 tyMinus2 = readF32(src + 0x14u) - center;
    const f32 txPlus2 = readF32(src + 0x10u) + center;
    const f32 yProd = sySin * tyMinus2;
    writeF32(dst + 0x14u, std::fmaf(syCos, txPlus2, yProd) + center);

    return 0x18u;
}

u32 readStreamU32x3Array_03c9cf4c(u8* self, u8* stream) {
    if (stream == nullptr) {
        return 0xffffffffu;
    }

    const u64 seekRes = callU64(0x03c9c09cu, stream, 0u, 3u);
    const u32 count = static_cast<u32>(seekRes) / 12u;
    callVoid(0x03c9c09cu, stream, 0u, 1u);

    const u32 wordCount = static_cast<u32>(readS32(self + 0x3cu) * 12) >> 2u;
    callVoid(0x04211a94u, readPtr(self + 0x58u), wordCount);

    const u32 err = callU32(0x03ca7fc0u, self, readPtr(self + 0x58u), 12u, count, stream);
    if (err == 0u) {
        writeU32(self + 0x40u, readU32(self + 0x44u));
        return 0u;
    }
    return 0xff676988u;
}

u32 readStreamU32x2Array_03cc0e64(u8* self, u8* stream) {
    if (stream == nullptr) {
        return 0xffffffffu;
    }

    const u64 seekRes = callU64(0x03cc0684u, stream, 0u, 3u);
    const u32 count = static_cast<u32>(seekRes) >> 3u;
    callVoid(0x03cc0684u, stream, 0u, 1u);

    const u32 wordCount = (readU32(self + 0x3cu) & 0x1fffffffu) << 1u;
    callVoid(0x04211a94u, readPtr(self + 0x58u), wordCount);

    const u32 err = callU32(0x03ca7fc0u, self, readPtr(self + 0x58u), 8u, count, stream);
    if (err == 0u) {
        writeU32(self + 0x40u, readU32(self + 0x44u));
        return 0u;
    }
    return 0xff676988u;
}

u8* querySoundTrackInfo_03c1a9d4(u8* soundSrc, const u8* soundName, u8* archive, u8* loader) {
    botw::GuestLocal<std::array<u8, 8>> trackCtxBuf;
    botw::GuestLocal<std::array<u8, 24>> entryBuf;
    u8* const trackCtx = trackCtxBuf.ptr()->data();
    u8* const entry = entryBuf.ptr()->data();

    callVoid(0x03c3445cu, trackCtx, soundSrc);
    writeU8(entry + 0x0au, 0u);
    writeU8(entry + 0x0cu, 0u);
    writeU8(entry + 0x08u, 0u);
    writeU8(entry + 0x0bu, 0u);
    writeU8(entry + 0x09u, 0u);

    botw::abi::call<u32>(0x03c3a3ec, trackCtx, entry, soundName, 0u);

    u8* const res = callPtr(0x03c19950u, loader, readPtr(entry + 0x00u));
    if (res == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 8>> rangeBuf;
    botw::GuestLocal<u8> flagByte;
    botw::GuestLocal<std::array<u8, 20>> iterBuf;
    *flagByte.ptr() = 0u;
    writeU32(rangeBuf.ptr()->data(), 0xffffffffu);

    callVoid(0x03c13f60u, archive, readPtr(entry + 0x00u), rangeBuf.ptr()->data());
    callVoid(0x03c36678u, iterBuf.ptr()->data(), res, static_cast<u32>(*flagByte.ptr()));
    return callPtr(0x03c36840u, iterBuf.ptr()->data(), readU32(entry + 0x04u));
}

void transformBlock6_03ccb998(u8* src, u8* dst, s32 shift, s32 mode) {
    if (mode == 6) {
        callVoid(0x03cca9b4u, dst, src, src + 0x1fcu, guestPtr(0x103e9e80u), 0x40u);
        callVoid(0x03ccacf0u, dst, src, guestPtr(0x103e9240u), 6u);
        callVoid(0x03ccb640u, dst, dst + 0x1fcu, src, guestPtr(0x103e9e80u), 0x40u,
                 static_cast<u32>(-shift));
    } else {
        callVoid(0x03cca9b4u, dst, src, src + 0xffcu, guestPtr(0x103e9680u), 0x200u);
        callVoid(0x03ccacf0u, dst, src, guestPtr(0x103e9f80u), static_cast<u32>(mode));
        callVoid(0x03ccb640u, dst, dst + 0xffcu, src, guestPtr(0x103e9680u), 0x200u,
                 static_cast<u32>(3 - shift));
    }
}

void initSoundHeapTables_03c20a78(const u8* cfg, u8* baseBuf) {
    if (readGuestU8(0x1047f1dfu) != 0u) {
        return;
    }

    const u32 sz0 = readU32(cfg + 0x08u);
    const u32 sz1 = readU32(cfg + 0x18u);
    u8* const ptr1 = baseBuf + sz0;
    u8* const ptr2 = ptr1 + sz1;

    u8* const mgr0 = callPtr(0x03c14d70u);
    callVoid(0x03c1f93cu, mgr0, baseBuf, sz0);

    u8* const mgr1 = callPtr(0x03c1f97cu);
    callVoid(0x03c1f93cu, mgr1, ptr1, sz1);

#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(0x1047f1c8u) = readU32(cfg + 0x08u);
    *botw::guest_to_host<botw::be<u32>>(0x1047f1ccu) = readU32(cfg + 0x18u);
#endif

    const u32 sz2 = readU32(cfg + 0x0cu);
    u8* const ptr3 = ptr2 + sz2;
    u8* const ptr4 = ptr3 + sz2;

    u8* const pool0 = callPtr(0x03c1e350u);
    callVoid(0x03c1d570u, pool0, ptr2, sz2, 0x03c1febcu);

    u8* const pool1 = callPtr(0x03c1e3a8u);
    callVoid(0x03c1d570u, pool1, ptr3, sz2, 0x03c206ccu);

    u8* const pool2 = callPtr(0x03c20a08u);
    callVoid(0x03c1d570u, pool2, ptr4, sz2, 0x03c20a60u);

#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(0x1047f1d0u) = readU32(cfg + 0x0cu);
    *botw::guest_to_host<u8>(0x1047f1dfu) = 1u;
#endif
}

u32 readWaveTrackHeader_03c34894(u8* self, u8* outInfo, const u8* itemName) {
    u8* const hdr = callPtr(0x03c34504u, readPtr(self + 0x04u), itemName);
    u8* const track = callPtr(0x03c344ecu, hdr);

    writeF32(outInfo + 0x00u, callF32(0x03c34554u, track));
    writeU8(outInfo + 0x09u, static_cast<u8>(callU32(0x03c345bcu, track)));
    writeU8(outInfo + 0x0au, static_cast<u8>(callU32(0x03c345dcu, track)));

    u8* const subPtr = callPtr(0x03c34600u, track, outInfo + 0x0bu, outInfo + 0x0cu, 3u);
    const u8* const subVal = callPtr(0x03c346c8u, subPtr);
    writeU32(outInfo + 0x04u, readU32(subVal + 0x00u));
    writeU8(outInfo + 0x08u, readU8(subVal + 0x04u));

    if (callU32(0x03c3473cu, self) == 0u) {
        writeU8(outInfo + 0x0fu, 0x40u);
        writeU8(outInfo + 0x10u, 0u);
        writeU8(outInfo + 0x11u, 0u);
    } else {
        writeU8(outInfo + 0x0fu, static_cast<u8>(callU32(0x03c3475cu, track)));
        writeU8(outInfo + 0x10u, static_cast<u8>(callU32(0x03c347c4u, track)));
        writeU8(outInfo + 0x11u, static_cast<u8>(callU32(0x03c3482cu, track)));
    }
    return 1u;
}

f32 calcWaveSinApprox_03c359c4(f32 angle) {
    const f32 scaled = angle * readGuestF32(0x103dc2d4u);
    const f32 limit = readGuestF32(0x103dc2d8u);
    u32 idxBits = 0u;
    if (scaled < limit) {
        idxBits = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled)));
    } else {
        idxBits = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled - limit))) + 0x80000000u;
    }
    const f32 frac = uint32ToF32ViaBias(idxBits & 0x00ffffffu, 0x103dc070u);
    const u32 tableOff = (idxBits >> 20) & 0xff0u;
    const f32 slope = readGuestF32(0x103d3794u + tableOff + 4u);
    const f32 base = readGuestF32(0x103d3794u + tableOff);
    return std::fmaf(slope * frac, readGuestF32(0x103dc2dcu), base);
}

u8* ctorXlinkStruct_03c1cea4(u8* self) {
    if (self != nullptr || (self = callPtr(0x0308e578u, 0xd4u), self != nullptr)) {
        writeU32(self + 0x00u, 0u);
        writeU32(self + 0x04u, 0u);
        callVoid(0x04217f6cu, self + 0x68u, 1u, 1u);
        callVoid(0x04217f6cu, self + 0x8cu, 1u, 1u);
        callVoid(0x04217f6cu, self + 0xb0u, 1u, 1u);
        for (u32 off = 0x08u; off <= 0x64u; off += 4u) {
            writeU32(self + off, 0u);
        }
    }
    return self;
}

void initRingBuffers_03c1cf88(u8* self, u8* baseBuf) {
    writeU32(self + 0x0cu, toGuestAddr(baseBuf + 0x240u));
    writeU32(self + 0x10u, toGuestAddr(baseBuf + 0x480u));
    writeU32(self + 0x14u, toGuestAddr(baseBuf + 0x6c0u));
    writeU32(self + 0x18u, toGuestAddr(baseBuf + 0x900u));
    writeU32(self + 0x1cu, toGuestAddr(baseBuf + 0xb40u));
    writeU32(self + 0x28u, toGuestAddr(baseBuf + 0xd80u));
    writeU32(self + 0x08u, toGuestAddr(baseBuf));
    writeU32(self + 0x2cu, toGuestAddr(baseBuf + 0xfc0u));
    writeU32(self + 0x20u, 0x90u);
    writeU32(self + 0x30u, toGuestAddr(baseBuf + 0x1200u));
    writeU32(self + 0x64u, 4u);
    writeU32(self + 0x34u, toGuestAddr(baseBuf + 0x1440u));
    writeU32(self + 0x24u, 6u);
    writeU32(self + 0x48u, toGuestAddr(baseBuf + 0x1680u));
    writeU32(self + 0x44u, 4u);
    writeU32(self + 0x4cu, toGuestAddr(baseBuf + 0x18c0u));
    writeU32(self + 0x60u, 0x90u);
    writeU32(self + 0x50u, toGuestAddr(baseBuf + 0x1b00u));
    writeU32(self + 0x40u, 0x90u);
    writeU32(self + 0x54u, toGuestAddr(baseBuf + 0x1d40u));
    callVoid(0x04217fe8u, self + 0x68u);
    callVoid(0x04217fe8u, self + 0x8cu);
    callVoid(0x04217fe8u, self + 0xb0u);
    writeU32(self + 0x04u, 0u);
}

void enqueueDrawCommand_03c3a7d8(u8* self, const u8* cmdArg, const u8* rect) {
    u8* const cmdMgr = callPtr(0x03c14d70u);
    u8* const cmd = callPtr(0x03c14f18u, cmdMgr, 0x44u);
    if (cmd != nullptr) {
        writeU32(cmd + 0x04u, 0x30u);
        writeU32(cmd + 0x10u, toGuestAddr(self + 0x2b0u));
        writeU32(cmd + 0x14u, readU32(rect + 0x00u));
        writeU32(cmd + 0x18u, readU32(rect + 0x04u));
        writeU32(cmd + 0x1cu, readU32(rect + 0x08u));
        writeU32(cmd + 0x20u, readU32(rect + 0x0cu));
        writeU32(cmd + 0x24u, readU32(rect + 0x10u));
        writeU32(cmd + 0x28u, readU32(rect + 0x14u));
        writeU32(cmd + 0x30u, readU32(cmdArg + 0x04u));
        writeU32(cmd + 0x2cu, readU32(cmdArg + 0x00u));
        writeU32(cmd + 0x34u, readU32(cmdArg + 0x0cu));
        const u8* const pairPtr = readPtr(cmdArg + 0x08u);
        writeU32(cmd + 0x38u, readU32(pairPtr + 0x00u));
        writeU32(cmd + 0x3cu, readU32(pairPtr + 0x04u));
        writeU32(cmd + 0x40u, readU32(rect + 0x00u));
        callVoid(0x03c15034u, cmdMgr);
    }
}

void writeAdobeApp14Marker_03c742fc(u8* writer) {
    callVoid(0x03c73ac0u, writer, 0xeeu);
    callVoid(0x03c73b08u, writer, 0x0eu);
    callVoid(0x03c73a40u, writer, 0x41u);
    callVoid(0x03c73a40u, writer, 0x64u);
    callVoid(0x03c73a40u, writer, 0x6fu);
    callVoid(0x03c73a40u, writer, 0x62u);
    callVoid(0x03c73a40u, writer, 0x65u);
    callVoid(0x03c73b08u, writer, 100u);
    callVoid(0x03c73b08u, writer, 0u);
    callVoid(0x03c73b08u, writer, 0u);

    const u32 colorMode = readU32(writer + 0x50u);
    if (colorMode == 3u) {
        callVoid(0x03c73a40u, writer, 1u);
    } else {
        const u32 transformCode = (colorMode == 5u) ? 2u : 0u;
        callVoid(0x03c73a40u, writer, transformCode);
    }
}

f32 calcInterpolatedGain_03c25024(const u8* self) {
    f32 gainA = readF32(self + 0x24u);
    const s32 curA = readS32(self + 0x2cu);
    const s32 durA = readS32(self + 0x28u);
    if (curA < durA) {
        const f32 startA = readF32(self + 0x20u);
        const f32 curAF = int32ToF32ViaBias(curA, 0x103dab90u);
        const f32 durAF = int32ToF32ViaBias(durA, 0x103dab90u);
        gainA = startA + ((gainA - startA) * curAF) / durAF;
    }

    f32 gainB = readF32(self + 0x34u);
    const s32 curB = readS32(self + 0x3cu);
    const s32 durB = readS32(self + 0x38u);
    if (curB < durB) {
        const f32 startB = readF32(self + 0x30u);
        const f32 curBF = int32ToF32ViaBias(curB, 0x103dab90u);
        const f32 durBF = int32ToF32ViaBias(durB, 0x103dab90u);
        gainB = startB + ((gainB - startB) * curBF) / durBF;
    }

    return gainA * gainB;
}

f32 calcTargetDistanceRatio_0284c004(u8* self) {
    botw::GuestLocal<std::array<u8, 24>> vecBuf;
    u8* const srcVec = vecBuf.ptr()->data() + 0x00u;
    u8* const dstPos = vecBuf.ptr()->data() + 0x0cu;

    callVoid(0x02510ef4u, self, dstPos);

    const u8* const actor = readPtr(self + 0x00u);
    writeF32(srcVec + 0x00u, readF32(actor + 0x204u));
    writeF32(srcVec + 0x04u, readF32(actor + 0x214u));
    writeF32(srcVec + 0x08u, readF32(actor + 0x224u));

    const f32 dist = callF32(0x03c6fd44u, srcVec, dstPos);
    const f32 minDist = readF32(readPtr(self + 0x6cu));
    const f32 maxDist = readF32(readPtr(self + 0x70u));
    f32 ratio = (dist - minDist) / (maxDist - minDist);

    const f32 minClamp = readGuestF32(0x10145044u);
    const f32 maxClamp = readGuestF32(0x10145084u);
    if (ratio < minClamp) {
        ratio = minClamp;
    } else if (ratio > maxClamp) {
        ratio = maxClamp;
    }

    return readF32(readPtr(self + 0x74u)) * (maxClamp - ratio);
}

void registerDebugReportEntries_029ea398(u8* self, u8* param) {
    u8* const mgr = readGuestPtr(0x1046d5b0u);
    if (mgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u8* const str = strBuf.ptr()->data();

    writeU32(str + 0x00u, 0x10184c38u);
    writeU32(str + 0x04u, 0x10263910u);
    const u32 val = callU32(0x029e9464u, self);
    callVoid(0x029e9de8u, self, param, str, val);

    writeU32(str + 0x00u, 0x10184c0cu);
    writeU32(str + 0x04u, 0x10263910u);
    callVoid(0x029e9de8u, self, param, str, 0u);

    u8* const key = callPtr(0x029e93d0u);
    writeU32(str + 0x00u, 0x10184c24u);
    writeU32(str + 0x04u, 0x10263910u);
    callVoid(0x0320400cu, mgr, key, str);
}

void destroyXlinkUiController_02a3a87c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x04u, 0x10189138u);
    writeU32(self + 0x00u, 0x10189190u);
    writeU32(self + 0x08u, 0x10189150u);
    writeU32(self + 0x0cu, 0x10189180u);
    writeU32(readGuestPtr(0x1046cd00u) + 0x94u, 0u);

    callVoid(0x036267e8u, self + 0x2fc8u, 2u);
    callVoid(0x0378da14u, self + 0x2fbcu);
    callVoid(0x0420cd64u, self + 0x3cu, 0x10u, 0x2f0u, 0x02a3dc90u, 0u, 0u);
    writeU32(self + 0x04u, 0x10188e60u);

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void updateActionTimerAndEffect_022c158c(u8* self) {
    if (readF32(readPtr(self + 0x18u)) < readGuestF32(0x10074750u)) {
        callVoid(0x022c0e28u, self);
    }

    const f32 val = callF32(0x022c1408u, self);
    writeF32(self + 0x2cu, val);
    writeF32(self + 0x30u, val);
    callVoid(0x03793fccu, self + 0x2cu);

    u8* const eff = callPtr(0x037966a8u, readPtr(self + 0x00u));
    if (eff != nullptr) {
        callVoid(0x0344a2b8u, readGuestF32(0x100747e0u), eff);
        callVoid(0x03448b44u, readF32(self + 0x2cu) * readGuestF32(0x100747d0u), eff);
        callVoid(0x02b63230u, eff, self + 0x5cu);
        callVoid(0x0344e840u, readF32(readPtr(self + 0x14u)), eff);
        callVoid(0x0344a3e8u, eff, 1u);
    }
}

void initActorBodyParts_02475d94(u8* self) {
    const u32 flags = readU32(self + 0xea4u);
    if (((flags >> 16) & 1u) != 1u) {
        writeU32(self + 0xea4u, flags | 0x10000u);

        botw::GuestLocal<std::array<u8, 560>> buf;
        u8* const strA = buf.ptr()->data() + 0u;
        u8* const strB = buf.ptr()->data() + 280u;

        callVoid(0x031cf5fcu, strA, guestPtr(0x100bf6fcu), guestPtr(0x100bf6e4u),
                 guestPtr(0x100bf6e0u));
        callVoid(0x02b272a0u, self + 0x1344u, self, strA);
        callVoid(0x02b27414u, self + 0x1344u);

        callVoid(0x031cf5fcu, strB, guestPtr(0x100bf6f0u), guestPtr(0x100bf6f0u),
                 guestPtr(0x100bf6e0u));
        callVoid(0x02b272a0u, self + 0x14b8u, self, strB);
        callVoid(0x02b27414u, self + 0x14b8u);

        callVoid(0x031cf8d0u, strB, 2u);
        callVoid(0x031cf8d0u, strA, 2u);
    }
}

void updateEnvFogColor_03b5beb4(u8* self, u8* drawArg, const u8* fogCfg, u8* outArg) {
    const u8* const cfg = readPtr(readPtr(self + 0x188u) + 0x124u);
    const f32 diff = readF32(self + 0x48u) - readF32(fogCfg + 0x0cu);

    botw::GuestLocal<std::array<u8, 12>> colorBuf;
    u8* const color = colorBuf.ptr()->data();

    if (readU32(cfg + 0x3cu) == 0u) {
        writeU32(color + 0x00u, readU32(cfg + 0x04u));
        writeU32(color + 0x04u, readU32(cfg + 0x08u));
        writeU32(color + 0x08u, readU32(cfg + 0x0cu));
        callVoid(0x03b73144u, self, drawArg, fogCfg, outArg, color);
    } else {
        const f32 timeParam =
            int32ToF32ViaBias(readS32(readPtr(self + 0x10cu) + 0x8b8u), 0x103a5698u);
        callVoid(0x03b5b8f8u, diff, timeParam, color, self, cfg + 0x3cu);
        callVoid(0x03b73144u, self, drawArg, fogCfg, outArg, color);
    }
}

void setupShaderSampler_03b4b1f4(u8* self, u8* sampler) {
    botw::GuestLocal<std::array<u8, 16>> strBuf;
    u8* const strA = strBuf.ptr()->data() + 0x00u;
    u8* const strB = strBuf.ptr()->data() + 0x08u;

    writeU32(strB + 0x00u, 0x103a3ff4u);
    writeU32(strB + 0x04u, 0x10263910u);
    const s32 idx = static_cast<s32>(callU32(0x03a7dc28u, self, strB));

    u8* slot = nullptr;
    if (idx >= 0 && static_cast<u32>(idx) < readU32(self + 0x1cu)) {
        slot = readPtr(self + 0x20u) + static_cast<u32>(idx) * 0xacu;
    }

    callVoid(0x03a7b7e8u, slot, 2u, sampler);

    writeU32(strA + 0x00u, 0x103a4004u);
    writeU32(strA + 0x04u, 0x10263910u);
    callVoid(0x03a7b9bcu, slot, 0u, strA);

    writeU32(strA + 0x00u, 0x103a400cu);
    writeU32(strA + 0x04u, 0x10263910u);
    callVoid(0x03a7b9bcu, slot, 1u, strA);
}

u8* initAglShaderUniform_03aea8c8(u8* self, u32 tag, u8 flag, u32 vtblAddr, u32 mode, u8 enabled,
                                  u8* shaderProgram) {
    if (self != nullptr || (self = callPtr(0x0308e578u, 0x2cu), self != nullptr)) {
        writeU32(self + 0x28u, tag);
        writeU8(self + 0x24u, enabled);
        writeU32(self + 0x20u, 0u);
        writeU32(self + 0x00u, 0xffffffffu);
        writeU32(self + 0x14u, 0u);
        writeU32(self + 0x0cu, mode);
        writeU32(self + 0x10u, toGuestAddr(shaderProgram));
        writeU32(self + 0x04u, vtblAddr);
        writeU32(self + 0x1cu, 0u);
        writeU8(self + 0x08u, flag);
        writeU32(self + 0x18u, 0u);
        writeU32(self + 0x14u, readU32(shaderProgram + 0x5cu));
        writeU32(self + 0x18u, callU32(0x03ae4aa0u, shaderProgram));
        writeU32(self + 0x1cu, callU32(0x03ae4aecu, readPtr(self + 0x10u)));

        u8* const owner = readPtr(self + 0x10u);
        writeU32(self + 0x20u, toGuestAddr(owner + 0x30u));

        const u8 mask = static_cast<u8>(((readU16(owner + 0x50u) >> 2u) & 1u) ^ 1u);
        writeU8(self + 0x24u, readU8(self + 0x24u) & mask);
    }
    return self;
}

void uploadUniformBlockVec4_03b24f18(const u8* self, u8* ubo, u32 index) {
    botw::GuestLocal<std::array<u8, 16>> vecBuf;
    u8* const vec = vecBuf.ptr()->data();

    writeU32(vec + 0x00u, readU32(self + 0x0cu));
    writeU32(vec + 0x04u, readU32(self + 0x10u));
    writeU32(vec + 0x08u, readU32(self + 0x14u));
    writeU32(vec + 0x0cu, readU32(self + 0x1cu));
    callVoid(0x03a83f6cu, ubo, readPtr(ubo + 0x04u) + readU32(ubo + 0x0cu) * index, 0u, vec, 0u,
             1u);

    const f32 doubled = readF32(self + 0x18u) + readF32(self + 0x18u);
    const u32 fill = readGuestU32(0x10372738u);
    writeF32(vec + 0x00u, doubled);
    writeU32(vec + 0x04u, fill);
    writeU32(vec + 0x08u, fill);
    writeU32(vec + 0x0cu, fill);
    callVoid(0x03a83f6cu, ubo, readPtr(ubo + 0x04u) + readU32(ubo + 0x0cu) * index, 1u, vec, 0u,
             1u);
}

void swapRenderBufferIndices_03b56900(u8* self, s32 mode) {
    const s32 cur = readS32(self + 0x2cu);
    s32 next = 0;
    if (mode == 2) {
        next = 1 - cur;
    } else if (cur == 2) {
        next = 0;
    } else {
        next = cur + 1;
    }

    writeS32(self + 0x2cu, next);
    const u32 selfAddr = toGuestAddr(self);
    const u32 byteOff = static_cast<u32>(next) << 2u;
    writeU32(self + 0x144u, readU32(guestPtr(selfAddr + 0x14cu + byteOff)));
    writeU32(self + 0x148u, readU32(guestPtr(selfAddr + 0x150u - byteOff)));

    if (readU8(self + 0x520u) == 0u) {
        return;
    }

    const u32 byteOff2 = readU32(self + 0x2cu) << 2u;
    writeU32(self + 0x158u, readU32(guestPtr(selfAddr + 0x160u + byteOff2)));
    writeU32(self + 0x15cu, readU32(guestPtr(selfAddr + 0x164u - byteOff2)));
}

void drawPassWithDepthState_03b25df0(u8* self, u8* drawCtx, u32 passIdx) {
    const u32 flags = readU32(self + 0x04u);
    if ((flags & 1u) != 0u && ((flags >> 2u) & 1u) == 1u) {
        botw::GuestLocal<std::array<u8, 160>> stateBuf;
        u8* const state = stateBuf.ptr()->data();

        callVoid(0x030c0928u, state);

        const u32 w6c = (readU32(state + 0x6cu) & 0xfffffff0u) | 0xffu;
        writeU32(state + 0x6cu, w6c);

        const u32 w18 = readU32(state + 0x18u);
        const u32 w18New = (w18 & 0xffff008fu) | ((w6c == 0u ? 0x10u : 0u) & 0x70u);
        writeU32(state + 0x18u, w18New);

        writeU8(state + 0x94u, 1u);

        const u32 w04 = (readU32(state + 0x04u) | 2u) & 0xfffffffbu;
        writeU32(state + 0x04u, w04);

        callVoid(0x030c0a80u, state, drawCtx);
        callVoid(0x03b25b04u, self, drawCtx, passIdx, 0u);
    }
}

} // namespace xlink2

BOTW_EXPORT(0x03c082bc, &xlink2::buildTransformMatrixA_03c082bc);
BOTW_EXPORT(0x03c9cf4c, &xlink2::readStreamU32x3Array_03c9cf4c);
BOTW_EXPORT(0x03c1a9d4, &xlink2::querySoundTrackInfo_03c1a9d4);
BOTW_EXPORT(0x03ccb998, &xlink2::transformBlock6_03ccb998);
BOTW_EXPORT(0x03c20a78, &xlink2::initSoundHeapTables_03c20a78);
BOTW_EXPORT(0x03c34894, &xlink2::readWaveTrackHeader_03c34894);
BOTW_EXPORT(0x03c359c4, &xlink2::calcWaveSinApprox_03c359c4);
BOTW_EXPORT(0x03c1cea4, &xlink2::ctorXlinkStruct_03c1cea4);
BOTW_EXPORT(0x03cc0e64, &xlink2::readStreamU32x2Array_03cc0e64);
BOTW_EXPORT(0x03c3a7d8, &xlink2::enqueueDrawCommand_03c3a7d8);
BOTW_EXPORT(0x03c1cf88, &xlink2::initRingBuffers_03c1cf88);
BOTW_EXPORT(0x03c742fc, &xlink2::writeAdobeApp14Marker_03c742fc);
BOTW_EXPORT(0x03c25024, &xlink2::calcInterpolatedGain_03c25024);
BOTW_EXPORT(0x0284c004, &xlink2::calcTargetDistanceRatio_0284c004);
BOTW_EXPORT(0x029ea398, &xlink2::registerDebugReportEntries_029ea398);
BOTW_EXPORT(0x02a3a87c, &xlink2::destroyXlinkUiController_02a3a87c);
BOTW_EXPORT(0x022c158c, &xlink2::updateActionTimerAndEffect_022c158c);
BOTW_EXPORT(0x02475d94, &xlink2::initActorBodyParts_02475d94);
BOTW_EXPORT(0x03b5beb4, &xlink2::updateEnvFogColor_03b5beb4);
BOTW_EXPORT(0x03b4b1f4, &xlink2::setupShaderSampler_03b4b1f4);
BOTW_EXPORT(0x03aea8c8, &xlink2::initAglShaderUniform_03aea8c8);
BOTW_EXPORT(0x03b24f18, &xlink2::uploadUniformBlockVec4_03b24f18);
BOTW_EXPORT(0x03b56900, &xlink2::swapRenderBufferIndices_03b56900);
BOTW_EXPORT(0x03b25df0, &xlink2::drawPassWithDepthState_03b25df0);
