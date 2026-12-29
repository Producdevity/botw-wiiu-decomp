#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace detail_02fc5440 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kOverlayVtblCAddr = 0x102433d4u;
constexpr u32 kOverlayVtbl10Addr = 0x102438a4u;
constexpr u32 kOverlayVtblA8Addr = 0x102438b4u;
constexpr u32 kOverlayVtblA4Addr = 0x102438ccu;
constexpr u32 kFixedStr64VtblInitAddr = 0x10242a10u;
constexpr u32 kFixedStr64VtblFinalAddr = 0x10242a40u;
constexpr u32 kFixedStr256VtblInitAddr = 0x10242ae0u;
constexpr u32 kFixedStr256VtblFinalAddr = 0x10242b10u;

constexpr u32 kFloatZeroAddr = 0x10242f64u;
constexpr u32 kFloatInitTimerAddr = 0x10242f68u;
constexpr u32 kFloatOneAddr = 0x10242f6cu;
constexpr u32 kFloatGaugeScaleAddr = 0x102430f0u;
constexpr u32 kUintToDoubleBiasAddr = 0x10243100u;
constexpr u32 kFloatWindowMinAddr = 0x10243134u;
constexpr u32 kFloatWindowMaxAddr = 0x10243138u;
constexpr u32 kFloatAnimParamAAddr = 0x1024313cu;
constexpr u32 kFloatFadeEndAddr = 0x10243140u;
constexpr u32 kFloatFadeHoldEndAddr = 0x10243144u;
constexpr u32 kFloatAnimParamBAddr = 0x10243148u;

constexpr u32 kFmtSubKeyAddr = 0x1024314cu;
constexpr u32 kFmtAltKeyAddr = 0x10243154u;
constexpr u32 kEmptyWideStrAddr = 0x1024315cu;
constexpr u32 kSuffixStrAddr = 0x1024315du;
constexpr u32 kMsgBankNameAddr = 0x10243160u;
constexpr u32 kPaneTitleKeyAddr = 0x10243178u;
constexpr u32 kPaneSubKeyAddr = 0x10243184u;
constexpr u32 kPrefixStrAddr = 0x10243190u;
constexpr u32 kPaneMainTextKeyAddr = 0x102431b4u;

constexpr u32 kStatusFrameSpecialAddr = 0x10243284u;
constexpr u32 kStatusTag1Addr = 0x10243288u;
constexpr u32 kStatusTag0Addr = 0x1024328cu;
constexpr u32 kStatusTag2Addr = 0x10243294u;
constexpr u32 kStatusPaneKeyAddr = 0x1024329cu;
constexpr u32 kStatusBankNameAddr = 0x102432acu;
constexpr u32 kStatusKey0Addr = 0x102432c4u;
constexpr u32 kStatusKey1Addr = 0x102432f8u;
constexpr u32 kStatusKey2Addr = 0x1024332cu;

constexpr u32 kRttiTypeAddr = 0x10242c40u;
constexpr u32 kSingletonMgrGlobalAddr = 0x1047e650u;
constexpr u32 kRttiInitFlagAddr = 0x104920f8u;
constexpr u32 kRttiPtrAddr = 0x104920fcu;

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kVecNewAddr = 0x0420cbd8u;
constexpr u32 kVecPreInitAddr = 0x04211384u;
constexpr u32 kSlotEntryCtorAddr = 0x02fc6d24u;
constexpr u32 kBaseCtorAddr = 0x03008710u;
constexpr u32 kSubInit1ba0Addr = 0x02e70068u;
constexpr u32 kSubInit2110Addr = 0x02fbbd54u;
constexpr u32 kCriticalSectionCtorAddr = 0x030bb49cu;
constexpr u32 kCriticalSectionLockAddr = 0x030bb668u;
constexpr u32 kCriticalSectionUnlockAddr = 0x030bb69cu;
constexpr u32 kBufferedSafeStringInitAddr = 0x030b0fbcu;
constexpr u32 kFormatFixedSafeString256Addr = 0x02fc62c8u;
constexpr u32 kPtrArraySetBufferAddr = 0x0308ea24u;
constexpr u32 kListNodeInsertFrontAddr = 0x0308e7e8u;
constexpr u32 kListNodeEraseAddr = 0x0308e808u;
constexpr u32 kConstructEmptyStrPairAddr = 0x03a38bf4u;
constexpr u32 kLookupMessageTextAddr = 0x03082c70u;
constexpr u32 kSetPaneMessageAddr = 0x03082d88u;
constexpr u32 kSetPaneTextRawAddr = 0x03082f40u;
constexpr u32 kCopySafeStrToPairAddr = 0x030833c0u;
constexpr u32 kConvertSafeStrToPairAddr = 0x03083a6cu;
constexpr u32 kIsUiBlockedAddr = 0x03089a30u;
constexpr u32 kIsGaugeActiveAddr = 0x03089fc8u;
constexpr u32 kShowPaneAddr = 0x03a31898u;
constexpr u32 kHidePaneAddr = 0x03a31b10u;
constexpr u32 kMarkDirty157Addr = 0x03a3fd18u;
constexpr u32 kSetGaugeValueAddr = 0x03a2c254u;
constexpr u32 kSetGaugeParamAAddr = 0x03a2c27cu;
constexpr u32 kSetGaugeParamBAddr = 0x03a2c2a4u;
constexpr u32 kSetGaugeTargetAddr = 0x03a2c2ccu;
constexpr u32 kCheckSingletonStateAddr = 0x02fd65a0u;
constexpr u32 kPushPendingEventAddr = 0x03073818u;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

constexpr u32 kOverlayAllocSize = 0x2240u;
constexpr u32 kSlotCount = 3u;
constexpr u32 kSlotStride = 8u;
constexpr u32 kPoolCapacity = 5u;
constexpr u32 kPoolNodeStride = 0x0cu;
constexpr u32 kMaxBoundedStringLen = 0x80000u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u32 guestAddrOf(const u8* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* ptrAdd(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* ptrAddConst(const u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline s32 readGuestS32(u32 addr) {
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline void writeGuestS32(u32 addr, s32 val) { *botw::guest_to_host<botw::be<s32>>(addr) = val; }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<botw::be<u16>*>(ptr) = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writePtr(u8* ptr, const u8* val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = guestAddrOf(val);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return guestPtr(botw::abi::call<u32>(target, std::forward<Args>(args)...));
}

template <typename Ret, typename... Args> inline Ret vcallAt(u8* vtbl, u32 offset, Args&&... args) {
    return botw::abi::call<Ret>(readU32(ptrAdd(vtbl, static_cast<s32>(offset))),
                                std::forward<Args>(args)...);
}

inline f32 u32ToF32(u32 value) {
    const u64 bits = (UINT64_C(0x43300000) << 32) | static_cast<u64>(value);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(kUintToDoubleBiasAddr));
}

inline s32 boundedStrLen(const u8* str, u8 nul) {
    if (readU8(str) == nul) {
        return 0;
    }
    s32 length = 0;
    const u8* cursor = str;
    while (true) {
        ++length;
        cursor = ptrAddConst(cursor, 1);
        if (length > static_cast<s32>(kMaxBoundedStringLen)) {
            return 0;
        }
        if (readU8(cursor) == nul) {
            return length;
        }
    }
}

inline void initSafeString(u8* dst, u32 strAddr) {
    writeU32(ptrAdd(dst, 0x00), strAddr);
    writeU32(ptrAdd(dst, 0x04), kSafeStringVtblAddr);
}

inline void initVec3Bits(u8* ptr, u32 bits) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x0cu);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), bits);
        writeU32(ptrAdd(ptr, 0x00), bits);
        writeU32(ptrAdd(ptr, 0x08), bits);
    }
}

inline void initZeroPtrArray(u8* ptr) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x0cu);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), 0u);
        writeU32(ptrAdd(ptr, 0x00), 0u);
        writeU32(ptrAdd(ptr, 0x08), 0u);
    }
}

inline void initColorAnimParams(u8* dst, u32 zeroBits, u32 oneBits) {
    if (dst == nullptr) {
        dst = callPtr(kOperatorNewAddr, 0x18u);
    }
    if (dst == nullptr) {
        return;
    }
    initVec3Bits(dst, zeroBits);
    writeU32(ptrAdd(dst, 0x10), oneBits);
    writeU32(ptrAdd(dst, 0x0c), zeroBits);
    writeU8(ptrAdd(dst, 0x14), 0u);
}

inline void initFixedSafeString(u8* dst, u32 capacity, u32 vtblInit, u32 vtblFinal) {
    const u32 allocSize = capacity + 0x0cu;
    if (dst == nullptr) {
        dst = callPtr(kOperatorNewAddr, allocSize);
    }
    if (dst == nullptr) {
        return;
    }
    u8* inner = dst;
    if (inner == nullptr) {
        inner = callPtr(kOperatorNewAddr, allocSize);
    }
    if (inner != nullptr) {
        u8* bufHdr = inner;
        if (bufHdr == nullptr) {
            bufHdr = callPtr(kOperatorNewAddr, 0x0cu);
        }
        if (bufHdr != nullptr) {
            u8* base = bufHdr;
            if (base == nullptr) {
                base = callPtr(kOperatorNewAddr, 0x08u);
            }
            if (base != nullptr) {
                writeU32(ptrAdd(base, 0x04), kSafeStringVtblAddr);
                writePtr(ptrAdd(base, 0x00), ptrAdd(inner, 0x0c));
            }
            writeU32(ptrAdd(bufHdr, 0x04), kBufferedSafeStringVtblAddr);
            writeU32(ptrAdd(bufHdr, 0x08), capacity);
            callVoid(kBufferedSafeStringInitAddr, bufHdr);
        }
        writeU32(ptrAdd(inner, 0x04), vtblInit);
        writeU8(readPtr(ptrAdd(inner, 0x00)), readGuestU8(kNullCharAddr));
    }
    writeU32(ptrAdd(dst, 0x04), vtblFinal);
}

inline void initNodePool5(u8* pool) {
    if (pool == nullptr) {
        pool = callPtr(kOperatorNewAddr, 0x54u);
    }
    if (pool == nullptr) {
        return;
    }
    u8* listHdr = pool;
    if (listHdr == nullptr) {
        listHdr = callPtr(kOperatorNewAddr, 0x18u);
    }
    if (listHdr != nullptr) {
        u8* listImpl = listHdr;
        if (listImpl == nullptr) {
            listImpl = callPtr(kOperatorNewAddr, 0x0cu);
        }
        if (listImpl != nullptr) {
            const u32 selfAddr = guestAddrOf(listImpl);
            writeU32(ptrAdd(listImpl, 0x04), selfAddr);
            writeU32(ptrAdd(listImpl, 0x08), 0u);
            writeU32(ptrAdd(listImpl, 0x00), selfAddr);
        }
        writeU32(ptrAdd(listHdr, 0x10), 0u);
        writeU32(ptrAdd(listHdr, 0x0c), 0u);
        writeU32(ptrAdd(listHdr, 0x14), 0u);
    }
    u8* const firstNode = ptrAdd(pool, 0x18);
    writePtr(ptrAdd(pool, 0x0c), firstNode);
    for (u32 i = 0u; i < kPoolCapacity - 1u; ++i) {
        u8* const cur = ptrAdd(firstNode, static_cast<s32>(i * kPoolNodeStride));
        u8* const next = ptrAdd(firstNode, static_cast<s32>((i + 1u) * kPoolNodeStride));
        writePtr(cur, next);
    }
    writeU32(ptrAdd(firstNode, static_cast<s32>((kPoolCapacity - 1u) * kPoolNodeStride)), 0u);
    writePtr(ptrAdd(pool, 0x10), firstNode);
    writeU32(ptrAdd(pool, 0x14), kPoolCapacity);
}

inline void pushEntryToList(u8* list, u32 value) {
    if (readS32(ptrAdd(list, 0x08)) >= readS32(ptrAdd(list, 0x14))) {
        return;
    }
    u8* const entry = readPtr(ptrAdd(list, 0x0c));
    if (entry != nullptr) {
        writeU32(ptrAdd(list, 0x0c), readU32(entry));
        writeU32(ptrAdd(entry, 0x08), 0u);
        writeU32(ptrAdd(entry, 0x04), 0u);
        writeU32(entry, value);
        callVoid(kListNodeInsertFrontAddr, list, ptrAdd(entry, 0x04));
    } else {
        callVoid(kListNodeInsertFrontAddr, list, 4u);
    }
    writeU32(ptrAdd(list, 0x08), static_cast<u32>(readS32(ptrAdd(list, 0x08)) + 1));
}

inline void eraseEntryNode(u8* list, u8* entry) {
    callVoid(kListNodeEraseAddr, ptrAdd(entry, 0x04));
    writeU32(ptrAdd(list, 0x08), static_cast<u32>(readS32(ptrAdd(list, 0x08)) - 1));
    writeU32(entry, readU32(ptrAdd(list, 0x0c)));
    writePtr(ptrAdd(list, 0x0c), entry);
}

inline void clearEntryList(u8* list) {
    u8* node = readPtr(ptrAdd(list, 0x04));
    while (node != list) {
        u8* const next = readPtr(ptrAdd(node, 0x04));
        eraseEntryNode(list, ptrAdd(node, -4));
        node = next;
    }
}

inline bool safeStrEquals(u8* lhs, u8* rhs, u8 nul, bool matchOnExhaust) {
    vcallAt<void>(readPtr(ptrAdd(lhs, 0x04)), 0x1cu, lhs);
    vcallAt<void>(readPtr(ptrAdd(lhs, 0x04)), 0x1cu, lhs);
    const u8* const lhsPtr = readPtr(lhs);
    vcallAt<void>(readPtr(ptrAdd(rhs, 0x04)), 0x1cu, rhs);
    const u8* const rhsPtr = readPtr(rhs);
    if (lhsPtr == rhsPtr) {
        return true;
    }
    for (u32 i = 0u; i < kMaxBoundedStringLen + 1u; ++i) {
        const u8 c1 = readU8(ptrAddConst(lhsPtr, static_cast<s32>(i)));
        const u8 c2 = readU8(ptrAddConst(rhsPtr, static_cast<s32>(i)));
        if (c1 != c2) {
            return false;
        }
        if (c1 == nul) {
            return true;
        }
    }
    return matchOnExhaust;
}

inline void assignBufferedSafeString(u8* dst, u8* src, u8 nul) {
    u8* const dstPtr = readPtr(dst);
    vcallAt<void>(readPtr(ptrAdd(src, 0x04)), 0x1cu, src);
    u8* const srcPtr = readPtr(src);
    if (dstPtr == srcPtr) {
        return;
    }
    vcallAt<void>(readPtr(ptrAdd(src, 0x04)), 0x1cu, src);
    s32 length = boundedStrLen(readPtr(src), nul);
    const s32 capacity = readS32(ptrAdd(dst, 0x08));
    if (length >= capacity) {
        length = capacity - 1;
    }
    callVoid(kOSBlockMoveAddr, dstPtr, srcPtr, static_cast<u32>(length), 0u);
    writeU8(ptrAdd(dstPtr, length), nul);
}

inline void copyPendingToHistoryAndClear(u8* self) {
    u8* const pending = ptrAdd(self, 0x1dcc);
    u8* const history = ptrAdd(self, 0x1de4);
    for (u32 i = 0u; i < kSlotCount; ++i) {
        const s32 off = static_cast<s32>(i * kSlotStride);
        writeU32(ptrAdd(history, off), readU32(ptrAdd(pending, off)));
        writeU32(ptrAdd(history, off + 4), readU32(ptrAdd(pending, off + 4)));
        writeU32(ptrAdd(pending, off), 0xffffffffu);
        writeU32(ptrAdd(pending, off + 4), 0x7fffffffu);
    }
    writeU8(ptrAdd(self, 0x1c04), 0u);
}

inline void assignCandidateMessage(u8* targetPane, u8* textStr) {
    botw::GuestLocal<std::array<u8, 0x08>> msgOut;
    callVoid(kConstructEmptyStrPairAddr, msgOut.ptr()->data());
    callVoid(kConvertSafeStrToPairAddr, textStr, msgOut.ptr()->data());
    botw::GuestLocal<std::array<u8, 0x08>> paneKey;
    initSafeString(paneKey.ptr()->data(), kPaneMainTextKeyAddr);
    callVoid(kSetPaneMessageAddr, targetPane, paneKey.ptr()->data(), msgOut.ptr()->data());
    callVoid(kShowPaneAddr, targetPane, 0u, 0u, 1u);
}

inline void applyStatusKey(u8* keyBuf, u32 keyStrAddr, u8 nul) {
    botw::GuestLocal<std::array<u8, 0x08>> keyStr;
    initSafeString(keyStr.ptr()->data(), keyStrAddr);
    assignBufferedSafeString(keyBuf, keyStr.ptr()->data(), nul);
}

#endif // BOTW_GUEST_LAYOUT

} // namespace detail_02fc5440

namespace uking {

u8* constructUiOverlay_02fbbe38(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02fc5440;
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, kOverlayAllocSize);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(kBaseCtorAddr, self);
    writeU32(ptrAdd(self, 0x0c), kOverlayVtblCAddr);
    writeU32(ptrAdd(self, 0x10), kOverlayVtbl10Addr);
    writeU32(ptrAdd(self, 0xa8), kOverlayVtblA8Addr);
    writeU32(ptrAdd(self, 0xa4), kOverlayVtblA4Addr);

    writeU32(ptrAdd(self, 0x1b90), 0u);
    writeU32(ptrAdd(self, 0x1b74), 0u);
    writeU8(ptrAdd(self, 0x1b9c), 0u);
    writeU32(ptrAdd(self, 0x1b7c), 0u);
    writeU8(ptrAdd(self, 0x1b94), 0u);
    writeU32(ptrAdd(self, 0x1b70), 0u);
    writeU32(ptrAdd(self, 0x1b8c), 0u);
    writeU32(ptrAdd(self, 0x1b68), 0u);
    writeU32(ptrAdd(self, 0x1b6c), 0u);
    writeU32(ptrAdd(self, 0x1b98), 0u);
    writeU32(ptrAdd(self, 0x1b88), 0u);
    writeU32(ptrAdd(self, 0x1b84), 0u);
    writeU32(ptrAdd(self, 0x1b80), 0u);
    writeU32(ptrAdd(self, 0x1b78), 0u);

    callVoid(kSubInit1ba0Addr, ptrAdd(self, 0x1ba0));
    writeU32(ptrAdd(self, 0x1bd0), 0u);
    writeU32(ptrAdd(self, 0x1bc8), 0u);
    writeU32(ptrAdd(self, 0x1bcc), 0u);
    if (ptrAdd(self, 0x1bd4) == nullptr) {
        callPtr(kOperatorNewAddr, 0x08u);
    }
    if (ptrAdd(self, 0x1bdc) == nullptr) {
        callPtr(kOperatorNewAddr, 0x08u);
    }

    const u32 zeroBits = readGuestU32(kFloatZeroAddr);
    const u32 oneBits = readGuestU32(kFloatOneAddr);

    writeU8(ptrAdd(self, 0x1be8), 0u);
    writeU32(ptrAdd(self, 0x1be4), zeroBits);
    u8* flagByte = ptrAdd(self, 0x1be9);
    if (flagByte == nullptr) {
        flagByte = callPtr(kOperatorNewAddr, 0x01u);
    }
    if (flagByte != nullptr) {
        writeU8(flagByte, 0u);
    }

    writeU32(ptrAdd(self, 0x1bec), 0u);
    writeU32(ptrAdd(self, 0x1c08), 0xffffffffu);
    writeU32(ptrAdd(self, 0x1bfc), 0u);
    writeU32(ptrAdd(self, 0x1c10), 0u);
    writeU32(ptrAdd(self, 0x1c14), 0u);
    writeU32(ptrAdd(self, 0x1c00), 0u);
    writeU32(ptrAdd(self, 0x1c0c), 0u);
    writeU32(ptrAdd(self, 0x1bf4), 0xffffffffu);
    writeU8(ptrAdd(self, 0x1c04), 0u);
    writeU32(ptrAdd(self, 0x1c18), readGuestU32(kFloatInitTimerAddr));
    writeU32(ptrAdd(self, 0x1bf0), 0u);
    writeU32(ptrAdd(self, 0x1bf8), 0xffffffffu);

    u8* cs = ptrAdd(self, 0x1c1c);
    if (cs == nullptr) {
        cs = callPtr(kOperatorNewAddr, 0x1b0u);
    }
    if (cs != nullptr) {
        callVoid(kCriticalSectionCtorAddr, cs);
        u8* inner = ptrAdd(cs, 0x3c);
        if (inner == nullptr) {
            inner = callPtr(kOperatorNewAddr, 0x174u);
        }
        if (inner != nullptr) {
            initVec3Bits(inner, zeroBits);
            writeU32(ptrAdd(inner, 0x0c), 0u);
            writeU32(ptrAdd(inner, 0x10), 0u);
            initFixedSafeString(ptrAdd(inner, 0x14), 0x40u, kFixedStr64VtblInitAddr,
                                kFixedStr64VtblFinalAddr);
            writeU32(ptrAdd(inner, 0x60), 0xffffffffu);
            initFixedSafeString(ptrAdd(inner, 0x64), 0x100u, kFixedStr256VtblInitAddr,
                                kFixedStr256VtblFinalAddr);
            writeU8(ptrAdd(inner, 0x171), 0u);
            writeU8(ptrAdd(inner, 0x170), 0u);
        }
    }

    callVoid(kVecPreInitAddr, ptrAdd(self, 0x1dcc), 0x18u);
    callVoid(kVecNewAddr, ptrAdd(self, 0x1dcc), kSlotCount, kSlotStride, kSlotEntryCtorAddr);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x1de4), 0x18u);
    callVoid(kVecNewAddr, ptrAdd(self, 0x1de4), kSlotCount, kSlotStride, kSlotEntryCtorAddr);

    writeU32(ptrAdd(self, 0x1dfc), 0u);
    writeU32(ptrAdd(self, 0x1e00), 0u);
    u8* subBlock = ptrAdd(self, 0x1e04);
    if (subBlock == nullptr) {
        subBlock = callPtr(kOperatorNewAddr, 0xa8u);
    }
    if (subBlock != nullptr) {
        writeU16(ptrAdd(subBlock, 0x04), 0u);
        writeU32(ptrAdd(subBlock, 0x00), 0u);
        writeU16(ptrAdd(subBlock, 0x06), 0u);
    }

    writeU32(ptrAdd(self, 0x1eb8), 0u);
    writeU32(ptrAdd(self, 0x1eb0), 0u);
    writeU32(ptrAdd(self, 0x1eb4), 0u);
    writeU32(ptrAdd(self, 0x1eac), 0u);
    initFixedSafeString(ptrAdd(self, 0x1ebc), 0x100u, kFixedStr256VtblInitAddr,
                        kFixedStr256VtblFinalAddr);
    initColorAnimParams(ptrAdd(self, 0x1fc8), zeroBits, oneBits);

    writeU8(ptrAdd(self, 0x1fe0), 0u);
    writeU8(ptrAdd(self, 0x1fe1), 0u);
    u8* const listA = ptrAdd(self, 0x1fe4);
    u8* const listB = ptrAdd(self, 0x2038);
    u8* const listC = ptrAdd(self, 0x208c);
    initNodePool5(listA);
    initNodePool5(listB);
    initNodePool5(listC);

    writeU32(ptrAdd(self, 0x20e8), 0u);
    writeU32(ptrAdd(self, 0x20e0), 0u);
    writeU32(ptrAdd(self, 0x20e4), 0u);
    writeU8(ptrAdd(self, 0x20f0), 0u);
    writeU32(ptrAdd(self, 0x20ec), 0u);
    initColorAnimParams(ptrAdd(self, 0x20f4), zeroBits, oneBits);
    writeU32(ptrAdd(self, 0x210c), zeroBits);
    callVoid(kSubInit2110Addr, ptrAdd(self, 0x2110));

    writeU32(ptrAdd(self, 0x21f8), 0u);
    writeU32(ptrAdd(self, 0x21fc), 0u);
    u8* ptrArray = ptrAdd(self, 0x2200);
    if (ptrArray == nullptr) {
        ptrArray = callPtr(kOperatorNewAddr, 0x1cu);
    }
    if (ptrArray != nullptr) {
        initZeroPtrArray(ptrArray);
        callVoid(kPtrArraySetBufferAddr, ptrArray, 4u, ptrAdd(ptrArray, 0x0c));
    }

    callVoid(kVecPreInitAddr, ptrAdd(self, 0x221c), 0x10u);
    writeU8(ptrAdd(self, 0x222c), 0u);
    writeU8(ptrAdd(self, 0x222d), 0u);
    writeU8(ptrAdd(self, 0x222e), 0u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x2230), 0x10u);

    for (u32 i = 0u; i < 4u; ++i) {
        writeU32(ptrAdd(self, static_cast<s32>(0x221cu + i * 4u)), 0u);
    }
    for (u32 i = 0u; i < 4u; ++i) {
        writeU32(ptrAdd(self, static_cast<s32>(0x2230u + i * 4u)), 0u);
    }

    clearEntryList(listA);
    clearEntryList(listB);
    clearEntryList(listC);
    return self;
#else
    return self;
#endif
}

void enqueueUiEntry_02fbcbc8(u8* self, u8* entry, u32 force) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02fc5440;
    if (readPtr(ptrAdd(self, 0x1c00)) == nullptr) {
        return;
    }
    if (force == 0u && callS32(kIsUiBlockedAddr) != 0) {
        return;
    }

    u8* const mgr = readGuestPtr(kSingletonMgrGlobalAddr);
    u8* slot = readPtr(ptrAdd(mgr, 0x18));
    if (readU32(ptrAdd(mgr, 0x14)) > 8u) {
        slot = ptrAdd(slot, 0x20);
    }
    u8* const singleton = readPtr(slot);
    if (readGuestS32(kRttiInitFlagAddr) == 0) {
        writeGuestS32(kRttiInitFlagAddr, 1);
        writeGuestU32(kRttiPtrAddr, kRttiTypeAddr);
    }
    if (singleton != nullptr &&
        vcallAt<u32>(readPtr(ptrAdd(singleton, 0x0c)), 0x14u, singleton) != 0u &&
        callU32(kCheckSingletonStateAddr, singleton, 0u) != 0u) {
        return;
    }

    u8* const cs = ptrAdd(self, 0x1c1c);
    callVoid(kCriticalSectionLockAddr, cs);
    u8* const cur = ptrAdd(cs, 0x3c);
    u8* const pending = ptrAdd(self, 0x1dcc);
    u8* const history = ptrAdd(self, 0x1de4);
    const u32 entryId = readU32(ptrAdd(entry, 0x60));

    s32 matchIdx = -1;
    u32 minSeqIdx = 0u;
    for (u32 i = 0u; i < kSlotCount; ++i) {
        u8* const hist = ptrAdd(history, static_cast<s32>(i * kSlotStride));
        if (readU32(hist) == entryId) {
            matchIdx = static_cast<s32>(i);
        }
        u8* const minHist = ptrAdd(history, static_cast<s32>(minSeqIdx * kSlotStride));
        if (readU32(ptrAdd(hist, 0x04)) <= readU32(ptrAdd(minHist, 0x04))) {
            minSeqIdx = i;
        }
    }

    bool accepted = false;
    u32 chosenSlot = 0u;
    for (u32 slotIdx = 0u; slotIdx < kSlotCount; ++slotIdx) {
        u8* const pend = ptrAdd(pending, static_cast<s32>(slotIdx * kSlotStride));
        if (readS32(pend) == -1) {
            writeU32(pend, entryId);
            if (matchIdx < 0) {
                writeU32(ptrAdd(pend, 0x04), 0u);
                accepted = true;
                chosenSlot = slotIdx;
            } else {
                u8* const matchedHist =
                    ptrAdd(history, static_cast<s32>(static_cast<u32>(matchIdx) * kSlotStride));
                writeU32(ptrAdd(pend, 0x04), readU32(ptrAdd(matchedHist, 0x04)) + 1u);
                u8* const minHist = ptrAdd(history, static_cast<s32>(minSeqIdx * kSlotStride));
                if (readU32(minHist) == readU32(pend)) {
                    accepted = true;
                    chosenSlot = slotIdx;
                }
            }
            break;
        }
    }

    if (!accepted) {
        botw::GuestLocal<std::array<u8, 0x1cu>> eventMsg;
        u8* const msgPtr = eventMsg.ptr()->data();
        writeU32(ptrAdd(msgPtr, 0x00), readU32(ptrAdd(entry, 0x00)));
        writeU32(ptrAdd(msgPtr, 0x04), readU32(ptrAdd(entry, 0x04)));
        writeU32(ptrAdd(msgPtr, 0x08), readU32(ptrAdd(entry, 0x08)));
        writeU32(ptrAdd(msgPtr, 0x0c), readU32(ptrAdd(entry, 0x0c)));
        writeU32(ptrAdd(msgPtr, 0x10), readU32(ptrAdd(entry, 0x10)));
        writeU32(ptrAdd(msgPtr, 0x14), entryId);
        writeU32(ptrAdd(msgPtr, 0x18), 0u);
        callVoid(kPushPendingEventAddr, msgPtr);
        writeU8(ptrAdd(self, 0x1c04), 1u);
        callVoid(kCriticalSectionUnlockAddr, cs);
        return;
    }

    const u8 nul = readGuestU8(kNullCharAddr);
    if (readU8(ptrAdd(self, 0x1c04)) != 0u) {
        u8* const chosenPend = ptrAdd(pending, static_cast<s32>(chosenSlot * kSlotStride));
        if (readU32(chosenPend) == readU32(ptrAdd(cur, 0x60))) {
            writeU8(ptrAdd(self, 0x1c04), 1u);
            callVoid(kCriticalSectionUnlockAddr, cs);
            return;
        }
        botw::GuestLocal<std::array<u8, 0x1cu>> prevMsg;
        u8* const prevPtr = prevMsg.ptr()->data();
        writeU32(ptrAdd(prevPtr, 0x00), readU32(ptrAdd(cur, 0x00)));
        writeU32(ptrAdd(prevPtr, 0x04), readU32(ptrAdd(cur, 0x04)));
        writeU32(ptrAdd(prevPtr, 0x08), readU32(ptrAdd(cur, 0x08)));
        writeU32(ptrAdd(prevPtr, 0x0c), readU32(ptrAdd(cur, 0x0c)));
        writeU32(ptrAdd(prevPtr, 0x10), readU32(ptrAdd(cur, 0x10)));
        writeU32(ptrAdd(prevPtr, 0x14), readU32(ptrAdd(cur, 0x60)));
        writeU32(ptrAdd(prevPtr, 0x18), 0u);
        callVoid(kPushPendingEventAddr, prevPtr);
    }

    writeU32(ptrAdd(cur, 0x00), readU32(ptrAdd(entry, 0x00)));
    writeU32(ptrAdd(cur, 0x04), readU32(ptrAdd(entry, 0x04)));
    writeU32(ptrAdd(cur, 0x08), readU32(ptrAdd(entry, 0x08)));
    assignBufferedSafeString(ptrAdd(cur, 0x14), ptrAdd(entry, 0x14), nul);
    writeU32(ptrAdd(cur, 0x10), readU32(ptrAdd(entry, 0x10)));
    writeU32(ptrAdd(cur, 0x0c), readU32(ptrAdd(entry, 0x0c)));
    writeU32(ptrAdd(cur, 0x60), readU32(ptrAdd(entry, 0x60)));
    assignBufferedSafeString(ptrAdd(cur, 0x64), ptrAdd(entry, 0x64), nul);
    writeU8(ptrAdd(cur, 0x170), readU8(ptrAdd(entry, 0x6c)));
    writeU8(ptrAdd(cur, 0x171), readU8(ptrAdd(entry, 0x6d)));
    writeU8(ptrAdd(self, 0x1c04), 1u);
    callVoid(kCriticalSectionUnlockAddr, cs);
#else
    (void)self;
    (void)entry;
    (void)force;
#endif
}

void updateUiGauge_02fc0f58(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02fc5440;
    if (readU8(ptrAdd(self, 0x1c04)) == 0u || callS32(kIsGaugeActiveAddr) == 0) {
        u8* const pane = readPtr(ptrAdd(self, 0x1c00));
        const u8 state = readU8(ptrAdd(pane, 0x55));
        if (state == 2u || state == 1u) {
            callVoid(kHidePaneAddr, pane, 0u, 0u);
        }
        copyPendingToHistoryAndClear(self);
        return;
    }

    u8* const cs = ptrAdd(self, 0x1c1c);
    callVoid(kCriticalSectionLockAddr, cs);
    u8* const cur = ptrAdd(cs, 0x3c);

    const f32 elapsed = readF32(ptrAdd(self, 0x1c18)) - readGuestF32(kFloatInitTimerAddr);
    const f32 windowMin = readGuestF32(kFloatWindowMinAddr);
    const f32 windowMax = readGuestF32(kFloatWindowMaxAddr);
    const bool inWindow = !(windowMin > elapsed) && !(elapsed > windowMax);
    const bool outsideWindow = !inWindow;

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 scaleF = readGuestF32(kFloatGaugeScaleAddr);
    const f32 altF = readGuestF32(kFloatOneAddr);

    auto calcRatio = [&]() -> f32 {
        const f32 num = u32ToF32(readU32(ptrAdd(cur, 0x0c)));
        const f32 den = u32ToF32(readU32(ptrAdd(cur, 0x10)));
        return (num / den) * scaleF;
    };

    auto clampRatio = [&](f32 value) -> f32 {
        if (value < zeroF) {
            return zeroF;
        }
        if (value > scaleF) {
            return scaleF;
        }
        return value;
    };

    u8* const pane = readPtr(ptrAdd(self, 0x1c00));
    const u8 state = readU8(ptrAdd(pane, 0x55));
    if (state == 0u || state == 3u) {
        callVoid(kShowPaneAddr, pane, 0u, 0u, 1u);
        u8* const gauge = readPtr(ptrAdd(self, 0x1bfc));
        if (outsideWindow) {
            callVoid(kSetGaugeTargetAddr, gauge, scaleF);
            callVoid(kSetGaugeValueAddr, gauge, scaleF);
            writeU8(ptrAdd(readPtr(ptrAdd(self, 0x1bfc)), 0x48), 0u);
        } else {
            const f32 clamped = clampRatio(calcRatio());
            callVoid(kSetGaugeTargetAddr, gauge, clamped);
            callVoid(kSetGaugeValueAddr, gauge, clamped);
            callVoid(kSetGaugeParamAAddr, readPtr(ptrAdd(self, 0x1bfc)),
                     readGuestF32(kFloatAnimParamAAddr));
            writeU8(ptrAdd(readPtr(ptrAdd(self, 0x1bfc)), 0x48), 1u);
        }
    }

    if (readU32(ptrAdd(cur, 0x60)) != readU32(ptrAdd(self, 0x1c08))) {
        botw::GuestLocal<std::array<u8, 0x08>> msgOut;
        callVoid(kConstructEmptyStrPairAddr, msgOut.ptr()->data());
        const u8 nul = readGuestU8(kNullCharAddr);
        u8* const nameStr = ptrAdd(cur, 0x64);
        if (readU8(readPtr(nameStr)) == nul) {
            botw::GuestLocal<std::array<u8, 0x08>> paneSubKey;
            initSafeString(paneSubKey.ptr()->data(), kPaneSubKeyAddr);
            callVoid(kSetPaneTextRawAddr, readPtr(ptrAdd(self, 0x1c00)), paneSubKey.ptr()->data(),
                     guestPtr(kEmptyWideStrAddr));
            callVoid(kCopySafeStrToPairAddr, ptrAdd(cur, 0x14), msgOut.ptr()->data());
            botw::GuestLocal<std::array<u8, 0x08>> paneTitleKey;
            initSafeString(paneTitleKey.ptr()->data(), kPaneTitleKeyAddr);
            callVoid(kSetPaneMessageAddr, readPtr(ptrAdd(self, 0x1c00)), paneTitleKey.ptr()->data(),
                     msgOut.ptr()->data());
            callVoid(kMarkDirty157Addr, self);
        } else {
            vcallAt<void>(readPtr(ptrAdd(nameStr, 0x04)), 0x1cu, nameStr);
            botw::GuestLocal<std::array<u8, 0x10cu>> fmtKey;
            callVoid(kFormatFixedSafeString256Addr, fmtKey.ptr()->data(), guestPtr(kFmtSubKeyAddr),
                     readU32(nameStr));
            botw::GuestLocal<std::array<u8, 0x08>> bankStr;
            initSafeString(bankStr.ptr()->data(), kMsgBankNameAddr);
            if (callS32(kLookupMessageTextAddr, bankStr.ptr()->data(), fmtKey.ptr()->data(),
                        msgOut.ptr()->data()) == 2) {
                botw::GuestLocal<std::array<u8, 0x08>> bankStrAlt;
                initSafeString(bankStrAlt.ptr()->data(), kMsgBankNameAddr);
                if (callS32(kLookupMessageTextAddr, bankStrAlt.ptr()->data(), nameStr,
                            msgOut.ptr()->data()) == 2) {
                    callVoid(kCopySafeStrToPairAddr, ptrAdd(cur, 0x14), msgOut.ptr()->data());
                }
            }
            botw::GuestLocal<std::array<u8, 0x08>> paneTitleKey;
            initSafeString(paneTitleKey.ptr()->data(), kPaneTitleKeyAddr);
            callVoid(kSetPaneMessageAddr, readPtr(ptrAdd(self, 0x1c00)), paneTitleKey.ptr()->data(),
                     msgOut.ptr()->data());
            vcallAt<void>(readPtr(ptrAdd(nameStr, 0x04)), 0x1cu, nameStr);
            callVoid(kFormatFixedSafeString256Addr, fmtKey.ptr()->data(), guestPtr(kFmtAltKeyAddr),
                     readU32(nameStr));

            bool hasPrefix = true;
            const u8* const prefix = guestPtr(kPrefixStrAddr);
            const u8* const baseText = readPtr(ptrAdd(cur, 0x14));
            for (u32 i = 0u;; ++i) {
                const u8 c = readU8(ptrAddConst(prefix, static_cast<s32>(i)));
                if (c == nul) {
                    break;
                }
                if (readU8(ptrAddConst(baseText, static_cast<s32>(i))) != c) {
                    hasPrefix = false;
                    break;
                }
            }

            bool shouldAppend = false;
            if (hasPrefix) {
                botw::GuestLocal<std::array<u8, 0x08>> suffixStr;
                initSafeString(suffixStr.ptr()->data(), kSuffixStrAddr);
                callVoid(readGuestU32(kSafeStringVtblAddr + 0x1cu), suffixStr.ptr()->data(), 1u);
                const u8* const suffixCStr = readPtr(suffixStr.ptr()->data());
                s32 suffixLen = 0;
                const u8* scan = suffixCStr;
                while (true) {
                    const u8 c = readU8(scan);
                    if (c == nul) {
                        break;
                    }
                    ++suffixLen;
                    scan = ptrAddConst(scan, 1);
                    if (suffixLen > static_cast<s32>(kMaxBoundedStringLen)) {
                        shouldAppend = true;
                        break;
                    }
                }
                if (!shouldAppend) {
                    if (suffixLen == 0) {
                        shouldAppend = true;
                    } else {
                        const u8* const baseSaved = readPtr(ptrAdd(cur, 0x14));
                        vcallAt<void>(readPtr(ptrAdd(cur, 0x18)), 0x1cu, ptrAdd(cur, 0x14));
                        const s32 baseLen = boundedStrLen(readPtr(ptrAdd(cur, 0x14)), nul);
                        if (baseLen >= suffixLen) {
                            shouldAppend = true;
                            for (s32 k = 0; k < suffixLen; ++k) {
                                if (readU8(ptrAddConst(baseSaved, baseLen - suffixLen + k)) !=
                                    readU8(ptrAddConst(suffixCStr, k))) {
                                    shouldAppend = false;
                                    break;
                                }
                            }
                        }
                    }
                }
            }

            if (shouldAppend) {
                botw::GuestLocal<std::array<u8, 0x08>> appendStr;
                initSafeString(appendStr.ptr()->data(), kSuffixStrAddr);
                u8* const fmtPtr = readPtr(fmtKey.ptr()->data());
                vcallAt<void>(readPtr(ptrAdd(fmtKey.ptr()->data(), 0x04)), 0x1cu,
                              fmtKey.ptr()->data());
                const s32 curLen = boundedStrLen(readPtr(fmtKey.ptr()->data()), nul);
                const s32 dstStart = curLen > 0 ? curLen : 0;
                vcallAt<void>(readPtr(ptrAdd(appendStr.ptr()->data(), 0x04)), 0x1cu,
                              appendStr.ptr()->data());
                s32 addLen = boundedStrLen(readPtr(appendStr.ptr()->data()), nul);
                const s32 avail = readS32(ptrAdd(fmtKey.ptr()->data(), 0x08)) - dstStart;
                if (addLen >= avail) {
                    addLen = avail - 1;
                }
                if (addLen > 0) {
                    vcallAt<void>(readPtr(ptrAdd(appendStr.ptr()->data(), 0x04)), 0x1cu,
                                  appendStr.ptr()->data());
                    callVoid(kOSBlockMoveAddr, ptrAdd(fmtPtr, dstStart),
                             readPtr(appendStr.ptr()->data()), static_cast<u32>(addLen), 0u);
                    if (dstStart + addLen >= curLen) {
                        writeU8(ptrAdd(fmtPtr, dstStart + addLen), nul);
                    }
                }
            }

            botw::GuestLocal<std::array<u8, 0x08>> bankStrFinal;
            initSafeString(bankStrFinal.ptr()->data(), kMsgBankNameAddr);
            botw::GuestLocal<std::array<u8, 0x08>> paneSubKey;
            initSafeString(paneSubKey.ptr()->data(), kPaneSubKeyAddr);
            if (callS32(kLookupMessageTextAddr, bankStrFinal.ptr()->data(), fmtKey.ptr()->data(),
                        msgOut.ptr()->data()) == 2) {
                callVoid(kSetPaneTextRawAddr, readPtr(ptrAdd(self, 0x1c00)),
                         paneSubKey.ptr()->data(), guestPtr(kEmptyWideStrAddr));
            } else {
                callVoid(kSetPaneMessageAddr, readPtr(ptrAdd(self, 0x1c00)),
                         paneSubKey.ptr()->data(), msgOut.ptr()->data());
            }
            callVoid(kMarkDirty157Addr, self);
        }
    }

    const f32 ratio = clampRatio(calcRatio());
    if (!outsideWindow) {
        if (ratio < readF32(ptrAdd(readPtr(ptrAdd(self, 0x1bfc)), 0x24))) {
            u8* const animA = readPtr(ptrAdd(self, 0x1c10));
            if (animA != nullptr && readU8(ptrAdd(cur, 0x171)) == 0u) {
                vcallAt<void>(readPtr(ptrAdd(animA, 0x14)), 0xacu, animA, altF);
            }
        }
        u8* const animB = readPtr(ptrAdd(self, 0x1c14));
        if (animB != nullptr) {
            const f32 target = (readU8(ptrAdd(cur, 0x171)) != 0u) ? altF : zeroF;
            vcallAt<void>(readPtr(ptrAdd(animB, 0x14)), 0xbcu, animB, target);
        }
        callVoid(kSetGaugeValueAddr, readPtr(ptrAdd(self, 0x1bfc)), ratio);
        if (readU8(ptrAdd(cur, 0x171)) != 0u) {
            callVoid(kSetGaugeTargetAddr, readPtr(ptrAdd(self, 0x1bfc)), ratio);
        }
        u8* const animC = readPtr(ptrAdd(self, 0x1c0c));
        if (animC != nullptr) {
            const f32 target = (readU8(ptrAdd(cur, 0x170)) != 0u) ? altF : zeroF;
            vcallAt<void>(readPtr(ptrAdd(animC, 0x14)), 0xbcu, animC, target);
        }
    } else {
        const f32 timerVal = readF32(ptrAdd(self, 0x1c18));
        const f32 fadeEnd = readGuestF32(kFloatFadeEndAddr);
        if (timerVal < fadeEnd) {
            const f32 interp = std::fmaf(-(scaleF - ratio), timerVal / fadeEnd, scaleF);
            callVoid(kSetGaugeValueAddr, readPtr(ptrAdd(self, 0x1bfc)), clampRatio(interp));
        } else if (timerVal < readGuestF32(kFloatFadeHoldEndAddr)) {
            callVoid(kSetGaugeValueAddr, readPtr(ptrAdd(self, 0x1bfc)), ratio);
        } else {
            callVoid(kSetGaugeParamAAddr, readPtr(ptrAdd(self, 0x1bfc)),
                     readGuestF32(kFloatAnimParamAAddr));
            callVoid(kSetGaugeParamBAddr, readPtr(ptrAdd(self, 0x1bfc)),
                     readGuestF32(kFloatAnimParamBAddr));
            writeU8(ptrAdd(readPtr(ptrAdd(self, 0x1bfc)), 0x48), 1u);
        }
    }

    writeU32(ptrAdd(self, 0x1c08), readU32(ptrAdd(cur, 0x60)));
    callVoid(kCriticalSectionUnlockAddr, cs);
    copyPendingToHistoryAndClear(self);
#else
    (void)self;
#endif
}

void updateUiStatus_02fc49a4(u8* self, u8* info) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02fc5440;
    const u8 nul = readGuestU8(kNullCharAddr);
    botw::GuestLocal<std::array<u8, 0x08>> statusStr;
    initSafeString(statusStr.ptr()->data(), readU32(ptrAdd(info, 0x94)));
    if (readU8(readPtr(statusStr.ptr()->data())) == nul) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x08>> bankStr;
    initSafeString(bankStr.ptr()->data(), kStatusBankNameAddr);
    botw::GuestLocal<std::array<u8, 0x10cu>> bankBuf;
    u8* const bankBufPtr = bankBuf.ptr()->data();
    writePtr(ptrAdd(bankBufPtr, 0x00), ptrAdd(bankBufPtr, 0x0c));
    writeU32(ptrAdd(bankBufPtr, 0x04), kBufferedSafeStringVtblAddr);
    writeU32(ptrAdd(bankBufPtr, 0x08), 0x100u);
    callVoid(kBufferedSafeStringInitAddr, bankBufPtr);
    writeU32(ptrAdd(bankBufPtr, 0x04), kFixedStr256VtblInitAddr);
    assignBufferedSafeString(bankBufPtr, bankStr.ptr()->data(), nul);
    writeU32(ptrAdd(bankBufPtr, 0x04), kFixedStr256VtblFinalAddr);

    botw::GuestLocal<std::array<u8, 0x10cu>> keyBuf;
    u8* const keyBufPtr = keyBuf.ptr()->data();
    writePtr(ptrAdd(keyBufPtr, 0x00), ptrAdd(keyBufPtr, 0x0c));
    writeU32(ptrAdd(keyBufPtr, 0x04), kBufferedSafeStringVtblAddr);
    writeU32(ptrAdd(keyBufPtr, 0x08), 0x100u);
    callVoid(kBufferedSafeStringInitAddr, keyBufPtr);
    writeU8(readPtr(keyBufPtr), nul);
    writeU32(ptrAdd(keyBufPtr, 0x04), kFixedStr256VtblFinalAddr);

    botw::GuestLocal<std::array<u8, 0x08>> tag0;
    botw::GuestLocal<std::array<u8, 0x08>> tag1;
    botw::GuestLocal<std::array<u8, 0x08>> tag2;
    initSafeString(tag0.ptr()->data(), kStatusTag0Addr);
    initSafeString(tag1.ptr()->data(), kStatusTag1Addr);
    initSafeString(tag2.ptr()->data(), kStatusTag2Addr);

    u32 frameBits = 0u;
    if (safeStrEquals(statusStr.ptr()->data(), tag0.ptr()->data(), nul, true)) {
        frameBits = readGuestU32(kFloatZeroAddr);
        applyStatusKey(keyBufPtr, kStatusKey0Addr, nul);
    } else if (safeStrEquals(statusStr.ptr()->data(), tag1.ptr()->data(), nul, true)) {
        frameBits = readGuestU32(kFloatOneAddr);
        applyStatusKey(keyBufPtr, kStatusKey1Addr, nul);
    } else if (safeStrEquals(statusStr.ptr()->data(), tag2.ptr()->data(), nul, true)) {
        frameBits = readGuestU32(kStatusFrameSpecialAddr);
        applyStatusKey(keyBufPtr, kStatusKey2Addr, nul);
    } else {
        frameBits = readGuestU32(kFloatOneAddr);
        applyStatusKey(keyBufPtr, kStatusKey1Addr, nul);
    }

    botw::GuestLocal<std::array<u8, 0x08>> msgOut;
    callVoid(kConstructEmptyStrPairAddr, msgOut.ptr()->data());
    callVoid(kLookupMessageTextAddr, bankBufPtr, keyBufPtr, msgOut.ptr()->data());

    botw::GuestLocal<std::array<u8, 0x08>> paneKey;
    initSafeString(paneKey.ptr()->data(), kStatusPaneKeyAddr);
    callVoid(kSetPaneMessageAddr, readPtr(ptrAdd(self, 0x20e0)), paneKey.ptr()->data(),
             msgOut.ptr()->data());
    u8* const gauge = readPtr(ptrAdd(self, 0x20e8));
    vcallAt<void>(readPtr(ptrAdd(gauge, 0x14)), 0xbcu, gauge, std::bit_cast<f32>(frameBits));
#else
    (void)self;
    (void)info;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02fc0f58, &uking::updateUiGauge_02fc0f58);
BOTW_EXPORT(0x02fbbe38, &uking::constructUiOverlay_02fbbe38);
BOTW_EXPORT(0x02fbcbc8, &uking::enqueueUiEntry_02fbcbc8);
BOTW_EXPORT(0x02fc49a4, &uking::updateUiStatus_02fc49a4);
