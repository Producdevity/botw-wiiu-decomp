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

[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kCafeOsBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kCafeOsMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kCafeOsLockMutexAddr = 0x04005138u;
[[maybe_unused]] constexpr u32 kCafeOsUnlockMutexAddr = 0x040051e0u;
[[maybe_unused]] constexpr u32 kCafeOsSetErrnoAddr = 0x04005238u;
[[maybe_unused]] constexpr u32 kCafeOsMemcpyAddr = 0x04005298u;
[[maybe_unused]] constexpr u32 kCafeOsMemsetAddr = 0x040052a8u;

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

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
    return static_cast<s32>(callU32(target, std::forward<Args>(args)...));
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

[[maybe_unused]] inline f32 int32ToF32ViaBias(s32 val, u32 biasAddr) {
    const u32 flipped = static_cast<u32>(val) ^ 0x80000000u;
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(flipped);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasAddr));
}

[[maybe_unused]] inline f32 uint8ToF32ViaBias(u8 val, u32 biasAddr) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(val);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasAddr));
}

[[maybe_unused]] inline void mul16SplitSignedHigh(u32 lhs, u32 rhs, u32& outHi32, u32& outLo32,
                                                  bool& outNeg) {
    bool neg = static_cast<s32>(rhs) < 0;
    if (neg) {
        rhs = static_cast<u32>(-static_cast<s32>(rhs));
    }
    if (static_cast<s32>(lhs) < 0) {
        neg = !neg;
        lhs = static_cast<u32>(-static_cast<s32>(lhs));
    }
    const u32 aLo = rhs & 0xffffu;
    const u32 aHi = rhs >> 16u;
    const u32 bLo = lhs & 0xffffu;
    const u32 bHi = lhs >> 16u;
    const u32 loProd = aLo * bLo;
    const u32 mid = aHi * bLo + aLo * bHi;
    outLo32 = (mid << 16u) + loProd;
    outHi32 = aHi * bHi + ((mid + (loProd >> 16u)) >> 16u);
    outNeg = neg;
}

[[maybe_unused]] inline u8* acquireRenderPoolSlot(u8* pool, u32 ownerArg, u32 ownerOffset) {
    u8* const mutex = pool + 0x18u;
    callVoid(0x030bb668u, mutex);
    const s32 count = readS32(pool + 0x00u);
    if (count < 1) {
        callVoid(0x030bb69cu, mutex);
        return nullptr;
    }
    const s32 nextCount = count - 1;
    writeS32(pool + 0x00u, nextCount);
    u8* const item = readPtr(readPtr(pool + 0x08u) + static_cast<u32>(nextCount) * 4u);
    if (item != nullptr) {
        const s32 activeCount = readS32(pool + 0x0cu);
        if (activeCount < readS32(pool + 0x10u)) {
            writeU32(readPtr(pool + 0x14u) + static_cast<u32>(activeCount) * 4u, toGuestAddr(item));
            writeS32(pool + 0x0cu, activeCount + 1);
        }
        writeU32(item + ownerOffset, ownerArg);
        callVoid(0x03a91434u, item, 1u);
    }
    callVoid(0x030bb69cu, mutex);
    return item;
}

[[maybe_unused]] inline void applyScalarShaderParamCommon(u8* cmd, u32 paramName, u32 rawCount,
                                                          u32 minVersion, u32 ptrOffset) {
    const u8* const globalMgr = readGuestPtr(0x1047ed58u);
    u8* state = nullptr;
    if (minVersion < readU32(globalMgr + 0x14u)) {
        state = readPtr(readPtr(globalMgr + 0x1cu) + ptrOffset);
    }
    callVoid(0x03a7ad10u, state, cmd, 1u);

    botw::GuestLocal<std::array<u8, 4>> valBuf;
    writeF32(valBuf.ptr()->data(), int32ToF32ViaBias(static_cast<s32>(rawCount), 0x1036a2a0u));

    u8* slot = readPtr(state + 0x34u);
    if (3u < readU32(state + 0x30u)) {
        slot += 0x24u;
    }
    if (readS32(slot) != -1) {
        callVoid(0x03a788f8u, slot, cmd, 4u, valBuf.ptr()->data());
    }
    callVoid(0x03ac7ee4u, cmd, state, paramName);
}

} // namespace

namespace xlink2 {

void advanceEnvelopePhase_03c35738(u8* state, u32 elapsed) {
    const u32 delay = readU32(state + 0x08u);
    const u32 pos = readU32(state + 0x10u);
    if (pos < delay) {
        if (pos + elapsed <= delay) {
            writeU32(state + 0x10u, pos + elapsed);
            return;
        }
        elapsed += pos - delay;
        writeU32(state + 0x10u, delay);
    }

    const f64 initBias = readGuestF64(0x103dc070u);
    f32 rate = readF32(state + 0x04u);
    if (readGuestF32(0x103dc08cu) < rate) {
        if (readU8(state + 0x1cu) == 0u) {
            writeU8(state + 0x1cu, 1u);
            rate = readF32(state + 0x04u);
            const f32 initScaled =
                uint8ToF32ViaBias(readU8(state + 0x0eu), 0x103dc070u) / readGuestF32(0x103dc06cu);
            (void)initBias;
            writeF32(state + 0x14u, initScaled);
        }
        const f32 elapsedF = int32ToF32ViaBias(static_cast<s32>(elapsed), 0x103dc080u);
        const f32 phase = readF32(state + 0x14u) + (rate * elapsedF) / readGuestF32(0x103dc2d0u);
        const s32 whole = ppcFctiwz(static_cast<f64>(phase));
        const f32 wholeF = int32ToF32ViaBias(whole, 0x103dc080u);
        writeU8(state + 0x1du, (phase < readGuestF32(0x103dc078u)) ? 0u : 1u);
        writeF32(state + 0x14u, phase - wholeF);
    }
}

u32 initSequencePlayer_03bf8ab8(u8* player, u8* seqData, u32 seqSize) {
    const u32 minSize = callU32(0x03bf8a70u, player, seqData, seqSize);
    if (seqSize < minSize) {
        return 0u;
    }

    u8* hdr = readPtr(player + 0x00u);
    writeU32(player + 0x38u, toGuestAddr(seqData));

    const s8 bankIdx = readS8(hdr + 0x1fu);
    if (bankIdx >= 0) {
        const s32 rel = readS32(hdr + 0x4cu);
        u8* const bankTable = (rel != 0) ? (hdr + 0x4cu + rel) : nullptr;
        const u32 entrySize =
            static_cast<u32>(readU16(bankTable + static_cast<s32>(bankIdx) * 0x10 + 2));
        if (entrySize != 0u) {
            callVoid(0x03c0d4f4u, seqData, (entrySize + 0x1fu) & 0xffffffe0u);
        }
        hdr = readPtr(player + 0x00u);
        writeU32(player + 0x04u, readU32(player + 0x04u) & 0xfffffffbu);
    }

    const u32 bitBytes = ((static_cast<u32>(readU16(hdr + 0x02u)) + 0x1fu) >> 3u) & 0x1ffffffcu;
    callVoid(kCafeOsMemsetAddr, readPtr(player + 0x10u), 0u, bitBytes);
    callVoid(0x03bf6314u, player + 0x1cu, seqData, seqSize, 1u);
    callVoid(0x03bf6b10u, player + 0x1cu);
    callVoid(0x03bf61f4u, player + 0x1cu, 0u);
    writeU32(player + 0x04u, readU32(player + 0x04u) | 1u);
    return 1u;
}

void mulScaledShiftOffset_03ccc484(u32 lhs, s32 baseShift, u32 rhsArg, s32 subShift, u8* outProd,
                                   u8* outShift) {
    botw::GuestLocal<std::array<u8, 4>> localShiftBuf;
    const u32 rhs = callU32(0x03ccc2b0u, rhsArg, localShiftBuf.ptr()->data());
    const s32 shift = (readS32(localShiftBuf.ptr()->data()) - subShift) + 0x1f;

    u32 hi32 = 0u;
    u32 lo32 = 0u;
    bool neg = false;
    mul16SplitSignedHigh(lhs, rhs, hi32, lo32, neg);
    if (neg) {
        if (lo32 == 0u) {
            writeS32(outShift, shift + baseShift);
            writeU32(outProd, static_cast<u32>(-static_cast<s32>(hi32)) << 1u);
            return;
        }
        hi32 = ~hi32;
    }
    writeU32(outProd, hi32 << 1u);
    writeS32(outShift, shift + baseShift);
}

void mulScaledWithExtraOut_03cd99c0(u32 lhs, s32 baseShift, u8* outProd, u8* inOutShift, u8* outRaw,
                                    u8* outBaseShift) {
    const u32 normArg = callU32(0x03ccc3fcu, lhs, baseShift, inOutShift);
    botw::GuestLocal<std::array<u8, 4>> localShiftBuf;
    const u32 rhs = callU32(0x03ccc2b0u, normArg, localShiftBuf.ptr()->data());
    const s32 shift = (readS32(localShiftBuf.ptr()->data()) - readS32(inOutShift)) + 0x1f;

    writeS32(outBaseShift, shift);
    writeU32(outRaw, rhs);

    u32 hi32 = 0u;
    u32 lo32 = 0u;
    bool neg = false;
    mul16SplitSignedHigh(lhs, rhs, hi32, lo32, neg);
    if (neg) {
        if (lo32 == 0u) {
            writeU32(outProd, static_cast<u32>(-static_cast<s32>(hi32)) << 1u);
            writeS32(inOutShift, shift + baseShift);
            return;
        }
        hi32 = ~hi32;
    }
    writeU32(outProd, hi32 << 1u);
    writeS32(inOutShift, shift + baseShift);
}

u32 allocCodecBuffer_03c9a5d0(u8* state, u32 count, u8* allocator) {
    if (count < 3u) {
        count = 3u;
    }
    if (readU32(state + 0x0cu) != 0u) {
        return 0xffffffffu;
    }
    if (callU32(0x03c936bcu, count, 0u, 0x3e800u) != 0u) {
        count = 0x3e800u;
    }
    u8* const buf = callPtr(kCafeOsMemAllocFromAllocatorAddr, allocator, count * 0x88u);
    writeU32(state + 0x0cu, toGuestAddr(buf));
    if (buf == nullptr) {
        return 0xff676981u;
    }
    callVoid(0x04211a94u, buf, (count * 0x88u) >> 2u);
    writeU32(state + 0x08u, count);
    return 0u;
}

u32 readChunkDelta64_03ca9fe8(u8* reader, u8* chunk, u8* outSize, u8* outOffset64) {
    botw::GuestLocal<std::array<u8, 8>> val64Buf;
    u8* const val64 = val64Buf.ptr()->data();
    writeU32(val64 + 0x00u, 0u);
    writeU32(val64 + 0x04u, 0u);

    if (chunk == nullptr || outSize == nullptr || outOffset64 == nullptr) {
        return 0xff676984u;
    }

    callVoid(0x03ca8288u, chunk, 0xcu, 1u);
    callVoid(0x03ca8618u, reader, val64, 4u, chunk);

    const u32 hi = readU32(val64 + 0x00u);
    const u32 lo = readU32(val64 + 0x04u);
    const u32 baseVal = readU32(reader + 0x80u);
    const u64 acc =
        (static_cast<u64>(readU32(outOffset64 + 0x00u)) << 32u) | readU32(outOffset64 + 0x04u);
    const u64 delta = static_cast<u64>(baseVal) - ((static_cast<u64>(hi) << 32u) | lo);
    const u64 nextAcc = acc + delta;
    writeU32(outOffset64 + 0x04u, static_cast<u32>(nextAcc));
    writeU32(outOffset64 + 0x00u, static_cast<u32>(nextAcc >> 32u));
    writeU32(outSize, lo);
    return 0x1e8486u;
}

u32 readTwoWords_03c93244(u32 ctx, u8* outPair, u8* stream) {
    if (stream == nullptr || outPair == nullptr) {
        return 0xff676984u;
    }
    if (callS32(0x03c92fe4u, ctx, 8u, stream) != 0) {
        return 0xffffff80u;
    }
    callVoid(0x03c93104u, ctx, outPair, 4u, stream);
    callVoid(0x03c93104u, ctx, outPair + 0x04u, 4u, stream);
    return (readU32(outPair) == 0u) ? 0xff676988u : 0u;
}

u32 getChannelParam_03cab354(u8* state, s32 channel) {
    botw::GuestLocal<std::array<u8, 8>> paramBuf;
    u8* const param = paramBuf.ptr()->data();
    u32 offset = 0u;
    if (channel == 1) {
        offset = 0x88u;
    } else if (channel == 2) {
        offset = 0x8cu;
    } else if (channel == 3) {
        offset = 0x90u;
    } else {
        return 100u;
    }

    const u32 val = readU32(state + offset);
    writeU32(param + 0x00u, 0u);
    writeU32(param + 0x04u, val);
    callVoid(0x03cab0b0u, state, static_cast<u32>(channel), 0u, val, param,
             static_cast<u32>(channel), 0xffffffffu, 0u);
    return readU32(param + 0x04u);
}

void setFilterStateMode_03c33e98(u32 unusedArg, u32 mode, u8* state) {
    if (mode == 0u) {
        callVoid(0x03c1e9b0u, unusedArg, mode, state);
        callVoid(0x03c33e48u, state, 2u);
    } else if (mode == 1u) {
        callVoid(0x03c1e9b0u, unusedArg, mode, state);
        callVoid(0x03c33e48u, state, 3u);
    } else if (mode < 4u) {
        callVoid(0x03c33e48u, state, 1u);
    } else {
        callVoid(0x03c33e48u, state, 2u);
    }
    writeU32(state + 0x238u, 0u);
    writeU8(state + 0xb2u, 0u);
    writeU8(state + 0xb0u, 0u);
    writeU8(state + 0xb1u, 0u);
}

s32 readThreeTagBytes_03ca1078(u8* reader, u32 val_1, u32 val_2, u32 val_3) {
    botw::GuestLocal<std::array<u8, 4>> byteBuf;
    u8* const outByte = byteBuf.ptr()->data();
    writeU32(outByte, 0u);

    s32 res = callS32(0x03ca0ea4u, reader, 1u, val_1, outByte, val_2, val_3);
    if (res == 0) {
        writeU8(reader + 0x4du, static_cast<u8>(readU32(outByte)));
        res = callS32(0x03ca0ea4u, reader, 1u, val_1, outByte, val_2, val_3);
        if (res == 0) {
            writeU8(reader + 0x4eu, static_cast<u8>(readU32(outByte)));
            res = callS32(0x03ca0ea4u, reader, 1u, val_1, outByte, val_2, val_3);
            if (res == 0) {
                writeU8(reader + 0x4fu, static_cast<u8>(readU32(outByte)));
                return 0;
            }
        }
    }
    return res;
}

void mulScaledShift_03ccc584(u32 lhs, u32 rhsArg, u8* outProd, u8* outShift) {
    botw::GuestLocal<std::array<u8, 4>> localShiftBuf;
    const u32 rhs = callU32(0x03ccc2b0u, rhsArg, localShiftBuf.ptr()->data());
    const s32 shift = readS32(localShiftBuf.ptr()->data()) + 0x1f;

    u32 hi32 = 0u;
    u32 lo32 = 0u;
    bool neg = false;
    mul16SplitSignedHigh(lhs, rhs, hi32, lo32, neg);
    if (neg) {
        if (lo32 == 0u) {
            writeS32(outShift, shift);
            writeU32(outProd, static_cast<u32>(-static_cast<s32>(hi32)) << 1u);
            return;
        }
        hi32 = ~hi32;
    }
    writeS32(outShift, shift);
    writeU32(outProd, hi32 << 1u);
}

void configureVoiceBankState_03c1cb0c(u32 voiceId, s32 mode) {
    const u32 mgr = callU32(0x03c1ca68u);
    u8* const slot = callPtr(0x03c1c9d4u, mgr, voiceId);
    if (mode == 0) {
        writeU8(slot + 0x03u, 1u);
        callVoid(kCafeOsBlockSetAddr, slot + 0x14u, 0u, 0x20u);
        writeU8(slot + 0x05u, 0u);
        writeU32(slot + 0x10u, 2u);
        writeU32(slot + 0x08u, 2u);
    } else if (mode == -2) {
        writeU8(slot + 0x05u, 0u);
        writeU32(slot + 0x10u, 1u);
    } else {
        writeU32(slot + 0x08u, 0u);
        callVoid(0x03c1cab4u, slot, voiceId, mode);
        writeU8(slot + 0x05u, 0u);
    }
}

void flushRenderResourceQueue_03a146e0(u8* mgr) {
    if (callS32(0x03a126a8u, mgr) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 56>> localBuf;
    u8* const base = localBuf.ptr()->data();
    u8* const resList = base + 0x00u;
    u8* const labelStr = base + 0x10u;
    u8* const safeCopy = base + 0x18u;

    writeU32(labelStr + 0x00u, 0x1035824cu);
    writeU32(labelStr + 0x04u, 0x10263910u);
    callVoid(0x03a049b4u, readGuestPtr(0x1047e3f8u), labelStr, 3u);
    callVoid(0x03a4d518u, resList);

    const u32 initRes = callU32(0x03a13cc0u, mgr, resList);
    u8* const pending = callPtr(0x03a14090u, mgr, resList);
    if ((readU32(readGuestPtr(0x1047ec78u) + 0xf8u) & 8u) == 0u) {
        callVoid(0x03a145f0u, mgr, resList);
    }
    if (initRes == 0u) {
        callVoid(0x03a14680u, mgr, resList);
    }
    if (pending != nullptr) {
        callVoid(0x030c078cu, pending, resList);
        u8* const copyPtr = callPtr(0x030c4190u, safeCopy, pending);
        callVoid(0x030c44ccu, copyPtr, resList, pending);
        callVoid(0x03a4d630u, resList, 0u, 0u);
    }
    callVoid(0x03a04a50u, readGuestPtr(0x1047e3f8u));
    callVoid(0x03a4d5b0u, resList, 2u);
}

void destroyShaderRenderMgr_03a16924(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    const u32 selfAddr = toGuestAddr(self);
    writeU32(self + 0x3d8u, 0x103589dcu);
    if (selfAddr + 0x33af0u != 0u) {
        writeU32(self + 0x33b14u, 0x10358908u);
    }
    callVoid(0x03a1af80u, guestPtr(selfAddr + 0x33adcu), 2u);

    if (selfAddr + 0x3dcu != 0u) {
        u8* const sub = guestPtr(selfAddr + 0x3dcu);
        writeU32(sub + 0x24u, 0x10350150u);
        callVoid(0x0420cd64u, sub + 0x330d4u, 8u, 0xc4u, 0x03a175a0u, 0u, 0u);
        callVoid(0x0420cd64u, sub + 0x329d4u, 0x20u, 0x38u, 0x03a17578u, 0u, 0u);
        callVoid(0x0420cd64u, sub + 0x1d4u, 0x20u, 0x1940u, 0x03a17644u, 0u, 0u);
    }

    callVoid(0x03a17f4cu, self + 0x04u, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void initMaterialShaderPass_03a47db4(u8* pass, u32 heap, u8* shaderData, u8* renderState,
                                     u8* material) {
    writeU32(pass + 0x0cu, toGuestAddr(material));
    u8* const matSub = readPtr(material + 0x4cu);
    if (matSub == nullptr) {
        callVoid(0x03a262ccu, pass, 0u);
    } else {
        callVoid(0x03a262ccu, pass, readU8(matSub + 0x9cu));
    }
    writeU32(pass + 0x34u, toGuestAddr(shaderData));

    u8* const samplerMem = callPtr(0x0308e5a0u, 0x10u, heap, 4u);
    u8* samplerObj = nullptr;
    if (samplerMem != nullptr) {
        samplerObj = callPtr(0x03a3c12cu, samplerMem);
    }
    writeU32(pass + 0x2cu, toGuestAddr(samplerObj));
    callVoid(0x03a3c1a8u, samplerObj, 6u, heap);
    writeU8(renderState + 0x33u, (readU8(renderState + 0x33u) & 0xdfu) | 0x10u);
    callVoid(0x03a3c3f0u, readPtr(pass + 0x2cu), 4u, renderState);
    writeU32(pass + 0x08u, toGuestAddr(shaderData) + 0x80u);
    writeU16(pass + 0x1eu, readU16(pass + 0x1eu) | 0x200u);
}

u32 submitRenderPipelineInit_03a13cc0(u8* pipeline, u8* resList) {
    const u32 flags10 = readU32(pipeline + 0x310u);
    if ((flags10 & 0x80u) != 0u) {
        return 0u;
    }

    writeU32(pipeline + 0x310u, flags10 | 0x80u);
    u8* const globalHook = readGuestPtr(0x1047dc04u);
    if (globalHook != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> labelBuf;
        u8* const labelStr = labelBuf.ptr()->data();
        writeU32(labelStr + 0x00u, 0x1035818cu);
        writeU32(labelStr + 0x04u, 0x10263910u);
        callVoid(0x03a049b4u, readGuestPtr(0x1047e3f8u), labelStr, 3u);
        callVoid(0x03994674u, globalHook, resList);
        callVoid(0x03a04a50u, readGuestPtr(0x1047e3f8u));
    }

    const u32 flags0c = readU32(pipeline + 0x30cu);
    if ((flags0c & 2u) == 0u && (flags0c & 8u) != 0u) {
        callVoid(0x03a12720u, pipeline);
    }
    return 1u;
}

void dispatchRenderBatchJob_03a5f70c(u8* mgr, u8* ctx, u32 batchIdx, s32 lockFlag) {
    u8* batch = readPtr(mgr + 0x194u);
    if (batchIdx < readU32(mgr + 0x190u)) {
        batch += batchIdx * 0x7b4u;
    }
    if (lockFlag != 0) {
        callVoid(0x03a82dc8u, batch + 0x2cu);
    }
    if ((readU32(mgr + 0x198u) & 1u) != 0u) {
        botw::GuestLocal<std::array<u8, 24>> safeCopyBuf;
        writeU32(batch + 0x4a8u, readU32(batch + 0x4a4u));
        callVoid(0x02f4c3c0u, batch + 0x4ecu, readU32(batch + 0x4a4u), readU8(batch + 0x592u),
                 readU16(batch + 0x590u));
        writeU32(batch + 0x4c8u, toGuestAddr(batch) + 0x4ecu);
        callVoid(0x030c078cu, batch + 0x4acu, ctx);
        u8* const copyPtr = callPtr(0x030c4190u, safeCopyBuf.ptr()->data(), batch + 0x4acu);
        callVoid(0x030c44ccu, copyPtr, ctx, batch + 0x4acu);
        callVoid(0x03a5f540u, mgr, ctx, batch, batch + 0x324u, batch + 0x2cu);
        callVoid(0x03ac4e2cu, readGuestPtr(0x1047eb9cu), readU32(batch + 0x4a0u));
        writeU32(batch + 0x4a0u, 0u);
    }
}

void submitEmitterDrawCommand_039da5f8(u8* queue, u32 cmdIdx, const u8* emitter, u8* resObj) {
    u8 firstByte = readU8(emitter);
    if (callS32(0x039d99d8u, queue, static_cast<u32>(firstByte)) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 24>> cmdBuf;
    u8* const cmdData = cmdBuf.ptr()->data();
    u8* const subObj = readPtr(emitter + 0x1b0u);
    writeU32(cmdData + 0x00u, toGuestAddr(subObj));
    writeU32(cmdData + 0x04u, readU32(emitter + 0x1b4u));
    writeU8(cmdData + 0x10u, 0u);
    writeU32(cmdData + 0x14u, 0u);
    writeU32(cmdData + 0x08u, 0u);
    writeU32(cmdData + 0x0cu, toGuestAddr(resObj));
    writeU32(cmdData + 0x14u, callU32(0x02f4c3bcu, readU32(subObj + 0x1cu)));

    u8 flag = 0u;
    if (resObj != nullptr) {
        flag = static_cast<u8>((callU32(0x03a7e804u, resObj) ^ 1u) & 0xffu);
        firstByte = readU8(emitter);
    }
    writeU8(cmdData + 0x10u, flag);

    if (readU8(readPtr(queue + 0x04u) + 0x6d0u) != 0u && (readU32(queue + 0x20cu) & 1u) != 0u) {
        callVoid(0x03aa1b74u, readPtr(queue + 0x214u), cmdIdx, static_cast<u32>(firstByte),
                 cmdData);
        return;
    }
    callVoid(0x03aa1b6cu, readPtr(queue + 0x214u), cmdIdx, static_cast<u32>(firstByte), cmdData);
}

void attachSceneNodeLists_03a0d668(u8* owner, u8* node) {
    callVoid(0x03a25bccu, node);

    u8* const prevListA = readPtr(node + 0x138u);
    if (prevListA != nullptr) {
        writeU32(node + 0x138u, 0u);
        callVoid(0x0308e808u, node + 0x12cu);
        writeS32(prevListA + 0x08u, readS32(prevListA + 0x08u) - 1);
    }
    writeU32(node + 0x138u, toGuestAddr(owner) + 4u);
    callVoid(0x0308e7e8u, owner + 0x04u, node + 0x12cu);
    writeS32(owner + 0x0cu, readS32(owner + 0x0cu) + 1);

    if (readU32(node + 0xb8u) == 0u) {
        u8* const prevListB = readPtr(node + 0x148u);
        if (prevListB != nullptr) {
            writeU32(node + 0x148u, 0u);
            callVoid(0x0308e808u, node + 0x13cu);
            writeS32(prevListB + 0x08u, readS32(prevListB + 0x08u) - 1);
        }
        writeU32(node + 0x148u, toGuestAddr(owner) + 0x1cu);
        callVoid(0x0308e7e8u, owner + 0x1cu, node + 0x13cu);
        writeS32(owner + 0x24u, readS32(owner + 0x24u) + 1);
        writeU32(node + 0xb8u, toGuestAddr(owner));
    }
}

void destroyParticleMgr_03aa2f84(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    const u32 selfAddr = toGuestAddr(self);
    writeU32(self + 0x1cu, 0x10366c00u);
    writeU32(self + 0xccu, 0x10366c38u);
    if (selfAddr + 0x238u != 0u) {
        callVoid(0x0420cd64u, guestPtr(selfAddr + 0x3e0u), 4u, 0x1cu, 0x03aa2f48u, 0u, 0u);
        callVoid(0x0420cd64u, guestPtr(selfAddr + 0x2f0u), 3u, 0x50u, 0x03aa2f5cu, 0u, 0u);
        callVoid(0x0420cd64u, guestPtr(selfAddr + 0x238u), 2u, 0x5cu, 0x03aa2f70u, 0u, 0u);
    }

    callVoid(0x03a90c4cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void initGlobalShaderChainA_03a28e00() {
    if (readGuestU32(0x10491728u) != 0u) {
        return;
    }
    writeGuestU32(0x10491728u, 1u);
    if (readGuestU32(0x10491714u) == 0u) {
        writeGuestU32(0x10491714u, 1u);
        if (readGuestU32(0x104866e8u) == 0u) {
            writeGuestU32(0x104866e8u, 1u);
            if (readGuestU32(0x104866d8u) == 0u) {
                writeGuestU32(0x104866d8u, 1u);
                if (readGuestU32(0x104866c0u) == 0u) {
                    writeGuestU32(0x104866c0u, 1u);
                    writeGuestU32(0x10491724u, 0u);
                }
                writeGuestU32(0x1049171cu, 0x10491720u);
                writeGuestU32(0x10491720u, 0x10491724u);
            } else {
                writeGuestU32(0x1049171cu, 0x10491720u);
            }
        }
        writeGuestU32(0x10491718u, 0x1049171cu);
    }
    writeGuestU32(0x1049172cu, 0x10491718u);
}

void initGlobalShaderChainB_03a2a0e4() {
    if (readGuestU32(0x10492720u) != 0u) {
        return;
    }
    writeGuestU32(0x10492720u, 1u);
    if (readGuestU32(0x10492170u) == 0u) {
        writeGuestU32(0x10492170u, 1u);
        if (readGuestU32(0x104866e8u) == 0u) {
            writeGuestU32(0x104866e8u, 1u);
            if (readGuestU32(0x104866d8u) == 0u) {
                writeGuestU32(0x104866d8u, 1u);
                if (readGuestU32(0x104866c0u) == 0u) {
                    writeGuestU32(0x104866c0u, 1u);
                    writeGuestU32(0x10491724u, 0u);
                }
                writeGuestU32(0x1049171cu, 0x10491720u);
                writeGuestU32(0x10491720u, 0x10491724u);
            } else {
                writeGuestU32(0x1049171cu, 0x10491720u);
            }
        }
        writeGuestU32(0x10492174u, 0x1049171cu);
    }
    writeGuestU32(0x10497500u, 0x10492174u);
}

u8* constructRenderPassNode_03a34ee4(u8* self, u32 val_1, u32 val_2, const u8* paramInfo,
                                     u8* outStats) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x100u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03c4b000u, self, val_1, val_2, paramInfo, outStats);
    writeU32(self + 0x08u, 0x1035cd28u);

    const u8 flags = readU8(self + 0xd0u) & 0xfdu;
    writeU8(self + 0xd0u, flags);

    const u32 targetId = readU32(readPtr(paramInfo + 0x14u) + 0x08u);
    const u32 changed = (readU32(self + 0xc8u) != targetId) ? 1u : 0u;
    const u8 updatedFlags =
        static_cast<u8>(((((flags >> 5u) & 1u) | changed) << 5u) | (flags & 0xdfu));
    writeU8(self + 0xd0u, updatedFlags);
    if (changed != 0u) {
        writeU32(self + 0xc8u, targetId);
    }

    if (callS32(0x03a34e78u, self, 0u) != 0) {
        writeS32(outStats + 0x0cu, readS32(outStats + 0x0cu) + 10);
    }
    return self;
}

void allocEmitterVertexBuffers_03b792a0(const u8* ctx, u8* emitter) {
    if (emitter == nullptr) {
        return;
    }

    const u32 subCount = readU32(readPtr(readPtr(emitter + 0x188u) + 0x1a4u) + 0x10u);
    const u32 childCount = readU32(emitter + 0x16cu);
    const u32 vertCount = readU32(ctx + 0x18u) * (childCount + 1u + childCount * subCount) * 2u;
    const u32 byteSize = vertCount * 0x30u;
    writeU32(emitter + 0x3a0u, vertCount);

    if (byteSize != 0u) {
        u8* const buf = callPtr(0x03b5b600u, byteSize, 0x80u);
        if (buf != nullptr) {
            writeU32(emitter + 0x380u, toGuestAddr(buf));
            const u32 mode = readU32(ctx + 0x18u);
            writeU32(emitter + 0x384u, 0u);
            const u32 storedCount = readU32(emitter + 0x3a0u);
            if (mode == 2u) {
                writeU32(emitter + 0x38cu, 0u);
                const u32 half = storedCount >> 1u;
                writeU32(emitter + 0x394u, storedCount);
                writeU32(emitter + 0x388u, half);
                writeU32(emitter + 0x398u, half);
                writeU32(emitter + 0x390u, half);
                return;
            }
            writeU32(emitter + 0x398u, storedCount);
            const u32 mulHi =
                static_cast<u32>((static_cast<u64>(storedCount) * 0xaaaaaaabull) >> 32u);
            const u32 third = mulHi >> 1u;
            const u32 twoThird = mulHi & 0xfffffffeu;
            writeU32(emitter + 0x390u, third);
            writeU32(emitter + 0x394u, twoThird);
            writeU32(emitter + 0x388u, third);
            writeU32(emitter + 0x38cu, twoThird);
            return;
        }
    }
    writeU32(emitter + 0x380u, 0u);
}

u32 evalSplinePosAndTangent_03be1598(u8* spline, u8* track, u8* outPos, u8* outVel) {
    botw::GuestLocal<std::array<u8, 24>> sampleBuf;
    u8* const posParam = sampleBuf.ptr()->data() + 0x00u;
    u8* const velParam = sampleBuf.ptr()->data() + 0x0cu;

    if (callS32(0x03be148cu, spline, track, posParam) == 0) {
        return 0u;
    }
    callVoid(0x03bc4884u, track, outPos, posParam);

    if ((readU8(spline + 0x68u) & 4u) == 0u) {
        if (readU8(track + 0xc8u) == 0u) {
            writeU32(outVel + 0x00u, readU32(outPos + 0x00u));
            writeU32(outVel + 0x04u, readU32(outPos + 0x04u));
            writeU32(outVel + 0x08u, readU32(outPos + 0x08u));
        } else {
            callVoid(0x03bc498cu, track, outVel, posParam);
        }
    } else {
        if (callS32(0x03be14f4u, spline, track, velParam) == 0) {
            return 0u;
        }
        callVoid(0x03bc498cu, track, outVel, velParam);
    }
    return 1u;
}

u8* acquireAudioChannelNode_03bd1f80(u8* pool) {
    if (readU32(pool + 0x24u) == 0u) {
        return nullptr;
    }

    u8* const mutex = pool + 0x2cu;
    callVoid(0x030bb668u, mutex);

    u8* node = nullptr;
    if (readS32(pool + 0x1cu) < readS32(pool + 0x28u)) {
        node = readPtr(pool + 0x20u);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, pool + 0x14u, guestPtr(0x4cu));
            writeS32(pool + 0x1cu, readS32(pool + 0x1cu) + 1);
        } else {
            writeU32(pool + 0x20u, readU32(node + 0x00u));
            callVoid(0x03bd17b4u, node);
            writeU32(node + 0x50u, 0u);
            writeU32(node + 0x4cu, 0u);
            callVoid(0x0308e7e8u, pool + 0x14u, node + 0x4cu);
            writeS32(pool + 0x1cu, readS32(pool + 0x1cu) + 1);
        }
    }
    callVoid(0x030bb69cu, mutex);
    return node;
}

u32 queryAssetCategoryType_03b98f54(u8* accessor, u8* assetCall, u32 propName) {
    if (callS32(0x03b97cbcu, accessor, assetCall, guestPtr(0x103c6a34u)) != 0) {
        const u8* const entry =
            callPtr(0x03b97c28u, accessor, readU32(assetCall + 0x18u), propName);
        if (entry != nullptr) {
            return readU32(entry) >> 24u;
        }
        const u32 tbl = callU32(0x03b9b7b4u, readPtr(accessor + 0x08u));
        const s32 type = callS32(0x03b96df0u, tbl, propName);
        if (type == 4) {
            return 1u;
        }
        if (type == 5) {
            return 4u;
        }
    }
    return 0u;
}

u32 ensureUserResourceLoaded_03bafbac(u8* user, u8* outNewlyLoaded) {
    if (readU32(user + 0x154u) != 0u) {
        writeU8(outNewlyLoaded, 0u);
        return 1u;
    }
    if (readU8(user + 0x12cu) != 0u) {
        u8* const sys = callPtr(0x03bb14f0u);
        u8* const res =
            callPtr(0x03bd6164u, readPtr(sys + 0x40u), user + 0x130u, readU8(user + 0x12eu));
        writeU32(user + 0x154u, toGuestAddr(res));
        if (res == nullptr) {
            return 0u;
        }
        if (callS32(0x03bafb44u, user) != 0) {
            writeU8(outNewlyLoaded, 1u);
            return 1u;
        }
    }
    callVoid(0x03babf48u, user);
    return 0u;
}

u8* acquireSoundHandleNode_03bd25f8(u8* pool, u32 initParam) {
    if (readS32(pool + 0x28u) < readS32(pool + 0x34u)) {
        u8* const node = readPtr(pool + 0x2cu);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, pool + 0x20u, guestPtr(0x70u));
            writeS32(pool + 0x28u, readS32(pool + 0x28u) + 1);
            return nullptr;
        }
        writeU32(pool + 0x2cu, readU32(node + 0x00u));
        callVoid(0x03bd35dcu, node);
        writeU32(node + 0x74u, 0u);
        writeU32(node + 0x70u, 0u);
        callVoid(0x0308e7e8u, pool + 0x20u, node + 0x70u);
        writeS32(pool + 0x28u, readS32(pool + 0x28u) + 1);
        callVoid(0x03bd3834u, node, initParam);
        return node;
    }
    return nullptr;
}

u32 formatUserAssetLabel_03bdd6fc(u8* user, u8* outStr) {
    if (outStr == nullptr) {
        return 0u;
    }
    if ((readU8(user + 0x09u) & 2u) == 0u) {
        const u8* const res = readPtr(user + 0x04u);
        if (res != nullptr) {
            const s32 nameOff = readS32(res + readS32(res + 0x0cu) + 8);
            const u32 strBase = callU32(0x03bde8d4u, user + 0x04u);
            if (strBase != 0u) {
                callVoid(0x030b0e10u, outStr, guestPtr(0x103cf0f0u),
                         readU32(readGuestPtr(0x1047f05cu) + 0x50u),
                         guestPtr(strBase + static_cast<u32>(nameOff)), readGuestU32(0x1047f0c8u));
                return 1u;
            }
        }
        callVoid(0x030b0e10u, outStr, guestPtr(0x103cf0f0u),
                 readU32(readGuestPtr(0x1047f05cu) + 0x50u), nullptr, readGuestU32(0x1047f0c8u));
    }
    return 1u;
}

f64 calcNaturalLogF32_04210924(f64 value) {
    const f32 zeroThresh = readGuestF32(0x10417dc4u);
    if (value > static_cast<f64>(zeroThresh)) {
        const f32 valF32 = static_cast<f32>(value);
        const u32 bits = std::bit_cast<u32>(valF32);
        if (bits < 0x7f800000u) {
            s32 exp = static_cast<s32>(bits >> 23u) - 0x7e;
            u32 mantBits = (bits & 0x007fffffu) | 0x3f000000u;
            if (mantBits < 0x3f3504f3u) {
                exp -= 1;
                mantBits += 0x00800000u;
            }
            const f32 m = std::bit_cast<f32>(mantBits);
            const f32 halfSqrt = readGuestF32(0x10417dd0u);
            const f32 u = (m - halfSqrt) / (m + halfSqrt);
            const f32 u2 = u * u;
            const f32 p0 = readGuestF32(0x10417dd4u);
            const f32 p1 = readGuestF32(0x10417dd8u);
            const f32 q0 = readGuestF32(0x10417ddcu);
            const f32 num = std::fmaf(p0, u2, p1) * u;
            const f32 frac = num / (u2 + q0);
            const f64 expD = callF64(0x042120d4u, exp);
            const f32 log2Scale = readGuestF32(0x10417de0u);
            const f32 res = static_cast<f32>(
                std::fma(expD, static_cast<f64>(log2Scale), static_cast<f64>(frac)));
            return static_cast<f64>(res);
        }
        return value;
    }
    if (value == static_cast<f64>(zeroThresh)) {
        callVoid(kCafeOsSetErrnoAddr, 0x22u);
        return static_cast<f64>(readGuestF32(0x10417dc8u));
    }
    callVoid(kCafeOsSetErrnoAddr, 0x21u);
    return static_cast<f64>(readGuestF32(0x10417dccu));
}

u32 setupParticleDrawUniforms_03b58700(u32 unusedArg, const u8* emitter, const u8* resObj,
                                       const u8* passObj, u8* drawState) {
    (void)unusedArg;
    callVoid(0x03b6880cu, 8u, readU32(emitter + 0x20u) * 0x30u, 0u, 0x30u,
             readU32(emitter + 0x144u));
    callVoid(0x03b6880cu, 9u, readU32(emitter + 0x20u) * 0xb0u, 0u, 0xb0u,
             readU32(emitter + 0x158u));

    const s32 texIdxB = readS32(resObj + 0x4e0u);
    if (readU8(readPtr(emitter + 0x10cu) + 0x752u) == 2u) {
        const s32 texIdxA = readS32(resObj + 0x4dcu);
        if (texIdxA != -1) {
            callVoid(0x03b65564u, emitter + 0x2c0u, texIdxA, 1 - readS32(emitter + 0x378u));
        }
        if (texIdxB != -1) {
            callVoid(0x03b65564u, emitter + 0x31cu, texIdxB, 1 - readS32(emitter + 0x378u));
        }
    }

    if (passObj == nullptr) {
        callVoid(0x03b5f3fcu, drawState, 4u, readU32(emitter + 0x20u));
    } else {
        callVoid(0x03b5f3d4u, drawState, readU32(passObj + 0x10u), readU32(passObj + 0x6cu),
                 readU32(emitter + 0x20u));
    }
    return 1u;
}

void applyPostProcessLevel_03ac6afc(u8* cmd, u32 param2, u32 param3, s32 bitA, s32 bitB, s32 bitC,
                                    u32 val_6) {
    const u8* const globalMgr = readGuestPtr(0x1047ed58u);
    u8* holder = nullptr;
    if (10u < readU32(globalMgr + 0x14u)) {
        holder = readPtr(readPtr(globalMgr + 0x1cu) + 0x28u);
    }
    const u8* const tbl = readPtr(holder);
    const s32 level = bitA * 4 + bitB * 2 + bitC;
    if (level < 1) {
        u8* const entry = readPtr(tbl + 0x08u);
        callVoid(0x03a7ad10u, entry, cmd, 1u);
        callVoid(0x03ac5a08u, cmd, entry, param2, param3, guestPtr(0x10549dc8u), val_6);
    } else {
        u8* entry = readPtr(tbl + 0x10u);
        if (static_cast<u32>(level - 1) < readU32(tbl + 0x0cu)) {
            entry += static_cast<u32>(level - 1) * 0xacu;
        }
        callVoid(0x03a7ad10u, entry, cmd, 1u);
        callVoid(0x03ac5a08u, cmd, entry, param2, param3, guestPtr(0x10549dc8u), val_6);
    }
}

u8* initTextureSamplerObject_03aee2e0(u8* self, const u8* resDesc, u8* extraData) {
    writeU32(self + 0xa0u, 0u);
    callVoid(kCafeOsBlockMoveAddr, self + 0x04u, resDesc + 0x18u, 0x74u, 0u);

    const u32 selfAddr = toGuestAddr(self);
    const s32 relExtra =
        (extraData != nullptr) ? static_cast<s32>(toGuestAddr(extraData) - (selfAddr + 0xa8u)) : 0;
    writeS32(self + 0xa8u, relExtra);
    writeU32(self + 0xacu, 0u);
    writeU32(self + 0xb8u, 0u);

    const u32 ptrA = readU32(resDesc + 0x00u) + readU32(resDesc + 0x04u);
    writeS32(self + 0xb0u, (ptrA != 0u) ? static_cast<s32>(ptrA - (selfAddr + 0xb0u)) : 0);

    const u32 ptrB = readU32(resDesc + 0x0cu) + readU32(resDesc + 0x10u);
    writeS32(self + 0xb4u, (ptrB != 0u) ? static_cast<s32>(ptrB - (selfAddr + 0xb4u)) : 0);

    const u32 fmtIdx = readU32(self + 0x18u) & 0x3fu;
    const u32 compSel = readGuestU32(0x1036e0bcu + fmtIdx * 4u);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x88u, compSel);
    writeU32(self + 0x80u, 0u);
    writeU32(self + 0x7cu, readU32(self + 0x14u));
    writeU32(self + 0x84u, readU32(self + 0x10u));

    callVoid(0x03bf659cu, self + 0x04u);
    callVoid(0x03c0be10u, self);
    return self;
}

void applyVec3ShaderParam_03ac863c(u8* cmd, u32 paramName, const u8* vec3) {
    const u8* const globalMgr = readGuestPtr(0x1047ed58u);
    u8* holder = nullptr;
    if (0x23u < readU32(globalMgr + 0x14u)) {
        holder = readPtr(readPtr(globalMgr + 0x1cu) + 0x8cu);
    }
    u8* const state = readPtr(readPtr(holder) + 0x10u);
    callVoid(0x03a7ad10u, state, cmd, 1u);

    botw::GuestLocal<std::array<u8, 16>> vec4Buf;
    u8* const vec4 = vec4Buf.ptr()->data();
    writeU32(vec4 + 0x08u, readU32(vec3 + 0x08u));
    writeU32(vec4 + 0x04u, readU32(vec3 + 0x04u));
    writeU32(vec4 + 0x00u, readU32(vec3 + 0x00u));
    writeU32(vec4 + 0x0cu, readGuestU32(0x1036a284u));

    u8* slot = readPtr(state + 0x34u);
    if (8u < readU32(state + 0x30u)) {
        slot += 0x60u;
    }
    if (readS32(slot) != -1) {
        callVoid(0x03a788f8u, slot, cmd, 4u, vec4);
    }
    callVoid(0x03ac7ee4u, cmd, state, paramName);
}

void applyScalarShaderParamA_03ac8720(u8* cmd, u32 paramName, u32 rawCount) {
    applyScalarShaderParamCommon(cmd, paramName, rawCount, 0x1bu, 0x6cu);
}

void applyScalarShaderParamB_03ac8800(u8* cmd, u32 paramName, u32 rawCount) {
    applyScalarShaderParamCommon(cmd, paramName, rawCount, 0x16u, 0x58u);
}

void destroyVisualSceneObj_03b157ec(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    const u32 selfAddr = toGuestAddr(self);
    writeU32(self + 0x18u, 0x1037140cu);
    writeU32(self + 0x1cu, 0x10371454u);
    callVoid(0x03b157b0u, self);

    u8* const sub = guestPtr(selfAddr + 0xd2cu);
    callVoid(0x03abdcd4u, sub);
    if (sub != nullptr) {
        writeU32(sub + 0x0cu, 0x10370edcu);
        writeU32(sub + 0x10u, 0x10370eecu);
        callVoid(0x03abdcd4u, sub);
        callVoid(0x030a5ab4u, sub, 0u);
    }

    callVoid(0x03a77990u, self + 0xa48u, 2u);
    callVoid(0x03a774c4u, self + 0x8f0u, 2u);
    callVoid(0x03a75b14u, self + 0x8b0u, 2u);
    callVoid(0x03a77990u, self + 0x748u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

} // namespace xlink2

BOTW_EXPORT(0x03c35738, &xlink2::advanceEnvelopePhase_03c35738);
BOTW_EXPORT(0x03bf8ab8, &xlink2::initSequencePlayer_03bf8ab8);
BOTW_EXPORT(0x03ccc484, &xlink2::mulScaledShiftOffset_03ccc484);
BOTW_EXPORT(0x03cd99c0, &xlink2::mulScaledWithExtraOut_03cd99c0);
BOTW_EXPORT(0x03c9a5d0, &xlink2::allocCodecBuffer_03c9a5d0);
BOTW_EXPORT(0x03ca9fe8, &xlink2::readChunkDelta64_03ca9fe8);
BOTW_EXPORT(0x03c93244, &xlink2::readTwoWords_03c93244);
BOTW_EXPORT(0x03cab354, &xlink2::getChannelParam_03cab354);
BOTW_EXPORT(0x03c33e98, &xlink2::setFilterStateMode_03c33e98);
BOTW_EXPORT(0x03ca1078, &xlink2::readThreeTagBytes_03ca1078);
BOTW_EXPORT(0x03ccc584, &xlink2::mulScaledShift_03ccc584);
BOTW_EXPORT(0x03c1cb0c, &xlink2::configureVoiceBankState_03c1cb0c);
BOTW_EXPORT(0x03a146e0, &xlink2::flushRenderResourceQueue_03a146e0);
BOTW_EXPORT(0x03a16924, &xlink2::destroyShaderRenderMgr_03a16924);
BOTW_EXPORT(0x03a47db4, &xlink2::initMaterialShaderPass_03a47db4);
BOTW_EXPORT(0x03a13cc0, &xlink2::submitRenderPipelineInit_03a13cc0);
BOTW_EXPORT(0x03a5f70c, &xlink2::dispatchRenderBatchJob_03a5f70c);
BOTW_EXPORT(0x039da5f8, &xlink2::submitEmitterDrawCommand_039da5f8);
BOTW_EXPORT(0x03a0d668, &xlink2::attachSceneNodeLists_03a0d668);
BOTW_EXPORT(0x03aa2f84, &xlink2::destroyParticleMgr_03aa2f84);
BOTW_EXPORT(0x03a28e00, &xlink2::initGlobalShaderChainA_03a28e00);
BOTW_EXPORT(0x03a2a0e4, &xlink2::initGlobalShaderChainB_03a2a0e4);
BOTW_EXPORT(0x03a34ee4, &xlink2::constructRenderPassNode_03a34ee4);
BOTW_EXPORT(0x03b792a0, &xlink2::allocEmitterVertexBuffers_03b792a0);
BOTW_EXPORT(0x03be1598, &xlink2::evalSplinePosAndTangent_03be1598);
BOTW_EXPORT(0x03bd1f80, &xlink2::acquireAudioChannelNode_03bd1f80);
BOTW_EXPORT(0x03b98f54, &xlink2::queryAssetCategoryType_03b98f54);
BOTW_EXPORT(0x03bafbac, &xlink2::ensureUserResourceLoaded_03bafbac);
BOTW_EXPORT(0x03bd25f8, &xlink2::acquireSoundHandleNode_03bd25f8);
BOTW_EXPORT(0x03bdd6fc, &xlink2::formatUserAssetLabel_03bdd6fc);
BOTW_EXPORT(0x04210924, &xlink2::calcNaturalLogF32_04210924);
BOTW_EXPORT(0x03b58700, &xlink2::setupParticleDrawUniforms_03b58700);
BOTW_EXPORT(0x03ac6afc, &xlink2::applyPostProcessLevel_03ac6afc);
BOTW_EXPORT(0x03aee2e0, &xlink2::initTextureSamplerObject_03aee2e0);
BOTW_EXPORT(0x03ac863c, &xlink2::applyVec3ShaderParam_03ac863c);
BOTW_EXPORT(0x03ac8720, &xlink2::applyScalarShaderParamA_03ac8720);
BOTW_EXPORT(0x03ac8800, &xlink2::applyScalarShaderParamB_03ac8800);
BOTW_EXPORT(0x03b157ec, &xlink2::destroyVisualSceneObj_03b157ec);
