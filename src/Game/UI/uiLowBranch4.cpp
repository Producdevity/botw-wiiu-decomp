#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsGx2ClearBuffersExAddr = 0x04004598u;
[[maybe_unused]] constexpr u32 kCafeOsGx2ClearColorAddr = 0x040045a0u;
[[maybe_unused]] constexpr u32 kCafeOsGx2ClearDepthStencilExAddr = 0x040045a8u;
[[maybe_unused]] constexpr u32 kCafeOsGx2SetContextStateAddr = 0x04004780u;
[[maybe_unused]] constexpr u32 kCafeOsDcZeroRangeAddr = 0x04004e68u;
[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kCafeOsBlockSetAddr = 0x04004fd8u;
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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline u64 readU64(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
#else
    (void)p;
    return 0ull;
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

[[maybe_unused]] inline u8* placeOrAlloc(u8* candidate, u32 size) {
    if (guestAddrOf(candidate) != 0u) {
        return candidate;
    }
    return callPtr(0x0308e578u, size);
}

[[maybe_unused]] inline void initBufferedStringSubObj(u8* base, u32 baseStrVtbl, u32 outerVtbl) {
    u8* outer = placeOrAlloc(base, 0x2cu);
    if (outer == nullptr) {
        return;
    }
    u8* strObj = placeOrAlloc(outer, 0x2cu);
    if (strObj != nullptr) {
        u8* baseStr = placeOrAlloc(strObj, 0x0cu);
        if (baseStr != nullptr) {
            u8* safeStr = placeOrAlloc(baseStr, 0x08u);
            if (safeStr != nullptr) {
                writePtr(safeStr + 0x00u, strObj + 0x0cu);
                writeU32(safeStr + 0x04u, kSafeStringVtblAddr);
            }
            writeU32(baseStr + 0x08u, 0x20u);
            writeU32(baseStr + 0x04u, kBufferedSafeStringVtblAddr);
            callVoid(0x030b0fbcu, baseStr);
        }
        writeU32(strObj + 0x04u, baseStrVtbl);
        writeU8(readPtr(strObj + 0x00u), readGuestU8(0x10263a00u));
    }
    writeU32(outer + 0x04u, outerVtbl);
}

[[maybe_unused]] inline void logPaneRefReset(u8* holderPtr, u32 msgAddr, u32 resetVal) {
    if (holderPtr == nullptr) {
        return;
    }
    u8* entry = readPtr(holderPtr + 0x00u);
    if (entry != nullptr && readU32(entry + 0x0cu) == readU32(holderPtr + 0x04u)) {
        u8* logger = readPtr(entry + 0x10u);
        const u32 typeTag = readU32(readPtr(entry + 0x14u));
        callVoid(0x03b9f470u, logger, guestPtr(msgAddr), typeTag);
        u8* refreshed = readPtr(holderPtr + 0x00u);
        callVoid(0x03ba12a8u, logger, refreshed, guestPtr(msgAddr),
                 readU32(readPtr(refreshed + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(holderPtr + 0x00u), resetVal);
    }
}

[[maybe_unused]] inline void resetOwnedLayoutRef(u8* owner, u32 entryOff, u32 idOff, u32 msgAddr,
                                                 u32 resetVal) {
    u8* entry = readPtr(owner + entryOff);
    if (entry != nullptr && readU32(entry + 0x0cu) == readU32(owner + idOff)) {
        u8* logger = readPtr(entry + 0x10u);
        callVoid(0x03b9f470u, logger, guestPtr(msgAddr), readU32(readPtr(entry + 0x14u)));
        u8* refreshed = readPtr(owner + entryOff);
        callVoid(0x03ba12a8u, logger, refreshed, guestPtr(msgAddr),
                 readU32(readPtr(refreshed + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(owner + entryOff), resetVal);
    }
}

[[maybe_unused]] inline void setControlBitFlag(u8* flagState, u32 bitIndex) {
    botw::GuestLocal<std::array<u8, 4>> bitIdxBuf;
    writeU32(bitIdxBuf.ptr()->data(), bitIndex);
    const u32 mask = callU32(0x0332ec0cu, bitIdxBuf.ptr()->data());
    botw::GuestLocal<std::array<u8, 4>> wordIdxBuf;
    writeU32(wordIdxBuf.ptr()->data(), bitIndex);
    const u32 wordIdx = callU32(0x0332ebe4u, wordIdxBuf.ptr()->data());
    u8* setWords = flagState + 0x0cu;
    if (wordIdx < 2u) {
        setWords += wordIdx * 4u;
    }
    writeU32(setWords, readU32(setWords) | mask);
    u8* clrWords = flagState + 0x14u;
    if (wordIdx < 2u) {
        clrWords += wordIdx * 4u;
    }
    writeU32(clrWords, readU32(clrWords) & ~mask);
}

[[maybe_unused]] inline void queryAndBindSlotString(u8* ctx, u8* outStr, u32 slotKey) {
    u8* data = readPtr(ctx + 0x00u);
    if (data == nullptr) {
        u8* dst = placeOrAlloc(outStr, 8u);
        if (dst != nullptr) {
            writeU32(dst + 0x04u, kSafeStringVtblAddr);
            writeU32(dst + 0x00u, readGuestU32(0x10549fecu));
        }
        return;
    }
    const u32 found = callU32(0x03bdde00u, ctx, slotKey);
    if (found == 0u) {
        u8* dst = placeOrAlloc(outStr, 8u);
        if (dst != nullptr) {
            writeU32(dst + 0x04u, kSafeStringVtblAddr);
            writeU32(dst + 0x00u, readGuestU32(0x10549fecu));
        }
        return;
    }
    u8* dst = placeOrAlloc(outStr, 8u);
    if (dst != nullptr) {
        writeU32(dst + 0x00u, found);
        writeU32(dst + 0x04u, kSafeStringVtblAddr);
    }
}

} // namespace

namespace uking::ui {

void resolveDefaultSafeString_02e65d74(u8* outStr) {
    u8* globalMgr = readGuestPtr(0x10467e08u);
    if (globalMgr == nullptr) {
        u8* dst = placeOrAlloc(outStr, 4u);
        if (dst != nullptr) {
            writeU32(dst, readGuestU32(0x10580390u));
        }
        return;
    }
    u8* entry = callPtr(0x02e57ce0u, globalMgr);
    if (entry == nullptr) {
        u8* dst = placeOrAlloc(outStr, 4u);
        if (dst != nullptr) {
            writeU32(dst, readGuestU32(0x10580390u));
        }
        return;
    }
    u8* dst = placeOrAlloc(outStr, 4u);
    if (dst != nullptr) {
        writeU32(dst, readU32(entry + 0xfc8u));
    }
}

void pushAudioRingPacket_030d7f4c(u8* ring, u8* srcA, u8* srcB, u8* srcC, u8* srcD, u8* srcE,
                                  u8* srcF, u8* outA, u8* outB) {
    if (callS32(0x030d7f20u) != 1) {
        return;
    }
    const u32 writeIdx = readU32(ring + 0xa8u);
    const u32 byteOff = writeIdx * 4u;
    const u32 limit = readU32(ring + 0xa0u) * 0x90u;

    callVoid(kCafeOsDcZeroRangeAddr, readPtr(ring + 0x80u) + byteOff, 0x240u);
    callVoid(kCafeOsDcZeroRangeAddr, readPtr(ring + 0x84u) + byteOff, 0x240u);
    callVoid(kCafeOsDcZeroRangeAddr, readPtr(ring + 0x88u) + byteOff, 0x240u);
    callVoid(kCafeOsDcZeroRangeAddr, readPtr(ring + 0x8cu) + byteOff, 0x240u);
    if (readU8(ring + 0xd1u) != 0u) {
        callVoid(kCafeOsDcZeroRangeAddr, readPtr(ring + 0x90u) + byteOff, 0x240u);
        callVoid(kCafeOsDcZeroRangeAddr, readPtr(ring + 0x94u) + byteOff, 0x240u);
    }

    callVoid(kCafeOsBlockMoveAddr, readPtr(ring + 0x80u) + byteOff, srcA, 0x240u, 0u);
    callVoid(kCafeOsBlockMoveAddr, readPtr(ring + 0x84u) + byteOff, srcB, 0x240u, 0u);
    callVoid(kCafeOsBlockMoveAddr, readPtr(ring + 0x88u) + byteOff, srcC, 0x240u, 0u);
    callVoid(kCafeOsBlockMoveAddr, readPtr(ring + 0x8cu) + byteOff, srcD, 0x240u, 0u);
    if (readU8(ring + 0xd1u) != 0u) {
        if (srcE != nullptr) {
            callVoid(kCafeOsBlockMoveAddr, readPtr(ring + 0x90u) + byteOff, srcE, 0x240u, 0u);
        }
        if (srcF != nullptr) {
            callVoid(kCafeOsBlockMoveAddr, readPtr(ring + 0x94u) + byteOff, srcF, 0x240u, 0u);
        }
    }

    u32 nextWrite = writeIdx + 0x90u;
    if (limit <= nextWrite) {
        nextWrite = 0u;
    }
    writeU32(ring + 0xa8u, nextWrite);
    if (readU32(ring + 0xb4u) < readU32(ring + 0xa4u)) {
        writeU32(ring + 0xb4u, readU32(ring + 0xb4u) + 1u);
    }

    const u32 targetRead = readU32(ring + 0xb0u);
    callVoid(kCafeOsDcZeroRangeAddr, outA, 0x240u);
    callVoid(kCafeOsDcZeroRangeAddr, outB, 0x240u);
    if (targetRead == readU32(ring + 0xacu) || readU32(ring + 0xb4u) < readU32(ring + 0xa4u)) {
        callVoid(kCafeOsBlockSetAddr, outA, 0u, 0x240u);
        callVoid(kCafeOsBlockSetAddr, outB, 0u, 0x240u);
        callVoid(0x030c9f14u, readU32(ring + 0x7cu), ring + 0x04u);
        return;
    }

    const u32 readByteOff = readU32(ring + 0xacu) * 4u;
    callVoid(kCafeOsBlockMoveAddr, outA, readPtr(ring + 0x80u) + readByteOff, 0x240u, 0u);
    callVoid(kCafeOsBlockMoveAddr, outB, readPtr(ring + 0x84u) + readByteOff, 0x240u, 0u);
    const u32 nextRead = readU32(ring + 0xacu) + 0x90u;
    if (nextRead < limit) {
        writeU32(ring + 0xacu, nextRead);
    } else {
        writeU32(ring + 0xacu, 0u);
    }
    callVoid(0x030c9f14u, readU32(ring + 0x7cu), ring + 0x04u);
}

void updateActorFacingFromMatrix_02ce7384(u8* holder, const u8* mat34) {
    u8* actor = readPtr(holder);
    writeF32(actor + 0x1238u, readF32(mat34 + 0x0cu));
    writeF32(actor + 0x123cu, readF32(mat34 + 0x1cu));
    writeF32(actor + 0x1240u, readF32(mat34 + 0x2cu));
    u8* sub = callPtr(0x037966a8u, readPtr(holder));
    if (sub != nullptr) {
        callVoid(0x0344b8e4u, sub, readPtr(holder) + 0x1238u);
    }

    const f32 z = readF32(mat34 + 0x28u);
    const f32 x = readF32(mat34 + 0x08u);
    const f32 zero = readGuestF32(0x101daf6cu);
    const u32 mask = readGuestU32(0x1031c9f4u);

    u32 angle = 0u;
    if (z == zero && x == zero) {
        u8* cur = readPtr(holder);
        angle = readU32(cur + 0x12ecu) & mask;
    } else if (z < zero) {
        if (x < zero) {
            if (x < z) {
                const u32 a = callU32(0x030ab9a0u, z / x);
                angle = ((0xc0000000u - a) + readU32(readPtr(holder) + 0x12ecu)) & mask;
            } else {
                const u32 a = callU32(0x030ab9a0u, x / z);
                angle = (a + 0x80000000u + readU32(readPtr(holder) + 0x12ecu)) & mask;
            }
        } else if (-z < x) {
            const u32 a = callU32(0x030ab9a0u, -(z / x));
            angle = (a + 0x40000000u + readU32(readPtr(holder) + 0x12ecu)) & mask;
        } else {
            const u32 a = callU32(0x030ab9a0u, -(x / z));
            angle = ((0x80000000u - a) + readU32(readPtr(holder) + 0x12ecu)) & mask;
        }
    } else if (x < zero) {
        if (z < -x) {
            const u32 a = callU32(0x030ab9a0u, -(z / x));
            angle = (a + 0xc0000000u + readU32(readPtr(holder) + 0x12ecu)) & mask;
        } else {
            const u32 a = callU32(0x030ab9a0u, -(x / z));
            angle = (readU32(readPtr(holder) + 0x12ecu) - a) & mask;
        }
    } else if (z < x) {
        const u32 a = callU32(0x030ab9a0u, z / x);
        angle = ((0x40000000u - a) + readU32(readPtr(holder) + 0x12ecu)) & mask;
    } else {
        const u32 a = callU32(0x030ab9a0u, x / z);
        angle = (a + readU32(readPtr(holder) + 0x12ecu)) & mask;
    }

    u8* cur = readPtr(holder);
    writeU32(cur + 0x1694u, angle);
    callVoid(0x02d66930u, cur, cur + 0x1694u);
}

void resetPaneRefs_02b12dbc(u8* owner) {
    resetOwnedLayoutRef(owner, 0x1cu, 0x20u, 0x101ab4b8u, 0xffffffffu);
    resetOwnedLayoutRef(owner, 0x14u, 0x18u, 0x101ab4b8u, 0xffffffffu);
    resetOwnedLayoutRef(owner, 0x24u, 0x28u, 0x101ab4b8u, 0xffffffffu);
    resetOwnedLayoutRef(owner, 0x2cu, 0x30u, 0x101ab4d0u, 0u);
    resetOwnedLayoutRef(owner, 0x34u, 0x38u, 0x101ab4d0u, 0u);
    writeU32(owner + 0x84u, readGuestU32(0x101ab4e8u));
}

f32 calcGridSlotDistance_02e7fdb8(u8* mgr, u32 idxA, u32 idxB) {
    botw::GuestLocal<std::array<u8, 0x20>> outBuf;
    u8* bufA = outBuf.ptr()->data();
    u8* bufB = bufA + 0x10u;

    writeU32(bufA + 0x0cu, 0u);
    writeU32(bufA + 0x08u, 0u);
    writeU32(bufA + 0x04u, 0u);
    writeU32(bufA + 0x00u, 0u);
    u8* nextMgr =
        callPtr(0x02e7cb3cu, mgr, idxA, bufA + 0x00u, bufA + 0x04u, bufA + 0x08u, bufA + 0x0cu);

    writeU32(bufB + 0x08u, 0u);
    writeU32(bufB + 0x0cu, 0u);
    writeU32(bufB + 0x04u, 0u);
    writeU32(bufB + 0x00u, 0u);
    u8* panel =
        callPtr(0x02e7cb3cu, nextMgr, idxB, bufB + 0x00u, bufB + 0x04u, bufB + 0x08u, bufB + 0x0cu);

    const u32 slotA = readU32(bufA + 0x00u);
    const u32 slotB = readU32(bufB + 0x00u);
    const u32 slotCount = readU32(panel + 0x21cu);
    u8* entry = nullptr;
    if (slotB < slotCount) {
        entry = readPtr(readPtr(panel + 0x224u) + slotB * 4u);
    }

    const f32 defaultDist = readGuestF32(0x10217bc0u);
    if (slotB != slotA) {
        return defaultDist;
    }

    const s32 rowA = readS32(bufA + 0x04u);
    const s32 rowB = readS32(bufB + 0x04u);
    s32 rowDiff = rowB - rowA;
    s32 colDiff = 0;
    const s32 layoutType = readS32(panel + 0x8cu);

    f32 stepA = defaultDist;
    f32 stepB = defaultDist;

    if (layoutType == 0) {
        const s32 colA = readS32(bufA + 0x0cu);
        const s32 colB = readS32(bufB + 0x0cu);
        colDiff = colB - colA;
        stepA = readF32(readPtr(entry + 0x04u) + 0x3cu);
        stepB = readF32(readPtr(entry + 0x04u) + 0x2cu) + readF32(entry + 0x23cu);
        if (readS32(panel + 0x94u) == 2) {
            rowDiff = -rowDiff;
        }
        u8* curEntry = nullptr;
        if (slotB < slotCount) {
            curEntry = readPtr(readPtr(panel + 0x224u) + slotB * 4u);
        }
        if (rowB != rowA) {
            colDiff = (rowDiff * (readS32(curEntry + 0x238u) - 1) - colA) + colB;
        }
    }

    if (layoutType == 1) {
        const s32 midA = readS32(bufA + 0x08u);
        const s32 midB = readS32(bufB + 0x08u);
        colDiff = midB - midA;
        stepA = readF32(readPtr(entry + 0x04u) + 0x40u);
        stepB = readF32(readPtr(entry + 0x04u) + 0x30u) + readF32(entry + 0x240u);
        if (readS32(panel + 0x94u) == 0) {
            rowDiff = -rowDiff;
        }
        u8* curEntry = nullptr;
        if (slotB < slotCount) {
            curEntry = readPtr(readPtr(panel + 0x224u) + slotB * 4u);
        }
        if (rowB != rowA) {
            colDiff = (rowDiff * (readS32(curEntry + 0x234u) - 1) - midA) + midB;
        }
    }

    const f32 colF = static_cast<f32>(static_cast<f64>(colDiff));
    const f32 rowF = static_cast<f32>(static_cast<f64>(rowDiff));
    return std::fmaf(stepB, rowF, stepA * colF);
}

u8* createSoundThread_030bbb3c(u8* self, const u8* nameStr, u8* heap, u32 param4, u32 param5,
                               u32 param6, u32 bufCount, u32 vecCap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x98u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x030a594cu, self);
    u8* nameField = placeOrAlloc(self + 0x10u, 8u);
    if (nameField != nullptr) {
        writeU32(nameField + 0x04u, kSafeStringVtblAddr);
        writeU32(nameField + 0x00u, readU32(nameStr + 0x00u));
    }
    writeU32(self + 0x18u, 0x1027abb4u);
    writeU32(self + 0x0cu, 0x1027ac94u);
    callVoid(0x030deb34u, self + 0x1cu);
    writeU32(self + 0x5cu, bufCount);

    u8* listNode = placeOrAlloc(self + 0x60u, 0x10u);
    if (listNode != nullptr) {
        writeU32(listNode + 0x04u, 0u);
        writeU32(listNode + 0x08u, 0u);
        writeU32(listNode + 0x00u, 0u);
        writeU32(listNode + 0x0cu, 0u);
    }

    writeU32(self + 0x70u, 0u);
    callVoid(0x030aa464u, self + 0x74u);
    writeU32(self + 0x80u, 0u);
    writeU32(self + 0x78u, param5);
    writeU32(self + 0x7cu, param6);
    writeU32(self + 0x84u, 0u);
    writePtr(self + 0x68u, self);
    writeU32(self + 0x88u, 1u);
    writeU32(self + 0x90u, 0u);
    writeU32(self + 0x94u, param4);

    callVoid(0x030dec18u, self + 0x1cu, vecCap, heap);
    u8* buf = callPtr(0x0308e5b4u, bufCount, heap, 4u);
    writePtr(self + 0x90u, buf);

    u8* workObj = callPtr(0x0308e5a0u, 0x6a0u, heap, 8u);
    if (workObj != nullptr) {
        callVoid(0x04211384u, workObj, 0x6a0u);
    }
    writePtr(self + 0x8cu, workObj);
    writeU32(workObj + 0x398u, 0xffffffffu);
    writeU32(readPtr(self + 0x8cu) + 0x394u, 0u);
    writeU32(self + 0x80u, readU32(self + 0x8cu));

    u8* globalList = readGuestPtr(0x1046c920u);
    if (globalList != nullptr) {
        u8* lock = globalList + 0x20u;
        callVoid(0x030bb668u, lock);
        u8* prevList = readPtr(self + 0x6cu);
        if (prevList != nullptr) {
            writeU32(self + 0x6cu, 0u);
            callVoid(0x0308e808u, self + 0x60u);
            writeS32(prevList + 0x08u, readS32(prevList + 0x08u) - 1);
        }
        writePtr(self + 0x6cu, globalList + 0x14u);
        callVoid(0x0308e7e8u, globalList + 0x14u, self + 0x60u);
        writeS32(globalList + 0x1cu, readS32(globalList + 0x1cu) + 1);
        callVoid(0x030bb69cu, lock);
    }
    return self;
}

u8* createSoundRequest_02dbea40(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x14u, 0u);
    writeU8(self + 0x10u, 0u);
    writeU32(self + 0x20u, 0xfffffffeu);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0x4b0u);
    callVoid(0x030cae08u, self + 0x28u, static_cast<u64>(0ull));
    callVoid(0x030cae08u, self + 0x30u, static_cast<u64>(0ull));
    callVoid(0x030cae08u, self + 0x38u, static_cast<u64>(0ull));
    callVoid(0x030cae08u, self + 0x40u, static_cast<u64>(0ull));
    callVoid(0x030cae08u, self + 0x48u, static_cast<u64>(0ull));
    callVoid(0x030cae08u, self + 0x50u, static_cast<u64>(0ull));
    writeU8(self + 0x5bu, 0u);
    writeU8(self + 0x59u, 0u);
    writeU8(self + 0x5du, 1u);
    writeU8(self + 0x58u, 0u);
    writeU8(self + 0x60u, 0u);
    writeU8(self + 0x5au, 0u);
    writeU8(self + 0x5fu, 0u);
    writeU8(self + 0x5eu, 0u);
    writeU8(self + 0x5cu, 0u);
    initBufferedStringSubObj(self + 0x64u, 0x101eaa6cu, 0x101eaa9cu);
    callVoid(0x037e5ec0u, self + 0x90u);
    writeU32(self + 0xc0u, 0xffffffffu);
    return self;
}

void enableUiPadDirections_02e62358(u8* mgr, u32 notify) {
    u8* flagState = readPtr(mgr + 0x04u);
    if (flagState != nullptr) {
        setControlBitFlag(flagState, 8u);
        setControlBitFlag(flagState, 9u);
        setControlBitFlag(flagState, 10u);
        setControlBitFlag(flagState, 2u);
    }
    if (notify != 0u) {
        callVoid(0x02e5f698u, mgr);
    }
}

u32 hasAnyUiBadge_02b5e924(u8* ctx) {
    if (callS32(0x02b5d8d0u) == 0) {
        return 0u;
    }
    u8* mgr = callPtr(0x02b5c17cu, ctx);
    if (mgr == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x30>> buf;
    u8* base = buf.ptr()->data();
    for (u32 slot = 1u; slot <= 6u; ++slot) {
        u8* keyStr = base + (slot - 1u) * 8u;
        writePtr(keyStr + 0x00u, callPtr(0x02b5bb20u, slot));
        writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
        u8* handle = callPtr(0x031271f0u, mgr + 0xbf0u, keyStr);
        if (callS32(0x0378da88u, handle) != 0) {
            return 1u;
        }
    }
    return 0u;
}

void processUiDialogClose_02c0c27c(u8* mgr, u8* actor) {
    if (callS32(0x02c0f17cu, mgr + 0xcb8u, 1u) != 0) {
        return;
    }
    if (actor != nullptr) {
        callVoid(0x03793684u, actor, 4u, 1u);
    }
    callVoid(0x02c10c28u, mgr + 0x550u);
    callVoid(0x02c0b174u, mgr);
    callVoid(0x02c0fde8u, mgr + 0x550u);
    callVoid(0x02c0ff04u, mgr + 0x550u);
    callVoid(0x02c100a8u, mgr + 0x550u);

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    writeU8(handle + 0x08u, 0u);
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    callVoid(0x02e5b5a8u, handle);
    if (readS32(handle + 0x04u) != 0 && callS32(0x02d3f548u, handle) != 0) {
        callVoid(0x02c0fb90u, mgr + 0xcb0u, 1u);
    }
    if (callS32(0x02e5bbe0u) != 0) {
        callVoid(0x02c0fb90u, mgr + 0xcb0u, 2u);
    }
    callVoid(0x02c0b53cu, mgr);
    callVoid(0x02c0b848u, mgr);
    callVoid(0x02c0bb90u, mgr);
    callVoid(0x02c0bd34u, mgr);
    callVoid(0x02c0bdc8u, mgr);
    callVoid(0x02c0bf4cu, mgr);
    callVoid(0x02c03874u, mgr);
    callVoid(0x02c0c1e4u, mgr);

    if (readU32(mgr + 0xfcu) == 0u) {
        u8* flagsPtr = readPtr(mgr + 0x4fcu);
        if (flagsPtr == nullptr || ((readU32(flagsPtr) >> 17) & 1u) == 0u) {
            callVoid(0x02c10784u, mgr + 0x550u);
            callVoid(0x02c107c0u, mgr + 0x550u);
            callVoid(0x02c0f2d0u, mgr + 0xcb8u, 0x400u);
        }
    }

    if (callS32(0x031f6a5cu) == 0) {
        callVoid(0x02c0f15cu, mgr + 0xcb8u, 0x1000u);
        callVoid(0x02c0f2d0u, mgr + 0xcb8u, 0x1000u);
    }
    callVoid(0x031f9d70u, handle, 2u);
}

s32 switchAlbumSlot_02e3fccc(u8* mgr, s32 slotIdx, u32 reloadFlag) {
    if (callS32(0x02e3fc60u, mgr) == 0) {
        return 0;
    }
    u8* albumGlobal = readGuestPtr(0x1046d618u);
    if (albumGlobal == nullptr) {
        return 0;
    }

    writeU8(mgr + 0x1961u, 0u);
    writeU16(mgr + 0x1970u, static_cast<u16>(readU16(mgr + 0x1970u) & 0xfff7u));

    if (reloadFlag != 0u) {
        writeU8(mgr + 0x1965u, 0u);
        if (callS32(0x0324fc04u, albumGlobal) != 0) {
            callVoid(0x02e3d2b8u, mgr, readU32(mgr + 0x1cu));
            writeU8(mgr + 0x1965u, 1u);
            callVoid(0x02e3fca0u);
            return 1;
        }
        writeU8(mgr + 0x1965u, 1u);
    }

    writeU32(albumGlobal + 0xa80u, 0u);
    const s32 ok = callS32(0x0324f788u, albumGlobal, slotIdx);
    if (ok != 0) {
        const u32 prevSlot = readU32(mgr + 0x1cu);
        if (slotIdx >= 0) {
            writeS32(mgr + 0x18u, slotIdx);
        }
        if (prevSlot != 8u) {
            u8* entry = mgr + 0x30u;
            if (prevSlot < 8u) {
                entry += prevSlot * 0x2f0u;
            }
            callVoid(0x02e37038u, mgr + 0x17b0u, entry, 0u);
        }
        writeU32(mgr + 0x28u, 5u);
        writeS32(mgr + 0x1cu, slotIdx);
        writeU8(mgr + 0x24u, static_cast<u8>(readU8(mgr + 0x24u) & 0xfdu));
        u8* notifyObj = readGuestPtr(0x1046fefcu);
        if (notifyObj != nullptr) {
            callVoid(0x034de288u, notifyObj);
        }
    }
    return ok;
}

u8* createLayoutAnimCtrl_03548524(u8* self, const u8* paramPtr) {
    const u32 paramVal = readU32(paramPtr + 0x00u);
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x128u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> stackArgs;
    u8* args = stackArgs.ptr()->data();
    writeU32(args + 0x00u, paramVal);
    callVoid(0x0354e490u, self, args);
    writeU32(self + 0x00u, 0x102dfd84u);
    initBufferedStringSubObj(self + 0xb0u, 0x102dfd00u, 0x102dfd30u);

    const f32 initVal = readGuestF32(0x102dfd68u);
    writeU32(self + 0xdcu, 0u);
    writeU32(self + 0xe8u, 0u);
    writeU32(self + 0xe0u, 0u);
    writeU32(self + 0xe4u, 0u);
    writeU32(args + 0x04u, 1u);
    callVoid(0x03bb5df0u, self + 0xecu, args + 0x04u, initVal, initVal);

    writeU32(self + 0x11cu, 0u);
    const u32 defVal = readGuestU32(0x102dfd6cu);
    writeU8(self + 0x120u, 0u);
    writeU32(self + 0x124u, defVal);
    writeU32(self + 0x114u, defVal);
    writeU32(self + 0x110u, defVal);
    writeU8(self + 0x122u, 0u);
    writeU32(self + 0x118u, 0u);
    writeU8(self + 0x121u, 1u);
    return self;
}

void releaseEffectHandles_03569924(u8* mgr) {
    callVoid(0x030bb668u, mgr + 0xfc0u);
    logPaneRefReset(readPtr(mgr + 0x434u), 0x102e3180u, 0x1eu);
    logPaneRefReset(readPtr(mgr + 0x438u), 0x102e3180u, 0x1eu);
    logPaneRefReset(readPtr(mgr + 0xa90u), 0x102e3180u, 0x1eu);
    writeU8(mgr + 0xa95u, 0u);
    callVoid(0x030bb69cu, mgr + 0xfc0u);
}

void allocLayoutAnimSlot_0351b8bc(u8* holder, const u8* desc) {
    u8* heap = readPtr(desc + 0x08u);
    u8* obj = callPtr(0x0308e5a0u, 0x154u, heap, 4u);
    if (obj == nullptr) {
        writeU32(holder + 0x0cu, 0u);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x20>> stackWork;
    u8* work = stackWork.ptr()->data();
    writeU32(work + 0x00u, readU32(desc + 0x04u));
    createLayoutAnimCtrl_03548524(obj, work + 0x00u);

    writeU32(obj + 0x00u, 0x102d5d5cu);
    initBufferedStringSubObj(obj + 0x128u, 0x102d5c5cu, 0x102d5c8cu);

    writePtr(holder + 0x0cu, obj);
    writeU32(work + 0x0cu, kSafeStringVtblAddr);
    writeU32(work + 0x14u, kSafeStringVtblAddr);
    writeU32(work + 0x08u, 0x102d5decu);
    writeU32(work + 0x10u, 0x102d5de4u);
    callVoid(0x035521ccu, obj, heap, work + 0x08u, work + 0x10u);
    callVoid(0x0354879cu, readPtr(holder + 0x0cu));
}

void toggleLayoutPanePair_0359b128(u8* pair, const u8* statePtr) {
    if (readS32(statePtr) == 0) {
        logPaneRefReset(pair + 0x14u, 0x102e82dcu, 0xffffffffu);
        u8* entry = readPtr(pair + 0x1cu);
        if (entry != nullptr && readU32(entry + 0x0cu) == readU32(pair + 0x20u)) {
            writeU32(entry + 0x58u, readGuestU32(0x102e82f4u));
            writeU16(entry + 0x54u, static_cast<u16>(readU16(entry + 0x54u) | 1u));
            writeU16(entry + 0x56u, static_cast<u16>(readU16(entry + 0x56u) | 1u));
        }
        return;
    }
    logPaneRefReset(pair + 0x1cu, 0x102e82dcu, 0xffffffffu);
}

u8* createLayoutSequence_0351e95c(u8* self, const u8* paramPair) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x188u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* base = placeOrAlloc(self, 0x134u);
    if (base != nullptr) {
        const u32 paramA = readU32(paramPair + 0x00u);
        u8* inner = placeOrAlloc(base, 0x0cu);
        if (inner != nullptr) {
            writeU32(inner + 0x08u, paramA);
            writeU8(inner + 0x04u, 0u);
            writeU32(inner + 0x00u, 0x102d6570u);
        }
        botw::GuestLocal<std::array<u8, 4>> argBuf;
        writeU32(argBuf.ptr()->data(), readU32(paramPair + 0x04u));
        createLayoutAnimCtrl_03548524(base + 0x0cu, argBuf.ptr()->data());
        writeU32(base + 0x00u, 0x102d65e8u);
        writeU32(base + 0x0cu, 0x102d6660u);
    }

    writeU32(self + 0x134u, 0u);
    const f32 initVal = readGuestF32(0x102d66e8u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x0cu, 0x102d67acu);
    writeU32(self + 0x00u, 0x102d6724u);

    botw::GuestLocal<std::array<u8, 4>> zeroFlag;
    writeU32(zeroFlag.ptr()->data(), 0u);
    callVoid(0x03bb5df0u, self + 0x13cu, zeroFlag.ptr()->data(), initVal, initVal);

    writeU32(self + 0x160u, 0u);
    u8* block = placeOrAlloc(self + 0x168u, 0x10u);
    if (block != nullptr) {
        writeU32(block + 0x00u, 0u);
        writeU32(block + 0x08u, 0u);
        writeU32(block + 0x04u, 0u);
        writeU8(block + 0x0du, 0u);
        writeU8(block + 0x0cu, 0u);
        writeU8(block + 0x0fu, 0u);
        writeU8(block + 0x0eu, 0u);
    }

    writeU32(self + 0x178u, 0u);
    writeU32(self + 0x180u, 0xffffffffu);
    writeU32(self + 0x17cu, readGuestU32(0x102d66ecu));
    u8* flagByte = placeOrAlloc(self + 0x184u, 1u);
    if (flagByte != nullptr) {
        writeU8(flagByte, 0u);
    }
    writeU8(self + 0x184u, static_cast<u8>(readU8(self + 0x184u) | 7u));
    callVoid(0x0351e8fcu, self, paramPair);
    return self;
}

u8* createAudioSubSystem_0397c500(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x8298u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x10349410u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU8(self + 0x10u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);

    u8* pairA = placeOrAlloc(self + 0x20u, 8u);
    if (pairA != nullptr) {
        writeU32(pairA + 0x04u, 0u);
        writeU32(pairA + 0x00u, 0u);
    }
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x68u, readGuestU32(0x1034908cu));
    callVoid(0x03a840fcu, self + 0x70u);

    writeU32(self + 0x128u, 1u);
    writeU32(self + 0x124u, readGuestU32(0x10349090u));

    u8* pairB = placeOrAlloc(self + 0x12cu, 8u);
    if (pairB != nullptr) {
        writeU32(pairB + 0x04u, 0u);
        writeU32(pairB + 0x00u, 0u);
    }
    writeU32(self + 0x134u, 0u);
    u8* pairC = placeOrAlloc(self + 0x138u, 8u);
    if (pairC != nullptr) {
        writeU32(pairC + 0x04u, 0u);
        writeU32(pairC + 0x00u, 0u);
    }
    u8* pairD = placeOrAlloc(self + 0x140u, 8u);
    if (pairD != nullptr) {
        writeU32(pairD + 0x04u, 0u);
        writeU32(pairD + 0x00u, 0u);
    }

    callVoid(0x0420cbd8u, self + 0x148u, 0x10u, 0x400u, 0x03982078u);
    callVoid(0x0420cbd8u, self + 0x4148u, 0x10u, 0x400u, 0x03982078u);
    writeU32(self + 0x8148u, 0x3cu);
    callVoid(0x0397c46cu, self + 0x81b8u);
    writeU32(self + 0x8294u, 0xffffffffu);
    return self;
}

void getPrimaryArchiveName_03bddf38(u8* ctx, u8* outStr) {
    const u8* table = readPtr(ctx + 0x00u);
    if (table == nullptr) {
        u8* dst = placeOrAlloc(outStr, 8u);
        if (dst != nullptr) {
            writeU32(dst + 0x04u, kSafeStringVtblAddr);
            writeU32(dst + 0x00u, readGuestU32(0x10549fecu));
        }
        return;
    }
    queryAndBindSlotString(ctx, outStr, readU32(table + 0x34u));
}

void getSecondaryArchiveName_03bde040(u8* ctx, u8* outStr) {
    const u8* table = readPtr(ctx + 0x00u);
    if (table == nullptr) {
        u8* dst = placeOrAlloc(outStr, 8u);
        if (dst != nullptr) {
            writeU32(dst + 0x04u, kSafeStringVtblAddr);
            writeU32(dst + 0x00u, readGuestU32(0x10549fecu));
        }
        return;
    }
    queryAndBindSlotString(ctx, outStr, readU32(table + 0x38u));
}

u64 openWaveStream_03ba90e0(u8* mgr, u8* streamDesc, u8* sourcePtr, u8* outStatus) {
    if (readU8(readGuestPtr(0x1047f05cu) + 0x14u) == 0u) {
        if (outStatus != nullptr) {
            writeU32(outStatus, 2u);
        }
    } else if (callS32(0x03bdd6d4u, streamDesc) != 0) {
        u8* streamObj = callPtr(0x03ba8a18u, readPtr(readGuestPtr(0x1047f05cu) + 0x18u));
        if (streamObj == nullptr) {
            if (outStatus != nullptr) {
                writeU32(outStatus, 7u);
            }
        } else {
            const u32 err = callU32(0x03bac7bcu, streamObj, streamDesc, sourcePtr);
            if (static_cast<s32>(err | (err - 1u)) < 0) {
                callVoid(0x03bd6eccu, streamObj + 0xf0u, readU8(mgr + 0xc8u));
                callVoid(0x03bd6ed4u, streamObj + 0xf0u, readU8(mgr + 0xc9u));
                if (readU8(mgr + 0xc8u) != 0u) {
                    callVoid(0x03bd70b0u, streamObj + 0xf0u, mgr + 0xccu);
                }
                callVoid(0x03ba9024u, mgr, streamObj);
                botw::GuestLocal<std::array<u8, 8>> handleBuf;
                u8* handle = handleBuf.ptr()->data();
                callVoid(0x03ba9bc4u, handle);
                callVoid(0x03baa3e8u, handle, streamObj);
                if (outStatus != nullptr) {
                    writeU32(outStatus, 0u);
                }
                return readU64(handle);
            }
            callVoid(0x03ba80f8u, readPtr(readGuestPtr(0x1047f05cu) + 0x18u), streamObj);
            if (outStatus != nullptr) {
                writeU32(outStatus, err);
            }
        }
    }
    return readGuestU64(0x10597f54u);
}

u32 matchSoundNamePattern_03bbbc18(u8* matcher, u8* inputStrPtr) {
    const u8 emptyCh = readGuestU8(0x10263a00u);
    u8* patternStrPtr = matcher + 0xc8u;
    if (readU8(readPtr(patternStrPtr)) == emptyCh) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x118>> stackWork;
    u8* base = stackWork.ptr()->data();
    u8* workInput = base + 0x00u;
    u8* workInputBuf = workInput + 0x0cu;
    u8* workPattern = base + 0x8cu;
    u8* workPatternBuf = workPattern + 0x0cu;

    writePtr(workInput + 0x00u, workInputBuf);
    writeU32(workInput + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(workInput + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, workInput);
    writeU8(readPtr(workInput + 0x00u), emptyCh);
    writeU32(workInput + 0x04u, 0x103ccef0u);

    writePtr(workPattern + 0x00u, workPatternBuf);
    writeU32(workPattern + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(workPattern + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, workPattern);
    writeU8(readPtr(workPattern + 0x00u), emptyCh);
    writeU32(workPattern + 0x04u, 0x103ccef0u);

    if (readU8(matcher + 0x118u) == 0u) {
        callVoid(0x03bbb360u, matcher, workInput, inputStrPtr);
        inputStrPtr = workInput;
        callVoid(0x03bbb360u, matcher, workPattern, patternStrPtr);
        patternStrPtr = workPattern;
    }

    const u32 matchMode = readU32(matcher + 0x114u);
    s32 matched = 0;
    if (matchMode == 0u) {
        matched = callS32(0x03bbb4a4u, matcher, inputStrPtr, patternStrPtr);
    } else if (matchMode == 1u) {
        matched = callS32(0x03bbb85cu, matcher, inputStrPtr, patternStrPtr);
    } else if (matchMode < 3u) {
        matched = callS32(0x03bbb4a4u, matcher, inputStrPtr, patternStrPtr);
        return (matched == 0) ? 1u : 0u;
    } else if (matchMode == 3u) {
        matched = callS32(0x03bbb85cu, matcher, inputStrPtr, patternStrPtr);
        return (matched == 0) ? 1u : 0u;
    } else {
        return 1u;
    }

    return (matched == 0) ? 0u : 1u;
}

} // namespace uking::ui

BOTW_EXPORT(0x02e65d74, &uking::ui::resolveDefaultSafeString_02e65d74);
BOTW_EXPORT(0x030d7f4c, &uking::ui::pushAudioRingPacket_030d7f4c);
BOTW_EXPORT(0x02ce7384, &uking::ui::updateActorFacingFromMatrix_02ce7384);
BOTW_EXPORT(0x02b12dbc, &uking::ui::resetPaneRefs_02b12dbc);
BOTW_EXPORT(0x02e7fdb8, &uking::ui::calcGridSlotDistance_02e7fdb8);
BOTW_EXPORT(0x030bbb3c, &uking::ui::createSoundThread_030bbb3c);
BOTW_EXPORT(0x02dbea40, &uking::ui::createSoundRequest_02dbea40);
BOTW_EXPORT(0x02e62358, &uking::ui::enableUiPadDirections_02e62358);
BOTW_EXPORT(0x02b5e924, &uking::ui::hasAnyUiBadge_02b5e924);
BOTW_EXPORT(0x02c0c27c, &uking::ui::processUiDialogClose_02c0c27c);
BOTW_EXPORT(0x02e3fccc, &uking::ui::switchAlbumSlot_02e3fccc);
BOTW_EXPORT(0x03548524, &uking::ui::createLayoutAnimCtrl_03548524);
BOTW_EXPORT(0x03569924, &uking::ui::releaseEffectHandles_03569924);
BOTW_EXPORT(0x0351b8bc, &uking::ui::allocLayoutAnimSlot_0351b8bc);
BOTW_EXPORT(0x0359b128, &uking::ui::toggleLayoutPanePair_0359b128);
BOTW_EXPORT(0x0351e95c, &uking::ui::createLayoutSequence_0351e95c);
BOTW_EXPORT(0x0397c500, &uking::ui::createAudioSubSystem_0397c500);
BOTW_EXPORT(0x03bddf38, &uking::ui::getPrimaryArchiveName_03bddf38);
BOTW_EXPORT(0x03bde040, &uking::ui::getSecondaryArchiveName_03bde040);
BOTW_EXPORT(0x03ba90e0, &uking::ui::openWaveStream_03ba90e0);
BOTW_EXPORT(0x03bbbc18, &uking::ui::matchSoundNamePattern_03bbbc18);
