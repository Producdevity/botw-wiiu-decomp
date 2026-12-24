#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsGX2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kCafeOsGX2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kCafeOsGX2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kCafeOsGX2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kCafeOsMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kCafeOsMemFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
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

[[maybe_unused]] inline bool isOffsetGuestNull(const u8* base, u32 offset) {
    return static_cast<u32>(toGuestAddr(base) + offset) == 0u;
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS16(u8* ptr, s16 val) {
    *reinterpret_cast<botw::be<s16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, const void* target) {
    writeU32(ptr, toGuestAddr(target));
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

[[maybe_unused]] inline void feedCrc64Word(u32& hi, u32& lo, u32 word) {
    for (u32 shift = 24u;; shift -= 8u) {
        const u8 byteVal = static_cast<u8>((word >> shift) & 0xffu);
        const u32 tableOff = ((lo ^ static_cast<u32>(byteVal)) & 0xffu) * 8u;
        const u32 nextLo = readGuestU32(0x103fcd88u + tableOff + 4u) ^ ((hi << 24u) | (lo >> 8u));
        const u32 nextHi = readGuestU32(0x103fcd88u + tableOff) ^ (hi >> 8u);
        hi = nextHi;
        lo = nextLo;
        if (shift == 0u) {
            break;
        }
    }
}

[[maybe_unused]] inline void copySafeStringIntoFixedBuffer(u8* dstStrObj, u8* srcSafeStr) {
    u8* const dstBuf = readPtr(dstStrObj + 0x00u);
    const u32 vtblAddr = readU32(srcSafeStr + 0x04u);
    callVoid(readGuestU32(vtblAddr + 0x1cu), srcSafeStr);
    u8* const srcPtr = readPtr(srcSafeStr + 0x00u);
    if (dstBuf == srcPtr) {
        return;
    }

    callVoid(readU32(readPtr(srcSafeStr + 0x04u) + 0x1cu), srcSafeStr);
    const u8 nulChar = readGuestU8(0x10263a00u);
    const u8* scanPtr = readPtr(srcSafeStr + 0x00u);
    s32 len = 0;
    while (*scanPtr != nulChar) {
        ++len;
        ++scanPtr;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
    const s32 cap = readS32(dstStrObj + 0x08u);
    if (cap <= len) {
        len = cap - 1;
    }
    callVoid(kCafeOsBlockMoveAddr, dstBuf, srcPtr, static_cast<u32>(len), 0u);
    dstBuf[len] = nulChar;
}

[[maybe_unused]] inline void initFixedSafeStringStorage(u8* strObj, u32 cap, u32 vtblAddr) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x08u, cap);
    writeU32(strObj + 0x04u, 0x10263950u);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, vtblAddr);
}

[[maybe_unused]] inline s32 updateShaderBlockCommon(u8* self, u32 slotIdx, u32 param2, u8 val,
                                                    u32 entryStride, u32 slotStride,
                                                    u32 slotCountOff, u32 slotPtrOff,
                                                    u32 stateBaseOff, u32 dataOff, u32 strideOff,
                                                    u32 biasOff, u32 valOff, u32 scaleOff) {
    u8* slotCounter = readPtr(self + 0x18u);
    if (slotIdx < readU32(self + 0x14u)) {
        slotCounter += static_cast<std::ptrdiff_t>(slotIdx * 4u);
    }
    writeS32(slotCounter, 0);

    const u32 activeCount = readU32(self + 0x10u);
    if (activeCount == 0u) {
        return 0;
    }

    const u32 capCount = readU32(self + 0x08u);
    const u32 limit = activeCount <= capCount ? activeCount : capCount;
    u8* const entriesBase = readPtr(self + 0x0cu);
    u8* const entriesEnd = entriesBase + static_cast<std::ptrdiff_t>(limit * entryStride);
    if (entriesBase == entriesEnd) {
        return 0;
    }

    for (u8* entry = entriesBase; entry != entriesEnd;
         entry += static_cast<std::ptrdiff_t>(entryStride)) {
        const u32 idx = static_cast<u32>(entry - entriesBase) / entryStride;
        const u32 vtbl = readU32(self + 0x00u);
        if (callS32(readGuestU32(vtbl + 0xa4u), self, idx) == 0) {
            continue;
        }
        const u32 enabled =
            callU32(readGuestU32(readU32(self + 0x00u) + 0x114u), self, entry, slotIdx, param2);
        u8* targetEntry = readPtr(self + 0x0cu);
        if (idx < readU32(self + 0x08u)) {
            targetEntry += static_cast<std::ptrdiff_t>(idx * entryStride);
        }
        u8* flagSlot = readPtr(targetEntry + slotPtrOff);
        if (slotIdx < readU32(targetEntry + slotCountOff)) {
            flagSlot += static_cast<std::ptrdiff_t>(slotIdx * slotStride);
        }
        const u32 prevFlags = readU32(flagSlot);
        if (((enabled ^ 1u) & 0xffu) == 0u) {
            writeU32(flagSlot, prevFlags & 0xfffffffeu);
        } else {
            writeU32(flagSlot, prevFlags | 1u);
        }
        if (enabled != 0u) {
            u8* slotData = readPtr(entry + slotPtrOff);
            if (slotIdx < readU32(entry + slotCountOff)) {
                slotData += static_cast<std::ptrdiff_t>(slotIdx * slotStride);
            }
            writeU8(slotData + valOff, val);
            const u32 computed = readU32(slotData + dataOff) +
                                 readU32(slotData + strideOff) * static_cast<u32>(val) *
                                     static_cast<u32>(readU16(slotData + scaleOff)) +
                                 readU32(slotData + biasOff);
            writeU32(slotData + stateBaseOff, computed);
            writeS32(slotCounter, readS32(slotCounter) + 1);
        }
    }
    return readS32(slotCounter);
}

[[maybe_unused]] inline void copy4x4Bytes(u8* dst, const u8* src) {
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        writeU32(dst + offset, readU32(src + offset));
    }
}

[[maybe_unused]] inline void copy112Bytes(u8* dst, const u8* src) {
    for (u32 offset = 0u; offset < 0x70u; offset += 4u) {
        writeU32(dst + offset, readU32(src + offset));
    }
}

} // namespace

namespace sead {

void renderDeferredPass_03a06ef4(u8* self, u8* drawCtx, u32 viewIdx) {
    u8* entry = readPtr(self + 0x08u);
    if (viewIdx < readU32(self + 0x04u)) {
        entry += static_cast<std::ptrdiff_t>(viewIdx * 0x3444u);
    }

    if (readU32(entry + 0x1560u) == 0u) {
        const f32 biasF32 = readGuestF32(0x1035696cu);
        const f32 widthF = readF32(entry + 0xfc0u) - readF32(entry + 0xfb8u);
        const s32 width =
            (widthF >= biasF32)
                ? static_cast<s32>(static_cast<u32>(static_cast<s32>(widthF - biasF32)) +
                                   0x80000000u)
                : static_cast<s32>(widthF);
        const f32 heightF = readF32(entry + 0xfc4u) - readF32(entry + 0xfbcu);
        const s32 height =
            (heightF >= biasF32)
                ? static_cast<s32>(static_cast<u32>(static_cast<s32>(heightF - biasF32)) +
                                   0x80000000u)
                : static_cast<s32>(heightF);

        botw::GuestLocal<std::array<u8, 8>> nameStrBuf{};
        u8* const nameStr = nameStrBuf.ptr()->data();
        writeU32(nameStr + 0x00u, 0x103569acu);
        writeU32(nameStr + 0x04u, 0x10263910u);

        u8* const texObj = callPtr(0x03ac47c0u, readGuestPtr(0x1047eb9cu), drawCtx, nameStr,
                                   readU32(self + 0x1cu), width, height, 1u, 0u, 0u, 1u, 0u);
        writePtr(entry + 0x1560u, texObj);
        callVoid(0x02f4c3c0u, entry + 0xff0u, texObj, static_cast<u32>(readU8(entry + 0x1096u)),
                 static_cast<u32>(readU16(entry + 0x1094u)));
        callVoid(0x03a82dc8u, entry + 0x156cu, readPtr(entry + 0x1560u));
        writeU32(entry + 0xfecu, 0u);
    }

    callVoid(0x03a775ecu, entry + 0x420u, drawCtx);

    botw::GuestLocal<std::array<u8, 0xa0>> stateBuf{};
    u8* const state = stateBuf.ptr()->data();
    callVoid(0x030c0928u, state);
    writeU32(state + 0x04u, readU32(state + 0x04u) & 0xfffffff9u);
    writeU32(state + 0x18u, readU32(state + 0x18u) & 0xffff00ffu);
    callVoid(0x030c0a80u, state, drawCtx);
    callVoid(0x03a068a8u, entry + 0xfb0u, drawCtx);

    u8* const sysMgr = readGuestPtr(0x1047e550u);
    u8* holderPtr = nullptr;
    if (readU32(sysMgr + 0x30u) > 4u) {
        holderPtr = readPtr(sysMgr + 0x34u) + 0x2b0;
    }
    u8* const holder = readPtr(holderPtr);
    u8* progPtr = readPtr(holder + 0x10u);
    if (readU32(holder + 0x0cu) > 2u) {
        progPtr += 0x158;
    }
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);

    const u8* const blockTable = readPtr(progPtr + 0x3cu);
    const u32 blockSize = readU32(entry + 0x2e64u);
    const u32 blockData = readU32(entry + 0x2e68u);
    if (readS32(blockTable) != -1) {
        if (readS8(blockTable + 0x01u) != -1) {
            callVoid(kCafeOsGX2SetPixelUniformBlockAddr,
                     static_cast<s32>(readS8(blockTable + 0x01u)), blockData, blockSize);
        }
        if (readS8(blockTable + 0x00u) != -1) {
            callVoid(kCafeOsGX2SetVertexUniformBlockAddr,
                     static_cast<s32>(readS8(blockTable + 0x00u)), blockData, blockSize);
        }
        if (readS8(blockTable + 0x02u) != -1) {
            callVoid(kCafeOsGX2SetGeometryUniformBlockAddr,
                     static_cast<s32>(readS8(blockTable + 0x02u)), blockData, blockSize);
        }
    }

    u8* uboEntry = readPtr(progPtr + 0x4cu);
    if (readU32(progPtr + 0x48u) > 1u) {
        uboEntry += 0x0c;
    }
    callVoid(0x03a833ecu, entry + 0x99cu, drawCtx, uboEntry, 0xffffffffu, 0u);
    callVoid(0x03a84740u, readGuestPtr(0x1047ec50u) + 0x5b0, drawCtx);

    if (((readU32(self + 0x10u) >> 10u) & 1u) != 1u) {
        u8* const drawMgr = readGuestPtr(0x1047ebc0u);
        if (readU32(drawMgr + 0x3c8u) != 0u) {
            callVoid(kCafeOsGX2DrawIndexedEx2Addr, readU32(drawMgr + 0x3b8u),
                     readU32(drawMgr + 0x3c8u), readU32(drawMgr + 0x3b4u),
                     readU32(drawMgr + 0x3bcu) + readU32(drawMgr + 0x3c0u), 0u, 1u, 0u);
        }
    }

    callVoid(0x03a775ecu, entry + 0xff0u, drawCtx);
}

u32 submitVideoFrame_03c3eea4(u8* self, u32 frameValid, u8* frameDesc, s32 mode, s32 baseSlot,
                              s32 planeStride) {
    if (readU8(self + 0x184u) == 0u) {
        return 0u;
    }
    if (frameValid == 0u) {
        writeU8(self + 0x27u, 1u);
        callVoid(readU32(readPtr(self + 0x174u) + 0x2cu), self);
        return 0u;
    }

    if (readU32(frameDesc + 0x04u) != 0u) {
        u32 planeCount = readU32(self + 0x49cu);
        if (planeCount != 0u) {
            u32 planeIdx = 0u;
            u32 stateOff = 0u;
            s32 strideAccum = 0;
            u32 metaOff = 0u;
            do {
                const s32 slotIdx = readS32(frameDesc + 0x00u);
                u8* const planeState = self + 0x4a4u + static_cast<std::ptrdiff_t>(stateOff);
                u32 bufAddr = 0u;
                if (mode == 0) {
                    bufAddr = readU32(planeState) +
                              static_cast<u32>((readS32(self + 0x1e8u) + 0x900) * slotIdx);
                } else {
                    bufAddr = readU32(self + 0x494u) +
                              static_cast<u32>(readS32(self + 0x1e8u) *
                                                   static_cast<s32>(planeCount) * baseSlot +
                                               strideAccum);
                }

                u8* metaPtr = nullptr;
                if (readU8(frameDesc + 0x10u) != 0u) {
                    metaPtr = planeState + static_cast<std::ptrdiff_t>(slotIdx * 6 + 0x408);
                    const u8* const srcMeta = frameDesc + static_cast<std::ptrdiff_t>(metaOff);
                    writeU16(metaPtr + 0x00u, readU16(srcMeta + 0x12u));
                    writeU16(metaPtr + 0x02u, readU16(srcMeta + 0x14u));
                    writeU16(metaPtr + 0x04u, readU16(srcMeta + 0x16u));
                }

                u8* const entry = planeState + static_cast<std::ptrdiff_t>(slotIdx * 0x20 + 8);
                writeU32(entry + 0x08u, 0u);
                writeU32(entry + 0x00u, bufAddr);
                writeU32(entry + 0x04u, 0u);
                writeU32(entry + 0x10u, 0u);
                writeU32(entry + 0x18u, 0u);
                writeU32(entry + 0x0cu, 0u);
                writeU8(entry + 0x14u, 0u);
                writeU32(entry + 0x1cu, 0u);
                writeU32(entry + 0x04u, readU32(frameDesc + 0x04u));
                writePtr(entry + 0x0cu, metaPtr);
                writeU32(entry + 0x08u, readU32(frameDesc + 0x0cu));

                callVoid(0x03c3c724u, planeState, entry,
                         static_cast<u32>(readU8(frameDesc + 0x78u)));

                planeCount = readU32(self + 0x49cu);
                ++planeIdx;
                strideAccum += planeStride;
                stateOff += 0x4ccu;
                metaOff += 6u;
            } while (planeIdx < planeCount);
        }

        u8* const slotInfo = self + static_cast<std::ptrdiff_t>(readS32(frameDesc + 0x00u) * 0x0c);
        writeU32(slotInfo + 0x59e8u, readU32(frameDesc + 0x08u));
        writeU32(slotInfo + 0x59ecu, readU32(frameDesc + 0x04u));
        writeU32(slotInfo + 0x59f0u, readU32(frameDesc + 0x74u));
    }

    if (readU8(frameDesc + 0x78u) != 0u) {
        writeU8(self + 0x18au, 1u);
    }
    if (readU8(self + 0x185u) == 0u && mode == 0) {
        const s32 rem = readS32(self + 0x194u) - 1;
        writeS32(self + 0x194u, rem);
        if (rem == 0 || readU8(self + 0x18au) != 0u) {
            writeU8(self + 0x185u, 1u);
        }
    }
    return 1u;
}

s32 readChunkDataA_03cc18f4(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -1;
    }

    const u32 savedPos = readU32(stream + 0x0cu);
    const s32 availErr = callS32(0x03cb5c84u, self, stream);
    if (availErr != 0) {
        return availErr;
    }

    if (readU8(self + 0x10u) == 0u) {
        const s32 payloadLen = readS32(self + 0x08u) - 0x0c;
        if (callS32(0x03cc1750u, self, payloadLen, stream) != 0) {
            callU64(0x03cc1620u, stream, savedPos, 1u);
            return -0x80;
        }

        const s32 bytesToRead = readS32(self + 0x08u) - 0x0c;
        botw::GuestLocal<std::array<u8, 4>> byteBuf{};
        u8* const bytePtr = byteBuf.ptr()->data();
        writeU8(bytePtr, 0u);
        if (bytesToRead > 1000000) {
            return -0x989678;
        }

        if (bytesToRead > 0 && readPtr(self + 0x38u) == nullptr) {
            u8* const buf = callPtr(kCafeOsMemAllocFromAllocatorAddr, readPtr(self + 0x04u),
                                    static_cast<u32>(bytesToRead));
            writePtr(self + 0x38u, buf);
            if (buf == nullptr) {
                return -9999999;
            }
        }

        s32 idx = 0;
        if (bytesToRead > 0) {
            do {
                const s32 readErr = callS32(0x03cc17f4u, self, bytePtr, 1u, stream);
                if (readErr != 0) {
                    return readErr;
                }
                if (readU8(self + 0x10u) == 0u) {
                    writeU8(readPtr(self + 0x38u) + idx, readU8(bytePtr));
                }
                ++idx;
            } while (idx < bytesToRead);
        }

        writeU8(self + 0x10u, 1u);
        const u64 seekRes =
            callU64(0x03cc1620u, stream, readU32(self + 0x14u) + readU32(self + 0x08u), 1u);
        if (static_cast<s32>(seekRes & 0xffffffffull) == -1) {
            callU64(0x03cc1620u, stream, 0u, 3u);
        }
    }
    return 0;
}

s32 readChunkDataB_03cbaeb4(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -1;
    }

    const s32 availErr = callS32(0x03cb5c84u, self, stream);
    if (availErr != 0) {
        return availErr;
    }

    if (readU8(self + 0x10u) == 0u) {
        const s32 hdrErr = callS32(0x03cbacf8u, self, self + 0x40u, 2u, stream);
        if (hdrErr != 0) {
            return hdrErr;
        }
        const u32 chunkSize = readU32(self + 0x08u);
        if (chunkSize < 0x0eu) {
            return -0x989678;
        }

        u32 dataLen = chunkSize - 0x0eu;
        u64 seekRes = 0ull;
        if (dataLen == 0u) {
            writeU16(self + 0x38u, 0u);
            writeU8(self + 0x10u, 1u);
            seekRes = callU64(0x03cbaa14u, stream, readU32(self + 0x14u) + chunkSize, 1u);
        } else {
            if (dataLen > 0x400u) {
                dataLen = 0x400u;
            }
            if (readPtr(self + 0x3cu) == nullptr) {
                u8* const buf =
                    callPtr(kCafeOsMemAllocFromAllocatorAddr, readPtr(self + 0x04u), dataLen);
                writePtr(self + 0x3cu, buf);
                if (buf == nullptr) {
                    return -9999999;
                }
            }
            u32 idx = 0u;
            do {
                const s32 readErr =
                    callS32(0x03cbabe8u, self, readPtr(self + 0x3cu) + idx, 1u, stream);
                if (readErr != 0) {
                    return readErr;
                }
                ++idx;
            } while (idx < dataLen);

            writeU16(self + 0x38u, static_cast<u16>(dataLen));
            writeU8(self + 0x10u, 1u);
            seekRes =
                callU64(0x03cbaa14u, stream, readU32(self + 0x14u) + readU32(self + 0x08u), 1u);
        }

        if (static_cast<s32>(seekRes & 0xffffffffull) == -1) {
            callU64(0x03cbaa14u, stream, 0u, 3u);
        }
    }
    return 0;
}

s32 updateShaderBlockC_03afdd2c(u8* self, u32 slotIdx, u32 param2, u8 val) {
    return updateShaderBlockCommon(self, slotIdx, param2, val, 0x64u, 0x78u, 0x5cu, 0x60u, 0x50u,
                                   0x60u, 0x58u, 0x64u, 0x6du, 0x70u);
}

u8* constructPicturePane_03c48290(u8* self, u8* resPtr, u8* buildInfo, u8* parentPane) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03c4952cu, self, resPtr, parentPane);
    writeU32(self + 0x08u, 0x103ddf98u);
    callVoid(0x0420cbd8u, self + 0xa8u, 4u, 4u, 0x03c48a8cu);
    callVoid(0x03c55824u, self + 0xb8u);

    const u8* srcRes = resPtr;
    if (buildInfo != nullptr && readS16(parentPane + 0x2cu) == 0) {
        srcRes = buildInfo;
    }

    u8 clamped = readU8(srcRes + 0x66u);
    if (clamped > 3u) {
        clamped = 3u;
    }
    callVoid(0x03c48284u, self, static_cast<u32>(clamped));
    copy4x4Bytes(self + 0xa8u, srcRes + 0x54u);

    if (clamped != 0u && readU8(self + 0xb8u) != 0u) {
        callVoid(0x03c55a9cu, self + 0xb8u, srcRes + 0x68u, static_cast<u32>(clamped));
    }

    u8* const texA = callPtr(0x03c55b08u, readU32(parentPane + 0x20u),
                             static_cast<u32>(readU16(resPtr + 0x64u)));
    u8* texB = nullptr;
    if (buildInfo != nullptr) {
        texB = callPtr(0x03c55b08u, readU32(parentPane + 0x24u),
                       static_cast<u32>(readU16(buildInfo + 0x64u)));
    }

    u8* const texRefMem = callPtr(0x03c540d4u, 0x20u, 4u);
    if (texRefMem == nullptr) {
        writeU32(self + 0xa4u, 0u);
    } else {
        writePtr(self + 0xa4u, callPtr(0x03c563c0u, texRefMem, texA, texB, parentPane));
    }
    return self;
}

u8* constructDebugFontMgr_03a74ee4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x13cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x18u, 0x02000000u);
    writeU32(self + 0x10u, 0x100u);
    writeU32(self + 0x20u, 4u);
    writeU32(self + 0x14u, 0x02000000u);
    writeU32(self + 0x1cu, 0x00100000u);
    writeU32(self + 0x0cu, 0x03000000u);
    writeU32(self + 0x28u, 0x80u);
    writeU32(self + 0x04u, 0x00800000u);
    writeU32(self + 0x24u, 0x10u);
    writeU32(self + 0x08u, 0u);

    if (!isOffsetGuestNull(self, 0x2cu)) {
        u8* const strObj = self + 0x2cu;
        initFixedSafeStringStorage(strObj, 0x100u, 0x1036246cu);
        copySafeStringIntoFixedBuffer(strObj, guestPtr(0x10549fecu));
        writeU32(strObj + 0x04u, 0x1036249cu);
    }

    writeU8(self + 0x13au, 0u);
    writeU8(self + 0x139u, 0u);
    writeU8(self + 0x138u, 1u);
    return self;
}

u64 resolveFrameByteOffset_03cc0b4c(u8* self, u32 frameIdx, u8* outTrack) {
    if (readU32(self + 0x90u) == frameIdx) {
        return (static_cast<u64>(readU32(self + 0x80u)) << 32u) |
               static_cast<u64>(readU32(self + 0x84u));
    }

    writeU32(self + 0x90u, 0xffffffffu);
    if (readS32(self + 0x38u) == 1) {
        const u64 prod =
            static_cast<u64>(readU32(readPtr(self + 0x58u) + 0x04u)) * static_cast<u64>(frameIdx);
        writeU32(self + 0x80u, static_cast<u32>(prod >> 32u));
        writeU32(self + 0x84u, static_cast<u32>(prod & 0xffffffffull));
        return prod;
    }

    const u8* const entries = readPtr(self + 0x58u);
    if (readS32(self + 0x38u) == 0 || entries == nullptr) {
        return 0ull;
    }

    const s32 entryCount = readS32(self + 0x3cu);
    if (readU8(self + 0x48u) != 0u) {
        const u64 trackFrame = callU64(0x03cc0ae8u, self);
        const u32 track = static_cast<u32>(trackFrame >> 32u);
        if (track != readU32(self + 0x40u)) {
            if (outTrack != nullptr) {
                writeU32(outTrack, track);
            }
            writeU32(self + 0x44u, track);
            return 0xffffffffffffffffull;
        }
        const u32 baseFrame =
            readU32(readPtr(self + 0x6cu) + static_cast<std::ptrdiff_t>(track * 4u));
        frameIdx = static_cast<u32>(trackFrame & 0xffffffffull) - baseFrame;
    }

    u32 rem = frameIdx;
    for (s32 i = 0; i < entryCount; ++i) {
        const u32 span = readU32(entries + static_cast<std::ptrdiff_t>(i * 8));
        if (rem < span) {
            const u32 val = readU32(entries + static_cast<std::ptrdiff_t>(i * 8 + 4));
            writeU32(self + 0x80u, 0u);
            writeU32(self + 0x84u, val);
            return static_cast<u64>(val);
        }
        rem -= span;
    }

    writeU32(self + 0x84u, 0u);
    writeU32(self + 0x80u, 0u);
    return 0ull;
}

s32 initDecoderSlot_03c923dc(u8* param1, u8* outHandlePtr, u8* allocator) {
    botw::GuestLocal<std::array<u8, 16>> slotsBuf{};
    u8* const slots = slotsBuf.ptr()->data();
    callVoid(0x04211a94u, slots, 4u);

    if (param1 == nullptr || outHandlePtr == nullptr || allocator == nullptr) {
        return -0x98967c;
    }

    u32 idx = 0u;
    const u32 existing = readU32(outHandlePtr);
    do {
        const u32 slotVal = readU32(slots + static_cast<std::ptrdiff_t>(idx * 4u));
        if (existing != 0u && slotVal == existing) {
            return -0x98967b;
        }
        if (slotVal == 0u) {
            break;
        }
        ++idx;
    } while (static_cast<s32>(idx) < 4);

    if (idx > 3u) {
        return -0x98967b;
    }

    if (callS32(0x03c9367cu, idx, 0u, 4u) != 0) {
        return -0x98967c;
    }

    u8* obj = readPtr(slots + static_cast<std::ptrdiff_t>(idx * 4u));
    if (obj == nullptr) {
        u8* const mem = callPtr(kCafeOsMemAllocFromAllocatorAddr, allocator, 0x68u);
        if (mem == nullptr) {
            return -9999999;
        }
        u8* const zeroed = callPtr(0x03c93d58u, 0x68u, mem);
        if (zeroed == nullptr || (obj = callPtr(0x03c93820u, zeroed), obj == nullptr)) {
            callVoid(kCafeOsMemFreeToAllocatorAddr, allocator, mem);
            return -9999999;
        }
    }

    const s32 initErr = callS32(0x03c939bcu, obj, param1, outHandlePtr, allocator);
    if (initErr == 0) {
        writePtr(outHandlePtr, obj);
        return 0;
    }

    callVoid(0x03c93c3cu, obj, readPtr(outHandlePtr));
    callVoid(kCafeOsMemFreeToAllocatorAddr, allocator, obj);
    return initErr;
}

s32 parseWaveChunk_03ca505c(u8* self, u8* stream) {
    if (stream == nullptr) {
        return -0x98967c;
    }

    if (callS32(0x03ca4cb4u, self, readS32(self + 0x08u) - 8, stream) != 0) {
        callU64(0x03ca4b84u, stream, readU32(self + 0x14u), 1u);
        return -0x80;
    }

    if (static_cast<s32>(callU64(0x03ca4b84u, stream, 6u, 2u) & 0xffffffffull) == -1) {
        return -0x80;
    }
    s32 err = callS32(0x03ca4e68u, self, self + 0x99cu, 2u, stream);
    if (err != 0) {
        return err;
    }

    if (static_cast<s32>(callU64(0x03ca4b84u, stream, 0x10u, 2u) & 0xffffffffull) == -1) {
        return -0x80;
    }
    err = callS32(0x03ca4e68u, self, self + 0x99eu, 2u, stream);
    if (err != 0) {
        return err;
    }
    err = callS32(0x03ca4e68u, self, self + 0x9a0u, 2u, stream);
    if (err != 0) {
        return err;
    }

    if (static_cast<s32>(callU64(0x03ca4b84u, stream, 0x0eu, 2u) & 0xffffffffull) == -1) {
        return -0x80;
    }

    botw::GuestLocal<std::array<u8, 32>> scratchBuf{};
    u8* const scratch = scratchBuf.ptr()->data();
    for (s32 i = 0; i < 0x20; ++i) {
        err = callS32(0x03ca4d58u, self, scratch + i, 1u, stream);
        if (err != 0) {
            return err;
        }
    }

    if (static_cast<s32>(callU64(0x03ca4b84u, stream, 4u, 2u) & 0xffffffffull) == -1) {
        return -0x80;
    }
    return 0;
}

u8* constructShaderProgramName_03acd83c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03acfe58u, self);
    writeU32(self + 0x08u, 0x1036b488u);

    if (!isOffsetGuestNull(self, 0x0cu)) {
        u8* const strObj = self + 0x0cu;
        initFixedSafeStringStorage(strObj, 0x20u, 0x1036b380u);
        writeU8(readPtr(strObj + 0x00u), readGuestU8(0x10263a00u));
    }
    writeU32(self + 0x10u, 0x1036b3b0u);

    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x38u, 0xffffffffu);
    writeU32(self + 0x08u, 0x1036b518u);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x44u, 0u);

    copySafeStringIntoFixedBuffer(self + 0x0cu, guestPtr(0x10549fecu));
    return self;
}

u8* constructEnvObj_03a3c5f8(u8* self, u32 param2, u8* safeStr, u32 param4) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x030a594cu, self);
    writeU32(self + 0x18u, param2);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x0cu, 0x1035d6f8u);
    writeU32(self + 0x10u, 0u);

    if (!isOffsetGuestNull(self, 0x1cu)) {
        u8* const strObj = self + 0x1cu;
        initFixedSafeStringStorage(strObj, 0x40u, 0x1035d5bcu);
        copySafeStringIntoFixedBuffer(strObj, safeStr);
        writeU32(strObj + 0x04u, 0x1035d5ecu);
    }

    writeU32(self + 0x68u, param4);
    return self;
}

u32 buildAnimBindState_03c63ec0(u8* srcInfo, u8* dstState, u8* allocCtx, u8* pairData) {
    u8* const animRes = readPtr(srcInfo + 0x00u);
    writePtr(dstState + 0x00u, animRes);

    botw::GuestLocal<std::array<u8, 16>> rangeBuf{};
    u8* const range = rangeBuf.ptr()->data();
    const u32 arrStart = readU32(animRes + 0x28u);
    const u32 arrEnd = arrStart + static_cast<u32>(readU16(animRes + 0x10u)) * 0x38u;
    writeU32(range + 0x00u, arrStart);
    writeU32(range + 0x04u, arrEnd);
    writeU32(range + 0x08u, arrStart);
    writeU32(range + 0x0cu, arrEnd);
    callVoid(0x03c5a878u, srcInfo + 0x08u, dstState + 0x04u, allocCtx, range + 0x08u);

    const u32 bitCount =
        (static_cast<u32>(readU16(readPtr(srcInfo + 0x00u) + 0x16u)) * 0x28u) / 0x28u;
    botw::GuestLocal<std::array<u8, 8>> bitSetBuf{};
    u8* const bitSet = bitSetBuf.ptr()->data();
    writeU32(bitSet + 0x00u, 0u);
    writeU32(bitSet + 0x04u, 0u);
    const u32 allocBytes = ((bitCount + 0x1fu) & 0xffffffe0u) >> 3u;
    u8* const bitMem = callPtr(readU32(readPtr(allocCtx) + 0x14u), allocCtx, allocBytes, 4u);
    writePtr(bitSet + 0x00u, bitMem);
    writeU32(bitSet + 0x04u, bitCount);
    callVoid(0x03c6d600u, bitSet);

    u8* const tableBase = readPtr(readPtr(dstState + 0x00u) + 0x40u);
    botw::GuestLocal<std::array<u8, 16>> iterABuf{};
    botw::GuestLocal<std::array<u8, 16>> iterBBuf{};
    botw::GuestLocal<std::array<u8, 8>> pairBuf{};
    u8* const iterA = iterABuf.ptr()->data();
    u8* const iterB = iterBBuf.ptr()->data();
    u8* const localPair = pairBuf.ptr()->data();

    callVoid(0x03c6d76cu, iterA, readPtr(srcInfo + 0x04u));
    callVoid(0x03c6d7d4u, iterB, readPtr(srcInfo + 0x04u));
    while (readU32(iterA + 0x00u) != readU32(iterB + 0x00u)) {
        const u32 idx = readU32(iterA + 0x00u);
        const u32 bindKey =
            static_cast<u32>(readU16(tableBase + static_cast<std::ptrdiff_t>(idx * 0x20u) + 0x1cu));
        callVoid(0x03c62f0cu, dstState, bitSet, bindKey);
        writeU32(localPair + 0x00u, readU32(pairData + 0x00u));
        writeU32(localPair + 0x04u, readU32(pairData + 0x04u));
        callVoid(0x03c638f0u, dstState, localPair, readU32(iterA + 0x00u));
        writeU8(dstState + 0x14u, 1u);
        callVoid(0x03c6d7f0u, iterA);
    }

    callVoid(readU32(readPtr(allocCtx) + 0x1cu), allocCtx, readPtr(bitSet + 0x00u));
    return 1u;
}

u8* constructResNameHolder_03b3f114(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x15cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x103751e8u);
    if (!isOffsetGuestNull(self, 0x14u)) {
        u8* const strObj = self + 0x14u;
        initFixedSafeStringStorage(strObj, 0x100u, 0x103750acu);
        copySafeStringIntoFixedBuffer(strObj, guestPtr(0x10549fecu));
        writeU32(strObj + 0x04u, 0x103750dcu);
    }

    callVoid(0x030bb49cu, self + 0x120u);
    return self;
}

u8* constructDrawLabel_039bc488(u8* self, u8* safeStr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initFixedSafeStringStorage(self, 0x40u, 0x1034c990u);
    copySafeStringIntoFixedBuffer(self, safeStr);
    writeU32(self + 0x04u, 0x1034c9c0u);
    return self;
}

BOTW_EXPORT(0x03a06ef4, &sead::renderDeferredPass_03a06ef4);
BOTW_EXPORT(0x03c3eea4, &sead::submitVideoFrame_03c3eea4);
BOTW_EXPORT(0x03cc18f4, &sead::readChunkDataA_03cc18f4);
BOTW_EXPORT(0x03cbaeb4, &sead::readChunkDataB_03cbaeb4);
BOTW_EXPORT(0x03afdd2c, &sead::updateShaderBlockC_03afdd2c);
BOTW_EXPORT(0x03c48290, &sead::constructPicturePane_03c48290);
BOTW_EXPORT(0x03a74ee4, &sead::constructDebugFontMgr_03a74ee4);
BOTW_EXPORT(0x03cc0b4c, &sead::resolveFrameByteOffset_03cc0b4c);
BOTW_EXPORT(0x03c923dc, &sead::initDecoderSlot_03c923dc);
BOTW_EXPORT(0x03ca505c, &sead::parseWaveChunk_03ca505c);
BOTW_EXPORT(0x03acd83c, &sead::constructShaderProgramName_03acd83c);
BOTW_EXPORT(0x03a3c5f8, &sead::constructEnvObj_03a3c5f8);
BOTW_EXPORT(0x03c63ec0, &sead::buildAnimBindState_03c63ec0);
BOTW_EXPORT(0x03b3f114, &sead::constructResNameHolder_03b3f114);
BOTW_EXPORT(0x039bc488, &sead::constructDrawLabel_039bc488);

} // namespace sead
