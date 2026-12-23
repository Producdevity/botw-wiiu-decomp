#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsMemAllocFromAllocatorAddr = 0x04004f60u;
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
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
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

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) { return static_cast<s32>(readU32(p)); }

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

[[maybe_unused]] inline void setGuestSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initInlineLinkList(u8* listObj) {
    writeU32(listObj + 0x04u, 0u);
    writeU32(listObj + 0x00u, 0u);
    writeU32(listObj + 0x08u, 0u);
}

[[maybe_unused]] inline s32 readStreamChunkHeaderCommon(u8* reader, u8* stream, bool checkSizeFirst,
                                                        u32 readHeaderFnAddr, u32 readDataFnAddr,
                                                        u32 seekFnAddr) {
    if (stream == nullptr) {
        return -1;
    }
    const s32 status = callS32(0x03cb5c84u, reader, stream);
    if (status != 0) {
        return status;
    }
    if (readU8(reader + 0x10u) == 0u) {
        u32 payloadSize = 0u;
        if (checkSizeFirst) {
            if (readU32(reader + 0x08u) < 0x0eu) {
                return static_cast<s32>(0xff676988u);
            }
            payloadSize = readU32(reader + 0x08u) - 0x0eu;
            const s32 hdrRes = callS32(readHeaderFnAddr, reader, reader + 0x40u, 2u, stream);
            if (hdrRes != 0) {
                return hdrRes;
            }
        } else {
            const s32 hdrRes = callS32(readHeaderFnAddr, reader, reader + 0x40u, 2u, stream);
            if (hdrRes != 0) {
                return hdrRes;
            }
            if (readU32(reader + 0x08u) < 0x0eu) {
                return static_cast<s32>(0xff676988u);
            }
            payloadSize = readU32(reader + 0x08u) - 0x0eu;
        }
        if (payloadSize != 0u) {
            if (payloadSize > 0x400u) {
                payloadSize = 0x400u;
            }
            u8* extraBuf = readPtr(reader + 0x3cu);
            if (extraBuf == nullptr) {
                extraBuf =
                    callPtr(kCafeOsMemAllocFromAllocatorAddr, readPtr(reader + 0x04u), payloadSize);
                writeU32(reader + 0x3cu, toGuestAddr(extraBuf));
                if (extraBuf == nullptr) {
                    return -9999999;
                }
            }
            const s32 dataRes = callS32(readDataFnAddr, reader, extraBuf, payloadSize, stream);
            if (dataRes != 0) {
                return dataRes;
            }
        }
        writeU16(reader + 0x38u, static_cast<u16>(payloadSize));
        writeU8(reader + 0x10u, 1u);
        const u64 seekRes =
            callU64(seekFnAddr, stream, readU32(reader + 0x14u) + readU32(reader + 0x08u));
        if (static_cast<u32>(seekRes) == 0xffffffffu) {
            callVoid(seekFnAddr, stream, 0u, 3u);
        }
    }
    return 0;
}

[[maybe_unused]] inline bool checkDerivedRtti6(const u8* typeInfo,
                                               const std::array<u32, 6>& flagAddrs,
                                               const std::array<u32, 6>& slotAddrs,
                                               const std::array<u32, 6>& values) {
    const u32 targetAddr = toGuestAddr(typeInfo);
    for (size_t i = 0; i < 6u; ++i) {
        if (readGuestU32(flagAddrs[i]) == 0u) {
            writeGuestU32(flagAddrs[i], 1u);
            writeGuestU32(slotAddrs[i], values[i]);
        }
        if (targetAddr == slotAddrs[i]) {
            return true;
        }
    }
    return false;
}

} // namespace

namespace xlink2 {

s32 submitVideoDecodePacket03cc8024(u8* decoder, const u8* packetData, u32 packetSize) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    u8* const buf = stackBuf.ptr()->data();
    writeU32(buf + 0x00u, 0u);
    writeU32(buf + 0x04u, 0u);
    writeU32(buf + 0x08u, 0u);

    if (decoder == nullptr || packetData == nullptr) {
        return -1;
    }
    if (packetSize >= 0x12c1u || packetSize == 0u) {
        return -2;
    }
    const s32 state = readS32(decoder + 0x10f28u);
    if (state == 1 || state == 2 || state == 4) {
        return -4;
    }
    callVoid(0x03cc7e58u, decoder);
    if (packetSize >= 0x12c1u) {
        return -2;
    }

    u8* const ringBuf = decoder + 0x209fcu;
    const s32 hdrLen = callS32(0x03cc7ea8u, readU16(decoder + 0x27cc8u),
                               readU16(decoder + 0x27ccau), packetSize, buf + 0x18u, ringBuf);
    callVoid(kCafeOsMemcpyAddr, ringBuf + static_cast<u32>(hdrLen), packetData, packetSize);
    writeU8(ringBuf + static_cast<u32>(hdrLen) + packetSize, 0xffu);
    writeU8(ringBuf + static_cast<u32>(hdrLen) + packetSize + 1u, 0xffu);
    callVoid(0x03cca148u, decoder, ringBuf);
    s32 res = callS32(0x03cc916cu, decoder, decoder + 0x21cc8u, buf + 0x0cu, buf + 0x00u);
    if (res > 0) {
        res = -3;
    }
    writeS32(decoder + 0x10f28u, 1);
    return res;
}

u32 parseShaderProgramSection03c18788(u8* program, u8* sectionPtr, u32 offset, u32 size,
                                      u8* outExtra) {
    if ((offset & 0x1fu) != 0u) {
        return 0u;
    }
    const u32 endOffset = offset + size;
    botw::GuestLocal<std::array<u8, 32>> stackBuf;
    u8* const buf = stackBuf.ptr()->data();
    writeU32(buf + 0x00u, offset);

    if (callU32(0x03c17bc8u, program, sectionPtr, buf + 0x00u, endOffset) == 0u) {
        return 0u;
    }
    if (callU32(0x03c137bcu, sectionPtr, buf + 0x04u) != 0u) {
        if (callU32(0x03c17fd0u, program, readPtr(buf + 0x04u), buf + 0x00u, endOffset) == 0u) {
            return 0u;
        }
        if (callU32(0x03c18234u, program, readPtr(buf + 0x18u), buf + 0x00u, endOffset) == 0u) {
            return 0u;
        }
        if (callU32(0x03c1845cu, program, readPtr(buf + 0x0cu), buf + 0x00u, endOffset) == 0u) {
            return 0u;
        }
        if (callU32(0x03c185fcu, program, readPtr(buf + 0x08u), buf + 0x00u, endOffset) == 0u) {
            return 0u;
        }
    }
    if (outExtra != nullptr &&
        callU32(0x03c18680u, program, buf + 0x04u, buf + 0x00u, endOffset, outExtra) == 0u) {
        return 0u;
    }
    writeU32(program + 0x04u, toGuestAddr(sectionPtr));
    return 1u;
}

f32 sampleParticleLookupCurve03c251a8(f32 value, const u8* curveInfo, s32 mode) {
    const f32 halfBound = readGuestF32(0x103dab64u);
    f32 clamped = value;
    u8 useAltTable = 0u;
    if (!(value > halfBound)) {
        const f32 negBound = readGuestF32(0x103dabccu);
        if (static_cast<f32>(value - negBound) < 0.0f) {
            clamped = negBound;
        }
        useAltTable = readU8(curveInfo + 0x06u);
    } else {
        useAltTable = readU8(curveInfo + 0x06u);
        clamped = halfBound;
    }

    const f32 scaleHalf = readGuestF32(0x103dabd0u);
    const f32 normalized = static_cast<f32>(clamped + halfBound) * scaleHalf;
    const f32 tableScale = readGuestF32(0x103dabd4u);
    const u32 tableIndex = readU32(curveInfo + 0x00u);
    const u8 normalizeFlag = readU8(curveInfo + 0x04u);
    const s32 sampleIdx = ppcFctiwz(static_cast<f64>(std::fmaf(normalized, tableScale, scaleHalf)));
    const u32 tableBaseAddr = (useAltTable == 0u && mode == 2) ? 0x1047f1f0u : 0x1047f1e4u;
    u8* const tablePtr = readGuestPtr(tableBaseAddr + tableIndex * 4u);
    f32 sample = readF32(tablePtr + static_cast<u32>(sampleIdx) * 4u);

    if (normalizeFlag != 0u) {
        sample = sample / readF32(tablePtr + 0x200u);
    }

    const f32 minClamp = readGuestF32(0x103dab70u);
    if (readU8(curveInfo + 0x05u) == 0u) {
        const f32 maxClamp = readGuestF32(0x103dabd8u);
        if (sample > maxClamp) {
            return maxClamp;
        }
        return (sample >= 0.0f) ? sample : minClamp;
    }
    if (sample > halfBound) {
        return halfBound;
    }
    return (sample >= 0.0f) ? sample : minClamp;
}

void filterStreamPacketSlot03c96fb0(u8* streamCtrl, u8* packet) {
    if (packet == nullptr) {
        return;
    }
    u8* const ctx = readPtr(streamCtrl + 0x18u);
    if (readU8(ctx + 0x43au) == 0u) {
        if (readU8(streamCtrl + 0x54u) != 0u) {
            return;
        }
        if (callU32(0x03ca2d78u, ctx) == 0u) {
            return;
        }
        if (readU32(packet + 0x0cu) != 0u) {
            writeU8(streamCtrl + 0x54u, static_cast<u8>(readU8(streamCtrl + 0x54u) + 1u));
            return;
        }
    } else if (readU32(packet + 0x0cu) != 0u) {
        if (readU8(ctx + 0x43au) == 0xffu) {
            callVoid(0x03ca2b88u, ctx, 0u);
            writeU32(streamCtrl + 0x50u, 0u);
        } else {
            const u32 stride = static_cast<u32>(readU8(ctx + 0x43au));
            const u32 counter = readU32(streamCtrl + 0x50u);
            if (counter != (counter / stride) * stride) {
                writeU32(packet + 0x04u, 0u);
            }
        }
        const u32 nextCounter = readU32(streamCtrl + 0x50u) + 1u;
        const u8 limit = readU8(readPtr(streamCtrl + 0x18u) + 0x43au);
        writeU32(streamCtrl + 0x50u, nextCounter);
        if (static_cast<u32>(limit) == nextCounter) {
            writeU32(streamCtrl + 0x50u, 0u);
        }
        return;
    }
    writeU32(packet + 0x04u, 0u);
}

u8* initWaveReader03c336c4(u8* self, u8* sourceData, u32 mode) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x14u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    callVoid(0x03c2c320u, self + 0x0cu);
    writeU8(self + 0x10u, static_cast<u8>(mode));
    if (mode == 0u) {
        if (callU32(0x03c3368cu, sourceData) != 0u) {
            writeU32(self + 0x00u, toGuestAddr(sourceData));
            u8* const infoSection = callPtr(0x03c335d4u, sourceData);
            u8* const dataSection = callPtr(0x03c33630u, sourceData);
            if (infoSection != nullptr && dataSection != nullptr &&
                readU32(infoSection) == 0x494e464fu && readU32(dataSection) == 0x44415441u) {
                writeU32(self + 0x04u, toGuestAddr(infoSection + 0x08u));
                writeU32(self + 0x08u, toGuestAddr(dataSection + 0x08u));
            }
        }
    } else if (mode == 1u) {
        writeU32(self + 0x0cu, toGuestAddr(sourceData));
    }
    return self;
}

u8* initSoundArchiveReader03c15510(u8* self, u8* sourceData) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x0cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    if (callU32(0x03c154d8u, sourceData) != 0u) {
        u8* const infoSection = callPtr(0x03c153c4u, sourceData);
        u8* const fileSection = callPtr(0x03c15420u, sourceData);
        u8* const infxSection = callPtr(0x03c1547cu, sourceData);
        if (infoSection != nullptr && fileSection != nullptr &&
            readU32(infoSection) == 0x494e464fu && readU32(fileSection) == 0x46494c45u) {
            if (infxSection != nullptr) {
                if (readU32(infxSection) != 0x494e4658u) {
                    return self;
                }
                writeU32(self + 0x08u, toGuestAddr(infxSection + 0x08u));
            }
            writeU32(self + 0x00u, toGuestAddr(infoSection + 0x08u));
            writeU32(self + 0x04u, toGuestAddr(fileSection + 0x08u));
        }
    }
    return self;
}

u32 selectActiveStreamTrack03cae2c8(u8* selector, u32 requestedTrack) {
    botw::GuestLocal<std::array<u8, 8>> trackState;
    u8* const statePtr = trackState.ptr()->data();

    auto queryTrack = [&](u32 trackId) -> bool {
        const u64 val = callU64(0x03ca2e58u, readPtr(selector + 0x1cu), trackId);
        writeU32(statePtr + 0x00u, static_cast<u32>(val >> 32));
        writeU32(statePtr + 0x04u, static_cast<u32>(val));
        return callU32(0x03cae128u, selector, trackId, statePtr) != 0u;
    };

    if (queryTrack(requestedTrack)) {
        return requestedTrack;
    }
    if (requestedTrack == 0u) {
        return 0xffffffffu;
    }
    if (requestedTrack == 1u) {
        if (queryTrack(2u)) {
            return 2u;
        }
        return queryTrack(3u) ? 3u : 0xffffffffu;
    }
    if (requestedTrack > 2u) {
        if (requestedTrack != 3u) {
            return 0xffffffffu;
        }
        if (queryTrack(1u)) {
            return 1u;
        }
        return queryTrack(2u) ? 2u : 0xffffffffu;
    }
    if (queryTrack(1u)) {
        return 1u;
    }
    return queryTrack(3u) ? 3u : 0xffffffffu;
}

u32 copyStreamMetadata03c97d20(u8* reader, u8* packet, u8* outChanged, u8* allocator) {
    if (packet == nullptr || outChanged == nullptr) {
        return 0xff676984u;
    }
    u8* const rootCtx = readPtr(readPtr(readPtr(reader + 0x18u)) + 0x4cu);
    const u32 slotIdx = callU32(0x03c936dcu, 3u);
    u8* const metaOwner = readPtr(readPtr(rootCtx + 0x50u) + slotIdx * 4u);
    u8* const metaTable = metaOwner + 0x128u;
    if (toGuestAddr(metaTable) == 0u) {
        return 0xff676988u;
    }

    const u32 packetTag = readU32(packet + 0x1cu);
    if (readU8(readPtr(reader + 0x18u) + 0x439u) == 0u) {
        u32 metaSize = 0u;
        u8* metaSrc = nullptr;
        if (readU32(reader + 0x44u) != packetTag) {
            metaSize = callU32(0x03c9b1d0u, metaTable);
            metaSrc = callPtr(0x03c9b2acu, metaTable, readU32(packet + 0x1cu));
            if (metaSrc == nullptr) {
                metaSize = 0u;
            }
            writeU32(reader + 0x44u, readU32(packet + 0x1cu));
        }
        if (metaSize != 0u) {
            const u32 curLen = readU32(packet + 0x04u);
            u8* const combined =
                callPtr(kCafeOsMemAllocFromAllocatorAddr, allocator, metaSize + curLen);
            if (combined == nullptr) {
                return 0xff676981u;
            }
            if (metaSrc == nullptr) {
                return 0xff676984u;
            }
            callVoid(kCafeOsMemcpyAddr, combined, metaSrc, metaSize);
            callVoid(kCafeOsMemcpyAddr, combined + metaSize, readPtr(packet + 0x00u), curLen);
            writeU32(packet + 0x00u, toGuestAddr(combined));
            writeU32(packet + 0x04u, curLen + metaSize);
            writeU8(outChanged, 1u);
        }
    } else if (readU32(reader + 0x44u) != packetTag) {
        writeU32(reader + 0x44u, packetTag);
    }
    return 0u;
}

u32 advanceStreamChunkOffset03caa660(u8* reader, u8* stream, u8* outRemaining, u8* outOffset64,
                                     u32 targetEnd) {
    if (stream == nullptr || outRemaining == nullptr || outOffset64 == nullptr || targetEnd == 0u) {
        return 0xff676984u;
    }

    u8* const ctx = readPtr(reader + 0x60u);
    u32 posHi = readU32(stream + 0x08u);
    u32 posLo = readU32(stream + 0x0cu);
    u32 retCode = 0x1e848au;
    if (readU32(ctx + 0x4b8u) != 0u || readU32(ctx + 0x4bcu) != 0u) {
        posHi = readU32(ctx + 0x4b8u);
        posLo = readU32(ctx + 0x4bcu);
        retCode = 0x1e8487u;
    }

    const u32 baseHi = readU32(stream + 0x20u);
    const u32 baseLo = readU32(stream + 0x24u);
    u32 remaining = targetEnd - posLo;
    writeU32(outRemaining, remaining);
    writeU32(reader + 0x64u, remaining);
    if (remaining == 0u) {
        return 0u;
    }

    if (remaining < 8u) {
        const s32 backStep = -static_cast<s32>((8u - remaining) & 0xffu);
        callVoid(0x03ca8288u, stream, backStep, 2u);
        posHi = readU32(stream + 0x08u);
        posLo = readU32(stream + 0x0cu);
        remaining = targetEnd - posLo;
        writeU32(outRemaining, remaining);
        writeU32(reader + 0x64u, remaining);
    }

    const u64 pos64 = (static_cast<u64>(posHi) << 32) | static_cast<u64>(posLo);
    const u64 base64 = (static_cast<u64>(baseHi) << 32) | static_cast<u64>(baseLo);
    const u64 cmpSum = pos64 + base64;
    const u32 cmpHi = static_cast<u32>(cmpSum >> 32);
    const u32 cmpLo = static_cast<u32>(cmpSum);
    if (readU32(reader + 0x68u) == cmpHi && readU32(reader + 0x6cu) == cmpLo) {
        const u32 borrow = (targetEnd < posLo) ? 1u : 0u;
        if (posHi + borrow == 0u && remaining == targetEnd - posLo) {
            return 0xff676988u;
        }
    }

    writeU32(reader + 0x70u, posLo);
    const u32 carry = ((posLo + baseLo) < posLo) ? 1u : 0u;
    const u32 outHi = baseHi + carry;
    const u32 outLo = posLo + baseLo;
    writeU32(outOffset64 + 0x04u, outLo);
    writeU32(outOffset64 + 0x00u, outHi);
    writeU32(reader + 0x68u, outHi);
    writeU32(reader + 0x6cu, outLo);
    return retCode;
}

u8* constructSoundPlayerBase03c3a4d8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x210u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03c39888u, self);

    u8* const listA = self + 0x178u;
    initInlineLinkList(listA);
    writeU32(listA + 0x08u, 0x103dbfa8u);

    u8* const listB = self + 0x184u;
    initInlineLinkList(listB);
    writeU32(listB + 0x08u, 0x103dbfc0u);

    writeU32(self + 0x174u, 0x103ddb50u);
    writeU32(self + 0x18cu, 0x103ddbc0u);
    writeU32(self + 0x180u, 0x103ddba8u);
    callVoid(0x03c33b24u, self + 0x1b0u);

    u8* const stateBytes = self + 0x1c4u;
    writeU8(stateBytes + 0x04u, 0u);
    writeU8(stateBytes + 0x00u, 0u);
    writeU8(stateBytes + 0x02u, 0u);
    writeU8(stateBytes + 0x03u, 0u);
    writeU8(stateBytes + 0x01u, 0u);

    writeU32(self + 0x1f4u, 0u);
    writeU8(self + 0x1dfu, 0u);
    writeU32(self + 0x1e0u, 0u);
    writeU8(self + 0x1ddu, 0u);
    writeU32(self + 0x1f0u, 0u);
    writeU8(self + 0x1deu, 0u);

    u8* const tailBlock = self + 0x1f8u;
    writeU32(tailBlock + 0x00u, 0u);
    writeU32(tailBlock + 0x14u, 0u);
    writeU32(tailBlock + 0x0cu, 0xffffffffu);
    writeU32(tailBlock + 0x10u, 0u);
    writeU32(tailBlock + 0x04u, 0u);
    writeU32(tailBlock + 0x08u, 0u);
    return self;
}

f32 wrapParticleCurveTime03c05c38(f32 timeVal, const u8* curve, u8* outCycleBias) {
    const f32 baseBias = readF32(curve + 0x14u);
    writeF32(outCycleBias, baseBias);

    const f32 minTime = readF32(curve + 0x08u);
    const f32 maxTime = readF32(curve + 0x0cu);
    if (!(timeVal < minTime) && !(timeVal > maxTime)) {
        return timeVal;
    }

    const f32 lowDelta = static_cast<f32>(minTime - timeVal);
    const u16 flags = readU16(curve + 0x00u);
    u32 isHighSide = 0u;
    u32 wrapMode = 0u;
    f32 delta = lowDelta;
    if (!(lowDelta > readGuestF32(0x103d3144u))) {
        wrapMode = (static_cast<u32>(flags) >> 12) & 3u;
        if (wrapMode == 0u) {
            return maxTime;
        }
        delta = static_cast<f32>(timeVal - maxTime);
        isHighSide = 1u;
    } else {
        wrapMode = (static_cast<u32>(flags) >> 8) & 3u;
        if (wrapMode == 0u) {
            return minTime;
        }
    }

    const f32 span = static_cast<f32>(maxTime - minTime);
    const u32 cycleCount = static_cast<u32>(ppcFctiwz(static_cast<f64>(delta / span)));
    const f32 cycleFloat = int32ToF32ViaBias(static_cast<s32>(cycleCount), 0x103d3148u);
    const f32 remainder = std::fmaf(-span, cycleFloat, delta);

    u32 useMinOrigin = 1u;
    if (wrapMode == 3u) {
        const f32 nextCycle = int32ToF32ViaBias(static_cast<s32>(cycleCount + 1u), 0x103d3148u);
        f32 stepOffset = nextCycle * readF32(curve + 0x18u);
        if (isHighSide == 0u) {
            stepOffset = -stepOffset;
        }
        writeF32(outCycleBias, baseBias + stepOffset);
        if (isHighSide == 1u) {
            return static_cast<f32>(minTime + remainder);
        }
    } else {
        if (wrapMode == 2u && (cycleCount & 1u) == 0u) {
            useMinOrigin = 0u;
        }
        if (useMinOrigin == isHighSide) {
            return static_cast<f32>(minTime + remainder);
        }
    }
    return static_cast<f32>(maxTime - remainder);
}

u8* constructSoundSystemEngine03c3c740(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1accu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x00u, 0u);

    initInlineLinkList(self + 0x2fcu);

    callVoid(0x03c17d10u, self + 0x308u);
    writeU32(self + 0x33cu, 0x103dbfe8u);

    callVoid(0x03c17d10u, self + 0x344u);
    writeU32(self + 0x378u, 0x103dc018u);

    u8* const nodePool = self + 0x380u;
    u8* const listHead = nodePool + 0x04u;
    writeU32(nodePool + 0x00u, 0u);
    writeU32(nodePool + 0x08u, toGuestAddr(listHead));
    writeU32(listHead, toGuestAddr(listHead));

    u8* const allocList = self + 0x38cu;
    initInlineLinkList(allocList);

    writeU32(self + 0x1598u, 0u);
    writeU32(self + 0x1ac4u, 0u);
    writeU32(self + 0x1ac8u, 0u);
    callVoid(0x03c14788u, allocList, self + 0x398u, 0x1200u, 0x90u);
    callVoid(kCafeOsMemsetAddr, self + 0x40u, 0u, 0x27fu);
    return self;
}

bool checkDerivedRttiA02034280(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x10486b28u, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x10486b24u, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x10006470u, 0x10006460u, 0x10006450u, 0x10006430u, 0x10006420u, 0x10006340u});
}

bool checkDerivedRttiB020396c4(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x10486b78u, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x10486b7cu, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x10007294u, 0x10007284u, 0x10007244u, 0x100071d4u, 0x1000718cu, 0x10007114u});
}

bool checkDerivedRttiC0204ea20(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x10486c00u, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x10486bfcu, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x1000823cu, 0x1000822cu, 0x1000821cu, 0x10008194u, 0x1000814cu, 0x1000806cu});
}

bool checkDerivedRttiD021d6454(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x1048868cu, 0x10487b18u, 0x10487614u, 0x10486d78u, 0x10485ed4u, 0x10485ed0u},
        {0x10488690u, 0x10487b1cu, 0x10487618u, 0x10486e2cu, 0x10486d3cu, 0x10486d38u},
        {0x100474e8u, 0x100474d8u, 0x100474c8u, 0x100474b8u, 0x100474a8u, 0x10047498u});
}

bool checkDerivedRttiE02264d34(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x104891ccu, 0x1048739cu, 0x10487388u, 0x10487130u, 0x10485ed4u, 0x10485ed0u},
        {0x104891d0u, 0x104873a0u, 0x10487384u, 0x10487158u, 0x10486d3cu, 0x10486d38u},
        {0x10065e58u, 0x10065e20u, 0x10065e10u, 0x10065e00u, 0x10065df0u, 0x10065de0u});
}

bool checkDerivedRttiF023b94a4(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x1048a68cu, 0x104891ecu, 0x10487388u, 0x10487130u, 0x10485ed4u, 0x10485ed0u},
        {0x1048a690u, 0x104891f0u, 0x10487384u, 0x10487158u, 0x10486d3cu, 0x10486d38u},
        {0x1009f518u, 0x1009f508u, 0x1009f4f8u, 0x1009f4e8u, 0x1009f4d8u, 0x1009f4c8u});
}

bool checkDerivedRttiG02479298(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x10488f34u, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x10488f38u, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x100bf4c4u, 0x100bf4b4u, 0x100bf474u, 0x100bf414u, 0x100bf3dcu, 0x100bf3ccu});
}

bool checkDerivedRttiH02483c9c(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x10488d50u, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x1048a3b0u, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x100c12bcu, 0x100c12acu, 0x100c129cu, 0x100c126cu, 0x100c124cu, 0x100c123cu});
}

bool checkDerivedRttiI0248bab8(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x10487aa4u, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x10487aa0u, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x100c1e44u, 0x100c1e34u, 0x100c1df4u, 0x100c1d84u, 0x100c1d4cu, 0x100c1cd4u});
}

bool checkDerivedRttiJ024914b4(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x104879bcu, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x104879c8u, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x100c294cu, 0x100c291cu, 0x100c28ecu, 0x100c28bcu, 0x100c28acu, 0x100c27ccu});
}

bool checkDerivedRttiK024bc920(u8* obj, const u8* typeInfo) {
    (void)obj;
    return checkDerivedRtti6(
        typeInfo, {0x10488100u, 0x104867bcu, 0x10486330u, 0x10485ce0u, 0x10485cd8u, 0x10485cd0u},
        {0x10488104u, 0x104867b8u, 0x10486334u, 0x10485ce4u, 0x10485cdcu, 0x10485cd4u},
        {0x100c5fbcu, 0x100c5facu, 0x100c5f9cu, 0x100c5f64u, 0x100c5f54u, 0x100c5f44u});
}

bool hasInventoryCategoryItem02a274b4(u8* unusedCtx, u32 category) {
    (void)unusedCtx;
    u8* const mgr = readGuestPtr(0x1047be88u);
    if (mgr == nullptr) {
        return false;
    }
    const u32 arg = callU32(0x036723a0u, mgr);
    if (category == 0u) {
        return callS32(0x03679988u, mgr, arg) > 0 || callS32(0x036799c8u, mgr, arg) > 0 ||
               callS32(0x036799a8u, mgr, arg) > 0;
    }
    if (category == 1u) {
        return callS32(0x03679948u, mgr, arg) > 0 || callS32(0x03679968u, mgr, arg) > 0;
    }
    if (category == 2u) {
        return callS32(0x03679988u, mgr, arg) > 0 || callS32(0x036799c8u, mgr, arg) > 0;
    }
    return false;
}

void updateActorXLinkState024bb908(u8* actor) {
    u8* const xlinkUser = readPtr(actor + 0x394u);
    if (xlinkUser == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 32>> strBuf;
    u8* const buf = strBuf.ptr()->data();
    setGuestSafeString(buf + 0x00u, 0x10263a00u);
    writeU32(buf + 0x10u, readGuestU32(0x100c5f08u));
    writeU32(buf + 0x14u, readGuestU32(0x100c5f0cu));

    const u32 eventActive = callU32(0x0370f4fcu, xlinkUser, 3u, buf + 0x00u, buf + 0x10u, 1u);
    const u16 flags = readU16(actor + 0x1014u);
    if ((flags & 1u) == 0u) {
        if (eventActive != 0u && (flags & 2u) == 0u) {
            callVoid(0x024bb3d4u, actor, buf + 0x00u);
        }
    } else if ((flags & 2u) == 0u) {
        bool runExitHook = true;
        if (eventActive != 0u) {
            if (callU32(0x02c19940u, actor) == 0u) {
                runExitHook = false;
            } else {
                writeU16(actor + 0x1014u, static_cast<u16>(flags | 2u));
            }
        }
        if (runExitHook) {
            callVoid(0x024bb884u, actor, buf + 0x00u);
        }
    }

    writeU32(buf + 0x18u, readGuestU32(0x100c5f00u));
    writeU32(buf + 0x1cu, readGuestU32(0x100c5f04u));
    const u32 checkDone = callU32(0x03712d8cu, xlinkUser, 0u, 0u, buf + 0x18u);
    if (checkDone != 0u || callU32(0x0370e3bcu, xlinkUser, 0u, 0u) != 0u) {
        writeU16(actor + 0x1014u, static_cast<u16>(readU16(actor + 0x1014u) & 0xfffdu));
    }
}

void updateActorCarryAttachment0201292c(u8* actor) {
    u8* const sysMgr = readGuestPtr(0x1047c318u);
    if (sysMgr != nullptr && readU32(sysMgr + 0x11cu) != 0u) {
        u8* const targetObj = callPtr(0x0200f9d4u, actor);
        if (targetObj != nullptr) {
            const u32 flags = readU32(actor + 0x1804u);
            if (((flags >> 28) & 1u) == 0u) {
                if (((flags >> 29) & 1u) != 0u) {
                    u8* const nodeA = callPtr(0x0313bc48u, targetObj);
                    if (nodeA != nullptr) {
                        u8* const nodeB = callPtr(0x0313c2dcu, nodeA, 0u);
                        if (nodeB != nullptr) {
                            callVoid(0x0378a374u, nodeB, 0u);
                        }
                    }
                }
            } else {
                botw::GuestLocal<std::array<u8, 24>> posPair;
                u8* const pairBuf = posPair.ptr()->data();
                u8* attachTarget = nullptr;
                if (readS32(actor + 0x16dcu) == 3) {
                    callVoid(0x0379864cu, actor, pairBuf);
                    callVoid(0x03138188u, targetObj, pairBuf);
                    attachTarget = callPtr(0x0313bba4u, targetObj, 0u);
                } else {
                    const f32 posX = readF32(targetObj + 0x38u);
                    const f32 posY = readF32(targetObj + 0x3cu);
                    const f32 posZ = readF32(targetObj + 0x40u);
                    writeF32(pairBuf + 0x00u, posX);
                    writeF32(pairBuf + 0x04u, readGuestF32(0x100034a8u));
                    writeF32(pairBuf + 0x08u, posZ);
                    writeF32(pairBuf + 0x0cu, posX);
                    writeF32(pairBuf + 0x10u, posY);
                    writeF32(pairBuf + 0x14u, posZ);
                    callVoid(0x03138188u, targetObj, pairBuf);
                    attachTarget = callPtr(0x0313bba4u, targetObj, 0u);
                }
                if (attachTarget != nullptr) {
                    callVoid(0x03138188u, attachTarget, pairBuf);
                    callVoid(0x0379b9c0u, actor);
                    return;
                }
            }
        }
    }
    callVoid(0x0379b9c0u, actor);
}

u8* constructActorPhysicsCtrl029c84d4(u8* self, u32 initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xacu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x029c9130u, self, initArg);
    const u32 ownerVal = readU32(self + 0x00u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x10u, 0x1017e0c0u);

    u8* const subCtrl = self + 0x24u;
    writeU32(subCtrl + 0x00u, 0u);
    writeU32(subCtrl + 0x84u, 0x1017e040u);

    u8* const innerNode = subCtrl + 0x04u;
    writeU32(innerNode + 0x04u, ownerVal);
    writeU32(innerNode + 0x00u, 0x1017e050u);
    writeU8(innerNode + 0x08u, 0u);
    callVoid(0x031764d8u, innerNode + 0x0cu, ownerVal);

    writeU32(subCtrl + 0x5cu, 0u);
    const u32 vecX = readGuestU32(0x10549dd0u);
    const u32 vecY = readGuestU32(0x10549dd4u);
    const u32 vecZ = readGuestU32(0x10549dd8u);
    writeU32(subCtrl + 0x60u, vecX);
    writeU32(subCtrl + 0x64u, vecY);
    writeU32(subCtrl + 0x68u, vecZ);
    writeU32(subCtrl + 0x6cu, vecX);
    writeU32(subCtrl + 0x70u, vecY);
    writeU32(subCtrl + 0x74u, vecZ);
    writeU32(subCtrl + 0x7cu, 0u);
    writeU32(subCtrl + 0x78u, 0u);
    writeU8(subCtrl + 0x80u, 0u);
    return self;
}

u8* constructActorMessageState02a2b7dc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xccu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, toGuestAddr(self + 0x0cu));
    writeU32(self + 0x04u, 0x10263910u);
    writeU32(self + 0x08u, 0x80u);
    writeU32(self + 0x04u, 0x10263950u);
    callVoid(0x030b0fbcu, self);
    writeU32(self + 0x04u, 0x10187c9cu);
    writeU8(readPtr(self + 0x00u), readGuestU8(0x10263a00u));
    writeU32(self + 0x04u, 0x10187cccu);

    const u32 defFloat = readGuestU32(0x10187be8u);
    writeU32(self + 0x94u, 0u);
    writeU32(self + 0x8cu, defFloat);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x90u, defFloat);
    callVoid(0x037e5ec0u, self + 0x9cu);
    return self;
}

BOTW_EXPORT(0x03cc8024, &xlink2::submitVideoDecodePacket03cc8024);
BOTW_EXPORT(0x03c18788, &xlink2::parseShaderProgramSection03c18788);
BOTW_EXPORT(0x03c251a8, &xlink2::sampleParticleLookupCurve03c251a8);
BOTW_EXPORT(0x03c96fb0, &xlink2::filterStreamPacketSlot03c96fb0);
BOTW_EXPORT(0x03c336c4, &xlink2::initWaveReader03c336c4);
BOTW_EXPORT(0x03c15510, &xlink2::initSoundArchiveReader03c15510);
BOTW_EXPORT(0x03cae2c8, &xlink2::selectActiveStreamTrack03cae2c8);
BOTW_EXPORT(0x03c97d20, &xlink2::copyStreamMetadata03c97d20);
BOTW_EXPORT(0x03caa660, &xlink2::advanceStreamChunkOffset03caa660);
BOTW_EXPORT(0x03c3a4d8, &xlink2::constructSoundPlayerBase03c3a4d8);
BOTW_EXPORT(0x03c05c38, &xlink2::wrapParticleCurveTime03c05c38);
BOTW_EXPORT(0x03c3c740, &xlink2::constructSoundSystemEngine03c3c740);
BOTW_EXPORT(0x02034280, &xlink2::checkDerivedRttiA02034280);
BOTW_EXPORT(0x020396c4, &xlink2::checkDerivedRttiB020396c4);
BOTW_EXPORT(0x0204ea20, &xlink2::checkDerivedRttiC0204ea20);
BOTW_EXPORT(0x021d6454, &xlink2::checkDerivedRttiD021d6454);
BOTW_EXPORT(0x02264d34, &xlink2::checkDerivedRttiE02264d34);
BOTW_EXPORT(0x023b94a4, &xlink2::checkDerivedRttiF023b94a4);
BOTW_EXPORT(0x02479298, &xlink2::checkDerivedRttiG02479298);
BOTW_EXPORT(0x02483c9c, &xlink2::checkDerivedRttiH02483c9c);
BOTW_EXPORT(0x0248bab8, &xlink2::checkDerivedRttiI0248bab8);
BOTW_EXPORT(0x024914b4, &xlink2::checkDerivedRttiJ024914b4);
BOTW_EXPORT(0x024bc920, &xlink2::checkDerivedRttiK024bc920);
BOTW_EXPORT(0x02a274b4, &xlink2::hasInventoryCategoryItem02a274b4);
BOTW_EXPORT(0x024bb908, &xlink2::updateActorXLinkState024bb908);
BOTW_EXPORT(0x0201292c, &xlink2::updateActorCarryAttachment0201292c);
BOTW_EXPORT(0x029c84d4, &xlink2::constructActorPhysicsCtrl029c84d4);
BOTW_EXPORT(0x02a2b7dc, &xlink2::constructActorMessageState02a2b7dc);

} // namespace xlink2
