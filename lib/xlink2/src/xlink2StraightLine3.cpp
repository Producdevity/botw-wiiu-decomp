#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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
    return static_cast<s16>(static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p)));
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

[[maybe_unused]] inline s32 lookupInterpolatedInt(f32 value, u32 scaleAddr, u32 biasAddr,
                                                  u32 tableAddr, u32 thresholdAddr) {
    const f32 scaled = value * readGuestF32(scaleAddr);
    const s32 idx = ppcFctiwz(static_cast<f64>(scaled));
    const f32 idxFloat = int32ToF32ViaBias(idx, biasAddr);
    const f32 frac = scaled - idxFloat;
    const u32 entryAddr = tableAddr + static_cast<u32>(idx) * 8u;
    const f32 delta = readGuestF32(entryAddr + 0x04u) * frac;
    const f32 threshold = readGuestF32(thresholdAddr);
    const s32 base = static_cast<s32>(readGuestU32(entryAddr));
    if (delta < threshold) {
        return base + ppcFctiwz(static_cast<f64>(delta));
    }
    return base + ppcFctiwz(static_cast<f64>(delta - threshold)) + static_cast<s32>(0x80000000u);
}

[[maybe_unused]] inline void initBufferedFixedSafeString(u8* strObj, u8* charBuf, u32 bufSize,
                                                         u32 derivedVtbl) {
    writeU32(strObj + 0x00u, toGuestAddr(charBuf));
    writeU32(strObj + 0x04u, 0x10263950u);
    writeU32(strObj + 0x08u, bufSize);
    callVoid(0x030b0fbcu, strObj);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(0x10263a00u));
    writeU32(strObj + 0x04u, derivedVtbl);
}

[[maybe_unused]] inline void initActorPoseParamBlock(u8* dst, const u8* src, u32 vtblAddr,
                                                     u32 floatZeroAddr, u32 floatOneAddr) {
    const u32 zeroVal = readGuestU32(floatZeroAddr);
    const u32 oneVal = readGuestU32(floatOneAddr);
    writeU32(dst + 0x00u, 0xffffffffu);
    writeU32(dst + 0x04u, 0u);
    writeU32(dst + 0x08u, zeroVal);
    writeU32(dst + 0x0cu, zeroVal);
    writeU32(dst + 0x10u, zeroVal);
    writeU32(dst + 0x14u, zeroVal);
    writeU32(dst + 0x18u, zeroVal);
    writeU32(dst + 0x1cu, zeroVal);
    callVoid(0x0378dca0u, dst + 0x20u);
    writeU32(dst + 0x3cu, 0u);
    writeU32(dst + 0x00u, 5u);
    writeU32(dst + 0x2cu, oneVal);
    writeU32(dst + 0x30u, oneVal);
    writeU32(dst + 0x34u, 0xffffffffu);
    writeU8(dst + 0x38u, 0u);
    callVoid(0x0294caa0u, vtblAddr, src, dst);
    callVoid(0x0378da14u, dst + 0x20u);
}

[[maybe_unused]] inline void decodeThreeChannelTable(u8* outTracks, const u8* data) {
    botw::GuestLocal<std::array<u8, 12>> viewBuf;
    u8* const view = viewBuf.ptr()->data();

    const u32 len0 = static_cast<u32>(readU16(data + 0x08u));
    u8* const span0 = callPtr(0x03a38c34u, view, len0 >> 1u, data + 0x0au);
    callVoid(0x03a38d9cu, outTracks + 0x00u, span0);

    const u32 off1 = len0 + 4u;
    const u32 len1 = static_cast<u32>(readU16(data + 0x08u + len0 + 2u));
    u8* const span1 = callPtr(0x03a38c34u, view, len1 >> 1u, data + 0x08u + off1);
    callVoid(0x03a38d9cu, outTracks + 0x08u, span1);

    const u32 off2 = off1 + len1;
    const u32 len2 = static_cast<u32>(readU16(data + 0x08u + off2));
    u8* const span2 = callPtr(0x03a38c34u, view, len2 >> 1u, data + 0x08u + off2 + 2u);
    callVoid(0x03a38d9cu, outTracks + 0x10u, span2);
}

[[maybe_unused]] inline void updateHsvChannel(u8* self, u32 colorOff, u32 targetOff,
                                              bool writeSecondWord, bool hasAlphaArg) {
    botw::GuestLocal<std::array<u8, 28>> workBuf;
    u8* const packedColor = workBuf.ptr()->data() + 0x00u;
    u8* const tempColor = workBuf.ptr()->data() + 0x04u;
    u8* const hsvVec = workBuf.ptr()->data() + 0x0cu;

    callVoid(0x03017034u, hsvVec);
    callVoid(0x03017148u, hsvVec);

    const f32 h = readF32(hsvVec + 0x00u);
    const f32 s = readF32(hsvVec + 0x04u);
    const f32 v = readF32(hsvVec + 0x08u);
    const f32 a = hasAlphaArg ? readF32(hsvVec + 0x0cu) : readGuestF32(0x102522fcu);

    writeU32(packedColor, 0x000000ffu);
    callVoid(0x030bfa3cu, packedColor, h, s, v, a);

    writeU32(tempColor, readU32(packedColor));
    const f32 step = readGuestF32(0x10252344u) / readGuestF32(0x1046b4c4u);
    callVoid(0x030bfd20u, self + colorOff, tempColor, step);

    u8* const target = readPtr(self + targetOff);
    if (target != nullptr) {
        const u32 val = readU32(self + colorOff);
        writeU32(writeSecondWord ? (target + 0x04u) : target, val);
    }
}

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    u8 pad[2];
    botw::be<u32> overflow_arg_area;
    botw::be<u32> reg_save_area;
};

} // namespace

namespace xlink2 {

u8* constructSoundParamArray_03c0e9e4(u8* self) {
    if (self != nullptr || (self = callPtr(0x0308e578u, 0x34u), self != nullptr)) {
        callVoid(0x0420cbd8u, self, 2u, 4u, 0x03c0f284u);
        const u32 zeroVal = readGuestU32(0x103d47a8u);
        const u32 oneVal = readGuestU32(0x103d47acu);
        writeU32(self + 0x2cu, 0u);
        writeU32(self + 0x20u, zeroVal);
        writeU32(self + 0x24u, zeroVal);
        writeU8(self + 0x30u, 0u);
        writeU32(self + 0x28u, 0u);
        writeU32(self + 0x08u, 0u);
        writeU32(self + 0x00u, 0xffffffffu);
        writeU32(self + 0x04u, 0xffffffffu);
        writeU32(self + 0x10u, oneVal);
        writeU32(self + 0x1cu, zeroVal);
        writeU32(self + 0x0cu, oneVal);
        writeU32(self + 0x18u, zeroVal);
        writeU32(self + 0x14u, zeroVal);
        writeU8(self + 0x31u, 0xffu);
    }
    return self;
}

void writeJfifHeader_03c74230(u8* encoder) {
    callVoid(0x03c73ac0u, encoder, 0xe0u);
    callVoid(0x03c73b08u, encoder, 0x10u);
    callVoid(0x03c73a40u, encoder, 0x4au);
    callVoid(0x03c73a40u, encoder, 0x46u);
    callVoid(0x03c73a40u, encoder, 0x49u);
    callVoid(0x03c73a40u, encoder, 0x46u);
    callVoid(0x03c73a40u, encoder, 0x00u);
    callVoid(0x03c73a40u, encoder, readU8(encoder + 0xf8u));
    callVoid(0x03c73a40u, encoder, readU8(encoder + 0xf9u));
    callVoid(0x03c73a40u, encoder, readU8(encoder + 0xfau));
    callVoid(0x03c73b08u, encoder, readU16(encoder + 0xfcu));
    callVoid(0x03c73b08u, encoder, readU16(encoder + 0xfeu));
    callVoid(0x03c73a40u, encoder, 0x00u);
    callVoid(0x03c73a40u, encoder, 0x00u);
}

void reportFormattedLog_03c0e828(u32 tagA, u32 tagB, u8* streamCtx) {
    botw::GuestLocal<GuestVaList> vaList;
    vaList->gpr = 3u;
    vaList->fpr = 0u;
    callVoid(0x03c0e7a0u, guestPtr(0x103d334cu), tagA, tagB);
    callVoid(0x03c0e740u, streamCtx, vaList.ptr());
    callVoid(0x03c0e7a0u, guestPtr(0x103d3348u));
    callVoid(0x03c0e744u);
}

void dispatchSoundCommand_03c3d4ac(u8* self) {
    u8* const queue = callPtr(0x03c1f97cu);
    u8* const cmd = callPtr(0x03c14f18u, queue, 0x5cu);
    writeU32(cmd + 0x04u, 0x36u);

    const s32 mode = readS32(self + 0x1cu);
    u32 ok = 0u;
    if (mode == 0) {
        ok = callU32(0x03c3d038u, self, cmd);
    } else if (mode == 1) {
        ok = callU32(0x03c3d2d8u, self, cmd);
    }

    writeU8(cmd + 0x14u, static_cast<u8>(ok & 0xffu));
    callVoid(0x03c15034u, queue, cmd);
    callVoid(0x03c1510cu, queue, 1u);
}

void formatBoundedString_03c55760(u8* dst, u32 dstSize, u32 maxLen, const u8* fmt) {
    botw::GuestLocal<GuestVaList> vaList;
    vaList->gpr = 4u;
    vaList->fpr = 0u;

    u32 cap = maxLen + 1u;
    if (dstSize < cap) {
        cap = dstSize;
    }

    callVoid(0x0420e2c8u, dst, cap, fmt, vaList.ptr());
    writeU8(guestPtr(toGuestAddr(dst) + dstSize - 1u), 0u);
}

u32 lookupSequenceTrack_03c1c4b4(u8* self, u8* bankData, s32 trackIdx, u32 outInfo) {
    if (callU32(0x03c19088u, readPtr(self + 0x04u)) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> scopeBuf;
    u8* const scope = scopeBuf.ptr()->data();
    callVoid(0x03c3c470u, scope);
    const u32 result = callU32(0x03c3c4e8u, scope, bankData + 0x26cu + trackIdx * 12,
                               bankData + 0x22cu + trackIdx * 16, outInfo);
    callVoid(0x03c3c49cu, scope, 2u);
    return result;
}

u8* constructSoundDeviceManager_03c21774(u8* self) {
    if (self != nullptr || (self = callPtr(0x0308e578u, 0x4dcu), self != nullptr)) {
        callVoid(0x0420cbd8u, self, 2u, 0x1b4u, 0x03c21710u);
        writeU8(self + 0x374u, 0u);
        writeU8(self + 0x376u, 0u);
        writeU32(self + 0x368u, 0u);
        writeU16(self + 0x380u, 0u);
        writeU32(self + 0x36cu, 0u);
        writeU8(self + 0x377u, 0u);
        writeU8(self + 0x375u, 0u);
        callVoid(0x0420cbd8u, self + 0x3b0u, 2u, 0x18u, 0x03c2d99cu);
        callVoid(0x0420cbd8u, self + 0x3f8u, 2u, 0x50u, 0x03c2de50u);
        writeU32(self + 0x4d4u, 0u);
        writeU32(self + 0x4d8u, 0u);
        writeU32(self + 0x4d0u, 0u);
    }
    return self;
}

void initStreamChannelInfo_03c41008(u8* self, const u8* fmtInfo, const u8* streamMeta) {
    writeU32(self + 0x1a0u, readU32(fmtInfo + 0x00u));
    writeU32(self + 0x1a4u, readU32(fmtInfo + 0x04u));
    writeU32(self + 0x1a8u, readU32(fmtInfo + 0x08u));

    u32 sampleCount = readU32(fmtInfo + 0x10u);
    if (sampleCount == 0u) {
        sampleCount = readU32(fmtInfo + 0x0cu) / 3u;
    }
    writeU32(self + 0x1acu, sampleCount);
    writeU32(self + 0x1d8u, readU32(fmtInfo + 0x14u));

    writeU32(self + 0x1f8u, readU32(streamMeta + 0x00u));
    writeU32(self + 0x1fcu, readU32(streamMeta + 0x04u));
    writeU32(self + 0x200u, readU32(streamMeta + 0x08u));
    writeU32(self + 0x204u, readU32(streamMeta + 0x0cu));
    writeU32(self + 0x208u, readU32(streamMeta + 0x10u));
    writeU8(self + 0x1dcu, 1u);
    writeU32(self + 0x20cu, readU32(streamMeta + 0x14u));

    u8* const mgr = callPtr(0x03c17f78u);
    callVoid(0x03c2cbe0u, mgr, self + 0x184u);
    writeU8(self + 0x1deu, 1u);
}

void submitEmitterRenderState_03c4ca78(u32 unusedCtx, u8* target, const u8* src) {
    (void)unusedCtx;
    botw::GuestLocal<std::array<u8, 84>> stateBuf;
    u8* const dst = stateBuf.ptr()->data();

    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
    writeU32(dst + 0x0cu, readU32(src + 0x0cu));
    writeU32(dst + 0x10u, readU32(src + 0x10u));
    writeU32(dst + 0x14u, readU32(src + 0x14u));
    writeU32(dst + 0x18u, readU32(src + 0x18u));
    writeU32(dst + 0x1cu, readU32(src + 0x1cu));
    writeU32(dst + 0x20u, readU32(src + 0x10u));
    writeU32(dst + 0x24u, readU32(src + 0x14u));
    writeU32(dst + 0x28u, readU32(src + 0x18u));
    writeU32(dst + 0x2cu, readU32(src + 0x2cu));
    writeU32(dst + 0x30u, readU32(src + 0x30u));
    writeU32(dst + 0x34u, readU32(src + 0x34u));
    writeU32(dst + 0x38u, readU32(src + 0x38u));
    writeU32(dst + 0x3cu, readU32(src + 0x3cu));
    writeU32(dst + 0x40u, readU32(src + 0x30u));
    writeU32(dst + 0x44u, readU32(src + 0x34u));
    writeU32(dst + 0x48u, readU32(src + 0x38u));
    writeU32(dst + 0x4cu, readU32(src + 0x4cu));
    writeU32(dst + 0x50u, readU32(src + 0x50u) & 0xfffffffeu);

    callVoid(0x0421a3a8u, target, dst);
}

void setupDecoderSubbandState_03cd7c50(u8* dec, u8* band, s32 limit, s32 bandIdx) {
    const s32 wordOff = bandIdx * 4;
    writeU32(dec + 0x17378u + wordOff, 1u);
    callVoid(0x03cd7a20u, dec, band + 0xbcu, readU32(dec + 0x124c4u));

    const s32 maxVal = readS32(dec + 0x124e8u + wordOff);
    writeS32(dec + 0x124d0u + wordOff, (limit << 5) < maxVal ? (limit << 5) : maxVal);

    const s32 valA = static_cast<s32>(readS8(dec + 0x17220u + bandIdx * 2));
    const s32 valB = static_cast<s32>(readS8(dec + 0x17220u + bandIdx * 2 + 1));
    writeU32(band + 0xa4u, readU32(band + 0xe0u));
    writeS32(band + 0x9cu, valA);
    writeS32(band + 0xa0u, valB);
    writeS32(band + 0xa8u, valA * 2 - valB);
}

u8* allocAlignedSoundBlock_03c293d4(u8* pool, u32 size, u32 tagA, u32 tagB) {
    const u32 allocSize = ((size + 0xffu) & 0xffffff00u) + 0x100u;
    u8* const hdr = callPtr(0x04217964u, readPtr(pool + 0x00u), allocSize, 0x100u);
    if (hdr == nullptr) {
        return nullptr;
    }

    u8* const payload = hdr + 0x100u;
    writeU32(hdr + 0x0cu, size);
    writeU32(hdr + 0x04u, 0u);
    writeU32(hdr + 0x08u, toGuestAddr(payload));
    writeU32(hdr + 0x14u, tagB);
    writeU32(hdr + 0x10u, tagA);
    writeU32(hdr + 0x00u, 0u);
    callVoid(0x03c293a0u, readPtr(pool + 0x0cu), hdr);
    return payload;
}

void writeStereoPcmPairs_03c8ce94(u8* ctx, u8* chInfo, const u8* samples, const u8* outPlanes,
                                  s32 byteOffset) {
    const u8* const coeffs = readPtr(chInfo + 0x54u);
    const s32 s0 = static_cast<s32>(readS16(samples + 0x00u));
    const s32 s1 = static_cast<s32>(readS16(samples + 0x02u));
    const s32 s8 = static_cast<s32>(readS16(samples + 0x10u));
    const s32 s9 = static_cast<s32>(readS16(samples + 0x12u));

    const s32 c0 = readS32(coeffs + 0x00u);
    const s32 c1 = readS32(coeffs + 0x04u);
    const s32 c8 = readS32(coeffs + 0x20u);
    const s32 c9 = readS32(coeffs + 0x24u);

    const s32 base = s0 * c0 + 4;
    const s32 leftDiff = s8 * c8;
    const s32 sumA = base + leftDiff;
    const s32 sumB = base - leftDiff;
    const s32 termA = s1 * c1 + s9 * c9;
    const s32 termB = s1 * c1 - s9 * c9;

    const u8* const lut = readPtr(ctx + 0x154u) + 0x80u;
    u8* const plane0 = readPtr(outPlanes + 0x00u) + byteOffset;
    writeU8(plane0 + 0x00u, readU8(lut + ((static_cast<u32>(sumA + termA) >> 3u) & 0x3ffu)));
    writeU8(plane0 + 0x01u, readU8(lut + ((static_cast<u32>(sumA - termA) >> 3u) & 0x3ffu)));

    u8* const plane1 = readPtr(outPlanes + 0x04u) + byteOffset;
    writeU8(plane1 + 0x00u, readU8(lut + ((static_cast<u32>(sumB + termB) >> 3u) & 0x3ffu)));
    writeU8(plane1 + 0x01u, readU8(lut + ((static_cast<u32>(sumB - termB) >> 3u) & 0x3ffu)));
}

s32 lookupInterpolatedInt_03c0e930(f32 value) {
    return lookupInterpolatedInt(value, 0x103d3378u, 0x103d3380u, 0x103d3388u, 0x103d3790u);
}

u32 applyTransformState_03a7496c(u8* self, u8* xform, u32 param, s32 updateFlag) {
    if (updateFlag != 0) {
        callVoid(0x03a4d73cu, xform, param);
    }

    botw::GuestLocal<std::array<u8, 24>> localBuf;
    u8* const copyVec = localBuf.ptr()->data() + 0x00u;
    u8* const zeroVec = localBuf.ptr()->data() + 0x0cu;

    writeU32(copyVec + 0x00u, readU32(xform + 0x00u));
    writeU32(copyVec + 0x04u, readU32(xform + 0x04u));
    writeU32(copyVec + 0x08u, readU32(xform + 0x08u));
    callVoid(0x03a74610u, self, copyVec, param);

    if (callU32(0x03a748a4u) == 0u) {
        writeU32(zeroVec + 0x00u, 0u);
        writeU32(zeroVec + 0x04u, 0u);
        writeU32(zeroVec + 0x08u, 0u);
        callVoid(0x03a74610u, self, zeroVec, 0u);
        return 0u;
    }
    return 1u;
}

u8* constructResArchiveReader_03a53840(u8* self, u32 srcRes, u32 unusedArg, u32 paramA, u32 paramB,
                                       u32 paramC, u32 paramD, u32 vtblAddr) {
    (void)unusedArg;
    if (self != nullptr || (self = callPtr(0x0308e578u, 0x1cu), self != nullptr)) {
        writeU32(self + 0x00u, vtblAddr);
        writeU32(self + 0x08u, srcRes);
        writeU32(self + 0x04u, 0u);
        callVoid(0x03a53784u, self + 0x0cu);
        writeU32(self + 0x18u, 0u);
        writeU32(self + 0x14u, 0u);

        botw::GuestLocal<std::array<u8, 8>> keyStr;
        writeU32(keyStr.ptr()->data() + 0x00u, 0x1035eec0u);
        writeU32(keyStr.ptr()->data() + 0x04u, 0x10263910u);
        const u32 reader = callU32(0x030aa83cu, keyStr.ptr()->data(), paramC, paramD,
                                   readU32(self + 0x08u), paramA, 0u);
        writeU32(self + 0x04u, reader);
        callVoid(0x03a537e4u, self + 0x0cu, readU32(self + 0x08u), paramA, paramB);
    }
    return self;
}

void initDefaultMaterialColors_03a71e9c() {
    const u32 cA = readGuestU32(0x103615b8u);
    const u32 cB = readGuestU32(0x10360f10u);
    const u32 cC = readGuestU32(0x103615a0u);
    const u32 cD = readGuestU32(0x10362318u);
    const u32 cE = readGuestU32(0x10360f14u);
    const u32 cF = readGuestU32(0x103615bcu);
    const u32 cG = readGuestU32(0x1036231cu);

    writeGuestU32(0x105963d8u, cA);
    writeGuestU32(0x105963dcu, cB);
    writeGuestU32(0x105963e0u, cB);
    writeGuestU32(0x105963e4u, cC);
    writeGuestU32(0x105963e8u, cB);
    writeGuestU32(0x105963ecu, cD);
    writeGuestU32(0x105963f0u, cB);
    writeGuestU32(0x105963f4u, cE);
    writeGuestU32(0x105963f8u, cB);
    writeGuestU32(0x105963fcu, cB);
    writeGuestU32(0x10596400u, cA);
    writeGuestU32(0x10596404u, cC);
    writeGuestU32(0x10596408u, cB);
    writeGuestU32(0x1059640cu, cB);
    writeGuestU32(0x10596410u, cB);
    writeGuestU32(0x10596418u, cF);
    writeGuestU32(0x1059641cu, cB);
    writeGuestU32(0x10596420u, cB);
    writeGuestU32(0x10596424u, cF);
    writeGuestU32(0x10596428u, cB);
    writeGuestU32(0x1059642cu, cG);
    writeGuestU32(0x10596430u, cB);
    writeGuestU32(0x10596434u, cF);
    writeGuestU32(0x10596438u, cB);
    writeGuestU32(0x1059643cu, cB);
    writeGuestU32(0x10596440u, cF);
    writeGuestU32(0x10596444u, cF);
    writeGuestU32(0x10596448u, cB);
    writeGuestU32(0x1059644cu, cB);
    writeGuestU32(0x10596450u, cB);
    writeGuestU32(0x10596414u, cE);
    writeGuestU32(0x10596454u, cE);
}

void freeModelInstance_03a87010(u8* mgr, u8* model) {
    callVoid(0x030bb668u, mgr + 0x668u);
    callVoid(0x0308e808u, model + readS32(mgr + 0x1c0u));
    writeS32(mgr + 0x1bcu, readS32(mgr + 0x1bcu) - 1);
    callVoid(0x030bb69cu, mgr + 0x668u);

    if (readU32(model + 0x10cu) != 0u || readU32(model + 0x108u) != 0u) {
        callVoid(0x030bb668u, mgr + 0x62cu);
        callVoid(0x0308e808u, model + readS32(mgr + 0x1d0u));
        writeS32(mgr + 0x1ccu, readS32(mgr + 0x1ccu) - 1);
        callVoid(0x030bb69cu, mgr + 0x62cu);
    }

    callVoid(0x03a87004u, model);
    writeS32(mgr + 0x210u, readS32(mgr + 0x210u) - 1);
}

void enqueueDisplayListJob_039fd9dc(u8* self, u8* jobQueue) {
    callVoid(0x030df838u, self + 0x60e0u);
    callVoid(0x030df228u, self + 0x60e0u, 1u);
    writeU32(self + 0x6178u, 0u);
    writeU32(self + 0x6174u, 0u);
    callVoid(0x030df7e8u, self + 0x60e0u, self + 0x6164u);

    botw::GuestLocal<std::array<u8, 12>> jobArgs;
    u8* const argA = jobArgs.ptr()->data() + 0x00u;
    u8* const argB = jobArgs.ptr()->data() + 0x04u;
    u8* const argC = jobArgs.ptr()->data() + 0x08u;
    writeU32(argA, 7u);
    writeU32(argB, 0u);
    writeU32(argC, 0u);
    callVoid(0x030cb7dcu, jobQueue, guestPtr(0x10355800u), self + 0x60e0u, argA, argB, argC);
}

u32 updateShaderStageMask_03a3add0(u8* self, const u8* stageDesc, u8* outState, s32 skipFlag,
                                   u32 stageParam) {
    writeU32(outState + 0x04u, stageParam);
    if (skipFlag == 0) {
        u8 stageByte = 0xffu;
        if (readU8(stageDesc + 0x08u) != 0u) {
            stageByte = readU8(stageDesc + 0x09u);
        }
        writeU8(self + 0x35u, stageByte);

        u8* const target = readPtr(outState + 0x00u);
        const u32 word0 = readU32(target + 0x00u);
        const u32 word1 = readU32(target + 0x04u);
        const u32 low0 = callU32(0x03a3ac04u, self);
        const u32 low1 = callU32(0x03a3ac34u, self);
        writeU32(target + 0x00u, (word0 & 0xffffff00u) | (low0 & 0xffu));
        writeU32(target + 0x04u, (word1 & 0xffffff00u) | (low1 & 0xffu));
        writeU8(readPtr(outState + 0x00u) + 0x31u, readU8(self + 0x35u));
    }
    return 0u;
}

void bindCoreDrawBuffer_039d8290(u8* self, const u8* drawCtx) {
    const u32 coreId = callU32(0x04005070u);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    const u8* bufArray = readPtr(self + 0x4dcu);
    if (slotIdx < readU32(self + 0x4d8u)) {
        bufArray += slotIdx * 4u;
    }

    botw::GuestLocal<std::array<u8, 12>> localBuf;
    u8* const keyStr = localBuf.ptr()->data() + 0x00u;
    u8* const sizeVal = localBuf.ptr()->data() + 0x08u;
    writeU32(keyStr + 0x00u, 0x10352e18u);
    writeU32(keyStr + 0x04u, 0x10263910u);
    writeU32(sizeVal, 0x80u);
    callVoid(0x039bd64cu, readPtr(bufArray), readU32(drawCtx + 0x04u), keyStr, 0u, sizeVal, 0u, 6u,
             0u, 0u, 0xffffu);
}

void registerShaderArchivePairA_03a02920() {
    botw::GuestLocal<std::array<u8, 32>> strBuf;
    u8* const s0 = strBuf.ptr()->data() + 0x00u;
    u8* const s1 = strBuf.ptr()->data() + 0x08u;
    u8* const s2 = strBuf.ptr()->data() + 0x10u;
    u8* const s3 = strBuf.ptr()->data() + 0x18u;

    writeU32(s0 + 0x00u, 0x10356050u);
    writeU32(s0 + 0x04u, 0x10263910u);
    writeU32(s1 + 0x00u, 0x10356034u);
    writeU32(s1 + 0x04u, 0x10263910u);
    writeGuestU32(0x10595fe4u, callU32(0x03a91538u, s0, s1, 0x03a02f08u, 0u, 0x380u));

    writeU32(s2 + 0x00u, 0x10356078u);
    writeU32(s2 + 0x04u, 0x10263910u);
    writeU32(s3 + 0x00u, 0x10356060u);
    writeU32(s3 + 0x04u, 0x10263910u);
    writeGuestU32(0x10595fe8u, callU32(0x03a91538u, s2, s3, 0x03a02f40u, 0u, 0x1e4u));
}

void registerShaderArchivePairB_03a0f248() {
    botw::GuestLocal<std::array<u8, 32>> strBuf;
    u8* const s0 = strBuf.ptr()->data() + 0x00u;
    u8* const s1 = strBuf.ptr()->data() + 0x08u;
    u8* const s2 = strBuf.ptr()->data() + 0x10u;
    u8* const s3 = strBuf.ptr()->data() + 0x18u;

    writeU32(s0 + 0x00u, 0x103575a0u);
    writeU32(s0 + 0x04u, 0x10263910u);
    writeU32(s1 + 0x00u, 0x10357558u);
    writeU32(s1 + 0x04u, 0x10263910u);
    writeGuestU32(0x105961d0u, callU32(0x03a91538u, s0, s1, 0x03a0f844u, 0u, 0x3a0u));

    writeU32(s2 + 0x00u, 0x10357574u);
    writeU32(s2 + 0x04u, 0x10263910u);
    writeU32(s3 + 0x00u, 0x10357588u);
    writeU32(s3 + 0x04u, 0x10263910u);
    writeGuestU32(0x105961d4u, callU32(0x03a91538u, s2, s3, 0x03a0f87cu, 0u, 0x1fcu));
}

void decodeThreeChannelTrackA_03a37278(u8* outTracks, const u8* data) {
    decodeThreeChannelTable(outTracks, data);
}

void decodeThreeChannelTrackB_03a3732c(u8* outTracks, const u8* data) {
    decodeThreeChannelTable(outTracks, data);
}

u8* cloneRenderPassState_03a2b9b4(u8* self, const u8* src, u32 ctx) {
    if (self != nullptr || (self = callPtr(0x0308e578u, 0x4cu), self != nullptr)) {
        callVoid(0x03a28f2cu, self);
        writeU32(self + 0x20u, 0u);
        const u32 fZero = readGuestU32(0x1035bdccu);
        writeU32(self + 0x1cu, 0u);
        writeU32(self + 0x2cu, fZero);
        writeU32(self + 0x14u, 0u);
        writeU32(self + 0x24u, fZero);
        const u32 fOne = readGuestU32(0x1035bdd4u);
        writeU32(self + 0x18u, 0u);
        writeU32(self + 0x28u, fZero);
        writeU32(self + 0x10u, 0x1035be48u);
        const u32 fHalf = readGuestU32(0x1035bdd8u);
        writeU32(self + 0x30u, readU32(src + 0x30u));
        const u32 src34 = readU32(src + 0x34u);
        writeU32(self + 0x38u, fHalf);
        writeU32(self + 0x34u, src34);
        writeU32(self + 0x40u, fOne);
        writeU32(self + 0x3cu, fOne);
        const u32 src44 = readU32(src + 0x44u);
        writeU8(self + 0x48u, 1u);
        writeU32(self + 0x44u, src44);
        writeU32(self + 0x0cu, ctx);
        writeU32(self + 0x08u, readU32(src + 0x08u));

        u8* const tex0 = callPtr(0x03a2fe80u, ctx, readU32(readPtr(src + 0x14u) + 0x38u));
        writeU32(self + 0x14u, toGuestAddr(tex0));
        u8* const tex1 = callPtr(0x03a2fe80u, ctx, readU32(readPtr(src + 0x18u) + 0x38u), 1u);
        writeU32(self + 0x18u, toGuestAddr(tex1));

        u8* const t0Ptr = readPtr(self + 0x14u);
        writeU8(t0Ptr + 0x33u, readU8(t0Ptr + 0x33u) & 0xdfu);
        u8* const t1Ptr = readPtr(self + 0x18u);
        writeU8(t1Ptr + 0x33u, readU8(t1Ptr + 0x33u) & 0xdfu);

        if (readU32(src + 0x1cu) != 0u) {
            u8* const tex2 = callPtr(0x03a2fe80u, ctx, readU32(readPtr(src + 0x1cu) + 0x38u), 1u);
            writeU32(self + 0x1cu, toGuestAddr(tex2));
            writeU8(tex2 + 0x33u, readU8(tex2 + 0x33u) & 0xdfu);
        }
        if (readU32(src + 0x20u) != 0u) {
            u8* const tex3 = callPtr(0x03a2fe80u, ctx, readU32(readPtr(src + 0x20u) + 0x38u), 1u);
            writeU32(self + 0x20u, toGuestAddr(tex3));
            writeU8(tex3 + 0x33u, readU8(tex3 + 0x33u) & 0xdfu);
        }
    }
    return self;
}

u32 initTextureSamplerRegs_03a43980(u8* self, const u8* texInfo, const u8* swizzleOverride) {
    botw::GuestLocal<std::array<u8, 4>> fmtBuf;
    u8* const fmtInfo = fmtBuf.ptr()->data();

    const u32 ok = callU32(0x03a4382cu, fmtInfo, readU16(texInfo + 0x98u),
                           readU8(texInfo + 0x97u) == 0u ? 1u : 0u);
    if (ok == 0u) {
        return 0u;
    }

    s32 width = readS32(texInfo + 0x1cu);
    if (width < 1) {
        width = 1;
    }

    const s32 minHeight = static_cast<s32>(callU32(0x03a7e470u, texInfo));
    s32 height = readS32(texInfo + 0x20u);
    if (height < minHeight) {
        height = minHeight;
    }

    u8* const gx2Tex = self + 0x0cu;
    callVoid(0x04004fd0u, gx2Tex, texInfo + 0x18u, 0x74u, 0u);

    writeU32(self + 0x84u, readU32(self + 0x1cu));
    writeU32(self + 0x8cu, readU32(self + 0x18u));
    writeU32(self + 0x80u, 0u);
    writeU32(self + 0x88u, 0u);

    u32 compSel = 0u;
    if (swizzleOverride == nullptr) {
        compSel = (static_cast<u32>(readU8(texInfo + 0x94u)) << 24) |
                  (static_cast<u32>(readU8(texInfo + 0x95u)) << 16) |
                  (static_cast<u32>(readU8(texInfo + 0x96u)) << 8) |
                  static_cast<u32>(readU8(texInfo + 0x97u));
    } else {
        compSel = ((readU32(swizzleOverride + 0x00u) & 0xffu) << 24) |
                  ((readU32(swizzleOverride + 0x04u) & 0xffu) << 16) |
                  ((readU32(swizzleOverride + 0x08u) & 0xffu) << 8) |
                  (readU32(swizzleOverride + 0x0cu) & 0xffu);
    }

    writeU32(self + 0x90u, compSel);
    callVoid(0x040046c8u, gx2Tex);

    writeU8(self + 0x08u, readU8(fmtInfo + 0x03u));
    writeU16(self + 0x06u, static_cast<u16>(height));
    writeU16(self + 0x04u, static_cast<u16>(width));
    writeU32(self + 0x00u, 1u);
    return 1u;
}

void buildResourceHashIndex_02eb3d38(u8* self, s32 skipBuild) {
    callVoid(0x030bb668u, self + 0x10u);
    u8* const table = self + 0x4cu;
    if (readU32(self + 0x54u) != 0u) {
        writeU32(self + 0x3813cu, 0xffffffffu);
        callVoid(0x02ec28d4u, readPtr(self + 0x50u), readU32(table + 0x00u), readU32(self + 0x54u),
                 readU32(self + 0x58u), 0x02eb2768u);
        if (skipBuild == 0) {
            callVoid(0x02eb2884u, self, table);
            u8* const builder = callPtr(0x02eb3460u, self, table);
            callVoid(0x02eb3764u, builder, table);
        }
    }
    callVoid(0x030bb69cu, self + 0x10u);
}

void dispatchArchiveLoad_02ec0df4(u8* self, u32 reqA, u32 reqB) {
    if (readU32(self + 0x08u) == 2u) {
        callVoid(0x02ec09e8u, self, reqA, reqB);
        return;
    }
    if (callU32(0x02e1abecu, 0u) == 0u) {
        callVoid(0x02ec0a88u);
        return;
    }
    callVoid(0x02ec0ae4u, self, reqA, reqB);
}

void updateHsvChannel0_0301720c(u8* self) {
    updateHsvChannel(self, 0x1c00u, 0x1bf4u, false, false);
}

void formatIntoStringWriter_030b1d78(u8* writer, const u8* fmt) {
    botw::GuestLocal<GuestVaList> vaList;
    vaList->gpr = 2u;
    vaList->fpr = 0u;

    const u32 pos = readU32(writer + 0x04u);
    const s32 rem = readS32(writer + 0x08u) - static_cast<s32>(pos);
    u8* const dst =
#if BOTW_GUEST_LAYOUT
        guestPtr(readU32(writer + 0x00u) + pos);
#else
        readPtr(writer + 0x00u) + pos;
#endif

    const s32 written = static_cast<s32>(callU32(0x030b1c88u, dst, rem, fmt, vaList.ptr()));
    writeS32(writer + 0x04u, static_cast<s32>(pos) + written);
}

u8* createMeshShapeNode_02c4e8f4(u8* mgr, u32 paramA, u32 paramB, u32 paramC, u8* heap) {
    u8* const node = callPtr(0x0308e5a0u, 0xbd0u, heap, 4u);
    if (node == nullptr) {
        callVoid(0x03aea0b8u, mgr, nullptr, paramA, paramB, paramC, heap);
        return nullptr;
    }

    callVoid(0x0397a5e4u, node);
    writeU32(node + 0x0cu, 0x10213de4u);
    writeU32(node + 0x10u, 0x10213ea4u);
    callVoid(0x03aea0b8u, mgr, node, paramA, paramB, paramC, heap);
    return node;
}

void initStaticDebugString_02c5107c() {
    writeGuestU32(0x10513540u, 0u);
    writeGuestU32(0x10513550u, 0x1051355cu);
    writeGuestU32(0x10513554u, 0x10263950u);
    writeGuestU32(0x10513558u, 0x100u);
    writeGuestU32(0x10513544u, readGuestU32(0x101c6270u));
    writeGuestU32(0x10513548u, readGuestU32(0x101c6274u));
    writeGuestU32(0x1051354cu, 0x008004efu);
    callVoid(0x030b0fbcu, guestPtr(0x10513550u));
    writeGuestU8(0x1051355cu, readGuestU8(0x10263a00u));
    writeGuestU32(0x10513554u, 0x101c6160u);
    callVoid(0x0420ce6cu, guestPtr(0x10463eb8u));
}

void buildActorParamBlockA_02d79de0(u32 vtblAddr, const u8* src) {
    botw::GuestLocal<std::array<u8, 64>> blockBuf;
    initActorPoseParamBlock(blockBuf.ptr()->data(), src, vtblAddr, 0x101e5360u, 0x101e5364u);
}

void buildActorParamBlockB_02d8d0ec(u32 vtblAddr, const u8* src) {
    botw::GuestLocal<std::array<u8, 64>> blockBuf;
    initActorPoseParamBlock(blockBuf.ptr()->data(), src, vtblAddr, 0x101e7598u, 0x101e7594u);
}

u32 checkEmptyPlayerTag_02f1e750(u8* self, u32 expectedTag) {
    const u32 tag = callU32(0x02ece5acu, self + 0xc4u);
    if (tag != expectedTag) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 76>> localBuf;
    u8* const strObj = localBuf.ptr()->data() + 0x00u;
    u8* const charBuf = localBuf.ptr()->data() + 0x0cu;
    initBufferedFixedSafeString(strObj, charBuf, 0x40u, 0x10225e94u);
    callVoid(0x02ea38e4u, readGuestPtr(0x104698f8u), strObj);
    return readU8(readPtr(strObj + 0x00u)) == readGuestU8(0x10263a00u) ? 1u : 0u;
}

void syncControlPadVelY_02f421a8(u8* self) {
    const u32 scaleBits = readGuestU32(0x1022bea4u);
    u8* const ctrl0 = readPtr(self + 0x1b6cu);
    if (ctrl0 != nullptr && readPtr(self + 0x1b70u) != nullptr) {
        const u8* const metrics = readPtr(readPtr(self + 0x18u) + 0x0cu);
        const f32 normY = -readF32(metrics + 0x20u) / readF32(metrics + 0x38u);
        const f32 normX = -readF32(metrics + 0x1cu) / readF32(metrics + 0x34u);

        writeU32(ctrl0 + 0x24u, scaleBits);
        writeU8(ctrl0 + 0x44u, readU8(ctrl0 + 0x44u) | 0x10u);
        writeF32(ctrl0 + 0x20u, normY);
        writeF32(ctrl0 + 0x1cu, normX);

        u8* const ctrl1 = readPtr(self + 0x1b70u);
        writeU32(ctrl1 + 0x24u, scaleBits);
        writeF32(ctrl1 + 0x1cu, normX);
        writeU8(ctrl1 + 0x44u, readU8(ctrl1 + 0x44u) | 0x10u);
        writeF32(ctrl1 + 0x20u, normY);
    }
    callVoid(0x03625e00u, self + 0xd0u);
    callVoid(0x02f41f44u, self);
}

void clampGaugeValue_02f51bec(u8* self) {
    botw::GuestLocal<std::array<u8, 68>> localBuf;
    u8* const bounds = localBuf.ptr()->data() + 0x00u;
    u8* const strObj = localBuf.ptr()->data() + 0x10u;
    u8* const charBuf = localBuf.ptr()->data() + 0x1cu;

    initBufferedFixedSafeString(strObj, charBuf, 0x20u, 0x1022e33cu);
    callVoid(0x02f51a14u, self, bounds);

    const f32 scale = readGuestF32(0x1022e794u);
    const f32 negLimit = -(readF32(bounds + 0x04u) * scale);
    const f32 posLimit = readF32(bounds + 0x00u) * scale;
    f32 curVal = readF32(self + 0x1c28u);

    if (curVal < negLimit) {
        writeF32(self + 0x1c28u, negLimit);
    } else {
        if (posLimit < curVal) {
            curVal = posLimit;
        }
        writeF32(self + 0x1c28u, curVal);
    }
}

void syncControlPadVelX_02f7802c(u8* self) {
    const u32 scaleBits = readGuestU32(0x10231574u);
    u8* const ctrl0 = readPtr(self + 0x1b68u);
    if (ctrl0 != nullptr && readPtr(self + 0x1b6cu) != nullptr) {
        const u8* const metrics = readPtr(readPtr(self + 0x18u) + 0x0cu);
        const f32 normY = -readF32(metrics + 0x20u) / readF32(metrics + 0x38u);
        const f32 normX = -readF32(metrics + 0x1cu) / readF32(metrics + 0x34u);

        writeU32(ctrl0 + 0x24u, scaleBits);
        writeU8(ctrl0 + 0x44u, readU8(ctrl0 + 0x44u) | 0x10u);
        writeF32(ctrl0 + 0x20u, normY);
        writeF32(ctrl0 + 0x1cu, normX);

        u8* const ctrl1 = readPtr(self + 0x1b6cu);
        writeU32(ctrl1 + 0x24u, scaleBits);
        writeF32(ctrl1 + 0x1cu, normX);
        writeU8(ctrl1 + 0x44u, readU8(ctrl1 + 0x44u) | 0x10u);
        writeF32(ctrl1 + 0x20u, normY);
    }
    callVoid(0x02f77ed0u, self);
    callVoid(0x03625e00u, self + 0xd0u);
}

void updateHsvChannel1_030172c4(u8* self) { updateHsvChannel(self, 0x1c04u, 0x1bf4u, true, true); }

void updateHsvChannel2_03017378(u8* self) { updateHsvChannel(self, 0x1c08u, 0x1bf8u, true, true); }

void updateHsvChannel3_0301742c(u8* self) { updateHsvChannel(self, 0x1c0cu, 0x1bfcu, true, true); }

s32 lookupInterpolatedInt_030ab9a0(f32 value) {
    return lookupInterpolatedInt(value, 0x10261360u, 0x10261340u, 0x10262378u, 0x10261364u);
}

void triggerDialogEventA_02f24fdc(u8* self, u8* strA, const u8* strB, s32 modeFlag) {
    callVoid(0x02f24d98u, self, modeFlag);
    callVoid(0x02f24e6cu, self, 2u);

    const s32 kind = static_cast<s32>(callU32(0x02eae914u, strA, 0u));
    u32 actionType = 3u;
    if (kind == 5) {
        actionType = 4u;
    } else if (kind == 6) {
        actionType = 5u;
    }

    botw::GuestLocal<std::array<u8, 40>> localBuf;
    u8* const argA = localBuf.ptr()->data() + 0x00u;
    u8* const argB = localBuf.ptr()->data() + 0x14u;

    writeU32(argA + 0x00u, 0u);
    writeU32(argA + 0x04u, 0xffffffffu);
    writeU32(argA + 0x08u, 0u);
    writeU32(argA + 0x0cu, 0u);
    writeU32(argA + 0x10u, 0xffffffffu);
    callVoid(0x03085b78u, strA, argA);

    if (modeFlag != 0) {
        callVoid(0x02f0bc70u, self + 0xc8u, argA, modeFlag);
        callVoid(0x02f0b4e0u, self + 0xacu, actionType, readU32(argA + 0x00u), 0u);
        return;
    }

    writeU32(argB + 0x00u, 0u);
    writeU32(argB + 0x04u, 0xffffffffu);
    writeU32(argB + 0x08u, 0u);
    writeU32(argB + 0x0cu, 0u);
    writeU32(argB + 0x10u, 0xffffffffu);
    if (readU8(readPtr(strB)) != readGuestU8(0x10263a00u)) {
        callVoid(0x03085b78u, strB, argB);
    }
    callVoid(0x02f0bc70u, self + 0xc8u, argA, 0u);
    callVoid(0x02f0b558u, self + 0xacu, actionType, readU32(argB + 0x00u), readU32(argA + 0x00u),
             0u, 0u);
}

void triggerDialogEventB_02f2513c(u8* self, u8* strA, const u8* strB, u32 modeArg,
                                  s32 hasSecondary) {
    callVoid(0x02f24d98u, self, modeArg);
    callVoid(0x02f24e6cu, self, 2u);

    const s32 kind = static_cast<s32>(callU32(0x02eae914u, strA, 0u));
    u32 actionType = 3u;
    if (kind == 5) {
        actionType = 4u;
    } else if (kind == 6) {
        actionType = 5u;
    }

    botw::GuestLocal<std::array<u8, 40>> localBuf;
    u8* const argA = localBuf.ptr()->data() + 0x00u;
    u8* const argB = localBuf.ptr()->data() + 0x14u;

    writeU32(argA + 0x00u, 0u);
    writeU32(argA + 0x04u, 0xffffffffu);
    writeU32(argA + 0x08u, 0u);
    writeU32(argA + 0x0cu, 0u);
    writeU32(argA + 0x10u, 0xffffffffu);
    callVoid(0x03085b78u, strA, argA);
    callVoid(0x02f0bc70u, self + 0xc8u, argA, 1u);

    if (hasSecondary == 0) {
        callVoid(0x02f0b4e0u, self + 0xacu, actionType, readU32(argA + 0x00u), 0u);
        return;
    }

    writeU32(argB + 0x00u, 0u);
    writeU32(argB + 0x04u, 0xffffffffu);
    writeU32(argB + 0x08u, 0u);
    writeU32(argB + 0x0cu, 0u);
    writeU32(argB + 0x10u, 0xffffffffu);
    if (readU8(readPtr(strB)) != readGuestU8(0x10263a00u)) {
        callVoid(0x03085b78u, strB, argB);
    }
    callVoid(0x02f0b558u, self + 0xacu, actionType, readU32(argB + 0x00u), readU32(argA + 0x00u),
             0u, 0u);
}

u32 queryTargetPosition_02b187ac(const u8* self, u8* outPos, u32 queryParam) {
    u8* const target = callPtr(0x037966a8u, readU32(self + 0x00u));
    if (target == nullptr || callU32(0x0344a570u, target) == 0u) {
        return 0u;
    }

    callVoid(0x0344a538u, target, queryParam);
    if (((readU32(target + 0xe8u) >> 4u) & 1u) != 0u) {
        const u8* const pos = callPtr(0x0344bf84u, target);
        writeU32(outPos + 0x00u, readU32(pos + 0x00u));
        writeU32(outPos + 0x04u, readU32(pos + 0x04u));
        writeU32(outPos + 0x08u, readU32(pos + 0x08u));
        return 1u;
    }

    const u8* const fallbackPos = callPtr(0x02c1b74cu, readU32(self + 0x00u), 0u);
    if (fallbackPos == nullptr) {
        callVoid(0x0344c0b8u, target, outPos);
        return 1u;
    }

    writeU32(outPos + 0x00u, readU32(fallbackPos + 0x00u));
    writeU32(outPos + 0x04u, readU32(fallbackPos + 0x04u));
    writeU32(outPos + 0x08u, readU32(fallbackPos + 0x08u));
    return 1u;
}

u32 dispatchQuestCutscene_02b26610(u32 questArg) {
    const s32 mode = static_cast<s32>(callU32(0x02b26218u));
    const u32 ctx = callU32(0x02b26254u, questArg);
    if (mode == 3) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 16>> localBuf;
    u8* const keyStr = localBuf.ptr()->data() + 0x00u;
    u8* const outState = localBuf.ptr()->data() + 0x08u;
    writeU32(outState + 0x04u, 0u);
    writeU32(outState + 0x00u, 0u);

    if (mode == 0) {
        writeU32(keyStr + 0x00u, 0x101ac19cu);
        writeU32(keyStr + 0x04u, 0x10263910u);
        callVoid(0x02e18cacu, keyStr, ctx, 0u);
        callVoid(0x02e18c94u, 0u, ctx, 0u);
        callVoid(0x0249caf4u, outState, ctx);
        return 1u;
    }
    if (mode == 1) {
        writeU32(keyStr + 0x00u, 0x101ac19cu);
        writeU32(keyStr + 0x04u, 0x10263910u);
        callVoid(0x02e18b8cu, keyStr, ctx, 0u);
        callVoid(0x02e18b74u, 0u, ctx, 0u);
        callVoid(0x0249cb94u, outState, ctx);
        return 1u;
    }
    if (mode == 2) {
        writeU32(keyStr + 0x00u, 0x101ac19cu);
        writeU32(keyStr + 0x04u, 0x10263910u);
        callVoid(0x02e18c1cu, keyStr, ctx, 0u);
        callVoid(0x02e18c04u, 0u, ctx, 0u);
        callVoid(0x0249cb44u, outState, ctx);
        return 1u;
    }
    return 0u;
}

u32 warpActorSlotToPos_02b484a4(u32 mgr, s32 slotIdx, const u8* pos) {
    if (static_cast<u32>(slotIdx - 2) > 8u || slotIdx == 2) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 60>> localBuf;
    u8* const handle = localBuf.ptr()->data() + 0x00u;
    u8* const mtx = localBuf.ptr()->data() + 0x0cu;

    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);

    if (callU32(0x02b481a0u, mgr, slotIdx, handle) == 0u || callU32(0x030e0f04u, handle) == 0u) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    const u32 boneInfo = callU32(0x030e3a9cu, handle);
    callVoid(0x03c6fe5cu, boneInfo, mtx);
    writeU32(mtx + 0x0cu, readU32(pos + 0x00u));
    writeU32(mtx + 0x1cu, readU32(pos + 0x04u));
    writeU32(mtx + 0x2cu, readU32(pos + 0x08u));
    callVoid(0x030e0e24u, handle, mtx, 0u, 0u, 0u, 0u, 0u, 0xffffffffu);
    callVoid(0x02b4841cu, mgr, slotIdx);
    callVoid(0x031f9d70u, handle, 2u);
    return 1u;
}

void scaleRgbaBytes_030bffa4(u8* rgba, f32 scale) {
    const f32 minVal = readGuestF32(0x1027b314u);

    const f32 c0 = uint32ToF32ViaBias(readU8(rgba + 0x00u), 0x1027b328u) * scale;
    const f32 clamped0 = (minVal < c0) ? c0 : minVal;
    const u8 out0 = static_cast<u8>(ppcFctiwz(static_cast<f64>(clamped0)) & 0xff);

    const f32 c1 = uint32ToF32ViaBias(readU8(rgba + 0x01u), 0x1027b328u) * scale;
    writeU8(rgba + 0x00u, out0);
    const f32 clamped1 = (minVal < c1) ? c1 : minVal;
    const u8 out1 = static_cast<u8>(ppcFctiwz(static_cast<f64>(clamped1)) & 0xff);

    const f32 c2 = uint32ToF32ViaBias(readU8(rgba + 0x02u), 0x1027b328u) * scale;
    writeU8(rgba + 0x01u, out1);
    const f32 clamped2 = (minVal < c2) ? c2 : minVal;
    const u8 out2 = static_cast<u8>(ppcFctiwz(static_cast<f64>(clamped2)) & 0xff);

    const f32 c3 = uint32ToF32ViaBias(readU8(rgba + 0x03u), 0x1027b328u) * scale;
    writeU8(rgba + 0x02u, out2);
    const f32 clamped3 = (minVal < c3) ? c3 : minVal;
    const u8 out3 = static_cast<u8>(ppcFctiwz(static_cast<f64>(clamped3)) & 0xff);
    writeU8(rgba + 0x03u, out3);
}

} // namespace xlink2

BOTW_EXPORT(0x03c0e9e4, &xlink2::constructSoundParamArray_03c0e9e4);
BOTW_EXPORT(0x03c74230, &xlink2::writeJfifHeader_03c74230);
BOTW_EXPORT(0x03c0e828, &xlink2::reportFormattedLog_03c0e828);
BOTW_EXPORT(0x03c3d4ac, &xlink2::dispatchSoundCommand_03c3d4ac);
BOTW_EXPORT(0x03c55760, &xlink2::formatBoundedString_03c55760);
BOTW_EXPORT(0x03c1c4b4, &xlink2::lookupSequenceTrack_03c1c4b4);
BOTW_EXPORT(0x03c21774, &xlink2::constructSoundDeviceManager_03c21774);
BOTW_EXPORT(0x03c41008, &xlink2::initStreamChannelInfo_03c41008);
BOTW_EXPORT(0x03c4ca78, &xlink2::submitEmitterRenderState_03c4ca78);
BOTW_EXPORT(0x03cd7c50, &xlink2::setupDecoderSubbandState_03cd7c50);
BOTW_EXPORT(0x03c293d4, &xlink2::allocAlignedSoundBlock_03c293d4);
BOTW_EXPORT(0x03c8ce94, &xlink2::writeStereoPcmPairs_03c8ce94);
BOTW_EXPORT(0x03c0e930, &xlink2::lookupInterpolatedInt_03c0e930);
BOTW_EXPORT(0x03a7496c, &xlink2::applyTransformState_03a7496c);
BOTW_EXPORT(0x03a53840, &xlink2::constructResArchiveReader_03a53840);
BOTW_EXPORT(0x03a71e9c, &xlink2::initDefaultMaterialColors_03a71e9c);
BOTW_EXPORT(0x03a87010, &xlink2::freeModelInstance_03a87010);
BOTW_EXPORT(0x039fd9dc, &xlink2::enqueueDisplayListJob_039fd9dc);
BOTW_EXPORT(0x03a3add0, &xlink2::updateShaderStageMask_03a3add0);
BOTW_EXPORT(0x039d8290, &xlink2::bindCoreDrawBuffer_039d8290);
BOTW_EXPORT(0x03a02920, &xlink2::registerShaderArchivePairA_03a02920);
BOTW_EXPORT(0x03a0f248, &xlink2::registerShaderArchivePairB_03a0f248);
BOTW_EXPORT(0x03a37278, &xlink2::decodeThreeChannelTrackA_03a37278);
BOTW_EXPORT(0x03a3732c, &xlink2::decodeThreeChannelTrackB_03a3732c);
BOTW_EXPORT(0x03a2b9b4, &xlink2::cloneRenderPassState_03a2b9b4);
BOTW_EXPORT(0x03a43980, &xlink2::initTextureSamplerRegs_03a43980);
BOTW_EXPORT(0x02eb3d38, &xlink2::buildResourceHashIndex_02eb3d38);
BOTW_EXPORT(0x02ec0df4, &xlink2::dispatchArchiveLoad_02ec0df4);
BOTW_EXPORT(0x0301720c, &xlink2::updateHsvChannel0_0301720c);
BOTW_EXPORT(0x030b1d78, &xlink2::formatIntoStringWriter_030b1d78);
BOTW_EXPORT(0x02c4e8f4, &xlink2::createMeshShapeNode_02c4e8f4);
BOTW_EXPORT(0x02c5107c, &xlink2::initStaticDebugString_02c5107c);
BOTW_EXPORT(0x02d79de0, &xlink2::buildActorParamBlockA_02d79de0);
BOTW_EXPORT(0x02d8d0ec, &xlink2::buildActorParamBlockB_02d8d0ec);
BOTW_EXPORT(0x02f1e750, &xlink2::checkEmptyPlayerTag_02f1e750);
BOTW_EXPORT(0x02f421a8, &xlink2::syncControlPadVelY_02f421a8);
BOTW_EXPORT(0x02f51bec, &xlink2::clampGaugeValue_02f51bec);
BOTW_EXPORT(0x02f7802c, &xlink2::syncControlPadVelX_02f7802c);
BOTW_EXPORT(0x030172c4, &xlink2::updateHsvChannel1_030172c4);
BOTW_EXPORT(0x03017378, &xlink2::updateHsvChannel2_03017378);
BOTW_EXPORT(0x0301742c, &xlink2::updateHsvChannel3_0301742c);
BOTW_EXPORT(0x030ab9a0, &xlink2::lookupInterpolatedInt_030ab9a0);
BOTW_EXPORT(0x02f24fdc, &xlink2::triggerDialogEventA_02f24fdc);
BOTW_EXPORT(0x02f2513c, &xlink2::triggerDialogEventB_02f2513c);
BOTW_EXPORT(0x02b187ac, &xlink2::queryTargetPosition_02b187ac);
BOTW_EXPORT(0x02b26610, &xlink2::dispatchQuestCutscene_02b26610);
BOTW_EXPORT(0x02b484a4, &xlink2::warpActorSlotToPos_02b484a4);
BOTW_EXPORT(0x030bffa4, &xlink2::scaleRgbaBytes_030bffa4);
