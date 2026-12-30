#include <array>
#include <cstdint>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_uiUnit02f78a04 {

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kFixedSafeString128VtableAddr = 0x10231054u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kActorInfoMgrPtrAddr = 0x1046ca84u;
constexpr u32 kMasterModeHolderPtrAddr = 0x1046cd60u;
constexpr u32 kDlcFlagHolderPtrAddr = 0x1046ce34u;
constexpr u32 kEmptyStringPtrAddr = 0x10549fecu;

constexpr u32 kCompendiumCountAddr = 0x1046a564u;
constexpr u32 kSpecialListACountAddr = 0x1046a56cu;
constexpr u32 kSpecialListBCountAddr = 0x1046a570u;
constexpr u32 kSpecialListCCountAddr = 0x1046a574u;

constexpr u32 kPaneKeyDropItemAddr = 0x105343f8u;
constexpr u32 kPaneKeyDropHeaderAddr = 0x10534418u;
constexpr u32 kPaneKeyStatHeaderAddr = 0x10534430u;
constexpr u32 kCatStrShieldAddr = 0x10534450u;
constexpr u32 kCatStrBowAddr = 0x10534458u;
constexpr u32 kCatStrArmorAddr = 0x10534460u;

constexpr u32 kSpecialListABaseAddr = 0x10534fa4u;
constexpr u32 kSpecialListBBaseAddr = 0x10535464u;
constexpr u32 kSpecialListCBaseAddr = 0x10535924u;
constexpr u32 kCompendiumCatOffsetsAddr = 0x10535dd0u;
constexpr u32 kCompendiumEntriesBaseAddr = 0x10535de4u;

constexpr u32 kIconFrameBowAddr = 0x10231570u;
constexpr u32 kIconFrameSwordAddr = 0x10231574u;
constexpr u32 kIconFrameShieldAddr = 0x102316c8u;
constexpr u32 kUnknownStatStrAddr = 0x102316e8u;
constexpr u32 kStatFormatStrAddr = 0x102316ecu;
constexpr u32 kStatTextKeyAddr = 0x102316f0u;
constexpr u32 kDropIconCategoryAddr = 0x1023174cu;

constexpr u32 kExcludePrefix0Addr = 0x102317c0u;
constexpr u32 kExcludePrefix1Addr = 0x102317c8u;
constexpr u32 kExcludePrefix2Addr = 0x102317d0u;
constexpr u32 kSortKeyNameAddr = 0x102317d8u;
constexpr u32 kExcludePrefix3Addr = 0x102317e0u;
constexpr u32 kExcludePrefix4Addr = 0x102317e8u;

constexpr u32 kFnIsUnknownStatItemAddr = 0x02b71a98u;

constexpr u32 kFnBuildLabelMsgAddr = 0x02f72304u;
constexpr u32 kFnSetStatPaneModeAddr = 0x02f72510u;
constexpr u32 kFnBindPictureBookTextAddr = 0x02f72750u;
constexpr u32 kFnCompareCategoryNodesAddr = 0x02f74374u;
constexpr u32 kFnIsDuplicateCategoryNodeAddr = 0x02f743b0u;
constexpr u32 kFnDtorDropStringAddr = 0x02f79864u;
constexpr u32 kFnFormatFixedSafeString5Addr = 0x02f7a1f8u;
constexpr u32 kFnCtorCategoryListAddr = 0x02f7a37cu;
constexpr u32 kFnCtorDropStringAddr = 0x02f7a524u;

constexpr u32 kFnSetPaneMsgAddr = 0x03082d88u;
constexpr u32 kFnSetPaneTextAddr = 0x03082e18u;
constexpr u32 kFnFormatDropItemLabelAddr = 0x030833c0u;
constexpr u32 kFnGetDropIconPathAddr = 0x03084370u;
constexpr u32 kFnCollectDropItemsAddr = 0x03088560u;
constexpr u32 kFnListNodeInsertBackAddr = 0x0308e7c8u;
constexpr u32 kFnListNodeInsertFrontAddr = 0x0308e7e8u;
constexpr u32 kFnListNodeEraseAddr = 0x0308e808u;
constexpr u32 kFnListNthNodeAddr = 0x0308e8a0u;
constexpr u32 kFnSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kFnAssureTerminationBufAddr = 0x030b0fbcu;

constexpr u32 kFnGetAttackPowerAddr = 0x0310d4f0u;
constexpr u32 kFnGetShieldGuardAddr = 0x0310d504u;
constexpr u32 kFnGetDropTableHintAddr = 0x0310dea4u;
constexpr u32 kFnFindActorByNameIterAddr = 0x0310e564u;
constexpr u32 kFnHasIterTagHashAddr = 0x0310e678u;
constexpr u32 kFnResolveMappedStringAddr = 0x0310e8ccu;
constexpr u32 kFnResolveEntryByNameAddr = 0x0310f1a0u;
constexpr u32 kFnGetActorInfoByIndexAddr = 0x03110db8u;

constexpr u32 kFnDestroyIconReqAddr = 0x037e5be8u;
constexpr u32 kFnInitIconReqAddr = 0x037e5bfcu;
constexpr u32 kFnTestIconBusyAddr = 0x037e5f50u;
constexpr u32 kFnCancelIconLoadAddr = 0x037e5f68u;
constexpr u32 kFnStartIconLoadAddr = 0x037e63a4u;

constexpr u32 kFnInitActorIterAddr = 0x0396bd98u;
constexpr u32 kFnReadConfigEntryA0Addr = 0x0396c450u;
constexpr u32 kFnInitMsgHolderAddr = 0x03a38bf4u;

constexpr u32 kFnVecConstructAddr = 0x0420cbd8u;
constexpr u32 kFnVecDestroyAddr = 0x0420cd64u;
constexpr u32 kFnMemZeroAddr = 0x04211384u;
constexpr u32 kFnOsBlockMoveAddr = 0x04004fd0u;

constexpr s32 kMaxSafeStringLen = 0x80000;

struct GuestSafeString {
    botw::be<u32> str_ptr;
    botw::be<u32> vtable_ptr;
};

struct GuestFixedSafeString5 {
    botw::be<u32> str_ptr;
    botw::be<u32> vtable_ptr;
    botw::be<s32> buf_size;
    std::array<u8, 8> buf;
};

struct GuestFixedSafeString128 {
    botw::be<u32> str_ptr;
    botw::be<u32> vtable_ptr;
    botw::be<s32> buf_size;
    std::array<u8, 128> buf;
};

inline u8* offsetBytes(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u32 readU32At(const u8* base, s32 offset) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(
        botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset))));
}

inline s32 readS32At(const u8* base, s32 offset) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(
        botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset))));
}

inline u8 readU8At(const u8* base, s32 offset) {
    return *botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline void writeU32At(u8* base, s32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(offsetBytes(base, offset)) = value;
}

inline void writeS32At(u8* base, s32 offset, s32 value) {
    *reinterpret_cast<botw::be<s32>*>(offsetBytes(base, offset)) = value;
}

inline void writeU8At(u8* base, s32 offset, u8 value) { *offsetBytes(base, offset) = value; }

inline u32 readGlobalU32(u32 guestAddr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(guestAddr));
}

inline s32 readGlobalS32(u32 guestAddr) {
    return static_cast<s32>(*botw::guest_to_host<const botw::be<s32>>(guestAddr));
}

inline f32 readGlobalF32(u32 guestAddr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(guestAddr));
}

inline void writeGlobalU32(u32 guestAddr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(guestAddr) = value;
}

inline void writeGlobalS32(u32 guestAddr, s32 value) {
    *botw::guest_to_host<botw::be<s32>>(guestAddr) = value;
}

inline u8 readNullChar() { return *botw::guest_to_host<const u8>(kNullCharAddr); }

inline void callAssureTermination(u8* safeStr) {
    const u32 vtable = readU32At(safeStr, 4);
    const u32 fnAddr = readGlobalU32(vtable + 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline void callDefaultAssureTermination(u8* safeStr) {
    const u32 fnAddr = readGlobalU32(kSafeStringVtableAddr + 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline s32 calcSafeStringLength(u32 strGuestAddr, u8 terminator) {
    const u8* ptr = botw::guest_to_host<const u8>(strGuestAddr);
    s32 len = 0;
    while (*ptr != terminator) {
        ++len;
        ++ptr;
        if (len > kMaxSafeStringLen) {
            return 0;
        }
    }
    return len;
}

inline bool isSafeStringEqual(u8* lhs, u8* rhs, u8 terminator, bool ctorFirstOnLhs = false) {
    if (ctorFirstOnLhs) {
        callDefaultAssureTermination(lhs);
    } else {
        callAssureTermination(lhs);
    }
    callAssureTermination(lhs);
    const u32 lhsPtr = readU32At(lhs, 0);
    callAssureTermination(rhs);
    const u32 rhsPtr = readU32At(rhs, 0);
    if (lhsPtr == rhsPtr) {
        return true;
    }
    const u8* lhsCur = botw::guest_to_host<const u8>(lhsPtr);
    const u8* rhsCur = botw::guest_to_host<const u8>(rhsPtr);
    for (s32 remaining = kMaxSafeStringLen + 1; remaining != 0; --remaining) {
        const u8 ch = *lhsCur;
        if (ch != *rhsCur) {
            return false;
        }
        if (ch == terminator) {
            return true;
        }
        ++lhsCur;
        ++rhsCur;
    }
    return false;
}

inline void copyIntoBufferedSafeString(u8* dstBufStr, u8* srcSafeStr, u8 terminator,
                                       bool ctorFirstOnSrc = false) {
    const u32 dstPtr = readU32At(dstBufStr, 0);
    if (ctorFirstOnSrc) {
        callDefaultAssureTermination(srcSafeStr);
    } else {
        callAssureTermination(srcSafeStr);
    }
    const u32 srcPtr = readU32At(srcSafeStr, 0);
    if (dstPtr == srcPtr) {
        return;
    }
    callAssureTermination(srcSafeStr);
    s32 copyLen = calcSafeStringLength(readU32At(srcSafeStr, 0), terminator);
    const s32 cap = readS32At(dstBufStr, 8);
    if (copyLen >= cap) {
        copyLen = cap - 1;
    }
    botw::abi::call<void>(kFnOsBlockMoveAddr, dstPtr, srcPtr, static_cast<u32>(copyLen), 0u);
    *botw::guest_to_host<u8>(dstPtr + static_cast<u32>(copyLen)) = terminator;
}

inline void copyLiteralIntoBufferedSafeString(u8* dstBufStr, u32 literalAddr, u8 terminator) {
    botw::GuestLocal<GuestSafeString> literalStr;
    literalStr.ptr()->str_ptr = literalAddr;
    literalStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
    copyIntoBufferedSafeString(dstBufStr, reinterpret_cast<u8*>(literalStr.ptr()), terminator,
                               true);
}

inline bool startsWithLiteral(u32 strGuestAddr, u32 prefixGuestAddr, u8 terminator) {
    const u8* prefix = botw::guest_to_host<const u8>(prefixGuestAddr);
    if (*prefix == terminator) {
        return true;
    }
    const u8* str = botw::guest_to_host<const u8>(strGuestAddr);
    s32 idx = 0;
    while (prefix[idx] != terminator) {
        if (str[idx] != prefix[idx]) {
            return false;
        }
        ++idx;
    }
    return true;
}

inline void appendUniqueSpecialEntry(u32 countGlobalAddr, u32 arrayBaseAddr, s32 capacity,
                                     u8* nameSafeStr, u8 terminator) {
    const s32 rawCount = readGlobalS32(countGlobalAddr);
    const s32 checkCount = (rawCount > capacity) ? capacity : rawCount;
    for (s32 i = 0; i < checkCount; ++i) {
        const u32 elemIdx =
            (static_cast<u32>(i) < static_cast<u32>(capacity)) ? static_cast<u32>(i) : 0u;
        u8* elemPtr = botw::guest_to_host<u8>(arrayBaseAddr + elemIdx * 0x4cu);
        if (isSafeStringEqual(elemPtr, nameSafeStr, terminator)) {
            return;
        }
    }
    const s32 curCount = readGlobalS32(countGlobalAddr);
    if (curCount < capacity) {
        const u32 slotIdx = (static_cast<u32>(curCount) < static_cast<u32>(capacity))
                                ? static_cast<u32>(curCount)
                                : 0u;
        u8* dstPtr = botw::guest_to_host<u8>(arrayBaseAddr + slotIdx * 0x4cu);
        writeGlobalS32(countGlobalAddr, curCount + 1);
        copyIntoBufferedSafeString(dstPtr, nameSafeStr, terminator);
    }
}

} // namespace detail_uiUnit02f78a04
#endif

void updateWeaponStatDisplay02f7280c(u8* self, u8* itemNamePtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02f78a04;

    botw::abi::call<void>(kFnSetPaneTextAddr, readU32At(self, 0), kPaneKeyStatHeaderAddr,
                          kEmptyStringPtrAddr);

    const u32 actorInfoMgr = readGlobalU32(kActorInfoMgrPtrAddr);
    f32 iconFrame = readGlobalF32(kIconFrameSwordAddr);
    u32 statVal = 0u;

    botw::GuestLocal<botw::be<u32>> profileOut;
    const s32 found = botw::abi::call<s32>(kFnResolveEntryByNameAddr, actorInfoMgr,
                                           profileOut.ptr(), itemNamePtr);

    const u8 terminator = readNullChar();
    if (found == 0) {
        botw::abi::call<void>(kFnSetStatPaneModeAddr, self, 4u);
    } else {
        botw::GuestLocal<GuestSafeString> profileStr;
        profileStr.ptr()->str_ptr = static_cast<u32>(*profileOut.ptr());
        profileStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

        if (isSafeStringEqual(botw::guest_to_host<u8>(kCatStrArmorAddr),
                              reinterpret_cast<u8*>(profileStr.ptr()), terminator)) {
            botw::abi::call<void>(kFnSetStatPaneModeAddr, self, 5u);
            u8* statPane = botw::guest_to_host<u8>(readU32At(self, 0x300));
            u8* paneInner = botw::guest_to_host<u8>(readU32At(statPane, 0x0c));
            writeU8At(paneInner, 0x44, static_cast<u8>(readU8At(paneInner, 0x44) & 0xfeu));
            botw::abi::call<void>(kFnBindPictureBookTextAddr, self, itemNamePtr);
            return;
        }

        if (isSafeStringEqual(botw::guest_to_host<u8>(kCatStrShieldAddr),
                              reinterpret_cast<u8*>(profileStr.ptr()), terminator)) {
            statVal = botw::abi::call<u32>(kFnGetShieldGuardAddr, actorInfoMgr, itemNamePtr);
            iconFrame = readGlobalF32(kIconFrameShieldAddr);
            botw::abi::call<void>(kFnSetStatPaneModeAddr, self, 4u);
        } else if (isSafeStringEqual(botw::guest_to_host<u8>(kCatStrBowAddr),
                                     reinterpret_cast<u8*>(profileStr.ptr()), terminator)) {
            iconFrame = readGlobalF32(kIconFrameBowAddr);
            statVal = botw::abi::call<u32>(kFnGetAttackPowerAddr, actorInfoMgr, itemNamePtr);
            botw::abi::call<void>(kFnSetStatPaneModeAddr, self, 4u);
        } else {
            statVal = botw::abi::call<u32>(kFnGetAttackPowerAddr, actorInfoMgr, itemNamePtr);
            botw::abi::call<void>(kFnSetStatPaneModeAddr, self, 4u);
        }
    }

    u8* iconAnim = botw::guest_to_host<u8>(readU32At(self, 0x2fc));
    const u32 animVtable = readU32At(iconAnim, 0x14);
    const u32 setFrameFn = readGlobalU32(animVtable + 0xbcu);
    botw::abi::call<void>(setFrameFn, iconAnim, iconFrame);

    botw::GuestLocal<GuestFixedSafeString5> statText;
    botw::abi::call<void>(kFnFormatFixedSafeString5Addr, statText.ptr(), kStatFormatStrAddr,
                          statVal);

    botw::GuestLocal<GuestSafeString> itemStr;
    itemStr.ptr()->str_ptr = botw::host_to_guest(itemNamePtr);
    itemStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
    if (botw::abi::call<s32>(kFnIsUnknownStatItemAddr, itemStr.ptr()) != 0) {
        copyLiteralIntoBufferedSafeString(reinterpret_cast<u8*>(statText.ptr()),
                                          kUnknownStatStrAddr, terminator);
    }

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr.ptr()->str_ptr = kStatTextKeyAddr;
    keyStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
    botw::abi::call<void>(kFnSetPaneTextAddr, readU32At(self, 0x300), keyStr.ptr(), statText.ptr());

    u8* statPane = botw::guest_to_host<u8>(readU32At(self, 0x300));
    u8* paneInner = botw::guest_to_host<u8>(readU32At(statPane, 0x0c));
    writeU8At(paneInner, 0x44, static_cast<u8>((readU8At(paneInner, 0x44) & 0xfeu) | 1u));
#else
    static_cast<void>(self);
    static_cast<void>(itemNamePtr);
#endif
}

void updateDropItemList02f7305c(u8* self, u8* itemNamePtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02f78a04;

    botw::GuestLocal<std::array<u8, 8>> actorIter;
    botw::abi::call<void>(kFnInitActorIterAddr, actorIter.ptr()->data());
    const s32 found =
        botw::abi::call<s32>(kFnFindActorByNameIterAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                             actorIter.ptr()->data(), itemNamePtr, 1u);

    if (found != 0) {
        const s32 hintId = botw::abi::call<s32>(kFnGetDropTableHintAddr, actorIter.ptr()->data());
        if (hintId > 0) {
            botw::GuestLocal<std::array<u8, 8>> msgHolder;
            botw::abi::call<void>(kFnInitMsgHolderAddr, msgHolder.ptr()->data());
            botw::abi::call<void>(kFnBuildLabelMsgAddr, msgHolder.ptr()->data(), hintId);
            botw::abi::call<void>(kFnSetPaneMsgAddr, readU32At(self, 0), kPaneKeyDropHeaderAddr,
                                  msgHolder.ptr()->data());
            return;
        }
    }

    botw::GuestLocal<std::array<u8, 0x478>> dropList;
    u8* dropBase = dropList.ptr()->data();
    botw::abi::call<void>(kFnMemZeroAddr, dropBase, 0x474u);
    botw::abi::call<void>(kFnVecConstructAddr, dropBase, 15u, 0x4cu, kFnCtorDropStringAddr);
    writeU32At(dropBase, 0x474, 0u);

    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr.ptr()->str_ptr = botw::host_to_guest(itemNamePtr);
    nameStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
    botw::abi::call<void>(kFnCollectDropItemsAddr, dropBase, nameStr.ptr(), 1u);

    u32 dropCount = readU32At(dropBase, 0x474);
    if (dropCount == 0u) {
        botw::GuestLocal<std::array<u8, 8>> msgHolder;
        botw::abi::call<void>(kFnInitMsgHolderAddr, msgHolder.ptr()->data());
        botw::abi::call<void>(kFnBuildLabelMsgAddr, msgHolder.ptr()->data(), 10u);
        botw::abi::call<void>(kFnSetPaneMsgAddr, readU32At(self, 0), kPaneKeyDropHeaderAddr,
                              msgHolder.ptr()->data());
        botw::abi::call<void>(kFnVecDestroyAddr, dropBase, 15u, 0x4cu, kFnDtorDropStringAddr, 0u,
                              0u);
        return;
    }

    const u8 terminator = readNullChar();
    const s32 totalDrops = static_cast<s32>(dropCount);
    const s32 div4 = totalDrops / 4;
    const s32 rem4 = totalDrops - div4 * 4;
    const s32 extraRow =
        static_cast<s32>((static_cast<u32>(-rem4) & ~static_cast<u32>(rem4)) >> 31u);
    const s32 rows = div4 + extraRow;

    if (static_cast<u32>(rows - 2) < 2u) {
        const s32 perRow = totalDrops / rows;
        s32 row = rows - 1;
        const s32 extra = totalDrops - perRow * rows;
        s32 col = perRow + ((extra > 0 && row < extra) ? 1 : 0);
        s32 srcIdx = totalDrops - 1;
        if (srcIdx >= 0) {
            s32 rowBase = row * 5;
            u32 remaining = dropCount;
            while (remaining != 0u) {
                --col;
                const u32 dstIdx = static_cast<u32>(rowBase + col);
                u8* dstEntry = (dstIdx < 15u)
                                   ? offsetBytes(dropBase, static_cast<s32>(dstIdx * 0x4cu))
                                   : dropBase;
                u8* srcEntry = (static_cast<u32>(srcIdx) < 15u)
                                   ? offsetBytes(dropBase, srcIdx * 0x4c)
                                   : dropBase;
                copyIntoBufferedSafeString(dstEntry, srcEntry, terminator);
                *botw::guest_to_host<u8>(readU32At(srcEntry, 0)) = terminator;

                if (col == 0) {
                    --row;
                    rowBase -= 5;
                    if (row == 0) {
                        break;
                    }
                    col = perRow + ((extra > 0 && row < extra) ? 1 : 0);
                }
                if (static_cast<s32>(dstIdx + 1u) > static_cast<s32>(dropCount)) {
                    dropCount = dstIdx + 1u;
                }
                --srcIdx;
                --remaining;
            }
        }
    }

    botw::abi::call<void>(kFnSetPaneTextAddr, readU32At(self, 0), kPaneKeyDropHeaderAddr,
                          kEmptyStringPtrAddr);

    for (u32 idx = 0u; idx < 15u && idx < dropCount; ++idx) {
        u8* entryPtr = offsetBytes(dropBase, static_cast<s32>(idx * 0x4cu));
        if (*botw::guest_to_host<const u8>(readU32At(entryPtr, 0)) == terminator) {
            continue;
        }
        const u32 labelPaneAddr = readU32At(self, static_cast<s32>(0x34cu + idx * 4u));
        if (labelPaneAddr == 0u) {
            continue;
        }

        u8* labelPane = botw::guest_to_host<u8>(labelPaneAddr);
        u8* paneInner = botw::guest_to_host<u8>(readU32At(labelPane, 0x0c));
        writeU8At(paneInner, 0x44, static_cast<u8>((readU8At(paneInner, 0x44) & 0xfeu) | 1u));

        botw::GuestLocal<std::array<u8, 8>> msgHolder;
        botw::abi::call<void>(kFnInitMsgHolderAddr, msgHolder.ptr()->data());
        const s32 err =
            botw::abi::call<s32>(kFnFormatDropItemLabelAddr, entryPtr, msgHolder.ptr()->data());
        if (err == 0) {
            botw::abi::call<void>(kFnSetPaneMsgAddr, labelPaneAddr, kPaneKeyDropItemAddr,
                                  msgHolder.ptr()->data());
        } else {
            botw::abi::call<void>(kFnSetPaneTextAddr, labelPaneAddr, kPaneKeyDropItemAddr,
                                  kEmptyStringPtrAddr);
        }

        const u32 iconLoaderAddr = readU32At(self, static_cast<s32>(0x398u + idx * 4u));
        if (iconLoaderAddr == 0u) {
            continue;
        }

        if (botw::abi::call<s32>(kFnTestIconBusyAddr, iconLoaderAddr) != 0) {
            botw::abi::call<void>(kFnCancelIconLoadAddr, iconLoaderAddr);
        }

        botw::GuestLocal<GuestFixedSafeString128> iconPathStr;
        iconPathStr.ptr()->str_ptr = botw::host_to_guest(iconPathStr.ptr()->buf.data());
        iconPathStr.ptr()->vtable_ptr = kBufferedSafeStringVtableAddr;
        iconPathStr.ptr()->buf_size = 128;
        botw::abi::call<void>(kFnAssureTerminationBufAddr, iconPathStr.ptr());
        *botw::guest_to_host<u8>(static_cast<u32>(iconPathStr.ptr()->str_ptr)) = terminator;
        iconPathStr.ptr()->vtable_ptr = kFixedSafeString128VtableAddr;

        botw::abi::call<void>(kFnGetDropIconPathAddr, entryPtr, iconPathStr.ptr(), -1);

        botw::GuestLocal<std::array<u8, 80>> iconReq;
        botw::abi::call<void>(kFnInitIconReqAddr, iconReq.ptr()->data());
        botw::GuestLocal<GuestSafeString> catStr;
        catStr.ptr()->str_ptr = kDropIconCategoryAddr;
        catStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
        botw::abi::call<void>(kFnSafeStringAssignAddr, offsetBytes(iconReq.ptr()->data(), 8),
                              catStr.ptr());

        botw::abi::call<void>(kFnStartIconLoadAddr, iconLoaderAddr, iconPathStr.ptr(),
                              iconReq.ptr()->data(), 0u);
        writeU8At(self, static_cast<s32>(0x388u + idx), 1);
        botw::abi::call<void>(kFnDestroyIconReqAddr, iconReq.ptr()->data(), 0u);
    }

    botw::abi::call<void>(kFnVecDestroyAddr, dropBase, 15u, 0x4cu, kFnDtorDropStringAddr, 0u, 0u);
#else
    static_cast<void>(self);
    static_cast<void>(itemNamePtr);
#endif
}

void buildPictureBookTable02f744c0() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02f78a04;

    if (readGlobalS32(kCompendiumCountAddr) > 0) {
        return;
    }

    writeGlobalU32(kCompendiumCountAddr, 0u);
    for (u32 i = 0u; i < 5u; ++i) {
        writeGlobalU32(kCompendiumCatOffsetsAddr + i * 4u, 0xffffffffu);
    }
    writeGlobalU32(kSpecialListBCountAddr, 0u);
    writeGlobalU32(kSpecialListACountAddr, 0u);
    writeGlobalU32(kSpecialListCCountAddr, 0u);

    constexpr u32 kCategoryListStride = 0x1f58u;
    botw::GuestLocal<std::array<u8, 5u * kCategoryListStride>> categoryLists;
    u8* listsBase = categoryLists.ptr()->data();
    botw::abi::call<void>(kFnVecConstructAddr, listsBase, 5u, kCategoryListStride,
                          kFnCtorCategoryListAddr);

    static constexpr std::array<u32, 5> kCategoryHashes = {
        0x24cd75feu, 0x994aef4bu, 0x682e5129u, 0x2755f107u, 0xbb8d80c2u,
    };

    const u32 actorInfoMgr = readGlobalU32(kActorInfoMgrPtrAddr);
    if (actorInfoMgr == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> actorIter;
    botw::abi::call<void>(kFnInitActorIterAddr, actorIter.ptr()->data());
    const u8 terminator = readNullChar();
    const s32 totalActors = readS32At(botw::guest_to_host<const u8>(actorInfoMgr), 0x44);

    botw::GuestLocal<botw::be<u32>> actorNameOut;
    botw::GuestLocal<GuestSafeString> actorNameStr;
    botw::GuestLocal<GuestSafeString> mappedStr;
    botw::GuestLocal<GuestSafeString> resolvedNameStr;

    static constexpr std::array<u32, 5> kExcludePrefixes = {
        kExcludePrefix0Addr, kExcludePrefix1Addr, kExcludePrefix2Addr,
        kExcludePrefix3Addr, kExcludePrefix4Addr,
    };

    for (s32 actorIdx = 0; actorIdx < totalActors; ++actorIdx) {
        const s32 valid =
            botw::abi::call<s32>(kFnGetActorInfoByIndexAddr, actorInfoMgr, actorIter.ptr()->data(),
                                 actorNameOut.ptr(), actorIdx);
        if (valid == 0) {
            continue;
        }

        const u32 rawNameAddr = static_cast<u32>(*actorNameOut.ptr());
        actorNameStr.ptr()->str_ptr = rawNameAddr;
        actorNameStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

        bool excluded = false;
        for (u32 prefixAddr : kExcludePrefixes) {
            if (startsWithLiteral(rawNameAddr, prefixAddr, terminator)) {
                excluded = true;
                break;
            }
        }
        if (excluded) {
            continue;
        }

        resolvedNameStr.ptr()->str_ptr = kNullCharAddr;
        resolvedNameStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

        const u32 mappedAddr =
            botw::abi::call<u32>(kFnResolveMappedStringAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                                 actorIter.ptr()->data());
        mappedStr.ptr()->str_ptr = mappedAddr;
        mappedStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

        if (*botw::guest_to_host<const u8>(mappedAddr) == terminator ||
            isSafeStringEqual(reinterpret_cast<u8*>(mappedStr.ptr()),
                              reinterpret_cast<u8*>(actorNameStr.ptr()), terminator, true)) {
            botw::GuestLocal<GuestSafeString> tmpName;
            tmpName.ptr()->str_ptr = static_cast<u32>(*actorNameOut.ptr());
            tmpName.ptr()->vtable_ptr = kSafeStringVtableAddr;
            botw::abi::call<void>(kFnSafeStringAssignAddr, resolvedNameStr.ptr(), tmpName.ptr());
        } else {
            botw::abi::call<void>(kFnSafeStringAssignAddr, resolvedNameStr.ptr(), mappedStr.ptr());
            callAssureTermination(reinterpret_cast<u8*>(resolvedNameStr.ptr()));
            botw::abi::call<void>(kFnFindActorByNameIterAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                                  actorIter.ptr()->data(),
                                  static_cast<u32>(resolvedNameStr.ptr()->str_ptr), 1u);
        }

        const u32 masterHolder = readGlobalU32(kMasterModeHolderPtrAddr);
        const bool skipHardModeCheck =
            (masterHolder != 0u &&
             readU32At(botw::guest_to_host<const u8>(masterHolder), 0x78) != 0u);

        bool goSpecial = false;
        if (!skipHardModeCheck) {
            if (botw::abi::call<s32>(kFnHasIterTagHashAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                                     actorIter.ptr()->data(), 0x33b0a8ccu) != 0) {
                goSpecial = true;
            }
        }

        if (!goSpecial) {
            const u32 dlcHolder = readGlobalU32(kDlcFlagHolderPtrAddr);
            const bool dlcEnabled =
                (dlcHolder != 0u &&
                 (readU32At(botw::guest_to_host<const u8>(dlcHolder), 0x18) & 1u) != 0u);
            if (!dlcEnabled) {
                if (botw::abi::call<s32>(kFnHasIterTagHashAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                                         actorIter.ptr()->data(), 0x559ef706u) != 0) {
                    goSpecial = true;
                }
            }
        }

        if (goSpecial) {
            if (botw::abi::call<s32>(kFnHasIterTagHashAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                                     actorIter.ptr()->data(), 0x994aef4bu) != 0) {
                if (botw::abi::call<s32>(kFnHasIterTagHashAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                                         actorIter.ptr()->data(), 0x36565b66u) != 0) {
                    appendUniqueSpecialEntry(kSpecialListBCountAddr, kSpecialListBBaseAddr, 16,
                                             reinterpret_cast<u8*>(resolvedNameStr.ptr()),
                                             terminator);
                } else {
                    appendUniqueSpecialEntry(kSpecialListACountAddr, kSpecialListABaseAddr, 16,
                                             reinterpret_cast<u8*>(resolvedNameStr.ptr()),
                                             terminator);
                }
            } else if (botw::abi::call<s32>(kFnHasIterTagHashAddr,
                                            readGlobalU32(kActorInfoMgrPtrAddr),
                                            actorIter.ptr()->data(), 0x2755f107u) != 0) {
                appendUniqueSpecialEntry(kSpecialListCCountAddr, kSpecialListCBaseAddr, 2,
                                         reinterpret_cast<u8*>(resolvedNameStr.ptr()), terminator);
            }
            continue;
        }

        s32 matchedCat = -1;
        for (s32 cat = 0; cat < 5; ++cat) {
            if (botw::abi::call<s32>(kFnHasIterTagHashAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                                     actorIter.ptr()->data(),
                                     kCategoryHashes[static_cast<u32>(cat)]) != 0) {
                matchedCat = cat;
                break;
            }
        }
        if (matchedCat < 0) {
            continue;
        }

        u8* listPtr = offsetBytes(listsBase, matchedCat * static_cast<s32>(kCategoryListStride));
        const s32 curCount = readS32At(listPtr, 8);
        const s32 maxCount = readS32At(listPtr, 20);
        u8* nodeObj = nullptr;
        if (curCount < maxCount) {
            const u32 freeHead = readU32At(listPtr, 12);
            if (freeHead != 0u) {
                nodeObj = botw::guest_to_host<u8>(freeHead);
                writeU32At(listPtr, 12, readU32At(nodeObj, 0));
                writeU32At(nodeObj, 16, 0u);
                writeU32At(nodeObj, 0, kNullCharAddr);
                writeU32At(nodeObj, 4, kSafeStringVtableAddr);
                writeU32At(nodeObj, 12, 0u);
                botw::abi::call<void>(kFnListNodeInsertFrontAddr, listPtr,
                                      offsetBytes(nodeObj, 12));
                writeS32At(listPtr, 8, readS32At(listPtr, 8) + 1);
            } else {
                botw::abi::call<void>(kFnListNodeInsertFrontAddr, listPtr, 12u);
                writeS32At(listPtr, 8, readS32At(listPtr, 8) + 1);
            }
            botw::abi::call<void>(kFnSafeStringAssignAddr, nodeObj, resolvedNameStr.ptr());
            const s32 ok = botw::abi::call<s32>(kFnReadConfigEntryA0Addr, actorIter.ptr()->data(),
                                                offsetBytes(nodeObj, 8), kSortKeyNameAddr);
            if (ok == 0) {
                writeU32At(nodeObj, 8, 0u);
            }
        } else {
            botw::abi::call<void>(kFnSafeStringAssignAddr, static_cast<u8*>(nullptr),
                                  resolvedNameStr.ptr());
            const s32 ok = botw::abi::call<s32>(kFnReadConfigEntryA0Addr, actorIter.ptr()->data(),
                                                8u, kSortKeyNameAddr);
            if (ok == 0) {
                writeGlobalU32(8u, 0u);
            }
        }
    }

    for (u32 cat = 0u; cat < 5u; ++cat) {
        u8* listPtr = offsetBytes(listsBase, static_cast<s32>(cat * kCategoryListStride));
        const u32 listGuest = botw::host_to_guest(listPtr);

        if (readS32At(listPtr, 8) > 1) {
            u32 curNode = botw::abi::call<u32>(kFnListNthNodeAddr, listPtr, 1u);
            while (curNode != listGuest) {
                u8* curPtr = botw::guest_to_host<u8>(curNode);
                u32 prevNode = readU32At(curPtr, 0);
                const u32 nextNode = readU32At(curPtr, 4);
                if (botw::abi::call<s32>(kFnCompareCategoryNodesAddr, prevNode - 12u,
                                         curNode - 12u) > 0) {
                    prevNode = readGlobalU32(prevNode);
                    while (prevNode != listGuest &&
                           botw::abi::call<s32>(kFnCompareCategoryNodesAddr, prevNode - 12u,
                                                curNode - 12u) > 0) {
                        prevNode = readGlobalU32(prevNode);
                    }
                    botw::abi::call<void>(kFnListNodeEraseAddr, curNode);
                    botw::abi::call<void>(kFnListNodeInsertBackAddr, prevNode, curNode);
                }
                curNode = nextNode;
            }
        }

        u32 outerNode = readU32At(listPtr, 4);
        while (outerNode != listGuest) {
            u32 innerNode = readGlobalU32(outerNode + 4u);
            while (innerNode != listGuest) {
                const s32 cmp = botw::abi::call<s32>(kFnIsDuplicateCategoryNodeAddr,
                                                     outerNode - 12u, innerNode - 12u);
                const u32 nextInner = readGlobalU32(innerNode + 4u);
                if (cmp == 0) {
                    botw::abi::call<void>(kFnListNodeEraseAddr, innerNode);
                    writeS32At(listPtr, 8, readS32At(listPtr, 8) - 1);
                    const u32 freeHead = readU32At(listPtr, 12);
                    const u32 objGuest = innerNode - 12u;
                    writeGlobalU32(objGuest, freeHead);
                    writeU32At(listPtr, 12, objGuest);
                }
                innerNode = nextInner;
            }
            outerNode = readGlobalU32(outerNode + 4u);
        }

        u32 objGuest = readU32At(listPtr, 4) - 12u;
        const u32 endObjGuest = listGuest - 12u;
        while (objGuest != endObjGuest) {
            const s32 totalCount = readGlobalS32(kCompendiumCountAddr);
            if (totalCount >= 500) {
                return;
            }
            const u32 dstIdx =
                (static_cast<u32>(totalCount) < 500u) ? static_cast<u32>(totalCount) : 0u;
            u8* dstEntry = botw::guest_to_host<u8>(kCompendiumEntriesBaseAddr + dstIdx * 0x4cu);
            u8* srcObj = botw::guest_to_host<u8>(objGuest);
            copyIntoBufferedSafeString(dstEntry, srcObj, terminator);

            const u32 catOffsetAddr = kCompendiumCatOffsetsAddr + cat * 4u;
            if (readGlobalS32(catOffsetAddr) < 0) {
                writeGlobalS32(catOffsetAddr, readGlobalS32(kCompendiumCountAddr));
            }
            writeGlobalS32(kCompendiumCountAddr, readGlobalS32(kCompendiumCountAddr) + 1);
            objGuest = readU32At(srcObj, 16) - 12u;
        }
    }
#endif
}

} // namespace uking

BOTW_EXPORT(0x02f7280c, &uking::updateWeaponStatDisplay02f7280c);
BOTW_EXPORT(0x02f7305c, &uking::updateDropItemList02f7305c);
BOTW_EXPORT(0x02f744c0, &uking::buildPictureBookTable02f744c0);
