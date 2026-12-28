// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstddef>
#if BOTW_GUEST_LAYOUT
#include <utility>
#endif

namespace uking::detail_029ebd84 {

struct SafeStringView {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);
BOTW_CHECK_OFFSET(SafeStringView, cstr, 0x00);
BOTW_CHECK_OFFSET(SafeStringView, vtbl, 0x04);

struct BufferedSafeStringView {
    SafeStringView base;
    botw::be<s32> capacity;
};
BOTW_CHECK_SIZE(BufferedSafeStringView, 0x0c);
BOTW_CHECK_OFFSET(BufferedSafeStringView, base, 0x00);
BOTW_CHECK_OFFSET(BufferedSafeStringView, capacity, 0x08);

struct FilterEntry {
    BufferedSafeStringView header;
    u8 buffer[0x30];
    botw::be<u32> primaryEnumIdx;
    botw::be<u32> secondaryEnumIdx;
    botw::be<u32> extraValue;
};
BOTW_CHECK_SIZE(FilterEntry, 0x48);
BOTW_CHECK_OFFSET(FilterEntry, header, 0x00);
BOTW_CHECK_OFFSET(FilterEntry, buffer, 0x0c);
BOTW_CHECK_OFFSET(FilterEntry, primaryEnumIdx, 0x3c);
BOTW_CHECK_OFFSET(FilterEntry, secondaryEnumIdx, 0x40);
BOTW_CHECK_OFFSET(FilterEntry, extraValue, 0x44);

struct FixedSafeString64 {
    BufferedSafeStringView header;
    u8 buffer[0x40];
};
BOTW_CHECK_SIZE(FixedSafeString64, 0x4c);
BOTW_CHECK_OFFSET(FixedSafeString64, header, 0x00);
BOTW_CHECK_OFFSET(FixedSafeString64, buffer, 0x0c);

struct FilterQuery {
    botw::be<u32> primaryEnumIdx;
    botw::be<u32> secondaryEnumIdx;
    BOTW_PAD(0x08, 0xdc);
    SafeStringView name;
};
BOTW_CHECK_SIZE(FilterQuery, 0xec);
BOTW_CHECK_OFFSET(FilterQuery, primaryEnumIdx, 0x00);
BOTW_CHECK_OFFSET(FilterQuery, secondaryEnumIdx, 0x04);
BOTW_CHECK_OFFSET(FilterQuery, name, 0xe4);

} // namespace uking::detail_029ebd84

namespace {

constexpr u32 kPrimaryDefaultCode = 0x00ffffffu;
constexpr u32 kSecondaryDefaultCode = 99999u;

constexpr std::array<u32, 13> kPrimaryEnumValues = {
    0x00ffffffu, 0x00010000u, 0x00010001u, 0x00010100u, 0x00010101u, 0x00010201u, 0x00010300u,
    0x00010500u, 0x00010800u, 0x00010700u, 0x00010600u, 0x00014000u, 0x00014100u,
};

constexpr std::array<u32, 23> kSecondaryEnumValues = {
    99999u, 4u,   22u,  14u,  23u,  27u,  591u, 851u, 852u, 854u, 856u, 859u,
    858u,   857u, 853u, 860u, 843u, 844u, 845u, 846u, 847u, 848u, 850u,
};

#if BOTW_GUEST_LAYOUT
constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kMaxSafeStringCmpBytes = 0x80001u;

constexpr std::array<u32, 11> kGroupEnumValues = {
    0x0000ffffu, 0x00000100u, 0x00000101u, 0x00000102u, 0x00000103u, 0x00000105u,
    0x00000108u, 0x00000107u, 0x00000106u, 0x00000140u, 0x00000141u,
};

constexpr u32 kParseEntryAddr = 0x029e7530u;
constexpr u32 kDestroyTempStrAddr = 0x029ec488u;
constexpr u32 kDestroyEntryAddr = 0x029ec49cu;
constexpr u32 kSafeStrCStrAddr = 0x029ec4b0u;
constexpr u32 kGetEnumValueAddr = 0x029ec53cu;
constexpr u32 kDestroyFixedStrAddr = 0x029ecc10u;
constexpr u32 kInitGroupCodeAddr = 0x029ece98u;
constexpr u32 kGetGroupEnumTableAddr = 0x029ed1a4u;
constexpr u32 kGetPrimaryEnumTableAddr = 0x029ed428u;
constexpr u32 kGetSecondaryEnumTableAddr = 0x029ed6e8u;
constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kGetEnumMutexAddr = 0x030ac77cu;
constexpr u32 kBufferedSafeStrInitAddr = 0x030b0fbcu;
constexpr u32 kMutexLockAddr = 0x030bb668u;
constexpr u32 kMutexUnlockAddr = 0x030bb69cu;
constexpr u32 kSetGdtStr64ArrayAddr = 0x032035ecu;
constexpr u32 kGetGdtStr64ArrayAddr = 0x0320ffc0u;
constexpr u32 kGetGdtStr64ArraySizeAddr = 0x03210630u;
constexpr u32 kMemMoveAddr = 0x04004fd0u;

constexpr u32 kDefaultEntryNameAddr = 0x101847c4u;
constexpr u32 kFixedStr64VtblAddr = 0x10184818u;
constexpr u32 kFixedStr48VtblAddr = 0x10184928u;
constexpr u32 kFilterEntryVtblAddr = 0x10184958u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStrVtblAddr = 0x10263950u;
constexpr u32 kEmptyStringAddr = 0x10263a00u;

constexpr u32 kGameDataMgrAddr = 0x1046d5b0u;
constexpr u32 kGroupEnumValuesGuardAddr = 0x10486854u;
constexpr u32 kGroupEnumHeaderGuardAddr = 0x10486858u;
constexpr u32 kPrimaryEnumValuesGuardAddr = 0x1048685cu;
constexpr u32 kPrimaryEnumHeaderGuardAddr = 0x10486860u;
constexpr u32 kSecondaryEnumValuesGuardAddr = 0x10486864u;
constexpr u32 kSecondaryEnumHeaderGuardAddr = 0x10486868u;
constexpr u32 kPrimaryEnumHeaderAddr = 0x104896e0u;
constexpr u32 kPrimaryEnumValuesAddr = 0x104896f8u;
constexpr u32 kSecondaryEnumHeaderAddr = 0x1048972cu;
constexpr u32 kSecondaryEnumValuesAddr = 0x10489734u;
constexpr u32 kGroupEnumHeaderAddr = 0x10489790u;
constexpr u32 kGroupEnumValuesAddr = 0x10489798u;

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetConstPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void callAssureTermination(u32 vtblAddr, void* strObj) {
    callVoid(readGuestU32(vtblAddr + 0x1cu), strObj);
}

template <std::size_t Count>
inline void ensureEnumTable(u32 headerGuardAddr, u32 valuesGuardAddr, u32 headerAddr,
                            u32 valuesAddr, const std::array<u32, Count>& values) {
    if (readGuestU32(headerGuardAddr) != 0u) {
        return;
    }
    writeGuestU32(headerAddr + 0x00u, 0u);
    writeGuestU32(headerAddr + 0x04u, 0u);
    writeGuestU32(headerGuardAddr, 1u);
    u8* const lockObj = callPtr(kGetEnumMutexAddr);
    callVoid(kMutexLockAddr, lockObj);
    if (readGuestU32(headerAddr + 0x04u) == 0u) {
        if (readGuestU32(valuesGuardAddr) == 0u) {
            for (u32 idx = 0u; idx < static_cast<u32>(Count); ++idx) {
                writeGuestU32(valuesAddr + idx * 4u, values[idx]);
            }
            writeGuestU32(valuesGuardAddr, 1u);
        }
        writeGuestU32(headerAddr + 0x00u, static_cast<u32>(Count));
        writeGuestU32(headerAddr + 0x04u, valuesAddr);
    }
    callVoid(kMutexUnlockAddr, lockObj);
}

inline void ensurePrimaryEnumTable() {
    ensureEnumTable(kPrimaryEnumHeaderGuardAddr, kPrimaryEnumValuesGuardAddr,
                    kPrimaryEnumHeaderAddr, kPrimaryEnumValuesAddr, kPrimaryEnumValues);
}

inline void ensureSecondaryEnumTable() {
    ensureEnumTable(kSecondaryEnumHeaderGuardAddr, kSecondaryEnumValuesGuardAddr,
                    kSecondaryEnumHeaderAddr, kSecondaryEnumValuesAddr, kSecondaryEnumValues);
}

inline void ensureGroupEnumTable() {
    ensureEnumTable(kGroupEnumHeaderGuardAddr, kGroupEnumValuesGuardAddr, kGroupEnumHeaderAddr,
                    kGroupEnumValuesAddr, kGroupEnumValues);
}

inline s32 findEnumIndex(u32 headerAddr, u32 targetValue) {
    const s32 count = static_cast<s32>(readGuestU32(headerAddr + 0x00u));
    if (count > 0) {
        const u8* const arr = readGuestPtr(headerAddr + 0x04u);
        const u32 countU = static_cast<u32>(count);
        for (u32 idx = 0u; idx < countU; ++idx) {
            if (readU32(arr + idx * 4u) == targetValue) {
                return static_cast<s32>(idx);
            }
        }
    }
    return -1;
}

inline u32 readEnumValue(u32 headerAddr, u32 index) {
    const u32 count = readGuestU32(headerAddr + 0x00u);
    const u8* const arr = readGuestPtr(headerAddr + 0x04u);
    return readU32(index < count ? (arr + index * 4u) : arr);
}
inline s32 calcBoundedStrLen(const u8* str, u8 terminator) {
    s32 len = 0;
    const u8* cursor = str;
    while (*cursor != terminator) {
        ++len;
        if (len > kMaxSafeStringLen) {
            return 0;
        }
        ++cursor;
    }
    return len;
}

inline bool compareSafeStringsEqual(const uking::detail_029ebd84::SafeStringView* lhs,
                                    const uking::detail_029ebd84::SafeStringView* rhs,
                                    u8 terminator) {
    callAssureTermination(static_cast<u32>(lhs->vtbl),
                          const_cast<uking::detail_029ebd84::SafeStringView*>(lhs));
    callAssureTermination(static_cast<u32>(lhs->vtbl),
                          const_cast<uking::detail_029ebd84::SafeStringView*>(lhs));
    const u8* lhsCursor = static_cast<const u8*>(lhs->cstr);
    callAssureTermination(static_cast<u32>(rhs->vtbl),
                          const_cast<uking::detail_029ebd84::SafeStringView*>(rhs));
    const u8* rhsCursor = static_cast<const u8*>(rhs->cstr);
    if (lhsCursor == rhsCursor) {
        return true;
    }
    for (u32 rem = kMaxSafeStringCmpBytes; rem != 0u; --rem) {
        const u8 chLhs = *lhsCursor++;
        const u8 chRhs = *rhsCursor++;
        if (chLhs != chRhs) {
            return false;
        }
        if (chLhs == terminator) {
            return true;
        }
    }
    return false;
}

inline s32 findSubstringIndex(const uking::detail_029ebd84::SafeStringView* haystack,
                              const uking::detail_029ebd84::SafeStringView* needle, u8 terminator) {
    callAssureTermination(static_cast<u32>(haystack->vtbl),
                          const_cast<uking::detail_029ebd84::SafeStringView*>(haystack));
    const u8* const haystackBase = static_cast<const u8*>(haystack->cstr);
    const s32 haystackLen = calcBoundedStrLen(haystackBase, terminator);
    callAssureTermination(static_cast<u32>(needle->vtbl),
                          const_cast<uking::detail_029ebd84::SafeStringView*>(needle));
    const s32 needleLen = calcBoundedStrLen(static_cast<const u8*>(needle->cstr), terminator);
    const s32 maxStart = haystackLen - needleLen;
    if (maxStart < 0) {
        return -1;
    }
    for (s32 startPos = 0; startPos <= maxStart; ++startPos) {
        botw::GuestLocal<uking::detail_029ebd84::SafeStringView> candidate{};
        candidate->cstr = const_cast<u8*>(offsetConstPtr(haystackBase, startPos));
        candidate->vtbl = kSafeStringVtblAddr;
        callAssureTermination(static_cast<u32>(candidate->vtbl), candidate.ptr());
        callAssureTermination(static_cast<u32>(candidate->vtbl), candidate.ptr());
        const u8* candCursor = static_cast<const u8*>(candidate->cstr);
        callAssureTermination(static_cast<u32>(needle->vtbl),
                              const_cast<uking::detail_029ebd84::SafeStringView*>(needle));
        const u8* needleCursor = static_cast<const u8*>(needle->cstr);
        if (candCursor == needleCursor || needleLen <= 0) {
            return startPos;
        }
        bool matched = true;
        for (s32 rem = needleLen; rem != 0; --rem) {
            const u8 chCand = *candCursor++;
            const u8 chNeedle = *needleCursor++;
            if (chCand != chNeedle) {
                matched = false;
                break;
            }
            if (chCand == terminator) {
                break;
            }
        }
        if (matched) {
            return startPos;
        }
    }
    return -1;
}
#else
template <std::size_t Count>
inline s32 findStaticEnumIndex(const std::array<u32, Count>& values, u32 targetValue) {
    for (u32 idx = 0u; idx < static_cast<u32>(Count); ++idx) {
        if (values[idx] == targetValue) {
            return static_cast<s32>(idx);
        }
    }
    return -1;
}
#endif

inline bool isKnownSecondaryCode(u32 value) {
    if (value < 591u) {
        if (value == 4u || value == 14u) {
            return true;
        }
        if (value >= 22u && value <= 23u) {
            return true;
        }
        return value == 27u;
    }
    if (value == 591u) {
        return true;
    }
    if (value >= 843u && value <= 848u) {
        return true;
    }
    if (value >= 850u && value <= 854u) {
        return true;
    }
    return value >= 856u && value <= 860u;
}

} // namespace

namespace uking {

void initSecondaryCode029ee678(u8* self, u32 value) {
    const u32 targetCode = isKnownSecondaryCode(value) ? value : kSecondaryDefaultCode;
#if BOTW_GUEST_LAYOUT
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 4u);
        if (self == nullptr) {
            return;
        }
    }
    ensureSecondaryEnumTable();
    const s32 foundIdx = findEnumIndex(kSecondaryEnumHeaderAddr, targetCode);
    *reinterpret_cast<botw::be<u32>*>(self) = foundIdx == -1 ? 0u : static_cast<u32>(foundIdx);
#else
    if (self == nullptr) {
        return;
    }
    const s32 foundIdx = findStaticEnumIndex(kSecondaryEnumValues, targetCode);
    *reinterpret_cast<botw::be<u32>*>(self) = foundIdx == -1 ? 0u : static_cast<u32>(foundIdx);
#endif
}

detail_029ebd84::FilterEntry* initFilterEntry029edce4(detail_029ebd84::FilterEntry* self) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr) {
        self = reinterpret_cast<detail_029ebd84::FilterEntry*>(callPtr(kOperatorNewAddr, 0x48u));
        if (self == nullptr) {
            return nullptr;
        }
    }
    const u8 terminator = readGuestU8(kEmptyStringAddr);
    self->header.base.vtbl = kSafeStringVtblAddr;
    self->header.base.cstr = self->buffer;
    self->header.capacity = 0x30;
    self->header.base.vtbl = kBufferedSafeStrVtblAddr;
    callVoid(kBufferedSafeStrInitAddr, self);
    self->header.base.vtbl = kFixedStr48VtblAddr;
    u8* const initialBuf = static_cast<u8*>(self->header.base.cstr);
    *initialBuf = terminator;
    self->header.base.vtbl = kFilterEntryVtblAddr;
    self->extraValue = 0u;
    self->primaryEnumIdx = 0u;

    botw::GuestLocal<detail_029ebd84::SafeStringView> defaultName{};
    defaultName->cstr = guestPtr(kDefaultEntryNameAddr);
    defaultName->vtbl = kSafeStringVtblAddr;
    callAssureTermination(kSafeStringVtblAddr, defaultName.ptr());
    u8* const dstPtr = static_cast<u8*>(self->header.base.cstr);
    u8* const srcPtr = static_cast<u8*>(defaultName->cstr);
    if (dstPtr != srcPtr) {
        callAssureTermination(static_cast<u32>(defaultName->vtbl), defaultName.ptr());
        const u8* const srcForLen = static_cast<const u8*>(defaultName->cstr);
        s32 copyLen = calcBoundedStrLen(srcForLen, terminator);
        const s32 cap = static_cast<s32>(self->header.capacity);
        if (copyLen >= cap) {
            copyLen = static_cast<s32>(static_cast<u32>(cap) - 1u);
        }
        callVoid(kMemMoveAddr, dstPtr, srcPtr, static_cast<u32>(copyLen), 0u);
        *offsetPtr(dstPtr, copyLen) = terminator;
    }

    ensurePrimaryEnumTable();
    const s32 primaryIdx = findEnumIndex(kPrimaryEnumHeaderAddr, kPrimaryDefaultCode);
    self->primaryEnumIdx = primaryIdx == -1 ? 0u : static_cast<u32>(primaryIdx);

    ensureSecondaryEnumTable();
    const s32 secondaryIdx = findEnumIndex(kSecondaryEnumHeaderAddr, kSecondaryDefaultCode);
    self->secondaryEnumIdx = secondaryIdx == -1 ? 0u : static_cast<u32>(secondaryIdx);
    self->extraValue = 0u;
    return self;
#else
    if (self == nullptr) {
        return nullptr;
    }
    self->header.base.vtbl = 0u;
    self->header.base.cstr = self->buffer;
    self->header.capacity = 0x30;
    self->buffer[0x2fu] = 0u;
    self->buffer[0] = 0u;
    const s32 primaryIdx = findStaticEnumIndex(kPrimaryEnumValues, kPrimaryDefaultCode);
    self->primaryEnumIdx = primaryIdx == -1 ? 0u : static_cast<u32>(primaryIdx);
    const s32 secondaryIdx = findStaticEnumIndex(kSecondaryEnumValues, kSecondaryDefaultCode);
    self->secondaryEnumIdx = secondaryIdx == -1 ? 0u : static_cast<u32>(secondaryIdx);
    self->extraValue = 0u;
    return self;
#endif
}

s32 countMatchingFlags029e8578([[maybe_unused]] u8* self,
                               const detail_029ebd84::FilterQuery* filter, const u8* flagName,
                               u32 filterMode) {
#if BOTW_GUEST_LAYOUT
    u8* const gameDataMgr = readGuestPtr(kGameDataMgrAddr);
    s32 matchCount = 0;
    if (gameDataMgr == nullptr) {
        return matchCount;
    }
    botw::GuestLocal<botw::be<s32>> arraySize(-1);
    callVoid(kGetGdtStr64ArraySizeAddr, readPtr(readPtr(gameDataMgr + 0x70cu)), arraySize.ptr(),
             flagName);
    const u8 terminator = readGuestU8(kEmptyStringAddr);
    for (s32 idx = 0; idx < static_cast<s32>(*arraySize); ++idx) {
        botw::GuestLocal<botw::gptr<u8>> rawEntryStr{};
        const u32 ok = callU32(kGetGdtStr64ArrayAddr, readPtr(readPtr(gameDataMgr + 0x710u)),
                               rawEntryStr.ptr(), flagName, static_cast<u32>(idx),
                               static_cast<u32>(readU8(gameDataMgr + 0x714u)), 1u);
        if (ok == 0u) {
            continue;
        }
        botw::GuestLocal<detail_029ebd84::SafeStringView> entryStrView{};
        u8* const rawCStr = static_cast<u8*>(*rawEntryStr);
        entryStrView->cstr = rawCStr;
        entryStrView->vtbl = kSafeStringVtblAddr;
        if (*rawCStr == terminator) {
            return matchCount;
        }

        botw::GuestLocal<detail_029ebd84::FilterEntry> entry{};
        initFilterEntry029edce4(entry.ptr());
        callVoid(kParseEntryAddr, entry.ptr(), entryStrView.ptr());

        if (filterMode == 0u) {
            if (compareSafeStringsEqual(&entry->header.base, &filter->name, terminator)) {
                return static_cast<s32>(entry->extraValue);
            }
        } else if (filterMode == 1u) {
            ensurePrimaryEnumTable();
            const u32 entryPrimaryVal =
                readEnumValue(kPrimaryEnumHeaderAddr, static_cast<u32>(entry->primaryEnumIdx));
            const u32 entryGroupCode = (entryPrimaryVal >> 8) & 0xffffu;
            ensureGroupEnumTable();
            const s32 foundGroupIdx = findEnumIndex(kGroupEnumHeaderAddr, entryGroupCode);
            const u32 clampedGroupIdx = foundGroupIdx == -1 ? 0u : static_cast<u32>(foundGroupIdx);
            ensureGroupEnumTable();
            const u32 entryGroupVal = readEnumValue(kGroupEnumHeaderAddr, clampedGroupIdx);

            ensurePrimaryEnumTable();
            const u32 filterPrimaryVal =
                readU32(callPtr(kGetEnumValueAddr, guestPtr(kPrimaryEnumHeaderAddr),
                                static_cast<u32>(filter->primaryEnumIdx)));
            botw::GuestLocal<botw::be<u32>> filterGroupIdx{};
            callVoid(kInitGroupCodeAddr, filterGroupIdx.ptr(), (filterPrimaryVal >> 8) & 0xffffu);
            u8* const groupTable = callPtr(kGetGroupEnumTableAddr);
            const u32 filterGroupVal =
                readU32(callPtr(kGetEnumValueAddr, groupTable, static_cast<u32>(*filterGroupIdx)));
            if (entryGroupVal == filterGroupVal) {
                ++matchCount;
            }
        } else if (filterMode == 2u) {
            u8* const primaryTableA = callPtr(kGetPrimaryEnumTableAddr);
            const u32 entryPrimaryVal = readU32(
                callPtr(kGetEnumValueAddr, primaryTableA, static_cast<u32>(entry->primaryEnumIdx)));
            u8* const primaryTableB = callPtr(kGetPrimaryEnumTableAddr);
            const u32 filterPrimaryVal = readU32(callPtr(kGetEnumValueAddr, primaryTableB,
                                                         static_cast<u32>(filter->primaryEnumIdx)));
            if (entryPrimaryVal == filterPrimaryVal) {
                ++matchCount;
            }
        } else if (filterMode == 3u) {
            u8* const secondaryTableA = callPtr(kGetSecondaryEnumTableAddr);
            const u32 entrySecondaryVal = readU32(callPtr(
                kGetEnumValueAddr, secondaryTableA, static_cast<u32>(entry->secondaryEnumIdx)));
            u8* const secondaryTableB = callPtr(kGetSecondaryEnumTableAddr);
            const u32 filterSecondaryVal = readU32(callPtr(
                kGetEnumValueAddr, secondaryTableB, static_cast<u32>(filter->secondaryEnumIdx)));
            if (entrySecondaryVal == filterSecondaryVal) {
                ++matchCount;
            }
        }

        callVoid(kDestroyEntryAddr, entry.ptr(), 0u);
        callVoid(kDestroyTempStrAddr, entryStrView.ptr(), 2u);
    }
    return matchCount;
#else
    (void)filter;
    (void)flagName;
    (void)filterMode;
    return 0;
#endif
}

void collectMatchingFlags029ea630([[maybe_unused]] u8* self,
                                  const detail_029ebd84::FilterQuery* filter, const u8* flagName,
                                  u32 filterMode) {
#if BOTW_GUEST_LAYOUT
    u8* const gameDataMgr = readGuestPtr(kGameDataMgrAddr);
    if (gameDataMgr == nullptr) {
        return;
    }

    botw::GuestLocal<detail_029ebd84::FixedSafeString64> outStr{};
    outStr->header.base.cstr = outStr->buffer;
    outStr->header.base.vtbl = kBufferedSafeStrVtblAddr;
    outStr->header.capacity = 0x40;
    callVoid(kBufferedSafeStrInitAddr, outStr.ptr());
    const u8 terminator = readGuestU8(kEmptyStringAddr);
    *static_cast<u8*>(outStr->header.base.cstr) = terminator;
    outStr->header.base.vtbl = kFixedStr64VtblAddr;

    botw::GuestLocal<botw::be<s32>> arraySize(-1);
    callVoid(kGetGdtStr64ArraySizeAddr, readPtr(readPtr(gameDataMgr + 0x70cu)), arraySize.ptr(),
             flagName);
    for (s32 idx = 0; idx < static_cast<s32>(*arraySize); ++idx) {
        botw::GuestLocal<botw::gptr<u8>> rawEntryStr{};
        const u32 ok = callU32(kGetGdtStr64ArrayAddr, readPtr(readPtr(gameDataMgr + 0x710u)),
                               rawEntryStr.ptr(), flagName, static_cast<u32>(idx),
                               static_cast<u32>(readU8(gameDataMgr + 0x714u)), 1u);
        if (ok == 0u) {
            continue;
        }
        botw::GuestLocal<detail_029ebd84::SafeStringView> entryStrView{};
        u8* const rawCStr = static_cast<u8*>(*rawEntryStr);
        entryStrView->cstr = rawCStr;
        entryStrView->vtbl = kSafeStringVtblAddr;
        if (*rawCStr == terminator) {
            break;
        }

        if (findSubstringIndex(entryStrView.ptr(), &filter->name, terminator) == -1) {
            callVoid(kDestroyTempStrAddr, entryStrView.ptr(), 2u);
            continue;
        }

        botw::GuestLocal<detail_029ebd84::FilterEntry> entry{};
        initFilterEntry029edce4(entry.ptr());
        callVoid(kParseEntryAddr, entry.ptr(), entryStrView.ptr());

        bool matched = false;
        if (filterMode == 0u) {
            if (compareSafeStringsEqual(&entry->header.base, &filter->name, terminator)) {
                entry->extraValue = 0u;
                botw::abi::call<void>(0x029e950cu, &outStr->header, entry.ptr());
                callAssureTermination(static_cast<u32>(outStr->header.base.vtbl), outStr.ptr());
                u8* const outCStr = static_cast<u8*>(outStr->header.base.cstr);
                callVoid(kSetGdtStr64ArrayAddr, gameDataMgr, outCStr, flagName,
                         static_cast<u32>(idx));
                return;
            }
        } else if (filterMode == 1u) {
            ensurePrimaryEnumTable();
            const u32 entryPrimaryVal =
                readEnumValue(kPrimaryEnumHeaderAddr, static_cast<u32>(entry->primaryEnumIdx));
            const u32 entryGroupCode = (entryPrimaryVal >> 8) & 0xffffu;
            ensureGroupEnumTable();
            const s32 foundGroupIdx = findEnumIndex(kGroupEnumHeaderAddr, entryGroupCode);
            const u32 clampedGroupIdx = foundGroupIdx == -1 ? 0u : static_cast<u32>(foundGroupIdx);
            ensureGroupEnumTable();
            const u32 entryGroupVal = readU32(
                callPtr(kGetEnumValueAddr, guestPtr(kGroupEnumHeaderAddr), clampedGroupIdx));

            u8* const primaryTable = callPtr(kGetPrimaryEnumTableAddr);
            const u32 filterPrimaryVal = readU32(
                callPtr(kGetEnumValueAddr, primaryTable, static_cast<u32>(filter->primaryEnumIdx)));
            botw::GuestLocal<botw::be<u32>> filterGroupIdx{};
            callVoid(kInitGroupCodeAddr, filterGroupIdx.ptr(), (filterPrimaryVal >> 8) & 0xffffu);
            u8* const groupTable = callPtr(kGetGroupEnumTableAddr);
            const u32 filterGroupVal =
                readU32(callPtr(kGetEnumValueAddr, groupTable, static_cast<u32>(*filterGroupIdx)));
            matched = (entryGroupVal == filterGroupVal);
        } else if (filterMode == 2u) {
            u8* const primaryTableA = callPtr(kGetPrimaryEnumTableAddr);
            const u32 entryPrimaryVal = readU32(
                callPtr(kGetEnumValueAddr, primaryTableA, static_cast<u32>(entry->primaryEnumIdx)));
            u8* const primaryTableB = callPtr(kGetPrimaryEnumTableAddr);
            const u32 filterPrimaryVal = readU32(callPtr(kGetEnumValueAddr, primaryTableB,
                                                         static_cast<u32>(filter->primaryEnumIdx)));
            matched = (entryPrimaryVal == filterPrimaryVal);
        } else if (filterMode == 3u) {
            u8* const secondaryTableA = callPtr(kGetSecondaryEnumTableAddr);
            const u32 entrySecondaryVal = readU32(callPtr(
                kGetEnumValueAddr, secondaryTableA, static_cast<u32>(entry->secondaryEnumIdx)));
            u8* const secondaryTableB = callPtr(kGetSecondaryEnumTableAddr);
            const u32 filterSecondaryVal = readU32(callPtr(
                kGetEnumValueAddr, secondaryTableB, static_cast<u32>(filter->secondaryEnumIdx)));
            matched = (entrySecondaryVal == filterSecondaryVal);
        }

        if (matched) {
            entry->extraValue = 0u;
            botw::abi::call<void>(0x029e950cu, &outStr->header, entry.ptr());
            u8* const outCStr = callPtr(kSafeStrCStrAddr, outStr.ptr());
            callVoid(kSetGdtStr64ArrayAddr, gameDataMgr, outCStr, flagName, static_cast<u32>(idx));
        }

        callVoid(kDestroyEntryAddr, entry.ptr(), 0u);
        callVoid(kDestroyTempStrAddr, entryStrView.ptr(), 2u);
    }

    callVoid(kDestroyFixedStrAddr, outStr.ptr(), 0u);
#else
    (void)filter;
    (void)flagName;
    (void)filterMode;
#endif
}

} // namespace uking

BOTW_EXPORT(0x029e8578, &uking::countMatchingFlags029e8578);
BOTW_EXPORT(0x029ea630, &uking::collectMatchingFlags029ea630);
BOTW_EXPORT(0x029ee678, &uking::initSecondaryCode029ee678);
BOTW_EXPORT(0x029edce4, &uking::initFilterEntry029edce4);
