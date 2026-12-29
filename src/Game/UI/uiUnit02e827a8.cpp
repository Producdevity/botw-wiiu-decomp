#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace detail_02e827a8 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kFixedSafeStringVtblAddr = 0x10217b74u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kHalfFactorAddr = 0x10217bacu;
constexpr u32 kFloatZeroAddr = 0x10217bc0u;
constexpr u32 kInitMinBoundAddr = 0x10217bd4u;
constexpr u32 kInitMaxBoundAddr = 0x10217bd8u;
constexpr u32 kUintToDoubleBiasAddr = 0x10217c10u;
constexpr u32 kCellNameFmtAddr = 0x10217c34u;

constexpr u32 kZeroVecXAddr = 0x10549db0u;
constexpr u32 kZeroVecYAddr = 0x10549db4u;
constexpr u32 kUnitVecXAddr = 0x10549dc8u;
constexpr u32 kUnitVecYAddr = 0x10549dccu;

constexpr u32 kResetCellAddr = 0x02e7493cu;
constexpr u32 kFinalizeGroupAddr = 0x02e74ec4u;
constexpr u32 kGetActiveGroupAddr = 0x02e77c78u;
constexpr u32 kGetScrollBaseIndexAddr = 0x02e7b7fcu;
constexpr u32 kResolveGridTargetAddr = 0x02e7c250u;
constexpr u32 kSelectGridTargetAddr = 0x02e7c674u;
constexpr u32 kUnpackGridCursorAddr = 0x02e7cb3cu;
constexpr u32 kGetAxisASpanAddr = 0x02e7cc80u;
constexpr u32 kGetAxisBSpanAddr = 0x02e7cd30u;
constexpr u32 kClampGridCursorAddr = 0x02e7cde0u;
constexpr u32 kMoveFocusSlotAddr = 0x02e7d2e8u;
constexpr u32 kCalcScrollOffsetAddr = 0x02e7d9d4u;
constexpr u32 kApplyScrollDeltaAddr = 0x02e7dc68u;
constexpr u32 kCanStepPrevAddr = 0x02e7fcfcu;
constexpr u32 kCanStepNextAddr = 0x02e7fd58u;
constexpr u32 kCalcGridSlotDistanceAddr = 0x02e7fdb8u;
constexpr u32 kCanWrapPrevAddr = 0x02e7ffd8u;
constexpr u32 kCanWrapNextAddr = 0x02e80020u;
constexpr u32 kStepScrollIndexWrapAddr = 0x02e80068u;
constexpr u32 kRegisterCellAnimAddr = 0x030089dcu;
constexpr u32 kBindCellAnimAddr = 0x03009e84u;
constexpr u32 kQueryPaneTransformAddr = 0x03081abcu;
constexpr u32 kDrawDebugRectAddr = 0x0308a408u;
constexpr u32 kBufferedFormatAddr = 0x030b0e10u;
constexpr u32 kBufferedAssureTermAddr = 0x030b0fbcu;
constexpr u32 kFindPaneByNameAddr = 0x03a307b8u;
constexpr u32 kCreateAnimHandleAddr = 0x03a3faccu;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u32 guestAddrOf(const u8* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* ptrAdd(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline f64 readGuestF64(u32 addr) {
    return std::bit_cast<f64>(static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr)));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<botw::be<s32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { writeU32(ptr, std::bit_cast<u32>(val)); }

inline s32 wrappingAdd(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) + static_cast<u32>(rhs));
}

inline s32 wrappingSub(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) - static_cast<u32>(rhs));
}

inline s32 wrappingMul(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) * static_cast<u32>(rhs));
}

inline f32 negateF32Bits(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u);
}

inline f32 fnmsubs(f32 lhs, f32 rhs, f32 sub) { return -std::fmaf(lhs, rhs, -sub); }

inline f32 u32ToF32ViaBias(u32 val) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(val ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(kUintToDoubleBiasAddr));
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return guestPtr(botw::abi::call<u32>(target, std::forward<Args>(args)...));
}

template <typename Ret, typename... Args> inline Ret vcallAt(u8* vtbl, u32 offset, Args&&... args) {
    return botw::abi::call<Ret>(readU32(ptrAdd(vtbl, static_cast<s32>(offset))),
                                std::forward<Args>(args)...);
}

inline u8* entryAt(u8* base, u32 countOff, u32 arrayOff, u32 index) {
    if (index >= readU32(ptrAdd(base, static_cast<s32>(countOff)))) {
        return nullptr;
    }
    return readPtr(
        ptrAdd(readPtr(ptrAdd(base, static_cast<s32>(arrayOff))), static_cast<s32>(index * 4u)));
}

inline u8* firstCellAt(u8* group) { return entryAt(group, 0x0cu, 0x14u, 0u); }

inline u8* cellAt(u8* group, u32 index) { return entryAt(group, 0x0cu, 0x14u, index); }

inline void drawClampedBounds(u8* self, s32 boundsOff, u32 colorAddr, f32 initMin, f32 initMax,
                              f32 halfFactor) {
    botw::GuestLocal<std::array<u8, 0x10>> rectStorage;
    u8* const rect = rectStorage.ptr()->data();

    writeF32(ptrAdd(rect, 0x00), initMin);
    writeF32(ptrAdd(rect, 0x04), initMin);
    writeF32(ptrAdd(rect, 0x08), initMax);
    writeF32(ptrAdd(rect, 0x0c), initMax);

    if (readF32(ptrAdd(self, boundsOff + 0x00)) < readF32(ptrAdd(rect, 0x00))) {
        writeU32(ptrAdd(rect, 0x00), readU32(ptrAdd(self, boundsOff + 0x00)));
    }
    if (readF32(ptrAdd(self, boundsOff + 0x04)) < readF32(ptrAdd(rect, 0x04))) {
        writeU32(ptrAdd(rect, 0x04), readU32(ptrAdd(self, boundsOff + 0x04)));
    }
    if (readF32(ptrAdd(rect, 0x08)) < readF32(ptrAdd(self, boundsOff + 0x08))) {
        writeU32(ptrAdd(rect, 0x08), readU32(ptrAdd(self, boundsOff + 0x08)));
    }
    if (readF32(ptrAdd(rect, 0x0c)) < readF32(ptrAdd(self, boundsOff + 0x0c))) {
        writeU32(ptrAdd(rect, 0x0c), readU32(ptrAdd(self, boundsOff + 0x0c)));
    }

    u8* const root = readPtr(self);
    u8* const view = readPtr(ptrAdd(self, 0x04));
    const f32 posX = readF32(ptrAdd(root, 0x290));
    const f32 posY = readF32(ptrAdd(root, 0x294));
    const f32 panX = readF32(ptrAdd(view, 0x24));
    const f32 panY = readF32(ptrAdd(view, 0x28));
    const f32 centerX = std::fmaf(panX, readF32(ptrAdd(view, 0x14)), posX);
    const f32 centerY = std::fmaf(panY, readF32(ptrAdd(view, 0x18)), posY);
    const f32 halfW = (readF32(ptrAdd(rect, 0x08)) - readF32(ptrAdd(rect, 0x00))) * halfFactor;
    const f32 halfH = (readF32(ptrAdd(rect, 0x0c)) - readF32(ptrAdd(rect, 0x04))) * halfFactor;

    writeF32(ptrAdd(rect, 0x00), centerX - halfW);
    writeF32(ptrAdd(rect, 0x04), centerY - halfH);
    writeF32(ptrAdd(rect, 0x08), centerX + halfW);
    writeF32(ptrAdd(rect, 0x0c), centerY + halfH);

    callVoid(kDrawDebugRectAddr, rect, readPtr(ptrAdd(root, 0x3c)), guestPtr(colorAddr), 0u, 0u,
             0u);
}

inline f32 calcItemAxisPos(u8* self, u32 dir, u32 slotIdx) {
    const f32 idxF = u32ToF32ViaBias(slotIdx);
    if (dir == 0u) {
        return std::fmaf(readF32(ptrAdd(self, 0x2c8)), idxF, readF32(ptrAdd(self, 0x308)));
    }
    if (dir == 1u) {
        return fnmsubs(readF32(ptrAdd(self, 0x2c8)), idxF, readF32(ptrAdd(self, 0x308)));
    }
    if (dir == 2u) {
        return fnmsubs(readF32(ptrAdd(self, 0x2c4)), idxF, readF32(ptrAdd(self, 0x304)));
    }
    return std::fmaf(readF32(ptrAdd(self, 0x2c4)), idxF, readF32(ptrAdd(self, 0x304)));
}

#endif

} // namespace detail_02e827a8

namespace uking {

void computeLayoutBounds_02e7639c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02e827a8;

    u8* view = readPtr(ptrAdd(self, 0x04));
    if (view == nullptr) {
        return;
    }

    const u32 zeroXBits = readGuestU32(kZeroVecXAddr);
    const u32 zeroYBits = readGuestU32(kZeroVecYAddr);
    const u32 unitXBits = readGuestU32(kUnitVecXAddr);
    const u32 unitYBits = readGuestU32(kUnitVecYAddr);

    writeU32(ptrAdd(view, 0x0c), zeroXBits);
    writeU32(ptrAdd(view, 0x10), zeroYBits);
    view = readPtr(ptrAdd(self, 0x04));
    writeU32(ptrAdd(view, 0x14), unitXBits);
    writeU32(ptrAdd(view, 0x18), unitYBits);
    view = readPtr(ptrAdd(self, 0x04));
    writeU32(ptrAdd(view, 0x1c), zeroXBits);
    writeU32(ptrAdd(view, 0x20), zeroYBits);
    view = readPtr(ptrAdd(self, 0x04));
    writeU32(ptrAdd(view, 0x2c), zeroXBits);
    writeU32(ptrAdd(view, 0x30), zeroYBits);
    view = readPtr(ptrAdd(self, 0x04));
    writeU32(ptrAdd(view, 0x34), zeroXBits);
    writeU32(ptrAdd(view, 0x38), zeroYBits);
    view = readPtr(ptrAdd(self, 0x04));
    writeU32(ptrAdd(view, 0x3c), zeroXBits);
    writeU32(ptrAdd(view, 0x40), zeroYBits);

    view = readPtr(ptrAdd(self, 0x04));
    if (readS32(view) <= 0) {
        return;
    }

    u8* const firstGroup = (readS32(view) != 0) ? readPtr(readPtr(ptrAdd(view, 0x08))) : nullptr;
    u8* const firstItem = readPtr(firstGroup);
    if (firstItem == nullptr) {
        return;
    }

    u8* const firstPane = readPtr(ptrAdd(firstItem, 0x0c));
    writeU32(ptrAdd(view, 0x0c), readU32(ptrAdd(firstPane, 0x1c)));
    writeU32(ptrAdd(view, 0x10), readU32(ptrAdd(firstPane, 0x20)));
    callVoid(kQueryPaneTransformAddr, readPtr(ptrAdd(firstPane, 0x0c)),
             ptrAdd(readPtr(ptrAdd(self, 0x04)), 0x14), 0u, 0u);

    if (readS32(ptrAdd(firstGroup, 0x0c)) <= 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10>> scratchStorage;
    u8* const vecBuf = scratchStorage.ptr()->data();
    const u8 nul = readGuestU8(kNullCharAddr);

    if (readU8(readPtr(ptrAdd(self, 0xac))) == nul) {
        u8* targetPane = nullptr;
        if (readU8(readPtr(ptrAdd(self, 0xf8))) != nul) {
            vcallAt<void>(readPtr(ptrAdd(self, 0xfc)), 0x1cu, ptrAdd(self, 0xf8));
            u8* const basePane = readPtr(ptrAdd(firstItem, 0x0c));
            targetPane = callPtr(readU32(ptrAdd(readPtr(ptrAdd(basePane, 0x08)), 0x5c)), basePane,
                                 readPtr(ptrAdd(self, 0xf8)), 1u);
        }
        if (targetPane == nullptr) {
            targetPane = readPtr(ptrAdd(firstItem, 0x0c));
        }

        writeU32(ptrAdd(vecBuf, 0x00), unitXBits);
        writeU32(ptrAdd(vecBuf, 0x04), unitYBits);
        callVoid(kQueryPaneTransformAddr, targetPane, vecBuf, 0u, 0u);

        const f32 width = readF32(ptrAdd(targetPane, 0x3c)) * readF32(ptrAdd(vecBuf, 0x00));
        u8* dstView = readPtr(ptrAdd(self, 0x04));
        writeF32(ptrAdd(dstView, 0x2c), width);
        const f32 height = readF32(ptrAdd(targetPane, 0x40)) * readF32(ptrAdd(vecBuf, 0x04));
        dstView = readPtr(ptrAdd(self, 0x04));
        writeF32(ptrAdd(dstView, 0x30), height);

        dstView = readPtr(ptrAdd(self, 0x04));
        writeU32(ptrAdd(dstView, 0x1c), readU32(ptrAdd(dstView, 0x2c)));
        writeU32(ptrAdd(dstView, 0x20), readU32(ptrAdd(dstView, 0x30)));

        const u32 zeroBits = readGuestU32(kFloatZeroAddr);
        dstView = readPtr(ptrAdd(self, 0x04));
        writeU32(ptrAdd(dstView, 0x24), zeroBits);
        writeU32(ptrAdd(dstView, 0x28), zeroBits);
        return;
    }

    u8* const firstCell = firstCellAt(firstGroup);
    u8* const cellItem = readPtr(firstCell);
    u8* sizePane = nullptr;
    if (readU8(readPtr(ptrAdd(self, 0xf8))) != nul) {
        vcallAt<void>(readPtr(ptrAdd(self, 0xfc)), 0x1cu, ptrAdd(self, 0xf8));
        u8* const basePane = readPtr(ptrAdd(cellItem, 0x0c));
        sizePane = callPtr(readU32(ptrAdd(readPtr(ptrAdd(basePane, 0x08)), 0x5c)), basePane,
                           readPtr(ptrAdd(self, 0xf8)), 1u);
    }
    if (sizePane == nullptr) {
        sizePane = readPtr(ptrAdd(cellItem, 0x0c));
    }

    const f32 unitX = std::bit_cast<f32>(unitXBits);
    const f32 unitY = std::bit_cast<f32>(unitYBits);
    writeF32(ptrAdd(readPtr(ptrAdd(self, 0x04)), 0x2c), readF32(ptrAdd(sizePane, 0x3c)) * unitX);
    writeF32(ptrAdd(readPtr(ptrAdd(self, 0x04)), 0x30), readF32(ptrAdd(sizePane, 0x40)) * unitY);

    f32 minX = readGuestF32(kInitMinBoundAddr);
    f32 minY = minX;
    f32 maxX = readGuestF32(kInitMaxBoundAddr);
    f32 maxY = maxX;
    const f32 halfFactor = readGuestF32(kHalfFactorAddr);
    const s32 totalCells = wrappingMul(readS32(ptrAdd(self, 0x234)), readS32(ptrAdd(self, 0x238)));

    if (totalCells > 0) {
        for (s32 idx = 0; idx < totalCells; ++idx) {
            u8* const srcCell = cellAt(firstGroup, static_cast<u32>(idx));
            callVoid(kQueryPaneTransformAddr, readPtr(ptrAdd(readPtr(srcCell), 0x0c)), 0u, 0u,
                     vecBuf);

            u8* curView = readPtr(ptrAdd(self, 0x04));
            const u32 groupCount = readU32(curView);
            u8* const groups = readPtr(ptrAdd(curView, 0x08));
            for (u32 groupIdx = 0u; groupIdx < groupCount; ++groupIdx) {
                u8* const grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                u8* const dstCell = cellAt(grp, static_cast<u32>(idx));
                writeU32(ptrAdd(dstCell, 0x18), readU32(ptrAdd(vecBuf, 0x00)));
                writeU32(ptrAdd(dstCell, 0x1c), readU32(ptrAdd(vecBuf, 0x04)));
            }

            curView = readPtr(ptrAdd(self, 0x04));
            const f32 halfW = readF32(ptrAdd(curView, 0x2c)) * halfFactor;
            const f32 halfH = readF32(ptrAdd(curView, 0x30)) * halfFactor;
            const f32 centerX = readF32(ptrAdd(vecBuf, 0x00));
            const f32 centerY = readF32(ptrAdd(vecBuf, 0x04));
            const f32 left = centerX - halfW;
            const f32 right = centerX + halfW;
            const f32 bottom = centerY - halfH;
            const f32 top = centerY + halfH;

            if (left < minX) {
                minX = left;
            }
            if (bottom < minY) {
                minY = bottom;
            }
            if (maxX < right) {
                maxX = right;
            }
            if (maxY < top) {
                maxY = top;
            }
        }
    }

    u8* outView = readPtr(ptrAdd(self, 0x04));
    writeF32(ptrAdd(outView, 0x1c), maxX - minX);
    outView = readPtr(ptrAdd(self, 0x04));
    writeF32(ptrAdd(outView, 0x20), maxY - minY);

    const f32 centerX = (minX + maxX) * halfFactor;
    const f32 centerY = (minY + maxY) * halfFactor;
    outView = readPtr(ptrAdd(self, 0x04));
    writeF32(ptrAdd(outView, 0x24), centerX);
    writeF32(ptrAdd(outView, 0x28), centerY);

    writeU32(ptrAdd(vecBuf, 0x00), zeroXBits);
    writeU32(ptrAdd(vecBuf, 0x04), zeroYBits);
    callVoid(kQueryPaneTransformAddr, readPtr(ptrAdd(firstItem, 0x0c)), 0u, 0u, vecBuf);

    outView = readPtr(ptrAdd(self, 0x04));
    writeF32(ptrAdd(outView, 0x24), readF32(ptrAdd(outView, 0x24)) - readF32(ptrAdd(vecBuf, 0x00)));
    writeF32(ptrAdd(outView, 0x28), readF32(ptrAdd(outView, 0x28)) - readF32(ptrAdd(vecBuf, 0x04)));

    const f32 shiftX = (minX + maxX) * halfFactor;
    const f32 shiftY = (minY + maxY) * halfFactor;
    outView = readPtr(ptrAdd(self, 0x04));
    const u32 groupCount = readU32(outView);
    u8* const groups = readPtr(ptrAdd(outView, 0x08));
    for (u32 groupIdx = 0u; groupIdx < groupCount; ++groupIdx) {
        u8* const grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
        const u32 cellCount = readU32(ptrAdd(grp, 0x0c));
        u8* const cells = readPtr(ptrAdd(grp, 0x14));
        for (u32 cellIdx = 0u; cellIdx < cellCount; ++cellIdx) {
            u8* const dstCell = readPtr(ptrAdd(cells, static_cast<s32>(cellIdx * 4u)));
            writeF32(ptrAdd(dstCell, 0x18), readF32(ptrAdd(dstCell, 0x18)) - shiftX);
            writeF32(ptrAdd(dstCell, 0x1c), readF32(ptrAdd(dstCell, 0x1c)) - shiftY);
        }
    }
#else
    (void)self;
#endif
}

void layoutAndCullItem_02e77cb4(u8* self, u8* item) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02e827a8;

    if (readS32(ptrAdd(item, 0x0c)) < 0) {
        return;
    }

    u8* root = readPtr(self);
    const u32 dir = readU32(ptrAdd(root, 0x94));
    bool shifted = false;

    if (dir == 0u) {
        writeU32(ptrAdd(item, 0x04), readU32(ptrAdd(self, 0x304)));
        f32 pos = calcItemAxisPos(self, dir, readU32(ptrAdd(item, 0x0c)));
        writeF32(ptrAdd(item, 0x08), pos);
        root = readPtr(self);
        const u32 align = readU32(ptrAdd(root, 0x2b0));
        if (align == 0u) {
            while (readF32(ptrAdd(self, 0x2d8)) < pos) {
                const s32 nextIdx =
                    wrappingSub(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx < 0) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x08), pos);
                shifted = true;
            }
        } else if (align == 1u) {
            while (pos < readF32(ptrAdd(self, 0x2d0))) {
                const s32 nextIdx =
                    wrappingAdd(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx >= readS32(ptrAdd(self, 0x278))) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x08), pos);
                shifted = true;
            }
        }
        root = readPtr(self);
    } else if (dir == 1u) {
        writeU32(ptrAdd(item, 0x04), readU32(ptrAdd(self, 0x304)));
        f32 pos = calcItemAxisPos(self, dir, readU32(ptrAdd(item, 0x0c)));
        writeF32(ptrAdd(item, 0x08), pos);
        root = readPtr(self);
        const u32 align = readU32(ptrAdd(root, 0x2b0));
        if (align == 0u) {
            while (readF32(ptrAdd(self, 0x2d8)) < pos) {
                const s32 nextIdx =
                    wrappingAdd(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx >= readS32(ptrAdd(self, 0x278))) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x08), pos);
                shifted = true;
            }
        } else if (align == 1u) {
            while (pos < readF32(ptrAdd(self, 0x2d0))) {
                const s32 nextIdx =
                    wrappingSub(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx < 0) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x08), pos);
                shifted = true;
            }
        }
        root = readPtr(self);
    } else if (dir == 2u) {
        f32 pos = calcItemAxisPos(self, dir, readU32(ptrAdd(item, 0x0c)));
        writeF32(ptrAdd(item, 0x04), pos);
        writeU32(ptrAdd(item, 0x08), readU32(ptrAdd(self, 0x308)));
        root = readPtr(self);
        const u32 align = readU32(ptrAdd(root, 0x2b0));
        if (align == 2u) {
            while (readF32(ptrAdd(item, 0x04)) < readF32(ptrAdd(self, 0x2cc))) {
                const s32 nextIdx =
                    wrappingSub(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx < 0) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x04), pos);
                shifted = true;
            }
        } else if (align == 3u) {
            while (readF32(ptrAdd(self, 0x2d4)) < readF32(ptrAdd(item, 0x04))) {
                const s32 nextIdx =
                    wrappingAdd(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx >= readS32(ptrAdd(self, 0x278))) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x04), pos);
                shifted = true;
            }
        }
        root = readPtr(self);
    } else if (dir == 3u) {
        f32 pos = calcItemAxisPos(self, dir, readU32(ptrAdd(item, 0x0c)));
        writeF32(ptrAdd(item, 0x04), pos);
        writeU32(ptrAdd(item, 0x08), readU32(ptrAdd(self, 0x308)));
        root = readPtr(self);
        const u32 align = readU32(ptrAdd(root, 0x2b0));
        if (align == 2u) {
            while (readF32(ptrAdd(item, 0x04)) < readF32(ptrAdd(self, 0x2cc))) {
                const s32 nextIdx =
                    wrappingAdd(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx >= readS32(ptrAdd(self, 0x278))) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x04), pos);
                shifted = true;
            }
        } else if (align == 3u) {
            while (readF32(ptrAdd(self, 0x2d4)) < readF32(ptrAdd(item, 0x04))) {
                const s32 nextIdx =
                    wrappingSub(readS32(ptrAdd(item, 0x0c)), readS32(ptrAdd(self, 0x22c)));
                if (nextIdx < 0) {
                    break;
                }
                writeS32(ptrAdd(item, 0x0c), nextIdx);
                pos = calcItemAxisPos(self, dir, static_cast<u32>(nextIdx));
                writeF32(ptrAdd(item, 0x04), pos);
                shifted = true;
            }
        }
        root = readPtr(self);
    }

    if (readS32(ptrAdd(root, 0x2ac)) != 2 && !shifted) {
        return;
    }

    writeU32(item, 0u);
    u8* const group = callPtr(kGetActiveGroupAddr, readPtr(ptrAdd(self, 0x04)));
    if (group == nullptr) {
        return;
    }

    const s32 totalCells = wrappingMul(readS32(ptrAdd(self, 0x234)), readS32(ptrAdd(self, 0x238)));
    if (totalCells > 0) {
        const f32 halfFactor = readGuestF32(kHalfFactorAddr);
        for (s32 idx = 0; idx < totalCells; ++idx) {
            u8* const cell = cellAt(group, static_cast<u32>(idx));
            if (((readU32(ptrAdd(cell, 0x14)) >> 2) & 1u) == 0u) {
                continue;
            }

            u8* const groupOrigin = readPtr(ptrAdd(group, 0x1c));
            const f32 centerX =
                (readF32(ptrAdd(self, 0x2fc)) + readF32(ptrAdd(groupOrigin, 0x04))) +
                readF32(ptrAdd(cell, 0x18));
            const f32 centerY =
                (readF32(ptrAdd(self, 0x300)) + readF32(ptrAdd(groupOrigin, 0x08))) +
                readF32(ptrAdd(cell, 0x1c));
            u8* const view = readPtr(ptrAdd(self, 0x04));
            const f32 halfW = readF32(ptrAdd(view, 0x2c)) * halfFactor;
            const f32 halfH = readF32(ptrAdd(view, 0x30)) * halfFactor;
            const f32 minX = centerX - halfW;
            const f32 maxX = centerX + halfW;
            const f32 minY = centerY - halfH;
            const f32 maxY = centerY + halfH;

            const bool outside =
                (readF32(ptrAdd(self, 0x28c)) > maxX) || (minX > readF32(ptrAdd(self, 0x294))) ||
                (readF32(ptrAdd(self, 0x290)) > maxY) || (minY > readF32(ptrAdd(self, 0x298)));
            if (outside) {
                u8* const mgr = readPtr(ptrAdd(readPtr(self), 0x3c));
                vcallAt<void>(readPtr(ptrAdd(mgr, 0x0c)), 0x48cu, mgr, cell);
                callVoid(kResetCellAddr, cell);
            }
        }
    }

    callVoid(kFinalizeGroupAddr, group);
    writeU32(ptrAdd(group, 0x04), 0u);
    writeU32(ptrAdd(group, 0x1c), 0u);
#else
    (void)self;
    (void)item;
#endif
}

void bindPaneEntries_02e79190(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02e827a8;

    if (readPtr(ptrAdd(self, 0x04)) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x4c>> strStorage;
    u8* const strObj = strStorage.ptr()->data();
    u8* const charBuf = ptrAdd(strObj, 0x0c);

    writeU32(ptrAdd(strObj, 0x00), guestAddrOf(charBuf));
    writeU32(ptrAdd(strObj, 0x04), kBufferedSafeStringVtblAddr);
    writeU32(ptrAdd(strObj, 0x08), 0x40u);
    callVoid(kBufferedAssureTermAddr, strObj);

    const u8 nul = readGuestU8(kNullCharAddr);
    writeU8(readPtr(strObj), nul);
    writeU32(ptrAdd(strObj, 0x04), kFixedSafeStringVtblAddr);

    u8* const view = readPtr(ptrAdd(self, 0x04));
    const u32 groupCount = readU32(view);
    u8* const groups = readPtr(ptrAdd(view, 0x08));

    if (readU8(readPtr(ptrAdd(self, 0xac))) == nul) {
        for (u32 groupIdx = 0u; groupIdx < groupCount; ++groupIdx) {
            u8* grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            if (readS32(ptrAdd(grp, 0x0c)) <= 0 || readPtr(grp) == nullptr) {
                continue;
            }

            u8* cell = firstCellAt(grp);
            writeU32(cell, readU32(grp));

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            writeU32(
                ptrAdd(cell, 0x04),
                callU32(kRegisterCellAnimAddr, readPtr(ptrAdd(readPtr(self), 0x3c)), readPtr(grp)));

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            if (readPtr(ptrAdd(cell, 0x04)) != nullptr) {
                u8* const cellArg = firstCellAt(grp);
                u8* const cellVal = firstCellAt(grp);
                callVoid(kBindCellAnimAddr, readPtr(ptrAdd(readPtr(self), 0x3c)), cellArg,
                         readPtr(ptrAdd(cellVal, 0x04)));
                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                u8* const cellDst = firstCellAt(grp);
                u8* const cellSrc = firstCellAt(grp);
                writeU32(ptrAdd(cellDst, 0x10),
                         callU32(kCreateAnimHandleAddr, readPtr(ptrAdd(readPtr(self), 0x3c)),
                                 readPtr(ptrAdd(cellSrc, 0x04))));
            } else {
                writeU32(ptrAdd(cell, 0x10), 0u);
            }

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            writeU32(ptrAdd(cell, 0x08), guestAddrOf(grp));

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            writeU32(ptrAdd(cell, 0x0c), readU32(self));

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            writeU32(ptrAdd(cell, 0x18), readGuestU32(kZeroVecXAddr));
            writeU32(ptrAdd(cell, 0x1c), readGuestU32(kZeroVecYAddr));

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            writeU32(ptrAdd(cell, 0x20), 0u);

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            writeU32(ptrAdd(cell, 0x24), 0u);

            grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
            cell = firstCellAt(grp);
            writeU32(ptrAdd(cell, 0x28), 0u);
        }
        return;
    }

    for (u32 groupIdx = 0u; groupIdx < groupCount; ++groupIdx) {
        u8* grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
        if (readS32(ptrAdd(grp, 0x0c)) <= 0 || readPtr(grp) == nullptr) {
            continue;
        }

        for (s32 row = 0; row < readS32(ptrAdd(self, 0x234)); ++row) {
            for (s32 col = 0; col < readS32(ptrAdd(self, 0x238)); ++col) {
                const u32 flatIdx = static_cast<u32>(
                    wrappingAdd(wrappingMul(row, readS32(ptrAdd(self, 0x238))), col));
                vcallAt<void>(readPtr(ptrAdd(self, 0xb0)), 0x1cu, ptrAdd(self, 0xac));
                callVoid(kBufferedFormatAddr, strObj, guestPtr(kCellNameFmtAddr),
                         readPtr(ptrAdd(self, 0xac)), flatIdx);

                u8* const rootPane =
                    readPtr(readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u))));
                vcallAt<void>(readPtr(ptrAdd(strObj, 0x04)), 0x1cu, strObj);
                u8* const foundPane = callPtr(kFindPaneByNameAddr, rootPane, readPtr(strObj));
                if (foundPane == nullptr) {
                    continue;
                }

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                u8* cell = cellAt(grp, flatIdx);
                writeU32(cell, guestAddrOf(foundPane));

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                writeU32(ptrAdd(cell, 0x04),
                         callU32(kRegisterCellAnimAddr, readPtr(ptrAdd(readPtr(self), 0x3c)),
                                 foundPane));

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                if (readPtr(ptrAdd(cell, 0x04)) != nullptr) {
                    u8* const cellArg = cellAt(grp, flatIdx);
                    u8* const cellVal = cellAt(grp, flatIdx);
                    callVoid(kBindCellAnimAddr, readPtr(ptrAdd(readPtr(self), 0x3c)), cellArg,
                             readPtr(ptrAdd(cellVal, 0x04)));
                    grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                    u8* const cellDst = cellAt(grp, flatIdx);
                    u8* const cellSrc = cellAt(grp, flatIdx);
                    writeU32(ptrAdd(cellDst, 0x10),
                             callU32(kCreateAnimHandleAddr, readPtr(ptrAdd(readPtr(self), 0x3c)),
                                     readPtr(ptrAdd(cellSrc, 0x04))));
                }

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                writeU32(ptrAdd(cell, 0x08), guestAddrOf(grp));

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                writeU32(ptrAdd(cell, 0x0c), readU32(self));

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                writeU32(ptrAdd(cell, 0x18), readGuestU32(kZeroVecXAddr));
                writeU32(ptrAdd(cell, 0x1c), readGuestU32(kZeroVecYAddr));

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                writeU32(ptrAdd(cell, 0x20), 0xffffffffu);

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                writeS32(ptrAdd(cell, 0x24), row);

                grp = readPtr(ptrAdd(groups, static_cast<s32>(groupIdx * 4u)));
                cell = cellAt(grp, flatIdx);
                writeS32(ptrAdd(cell, 0x28), col);
            }
        }
    }
#else
    (void)self;
#endif
}

void handleScrollInput_02e8018c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02e827a8;

    u32 inputFlags = readU32(ptrAdd(self, 0x20));
    if ((inputFlags & 0xf00u) == 0u) {
        return;
    }
    if (readU32(ptrAdd(self, 0x298)) != readU32(ptrAdd(self, 0x29c))) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18>> localsStorage;
    u8* const slotPtr = localsStorage.ptr()->data();
    u8* const rowPtr = ptrAdd(slotPtr, 0x04);
    u8* const axisBPtr = ptrAdd(slotPtr, 0x08);
    u8* const axisAPtr = ptrAdd(slotPtr, 0x0c);
    u8* const targetIdxPtr = ptrAdd(slotPtr, 0x10);
    u8* const baseIdxPtr = ptrAdd(slotPtr, 0x14);

    writeU32(slotPtr, 0u);
    writeU32(rowPtr, 0u);
    writeU32(axisBPtr, 0u);
    writeU32(axisAPtr, 0u);
    callVoid(kUnpackGridCursorAddr, self, readU32(ptrAdd(self, 0x298)), slotPtr, rowPtr, axisAPtr,
             axisBPtr);

    const u32 origSlot = readU32(slotPtr);
    const u32 origRow = readU32(rowPtr);
    const u32 origAxisB = readU32(axisBPtr);
    const u32 origAxisA = readU32(axisAPtr);

    u8* const entry = entryAt(self, 0x21cu, 0x224u, origSlot);
    const u32 countA = readU32(ptrAdd(entry, 0x234));
    const u32 countB = readU32(ptrAdd(entry, 0x238));
    const u32 spanA = callU32(kGetAxisASpanAddr, self, origSlot, origRow, origAxisB);

    inputFlags = readU32(ptrAdd(self, 0x20));
    bool movedA = false;
    s32 deltaA = 0;

    if (((inputFlags >> 8) & 1u) != 0u) {
        u32 canMove = callU32(kCanStepPrevAddr, self, origAxisA, spanA, countA, 1u);
        if (readS32(ptrAdd(self, 0x8c)) == 1) {
            canMove = (canMove != 0u || callU32(kCanWrapPrevAddr, self, origSlot, origRow) != 0u)
                          ? 1u
                          : 0u;
        }
        if (canMove != 0u) {
            movedA = true;
            deltaA = -1;
        }
    }

    if (((inputFlags >> 9) & 1u) != 0u) {
        u32 canMove = callU32(kCanStepNextAddr, self, origAxisA, spanA, countA, 1u);
        if (readS32(ptrAdd(self, 0x8c)) == 1) {
            canMove = (canMove != 0u || callU32(kCanWrapNextAddr, self, origSlot, origRow) != 0u)
                          ? 1u
                          : 0u;
        }
        if (canMove != 0u) {
            movedA = true;
            deltaA = 1;
        }
    }

    if (movedA) {
        const u32 pageSpanA = (readS32(ptrAdd(self, 0x8c)) == 1) ? spanA : countA;
        callU32(kStepScrollIndexWrapAddr, self, axisAPtr, slotPtr, rowPtr, deltaA, pageSpanA,
                countA);
        inputFlags = readU32(ptrAdd(self, 0x20));
    }

    u32 curSlot = readU32(slotPtr);
    u32 curRow = readU32(rowPtr);
    const u32 spanB = callU32(kGetAxisBSpanAddr, self, curSlot, curRow, readU32(axisAPtr));

    bool movedB = false;
    s32 deltaB = 0;

    if (((inputFlags >> 10) & 1u) != 0u) {
        u32 canMove = callU32(kCanStepPrevAddr, self, readU32(axisBPtr), spanB, countB, 0u);
        if (readS32(ptrAdd(self, 0x8c)) == 0) {
            canMove =
                (canMove != 0u || callU32(kCanWrapPrevAddr, self, curSlot, curRow) != 0u) ? 1u : 0u;
        }
        if (canMove != 0u) {
            movedB = true;
            deltaB = -1;
        }
    }

    if (((inputFlags >> 11) & 1u) != 0u) {
        u32 canMove = callU32(kCanStepNextAddr, self, readU32(axisBPtr), spanB, countB, 0u);
        if (readS32(ptrAdd(self, 0x8c)) == 0) {
            canMove =
                (canMove != 0u || callU32(kCanWrapNextAddr, self, curSlot, curRow) != 0u) ? 1u : 0u;
        }
        if (canMove != 0u) {
            movedB = true;
            deltaB = 1;
        }
    }

    if (movedB) {
        const u32 pageSpanB = (readS32(ptrAdd(self, 0x8c)) == 0) ? spanB : countB;
        callU32(kStepScrollIndexWrapAddr, self, axisBPtr, slotPtr, rowPtr, deltaB, pageSpanB,
                countB);
    }

    curSlot = readU32(slotPtr);
    curRow = readU32(rowPtr);
    callVoid(kClampGridCursorAddr, self, axisAPtr, axisBPtr, curSlot, curRow);

    const u32 prevIdx = readU32(ptrAdd(self, 0x298));
    writeU32(targetIdxPtr, 0xffffffffu);
    u8* const target = callPtr(kResolveGridTargetAddr, self, readU32(slotPtr), readU32(rowPtr),
                               readU32(axisAPtr), readU32(axisBPtr), targetIdxPtr);
    callVoid(kSelectGridTargetAddr, target, readU32(targetIdxPtr));

    if (readU32(targetIdxPtr) != readU32(ptrAdd(self, 0x29c))) {
        return;
    }

    const u32 finalSlot = readU32(slotPtr);
    const u32 finalRow = readU32(rowPtr);
    const bool scrollModeOne = (readU32(ptrAdd(self, 0x90)) == 1u);
    if (finalSlot != origSlot || (!scrollModeOne && finalRow != origRow)) {
        callVoid(kMoveFocusSlotAddr, self, finalRow, finalSlot, 0u);
        return;
    }

    if (scrollModeOne) {
        writeU32(baseIdxPtr, 0u);
        callVoid(kGetScrollBaseIndexAddr, self, origRow, origSlot, baseIdxPtr);

        const s32 layoutType = readS32(ptrAdd(self, 0x8c));
        const f32 zero = readGuestF32(kFloatZeroAddr);
        f32 offset = zero;
        f32 delta = zero;

        if (layoutType == 0) {
            offset =
                u32ToF32ViaBias(origAxisB) * readF32(ptrAdd(readPtr(ptrAdd(entry, 0x04)), 0x3c));
        }
        if (layoutType == 1) {
            offset =
                u32ToF32ViaBias(origAxisA) * readF32(ptrAdd(readPtr(ptrAdd(entry, 0x04)), 0x40));
        }
        if (layoutType == 0) {
            offset += callF32(kCalcScrollOffsetAddr, self, readU32(baseIdxPtr));
        }
        if (readS32(ptrAdd(self, 0x8c)) == 1) {
            offset -= callF32(kCalcScrollOffsetAddr, self, readU32(baseIdxPtr));
        }
        offset += callF32(kCalcGridSlotDistanceAddr, self, prevIdx, readU32(targetIdxPtr));

        u8* const boundsEntry = entryAt(self, 0x21cu, 0x224u, readU32(slotPtr));
        const s32 boundsLayout = readS32(ptrAdd(self, 0x8c));
        const f32 halfFactor = readGuestF32(kHalfFactorAddr);
        f32 maxBound = zero;
        f32 minBound = zero;

        if (boundsLayout == 0) {
            u8* const boundsView = readPtr(ptrAdd(boundsEntry, 0x04));
            const f32 pad =
                (readF32(ptrAdd(boundsView, 0x1c)) - readF32(ptrAdd(boundsView, 0x2c))) *
                halfFactor;
            maxBound = readF32(ptrAdd(boundsEntry, 0x2b4)) + pad;
            minBound = readF32(ptrAdd(boundsEntry, 0x2ac)) + pad;
        }
        if (boundsLayout == 1) {
            u8* const boundsView = readPtr(ptrAdd(boundsEntry, 0x04));
            const f32 pad =
                (readF32(ptrAdd(boundsView, 0x20)) - readF32(ptrAdd(boundsView, 0x30))) *
                halfFactor;
            maxBound = readF32(ptrAdd(boundsEntry, 0x2b8)) + pad;
            minBound = readF32(ptrAdd(boundsEntry, 0x2b0)) + pad;
        }

        if (offset < minBound) {
            delta = offset - minBound;
        }
        if (maxBound < offset) {
            delta = offset - maxBound;
        }
        if (boundsLayout == 0) {
            delta = negateF32Bits(delta);
        }

        callVoid(kApplyScrollDeltaAddr, self, 0u, delta);
    }

    if (prevIdx == readU32(targetIdxPtr)) {
        return;
    }

    u8* const delegate = readPtr(ptrAdd(self, 0x30c));
    if (delegate == nullptr) {
        return;
    }

    u8* const sub = ptrAdd(delegate, 0x138);
    vcallAt<void>(readPtr(ptrAdd(delegate, 0x14c)), 0x1cu, ptrAdd(delegate, 0x148));
    u8* const objBase = readPtr(ptrAdd(sub, 0x04));
    if (objBase == nullptr) {
        return;
    }

    const s16 fnIdx = static_cast<s16>(readU16(ptrAdd(sub, 0x0a)));
    if (fnIdx == 0) {
        return;
    }

    const s16 thisAdj = static_cast<s16>(readU16(ptrAdd(sub, 0x08)));
    u8* const adjThis = ptrAdd(objBase, static_cast<s32>(thisAdj));
    u8* const arg = readPtr(ptrAdd(delegate, 0x148));

    if (fnIdx < 0) {
        callVoid(readU32(ptrAdd(sub, 0x0c)), adjThis, arg);
    } else {
        const s16 vtblOff = static_cast<s16>(readU16(ptrAdd(sub, 0x0e)));
        u8* const vtbl = readPtr(ptrAdd(adjThis, static_cast<s32>(vtblOff)));
        const u32 fnAddr =
            readU32(ptrAdd(vtbl, static_cast<s32>(static_cast<u32>(fnIdx) * 8u) + 4));
        callVoid(fnAddr, adjThis, arg);
    }
#else
    (void)self;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02e7639c, &uking::computeLayoutBounds_02e7639c);
BOTW_EXPORT(0x02e77cb4, &uking::layoutAndCullItem_02e77cb4);
BOTW_EXPORT(0x02e79190, &uking::bindPaneEntries_02e79190);
BOTW_EXPORT(0x02e8018c, &uking::handleScrollInput_02e8018c);
