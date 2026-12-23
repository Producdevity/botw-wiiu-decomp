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

[[maybe_unused]] constexpr u32 kCafeOsMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kCafeOsMemFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kCafeOsGetCurrentThreadAddr = 0x04005078u;
[[maybe_unused]] constexpr u32 kCafeOsGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kCafeOsIsDebuggerInitializedAddr = 0x04005110u;
[[maybe_unused]] constexpr u32 kCafeOsGhsMtxDstAddr = 0x04005268u;
[[maybe_unused]] constexpr u32 kCafeOsGhsMtxInitAddr = 0x04005270u;
[[maybe_unused]] constexpr u32 kCafeOsGhsMtxLockAddr = 0x04005278u;
[[maybe_unused]] constexpr u32 kCafeOsGhsMtxUnlockAddr = 0x04005280u;
[[maybe_unused]] constexpr u32 kCafeOsExitAddr = 0x04005290u;
[[maybe_unused]] constexpr u32 kCafeOsMemcpyAddr = 0x04005298u;
[[maybe_unused]] constexpr u32 kCafeOsMemsetAddr = 0x040052a8u;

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

[[maybe_unused]] inline u16 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(static_cast<u32>(*reinterpret_cast<const be<u32>*>(p)));
}

[[maybe_unused]] inline u64 readU64(const u8* p) { return *reinterpret_cast<const be<u64>*>(p); }

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) {
    *reinterpret_cast<be<u32>*>(p) = static_cast<u32>(v);
}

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

[[maybe_unused]] inline void triggerGuestFault() {
#if BOTW_GUEST_LAYOUT
    volatile u8 sink = *botw::guest_to_host<volatile u8>(0u);
    (void)sink;
#endif
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    return amt >= 32u ? 0u : (val << amt);
}

[[maybe_unused]] inline s32 ppcSraw(s32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    if (amt >= 32u) {
        return val < 0 ? -1 : 0;
    }
    return val >> amt;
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

[[maybe_unused]] inline void setGuestSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline u32 computeTrackSpanCommon(u32 lookupFnAddr, u8* track, u32 startSample,
                                                   u32 endSample, u8* outSpan, u8* outChunk) {
    if (outSpan == nullptr) {
        return 0xff676984u;
    }
    if (readU8(track + 0x48u) != 0u) {
        if (readU32(track + 0x38u) == 0u || readU32(track + 0x58u) == 0u) {
            writeU32(outSpan, 0u);
            return 0u;
        }
        const u32 chunkA = callU32(lookupFnAddr, track, startSample);
        const u32 curChunk = readU32(track + 0x40u);
        if (chunkA != curChunk) {
            if (outChunk != nullptr) {
                writeU32(outChunk, chunkA);
                writeU32(track + 0x44u, chunkA);
            }
            writeU32(outSpan, 0xffffffffu);
            return 0xffffffffu;
        }
        const u32 chunkB = callU32(lookupFnAddr, track, endSample);
        if (chunkB != curChunk) {
            writeU32(outSpan, readU32(readPtr(track + 0x6cu) + curChunk * 4u + 4u) - startSample);
            return 0u;
        }
    }
    writeU32(outSpan, (endSample + 1u) - startSample);
    return 0u;
}

[[maybe_unused]] inline void applyGaugeRampStep(u8* anim) {
    const f32 cur = callF32(0x03060d40u, anim + 0x04u);
    const f32 next = cur + readGuestF32(0x1025a970u);
    writeU8(anim + 0x03u, 2u);
    writeF32(anim + 0x1cu, next);
}

} // namespace

namespace xlink2 {

u32 initVideoDecoderContext03cc7cf8(u8* decoder, s32 structSize, const u8* codecInfo) {
    callVoid(0x03c70318u, guestPtr(0x1048568cu));
    callVoid(0x03c70318u, guestPtr(0x1048568cu));
    if (decoder == nullptr || structSize != 0x27ccc) {
        return 0xffffffffu;
    }
    if (codecInfo != nullptr) {
        const u16 widthCode = readU16(codecInfo + 0x00u);
        if ((static_cast<u32>(widthCode) - 3u) < 9u) {
            const u16 modeCode = readU16(codecInfo + 0x02u);
            if (modeCode == 1u || modeCode == 2u || modeCode == 6u) {
                callVoid(kCafeOsMemsetAddr, decoder, 0u, 0x27cccu);
                writeU32(decoder + 0x1244cu, toGuestAddr(decoder));
                writeU16(decoder + 0x27cc8u, readU16(codecInfo + 0x00u));
                writeU16(decoder + 0x27ccau, readU16(codecInfo + 0x02u));
                writeU32(decoder + 0x12450u, toGuestAddr(decoder + 0xd004u));
                writeU32(decoder + 0x1245cu, toGuestAddr(decoder + 0x10208u));
                writeU32(decoder + 0x12460u, toGuestAddr(decoder + 0x10214u));
                writeU32(decoder + 0x12454u, toGuestAddr(decoder + 0x10004u));
                writeU32(decoder + 0x12458u, readU32(decoder + 0xd000u));
                callVoid(0x03cc8820u, decoder);
                writeU32(decoder + 0x10f28u, 0u);
                return 0u;
            }
        }
    }
    return 0xfffffffeu;
}

u32 allocVideoTrackBuffers03cb273c(u8* mgr, u32 configInfo) {
    if (readPtr(mgr + 0x34u) == nullptr) {
        u8* const rawMem = callPtr(kCafeOsMemAllocFromAllocatorAddr, readPtr(mgr + 0x04u), 0x6cu);
        if (rawMem == nullptr) {
            return 0xff676981u;
        }
        const u32 ok = callU32(0x03caffd0u, 0x6cu, rawMem);
        u8* obj = nullptr;
        if (ok != 0u) {
            obj = callPtr(0x03cafa50u, ok);
        }
        writeU32(mgr + 0x34u, toGuestAddr(obj));
        if (obj == nullptr) {
            callVoid(kCafeOsMemFreeToAllocatorAddr, readPtr(mgr + 0x04u), rawMem);
            return 0xff676981u;
        }
        callVoid(0x03cafa80u, obj, configInfo);
    }

    u32 maxCount = callU32(0x03cafb40u, readPtr(mgr + 0x34u), 1u);
    const u32 countB = callU32(0x03cafb40u, readPtr(mgr + 0x34u), 2u);
    if (maxCount < countB) {
        maxCount = callU32(0x03cafb40u, readPtr(mgr + 0x34u), 2u);
    }
    const u32 countC = callU32(0x03cafb40u, readPtr(mgr + 0x34u), 3u);
    if (maxCount < countC) {
        maxCount = callU32(0x03cafb40u, readPtr(mgr + 0x34u), 3u);
    }

    u8* const arrayMem =
        callPtr(kCafeOsMemAllocFromAllocatorAddr, readPtr(mgr + 0x04u), maxCount * 0x38u);
    writeU32(mgr + 0x30u, toGuestAddr(arrayMem));
    if (arrayMem == nullptr) {
        return 0xff676981u;
    }
    callVoid(0x04211a94u, arrayMem, (maxCount * 0x38u) >> 2u);
    return 0u;
}

u32 initDrawParticleEmitter03c00f64(u8* dst, u8* desc, u8* baseData, u32 availSize) {
    u8* infoPtr = desc + 0x08u;
    if (readPtr(desc + 0x08u) == nullptr) {
        const u64 pairVal = callU64(0x03c00b1cu, infoPtr, desc);
        infoPtr = guestPtr(static_cast<u32>(pairVal >> 32));
        desc = guestPtr(static_cast<u32>(pairVal));
    }
    if (availSize < readU32(infoPtr + 0x04u)) {
        return 0u;
    }

    u8* const header = readPtr(desc + 0x00u);
    writeU32(dst + 0x00u, toGuestAddr(header));
    writeU16(dst + 0x04u, static_cast<u16>(readU32(header + 0x04u) | 0x16u));
    writeU8(dst + 0x06u, static_cast<u8>(readU32(desc + 0x04u)));

    u32 nameAddr = 0u;
    if (readU32(header + 0x14u) != 0u) {
        nameAddr = toGuestAddr(header + 0x14u) + readU32(header + 0x14u);
    }
    writeU32(dst + 0x08u, nameAddr);

    u8* layout = readPtr(infoPtr + 0x00u);
    u32 ptrA = 0u;
    if (readU32(layout + 0x08u) != 0u) {
        ptrA = toGuestAddr(baseData) + readU32(layout + 0x0cu);
    }
    writeU32(dst + 0x0cu, ptrA);
    writeU32(dst + 0x34u, ptrA);

    layout = readPtr(infoPtr + 0x00u);
    u32 ptrB = 0u;
    if (readU32(layout + 0x00u) != 0u) {
        ptrB = toGuestAddr(baseData) + readU32(layout + 0x04u);
    }
    writeU32(dst + 0x10u, ptrB);
    writeU32(dst + 0x38u, ptrB);

    layout = readPtr(infoPtr + 0x00u);
    u32 ptrC = 0u;
    if (readU32(layout + 0x10u) != 0u) {
        ptrC = toGuestAddr(baseData) + readU32(layout + 0x14u);
    }
    writeU32(dst + 0x14u, ptrC);

    const u16 hdrShort = readU16(header + 0x08u);
    writeU32(dst + 0x30u, 0u);
    writeU32(dst + 0x3cu, 0u);
    writeU16(dst + 0x2eu, 0xffffu);
    writeU32(dst + 0x44u, toGuestAddr(baseData));
    writeU32(dst + 0x40u, 0u);
    writeU16(dst + 0x2cu, hdrShort);
    writeU32(dst + 0x48u, 0u);
    callVoid(0x04211a94u, dst + 0x18u, 5u);
    callVoid(0x03c00bd8u, dst);
    return 1u;
}

u32 computeTrackSpanA03cc0d0c(u8* track, u32 startSample, u32 endSample, u8* outSpan,
                              u8* outChunk) {
    return computeTrackSpanCommon(0x03cc0ae8u, track, startSample, endSample, outSpan, outChunk);
}

u32 computeTrackSpanB03cc2e54(u8* track, u32 startSample, u32 endSample, u8* outSpan,
                              u8* outChunk) {
    return computeTrackSpanCommon(0x03cc2adcu, track, startSample, endSample, outSpan, outChunk);
}

u8* allocEffectAssetEntry03c596cc(u8* pool, u16 keyA, s16 keyB, s16 keyC) {
    u8* const entry = readPtr(pool + 0x04u);
    if (entry == nullptr) {
        return nullptr;
    }

    writeU32(pool + 0x04u, readU32(entry + 0x00u));
    writeU32(entry + 0x14u, 0u);
    writeU32(entry + 0x08u, 0u);
    writeU32(entry + 0x04u, 0u);
    writeU32(entry + 0x10u, 0u);
    writeU32(entry + 0x00u, 0u);
    writeU32(entry + 0x0cu, 0u);

    u8* flagField = guestPtr(toGuestAddr(entry) + 0x1cu);
    if (flagField == nullptr) {
        flagField = callPtr(0x0308e578u, 1u);
    }
    if (flagField != nullptr) {
        writeU8(flagField, 0u);
    }
    writeU8(entry + 0x1fu, 0u);
    writeU8(entry + 0x1eu, 0u);
    writeU8(entry + 0x1du, 1u);

    u8* maskField = guestPtr(toGuestAddr(entry) + 0x20u);
    if (maskField == nullptr) {
        maskField = callPtr(0x0308e578u, 4u);
    }
    if (maskField != nullptr) {
        writeU32(maskField, 0u);
    }

    writeU16(entry + 0x24u, 0u);
    writeU16(entry + 0x28u, 0u);
    writeU16(entry + 0x18u, keyA);
    writeU16(entry + 0x1au,
             static_cast<u16>(static_cast<u32>(keyB) + (static_cast<u32>(keyC) << 11)));
    writeU16(entry + 0x2cu, 0u);
    writeU16(entry + 0x26u, 0u);
    writeU16(entry + 0x2au, 0u);
    writeU16(entry + 0x2eu, 0u);

    u8* const root = callPtr(0x03c594b8u, pool, readPtr(pool + 0x00u), entry);
    writeU32(pool + 0x00u, toGuestAddr(root));
    writeU8(root + 0x1du, 0u);
    return entry;
}

u32 initParticleBufferA03bfb188(u8* dst, u8* desc, u8* baseData, u32 availSize) {
    u8* const infoPtr = desc + 0x10u;
    if (readPtr(desc + 0x10u) == nullptr) {
        callVoid(0x03bfb098u, infoPtr, desc);
    }
    if (availSize < readU32(desc + 0x14u)) {
        return 0u;
    }

    const s32 countA = readS32(desc + 0x00u);
    const s32 countB = readS32(desc + 0x04u);
    const s32 chosenCount = (countB <= countA) ? countA : countB;
    const u32 countC = readU32(desc + 0x08u);

    writeU32(dst + 0x44u, 0u);
    writeU32(dst + 0x30u, toGuestAddr(baseData));

    u8* layout = readPtr(infoPtr);
    u32 ptrA = 0u;
    if (readU32(layout + 0x08u) != 0u) {
        ptrA = toGuestAddr(baseData) + readU32(layout + 0x0cu);
    }
    callVoid(0x03bf6c90u, dst + 0x38u, guestPtr(ptrA), static_cast<u32>(chosenCount));

    layout = readPtr(infoPtr);
    u32 ptrB = 0u;
    if (readU32(layout + 0x10u) != 0u) {
        ptrB = toGuestAddr(baseData) + readU32(layout + 0x14u);
    }
    callVoid(0x03bf6cecu, dst + 0x1cu, guestPtr(ptrB), countC);

    layout = readPtr(infoPtr);
    u32 ptrC = 0u;
    if (readU32(layout + 0x00u) != 0u) {
        ptrC = toGuestAddr(baseData) + readU32(layout + 0x04u);
    }
    writeU32(dst + 0x2cu, ptrC);
    writeU32(dst + 0x54u, ptrC);
    writeU32(dst + 0x50u, 8u);
    writeU32(dst + 0x4cu, readU32(desc + 0x04u));

    layout = readPtr(infoPtr);
    u32 ptrD = 0u;
    if (readU32(layout + 0x18u) != 0u) {
        ptrD = toGuestAddr(baseData) + readU32(layout + 0x1cu);
    }
    writeU32(dst + 0x58u, ptrD);
    return 1u;
}

u32 initParticleBufferB03bf948c(u8* dst, u8* desc, u8* baseData, u32 availSize) {
    u8* const infoPtr = desc + 0x14u;
    if (readPtr(desc + 0x14u) == nullptr) {
        callVoid(0x03bf93a8u, infoPtr, desc);
    }
    if (availSize < readU32(desc + 0x18u)) {
        return 0u;
    }

    const s32 countA = readS32(desc + 0x00u);
    const s32 countB = readS32(desc + 0x04u);
    const s32 chosenCount = (countB <= countA) ? countA : countB;
    const u32 countD = readU32(desc + 0x0cu);

    writeU32(dst + 0x44u, 0u);
    writeU32(dst + 0x30u, toGuestAddr(baseData));

    u8* layout = readPtr(infoPtr);
    u32 ptrA = 0u;
    if (readU32(layout + 0x08u) != 0u) {
        ptrA = toGuestAddr(baseData) + readU32(layout + 0x0cu);
    }
    callVoid(0x03bf6c90u, dst + 0x38u, guestPtr(ptrA), static_cast<u32>(chosenCount));

    layout = readPtr(infoPtr);
    u32 ptrB = 0u;
    if (readU32(layout + 0x18u) != 0u) {
        ptrB = toGuestAddr(baseData) + readU32(layout + 0x1cu);
    }
    callVoid(0x03bf6cecu, dst + 0x1cu, guestPtr(ptrB), countD);

    layout = readPtr(infoPtr);
    u32 ptrC = 0u;
    if (readU32(layout + 0x00u) != 0u) {
        ptrC = toGuestAddr(baseData) + readU32(layout + 0x04u);
    }
    writeU32(dst + 0x2cu, ptrC);
    writeU32(dst + 0x4cu, readU32(desc + 0x04u));
    writeU32(dst + 0x50u, readU32(desc + 0x08u));

    layout = readPtr(infoPtr);
    u32 ptrD = 0u;
    if (readU32(layout + 0x10u) != 0u) {
        ptrD = toGuestAddr(baseData) + readU32(layout + 0x14u);
    }
    writeU32(dst + 0x54u, ptrD);
    return 1u;
}

u32 dispatchStreamChunk03c94ecc(u8* ctx, u8* outObj, s32 mode, u32 unusedOpt, u32 chunkOffset,
                                u32 chunkSize, u32 streamFlags, u32 streamUserData, u32 errLine,
                                u32 errFile) {
    (void)unusedOpt;
    u8* const state = readPtr(ctx + 0x34u);
    if (readU8(state + 0x43bu) != 0u) {
        return 0xff676985u;
    }
    u8* const sub = readPtr(readPtr(state) + 0x4cu);
    if (sub == nullptr || readU8(sub + 0x10u) == 0u) {
        return 0xff676985u;
    }

    const u64 pairVal = callU64(0x03ca2bc0u, state);
    if (static_cast<s32>(static_cast<u32>(pairVal >> 32)) <= 0) {
        u8* const mgr = readPtr(readPtr(state) + 0x48u);
        return callU32(0x03cadfd0u, mgr, readU32(mgr + 0x18u), errLine, errFile);
    }
    if (mode == 1) {
        return callU32(0x03c94dfcu, ctx, static_cast<u32>(pairVal), chunkOffset, chunkSize,
                       streamFlags, streamUserData);
    }
    if (readU8(state + 0x439u) == 0u && outObj == nullptr) {
        return 0xff676984u;
    }
    return 0u;
}

u32 configureVideoStreamQueue03c989bc(u8* ctx, u8* trackObj, u8* allocator) {
    if (trackObj == nullptr) {
        return 0xff676984u;
    }
    const u32 rate = callU32(0x03c9adccu, trackObj + 0x128u);
    u32 scaled = (rate * 6000u) / 8000u;
    u32 queueCap = 0u;
    if (readU8(readPtr(ctx + 0x18u) + 0x439u) == 0u) {
        if (scaled < 1000u) {
            scaled = 1000u;
        }
        queueCap = scaled;
    }

    u8* queue = readPtr(ctx + 0x04u);
    if (queue == nullptr) {
        u8* const mem = callPtr(kCafeOsMemAllocFromAllocatorAddr, allocator, 0x30u);
        if (mem == nullptr) {
            return 0xff676981u;
        }
        const u32 ok = callU32(0x03c9a80cu, 0x30u, mem);
        if (ok != 0u) {
            queue = callPtr(0x03c9f4fcu, ok);
        }
        writeU32(ctx + 0x04u, toGuestAddr(queue));
        if (queue == nullptr) {
            callVoid(kCafeOsMemFreeToAllocatorAddr, allocator, mem);
            return 0xff676981u;
        }
    }
    return callU32(0x03c9f804u, queue, readPtr(ctx + 0x2cu) + 0x02u, queueCap, allocator);
}

s32 readAudioFrameData03c969a8(u8* ctx, u32 trackId, u8* outPair, u8* outBuf, u8* outSize) {
    u8* const inner = readPtr(readPtr(ctx + 0x18u));
    u8* const mgr = readPtr(inner + 0x48u);
    const u32 subId = readU32(mgr + 0x18u);

    botw::GuestLocal<std::array<u8, 4>> flagBuf;
    flagBuf.ptr()->data()[0] = 0u;

    u8* const entry = callPtr(0x03cabca0u, mgr, trackId, subId);
    u8* const trackState = callPtr(0x03ca90e4u, mgr, subId);
    if (outPair == nullptr || outBuf == nullptr || outSize == nullptr) {
        return -0x98967c;
    }

    if (callU32(0x03ca2d78u, readPtr(ctx + 0x18u)) == 0u) {
        writeU32(outPair + 0x00u, readU32(entry + 0x00u));
        writeU32(outPair + 0x04u, readU32(entry + 0x04u));
    }

    if (subId == 0u) {
        return static_cast<s32>(
            callU32(0x03cb0890u, readPtr(ctx + 0x0cu), outPair, outBuf, outSize));
    }

    const s32 status = static_cast<s32>(callU32(0x03cb12c4u, readPtr(ctx + 0x0cu), outPair, outBuf,
                                                outSize, flagBuf.ptr()->data()));
    if (status == 0 && flagBuf.ptr()->data()[0] != 0u) {
        callVoid(0x03c96900u, ctx, trackId, outBuf, outSize, 0u, readU32(trackState));
    }
    return status;
}

void dispatchSaveLoadAction02fd1534(u8* mgr) {
    if (callU32(0x03074fc0u) != 0u) {
        callVoid(0x03074cc0u);
        return;
    }
    if (callU32(0x03074af8u) != 0u) {
        callVoid(0x030747f8u);
        return;
    }
    for (u32 slot = 0u; slot < 4u; ++slot) {
        if (callU32(0x030756b4u, slot) != 0u) {
            callVoid(0x030751f0u, slot);
            return;
        }
    }
    callVoid(0x02fd14e8u, mgr);
}

void syncUiButtonStates02b72550(u8* ctrl) {
    botw::GuestLocal<std::array<u8, 8>> keyStrA;
    botw::GuestLocal<std::array<u8, 8>> keyStrB;
    botw::GuestLocal<std::array<u8, 8>> keyStrC;
    botw::GuestLocal<std::array<u8, 8>> keyStrD;

    setGuestSafeString(keyStrA.ptr()->data(), 0x101b0498u);
    if (callU32(0x0339bef8u, ctrl, keyStrA.ptr()->data()) == 0u) {
        return;
    }

    setGuestSafeString(keyStrA.ptr()->data(), 0x101b0490u);
    bool hasAny = false;
    if (callU32(0x03397df8u, ctrl, keyStrA.ptr()->data()) != 0u) {
        hasAny = true;
    } else {
        setGuestSafeString(keyStrD.ptr()->data(), 0x101b0498u);
        if (callU32(0x03397df8u, ctrl, keyStrD.ptr()->data()) != 0u) {
            hasAny = true;
        }
    }

    if (hasAny) {
        if (callU32(0x02e26cccu, readGuestPtr(0x10467bd8u)) != 0u) {
            setGuestSafeString(keyStrB.ptr()->data(), 0x101b0490u);
            callVoid(0x0339bd38u, ctrl, keyStrB.ptr()->data());
            setGuestSafeString(keyStrB.ptr()->data(), 0x101b0498u);
            callVoid(0x0339bd18u, ctrl, keyStrB.ptr()->data());
            return;
        }
        setGuestSafeString(keyStrC.ptr()->data(), 0x101b0490u);
        callVoid(0x0339bd18u, ctrl, keyStrC.ptr()->data());
        setGuestSafeString(keyStrC.ptr()->data(), 0x101b0498u);
        callVoid(0x0339bd38u, ctrl, keyStrC.ptr()->data());
    }
}

void setupActorModelBuffers02d4a7e4(u8* actor) {
    u8* const listA = readPtr(actor + 0x394u);
    callVoid(0x037114d0u, listA, 1u);

    auto getSlotA = [&]() -> u8* {
        u8* base = readPtr(listA + 0x98u);
        if (1u < readU32(listA + 0x94u)) {
            base += 0x34u;
        }
        return base;
    };

    callVoid(0x03718858u, getSlotA(), actor + 0x1440u, 3u, 1u);
    callVoid(0x03718858u, getSlotA(), actor + 0x1448u, 0u, 1u);
    callVoid(0x03718858u, getSlotA(), actor + 0x1508u, 3u, 1u);
    callVoid(0x03717e4cu, getSlotA(), 0u);

    u8* const listB = readPtr(actor + 0x394u);
    callVoid(0x037114d0u, listB, 2u);

    auto getSlotB = [&]() -> u8* {
        u8* base = readPtr(listB + 0x98u);
        if (2u < readU32(listB + 0x94u)) {
            base += 0x68u;
        }
        return base;
    };

    callVoid(0x03718858u, getSlotB(), actor + 0x1440u, 3u, 1u);
    callVoid(0x03717e4cu, getSlotB(), 1u);
}

u32 tryTriggerActorEvent02e27f7c(u8* actor, u32 eventArg) {
    if (readU8(actor + 0x103eu) == 0u && callU32(0x02e278d4u, actor + 0x174u, eventArg) != 0u) {
        if (readU8(actor + 0x198u) == 0u) {
            callVoid(0x02e27b7cu, actor, actor + 0x19cu);
        } else {
            callVoid(0x02e279ccu, actor, actor + 0x19cu);
        }
        callVoid(0x02e27b08u, actor);
        return 1u;
    }

    if (callU32(0x02e27c98u, actor + 0x2c0u, eventArg) == 0u) {
        return 0u;
    }
    if (readU8(actor + 0x2e4u) == 0u) {
        callVoid(0x02e27e50u, actor, actor + 0x2e8u);
    } else {
        callVoid(0x02e27d90u, actor, actor + 0x2e8u);
    }
    return 1u;
}

void updateInputStickVector02f03018(u8* controller) {
    s32 count = readS32(controller + 0x8620u);
    if (readU8(controller + 0x86a9u) != 0u) {
        count += 1;
    }

    f32 vecX = readGuestF32(0x10221664u);
    f32 vecZ = vecX;
    if (count > 0) {
        const u32 packed = readU32(readPtr(controller + 0x8614u));
        u32 rawX = (packed >> 13u) & 0x1fffu;
        u32 rawZ = packed & 0xfffu;
        if ((packed & 0x04000000u) != 0u) {
            rawX = 0u - rawX;
        }
        if ((packed & 0x1000u) != 0u) {
            rawZ = 0u - rawZ;
        }
        vecX = int32ToF32ViaBias(static_cast<s32>(rawX), 0x102216a8u);
        vecZ = int32ToF32ViaBias(static_cast<s32>(rawZ), 0x102216a8u);
    }
    const f32 vecY = readGuestF32(0x10221664u);

    botw::GuestLocal<std::array<u8, 12>> vecBuf;
    writeF32(vecBuf.ptr()->data() + 0x00u, vecX);
    writeF32(vecBuf.ptr()->data() + 0x04u, vecY);
    writeF32(vecBuf.ptr()->data() + 0x08u, vecZ);
    callVoid(0x02efe188u, controller, vecBuf.ptr()->data());

    const s8 timer = readS8(controller + 0x8708u);
    if (timer < 1) {
        writeU8(controller + 0x8708u, 0x20u);
        callVoid(0x02efc56cu, controller, 2u);
        return;
    }
    writeU8(controller + 0x8708u, static_cast<u8>(timer - 1));
}

void updateUiScrollProgressA02f39278(u8* screen) {
    if (readS32(screen + 0x1b8cu) != 2) {
        const s32 prevTarget = readS32(screen + 0x1b70u);
        botw::GuestLocal<std::array<u8, 8>> strBuf;
        setGuestSafeString(strBuf.ptr()->data(), callU32(0x02e1eba8u));
        if (callU32(0x02e1dba4u, screen + 0x1b70u, strBuf.ptr()->data()) != 0u) {
            callVoid(0x02e6c164u, screen + 0x1b90u, readS32(screen + 0x1b70u) - prevTarget);
        }
    }

    if (((readU8(screen + 0x181u) >> 1u) & 1u) == 0u) {
        callVoid(0x02e6c16cu, screen + 0x1b90u);
        const s32 delta = static_cast<s32>(
            callU32(0x03089dfcu, readU32(screen + 0x1b6cu), readU32(screen + 0x1b70u)));
        const s32 nextPos = readS32(screen + 0x1b6cu) + delta;
        writeS32(screen + 0x1b6cu, nextPos);

        botw::GuestLocal<std::array<u8, 8>> tagStr;
        setGuestSafeString(tagStr.ptr()->data(), 0x1022abb8u);
        callVoid(0x03089e5cu, readPtr(screen + 0x18u), tagStr.ptr()->data(), nextPos,
                 readU32(screen + 0x1b70u));

        if (readS32(screen + 0x1b6cu) == readS32(screen + 0x1b70u)) {
            u32 msgAddr = 0x10531458u;
            const s32 state = readS32(screen + 0x1b8cu);
            if (state != 1) {
                if (state == 2) {
                    writeS32(screen + 0x1b8cu, 1);
                    callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x10531458u));
                    return;
                }
                msgAddr = 0x105313f8u;
            }
            callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(msgAddr));
        }
    }
}

u8* constructUiMenuScreen02f7ee70(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1ce4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03008710u, self);
    writeU32(self + 0x0cu, 0x102337ccu);
    writeU32(self + 0x10u, 0x10233d1cu);
    writeU32(self + 0xa8u, 0x10233d2cu);
    writeU32(self + 0xa4u, 0x10233d44u);
    writeU8(self + 0x1b68u, 1u);
    writeU32(self + 0x1b70u, 0u);
    writeU8(self + 0x1b78u, 0u);
    writeU32(self + 0x1b6cu, 0u);
    writeU32(self + 0x1b74u, 0u);

    u8* pairA = guestPtr(toGuestAddr(self) + 0x1b7cu);
    if (pairA == nullptr) {
        pairA = callPtr(0x0308e578u, 8u);
    }
    if (pairA != nullptr) {
        writeU32(pairA + 0x04u, 0u);
        writeU32(pairA + 0x00u, 0u);
    }

    u8* pairB = guestPtr(toGuestAddr(self) + 0x1b84u);
    if (pairB == nullptr) {
        pairB = callPtr(0x0308e578u, 0x14u);
    }
    if (pairB != nullptr) {
        writeU32(pairB + 0x10u, 0u);
        writeU32(pairB + 0x00u, 0u);
        writeU32(pairB + 0x08u, 0u);
        writeU32(pairB + 0x0cu, 0u);
        writeU32(pairB + 0x04u, 0u);
    }

    callVoid(0x0305d6b0u, self + 0x1b98u);
    writeU8(self + 0x1ce0u, 0u);
    writeU32(self + 0x1cdcu, 0xffffffffu);
    callVoid(0x02f7ee58u, guestPtr(0x1053f754u));
    writeGuestU8(0x1046a586u, 0u);
    writeGuestU8(0x1046a585u, 0u);
    writeGuestU8(0x1046a584u, 0u);
    return self;
}

s32 getHeapMaxAllocatableSize030a7e80(u8* heap, s32 align) {
    const u32 absAlign = static_cast<u32>((align ^ (align >> 31)) - (align >> 31));
    if (((absAlign - 1u) & absAlign) == 0u) {
        u8* lockObj = nullptr;
        if ((readU16(heap + 0x90u) & 1u) != 0u) {
            lockObj = heap + 0x54u;
            callVoid(0x030bb668u, lockObj);
        }

        s32 freeBytes = 0;
        if (static_cast<s32>(absAlign) < 5) {
            u8* const node = callPtr(0x030a6d7cu, heap, 4u, 2u);
            if (node != nullptr) {
                freeBytes = readS32(node + 0x0cu) - freeBytes;
                if (lockObj != nullptr) {
                    callVoid(0x030bb69cu, lockObj);
                }
                return freeBytes;
            }
        } else {
            u8* const node = callPtr(0x030a6fb4u, heap, 4u, absAlign, 2u);
            if (node != nullptr) {
                const u32 hdrEnd = toGuestAddr(node) + readU16(node + 0x0au) + 0x10u;
                const u32 aligned = (hdrEnd + absAlign - 1u) & ~(absAlign - 1u);
                freeBytes = readS32(node + 0x0cu) - static_cast<s32>(aligned - hdrEnd);
                if (lockObj != nullptr) {
                    callVoid(0x030bb69cu, lockObj);
                }
                return freeBytes;
            }
        }
        if (lockObj != nullptr) {
            callVoid(0x030bb69cu, lockObj);
        }
    }
    return 0;
}

f32 getUiSpeedScale02f692e8(u8* screen) {
    const u32 idx = callU32(0x02e90c74u, readGuestPtr(0x104698f8u) + 0x648u);
    const s8 rawByte = readS8(readPtr(screen + 0x1b68u) + 0x8706u);
    const f32 valF = int32ToF32ViaBias(static_cast<s32>(rawByte), 0x1022f8d0u);
    const s8 mode = static_cast<s8>(static_cast<u8>(ppcFctiwz(static_cast<f64>(valF)) & 0xff));
    const u32 modeU = static_cast<u32>(static_cast<s32>(mode));

    if (modeU < 1u) {
        return readGuestF32(0x1022f6d0u + (idx < 4u ? idx * 4u : 0u));
    }
    if (modeU == 1u) {
        return readGuestF32(0x1022f6e0u + (idx < 4u ? idx * 4u : 0u));
    }
    if (modeU == 2u) {
        return readGuestF32(0x1022f6f0u + (idx < 4u ? idx * 4u : 0u));
    }
    return readGuestF32(0x1022f880u);
}

void updateUiScrollProgressB02f8f1f8(u8* screen) {
    if (readS32(screen + 0x1b90u) != 2) {
        const s32 prevTarget = readS32(screen + 0x1b74u);
        const s32 newTarget = static_cast<s32>(callU32(0x02f8ef78u, screen));
        if (readS32(screen + 0x1b70u) != newTarget) {
            writeS32(screen + 0x1b74u, newTarget);
            callVoid(0x02e6c164u, screen + 0x1b94u, newTarget - prevTarget);
        }
        writeS32(screen + 0x1b70u, newTarget);
    }

    if (((readU8(screen + 0x181u) >> 1u) & 1u) == 0u) {
        callVoid(0x02e6c16cu, screen + 0x1b94u);
        const s32 delta = static_cast<s32>(
            callU32(0x03089dfcu, readU32(screen + 0x1b6cu), readU32(screen + 0x1b74u)));
        const s32 nextPos = readS32(screen + 0x1b6cu) + delta;
        writeS32(screen + 0x1b6cu, nextPos);

        botw::GuestLocal<std::array<u8, 8>> tagStr;
        setGuestSafeString(tagStr.ptr()->data(), 0x10237670u);
        callVoid(0x03089e5cu, readPtr(screen + 0x18u), tagStr.ptr()->data(), nextPos,
                 readU32(screen + 0x1b74u));

        if (readS32(screen + 0x1b6cu) == readS32(screen + 0x1b74u)) {
            u32 msgAddr = 0x10540218u;
            const s32 state = readS32(screen + 0x1b90u);
            if (state != 1) {
                if (state == 2) {
                    writeS32(screen + 0x1b90u, 1);
                    callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x10540218u));
                    return;
                }
                msgAddr = 0x105401b8u;
            }
            callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(msgAddr));
        }
    }
}

u8* constructAudioTimerObj03046284(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x48u, 0x10259a24u);
    writeU8(self + 0x00u, 0u);

    const u32 valF8 = readGuestU32(0x102599f8u);
    writeU32(self + 0x10u, readGuestU32(0x102599f4u));
    const u32 val00 = readGuestU32(0x10259a00u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x0cu, val00);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0xa0u);
    writeU32(self + 0x08u, valF8);
    writeU8(self + 0x01u, 0x1eu);
    writeU32(self + 0x20u, readGuestU32(0x1054bbdcu));
    writeU32(self + 0x24u, readGuestU32(0x1054bbe0u));
    writeU32(self + 0x28u, readGuestU32(0x1054bbdcu));
    writeU32(self + 0x2cu, readGuestU32(0x1054bbe0u));

    const u64 sysTime = callU64(kCafeOsGetSystemTimeAddr);
    writeU64(self + 0x30u, sysTime);

    u8* bounds = guestPtr(toGuestAddr(self) + 0x38u);
    if (bounds == nullptr) {
        bounds = callPtr(0x0308e578u, 0x10u);
    }
    if (bounds != nullptr) {
        const u32 minV = readGuestU32(0x102599ecu);
        const u32 maxV = readGuestU32(0x102599f0u);
        writeU32(bounds + 0x00u, minV);
        writeU32(bounds + 0x08u, maxV);
        writeU32(bounds + 0x04u, minV);
        writeU32(bounds + 0x0cu, maxV);
    }
    return self;
}

void updateActorVoiceCaption02dd0380(u8* actor) {
    u8* const mgr = readGuestPtr(0x1047be88u);
    u8* const captionTarget = readPtr(readPtr(actor) + 0xe4u) + 0x0cu;
    if (readU32(captionTarget) != 0u && mgr != nullptr && readU32(mgr + 0x45cu) != 0u &&
        readU32(readPtr(mgr + 0x464u)) != 0u) {
        const f32 dist = callF32(0x031b7f90u, captionTarget);
        if (!(readGuestF32(0x101ec8b0u) > dist)) {
            u8* targetObj = nullptr;
            if (readU32(mgr + 0x45cu) != 0u) {
                targetObj = readPtr(readPtr(mgr + 0x464u));
            }
            const f32 dist2 = callF32(0x031b7f90u, captionTarget);
            callVoid(0x03661ae8u, targetObj, dist2 * readGuestF32(0x101ecf40u));
        }

        u8* const strPtr = callPtr(0x031b7fb0u, captionTarget);
        if (readU8(readPtr(strPtr)) != readGuestU8(0x10263a00u)) {
            u8* const strPtr2 = callPtr(0x031b7fb0u, captionTarget);
            botw::GuestLocal<std::array<u8, 8>> msgStr;
            setGuestSafeString(msgStr.ptr()->data(), readU32(strPtr2));
            callVoid(0x036796e0u, mgr, msgStr.ptr()->data(), 0u, 0u, 1u);
        }
    }
}

void logActorState02e3b284(u8* actor) {
    botw::GuestLocal<std::array<u8, 44>> strBuf;
    callVoid(0x02e43790u, strBuf.ptr()->data(), guestPtr(0x102148c4u), readU32(actor + 0x1cu));

    u8* const logger = readGuestPtr(0x1046d618u);
    if (logger != nullptr) {
        const u32 valA = callU32(0x0307cb68u);
        const u32 valB = callU32(0x0307cb7cu);
        u16 flags = readU16(actor + 0x1970u);
        if (((flags >> 7u) & 1u) == 0u) {
            u16 bit7 = 0u;
            if (((flags >> 8u) & 1u) == 0u) {
                const u32 slotIdx = readU32(actor + 0x1cu);
                u8* slotPtr = actor + 0x30u;
                if (slotIdx < 8u) {
                    slotPtr += slotIdx * 0x2f0u;
                }
                writeU32(slotPtr + 0x2e0u, valB);
                flags = readU16(actor + 0x1970u);
                bit7 = (flags >> 7u) & 1u;
            }
            if (bit7 == 0u) {
                if (((flags >> 8u) & 1u) == 0u) {
                    callVoid(0x0324f464u, logger, strBuf.ptr()->data(), valA, valB, 0x2800u);
                    return;
                }
                if (((flags >> 8u) & 1u) != 1u) {
                    callVoid(0x0324f644u, logger, strBuf.ptr()->data(), valA, valB, valB,
                             guestPtr(0x10549fecu), 1u);
                }
            }
        }
    }
}

void configureAudioBusChannels02eb4400(u8* unusedCtx, u32 channelCount) {
    (void)unusedCtx;
    if (channelCount == 0u) {
        return;
    }
    if (channelCount == 1u) {
        callVoid(0x02e18d84u, 1u, 0u);
        return;
    }
    if (channelCount < 3u) {
        callVoid(0x02e18d94u, 1u, 0u);
        callVoid(0x02e17704u, 0u, 1u);
        callVoid(0x02e17714u, 1u, 1u);
        return;
    }
    if (channelCount == 3u) {
        callVoid(0x02e18da4u, 1u, 0u);
        callVoid(0x02e17704u, 0u, 1u);
        callVoid(0x02e17714u, 0u, 1u);
        callVoid(0x02e17724u, 1u, 1u);
        return;
    }
    if (channelCount != 4u) {
        return;
    }
    callVoid(0x02e18db4u, 1u, 0u);
    callVoid(0x02e17704u, 0u, 1u);
    callVoid(0x02e17714u, 0u, 1u);
    callVoid(0x02e17724u, 0u, 1u);
    callVoid(0x02e17734u, 1u, 1u);
}

bool isTrackAnimationFinished02f239d8(u8* animCtrl, s32 slotIdx) {
    const s32 state = readS32(animCtrl + 0xa4u);
    if (state == 0 || state == 1) {
        if (slotIdx == 0) {
            u8* const anim = readPtr(animCtrl + 0xacu);
            const f32 target = uint32ToF32ViaBias(callU32(0x03c457dcu, anim), 0x10226d08u);
            return readF32(anim + 0x0cu) == target;
        }
        if (slotIdx == 1) {
            if (readU8(animCtrl + 0xa8u) != 0u) {
                u8* const anim = readPtr(animCtrl + 0xb4u);
                const f32 target = uint32ToF32ViaBias(callU32(0x03c457dcu, anim), 0x10226d08u);
                if (readF32(anim + 0x0cu) == target) {
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}

BOTW_EXPORT(0x03cc7cf8, &initVideoDecoderContext03cc7cf8);
BOTW_EXPORT(0x03cb273c, &allocVideoTrackBuffers03cb273c);
BOTW_EXPORT(0x03c00f64, &initDrawParticleEmitter03c00f64);
BOTW_EXPORT(0x03cc0d0c, &computeTrackSpanA03cc0d0c);
BOTW_EXPORT(0x03cc2e54, &computeTrackSpanB03cc2e54);
BOTW_EXPORT(0x03bfb188, &initParticleBufferA03bfb188);
BOTW_EXPORT(0x03c596cc, &allocEffectAssetEntry03c596cc);
BOTW_EXPORT(0x03bf948c, &initParticleBufferB03bf948c);
BOTW_EXPORT(0x03c94ecc, &dispatchStreamChunk03c94ecc);
BOTW_EXPORT(0x03c989bc, &configureVideoStreamQueue03c989bc);
BOTW_EXPORT(0x03c969a8, &readAudioFrameData03c969a8);
BOTW_EXPORT(0x02fd1534, &dispatchSaveLoadAction02fd1534);
BOTW_EXPORT(0x02b72550, &syncUiButtonStates02b72550);
BOTW_EXPORT(0x02d4a7e4, &setupActorModelBuffers02d4a7e4);
BOTW_EXPORT(0x02e27f7c, &tryTriggerActorEvent02e27f7c);
BOTW_EXPORT(0x02f03018, &updateInputStickVector02f03018);
BOTW_EXPORT(0x02f39278, &updateUiScrollProgressA02f39278);
BOTW_EXPORT(0x02f7ee70, &constructUiMenuScreen02f7ee70);
BOTW_EXPORT(0x030a7e80, &getHeapMaxAllocatableSize030a7e80);
BOTW_EXPORT(0x02f692e8, &getUiSpeedScale02f692e8);
BOTW_EXPORT(0x02f8f1f8, &updateUiScrollProgressB02f8f1f8);
BOTW_EXPORT(0x03046284, &constructAudioTimerObj03046284);
BOTW_EXPORT(0x02dd0380, &updateActorVoiceCaption02dd0380);
BOTW_EXPORT(0x02e3b284, &logActorState02e3b284);
BOTW_EXPORT(0x02eb4400, &configureAudioBusChannels02eb4400);
BOTW_EXPORT(0x02f239d8, &isTrackAnimationFinished02f239d8);

} // namespace xlink2
