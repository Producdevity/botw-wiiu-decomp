#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit03038740 {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString6BaseVtable = 0x10256c2cu;
constexpr u32 kFixedSafeString6FinalVtable = 0x10256c5cu;

constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kMsgArchiveAddr = 0x10547918u;
constexpr u32 kActorInfoDataPtrAddr = 0x1046ca84u;
constexpr u32 kPlayerMgrPtrAddr = 0x10463f38u;
constexpr u32 kPouchMgrPtrAddr = 0x10469978u;
constexpr u32 kFieldMgrPtrAddr = 0x104636b0u;
constexpr u32 kFrame5F32Addr = 0x10256dbcu;
constexpr u32 kFrame6F32Addr = 0x10256d84u;

constexpr u32 kTagEquipUnequip = 0xdac84a6cu;
constexpr u32 kTagSpecialEquip = 0xd75da434u;
constexpr u32 kTagNoDrop = 0x80e484a4u;
constexpr u32 kTagSpecialFood = 0x9723a5b4u;
constexpr u32 kTagNoHold = 0x4850af43u;

constexpr u32 kFnByamlIterCtor = 0x0396bd98u;
constexpr u32 kFnByamlIterIsValid = 0x0396bf60u;
constexpr u32 kFnActorInfoGetIter = 0x0310e564u;
constexpr u32 kFnActorInfoHasTag = 0x0310e678u;
constexpr u32 kFnGetPlayer = 0x02d497c4u;
constexpr u32 kFnPlayerFlag3e0c = 0x02d33e0cu;
constexpr u32 kFnPlayerFlag3f00 = 0x02d33f00u;
constexpr u32 kFnPlayerFlag3384 = 0x02d43384u;
constexpr u32 kFnClassifyPouchItem = 0x02eae914u;
constexpr u32 kFnCountPouchItem = 0x02eaf158u;
constexpr u32 kFnPouchCheckEquip = 0x02ebcc64u;
constexpr u32 kFnPouchCheckDrop = 0x02ebca5cu;
constexpr u32 kFnCheckByamlEquipable = 0x030322f8u;
constexpr u32 kFnCheckSystemBlocked = 0x0307864cu;
constexpr u32 kFnCheckFieldBlocked = 0x02a10068u;
constexpr u32 kFnCheckSpecialContext = 0x0307e5a0u;
constexpr u32 kFnGetFlag861c = 0x02e1861cu;
constexpr u32 kFnGetFlagadfc = 0x02e1adfcu;
constexpr u32 kFnGetFlagad6c = 0x02e1ad6cu;
constexpr u32 kFnGetFlag7814 = 0x02e17814u;
constexpr u32 kFnGetFlag7824 = 0x02e17824u;
constexpr u32 kFnMsgStringCtor = 0x03a38bf4u;
constexpr u32 kFnBufferedAssureTerm = 0x030b0fbcu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnLookupMessageText = 0x03082c70u;
constexpr u32 kFnSetPaneMessage = 0x03082d88u;

struct TwoBtnPopupStrings {
    u32 label6Addr;
    u32 label5Addr;
    u32 label4Addr;
    u32 cancelKeyAddr;
    u32 btnPaneAddr;
};

constexpr TwoBtnPopupStrings kTwoBtnPopupAStrings = {
    0x10256dc0u, 0x10256dc8u, 0x10256dd0u, 0x10256dd8u, 0x10256de0u,
};

constexpr TwoBtnPopupStrings kTwoBtnPopupBStrings = {
    0x10256e20u, 0x10256e28u, 0x10256e30u, 0x10256e38u, 0x10256e40u,
};

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline void callAssureTermination(u8* safeStr) {
    const u32 vtbl = readU32(offsetPtr(safeStr, 4));
    botw::abi::call<void>(readGlobalU32(vtbl + 0x1cu), safeStr);
}

inline void initSafeString(u8* storage, u32 strGuestAddr) {
    writeU32(storage, strGuestAddr);
    writeU32(offsetPtr(storage, 4), kSafeStringVtable);
}

inline void callLayoutSetFrame(u8* self, f32 frameVal) {
    u8* layout = readGuestPtr(offsetPtr(self, 0x1b68));
    const u32 vtbl = readU32(offsetPtr(layout, 0x14));
    botw::abi::call<void>(readGlobalU32(vtbl + 0xbcu), layout, frameVal);
}

inline void callButtonVfn(u8* button, u32 vtblOffset, u32 arg) {
    const u32 vtbl = readU32(offsetPtr(button, 0x10));
    botw::abi::call<void>(readGlobalU32(vtbl + vtblOffset), button, arg);
}

inline bool hasActorTag(u8* byamlIter, u32 tagHash) {
    return botw::abi::call<u32>(kFnByamlIterIsValid, byamlIter) != 0u &&
           botw::abi::call<u32>(kFnActorInfoHasTag, readGlobalPtr(kActorInfoDataPtrAddr), byamlIter,
                                tagHash) != 0u;
}

inline void initFixedSafeString6(u8* dstStr, u32 srcStrGuestAddr) {
    botw::GuestLocal<std::array<u8, 8>> srcStrBuf;
    u8* srcStr = srcStrBuf.ptr()->data();

    initSafeString(srcStr, srcStrGuestAddr);

    const u32 inlineBufAddr = botw::host_to_guest(dstStr) + 12u;
    writeU32(dstStr, inlineBufAddr);
    writeU32(offsetPtr(dstStr, 4), kBufferedSafeStringVtable);
    writeU32(offsetPtr(dstStr, 8), 6u);
    botw::abi::call<void>(kFnBufferedAssureTerm, dstStr);

    writeU32(offsetPtr(dstStr, 4), kFixedSafeString6BaseVtable);
    const u32 dstBufAddr = readU32(dstStr);

    callAssureTermination(srcStr);
    const u32 srcBufAddr = readU32(srcStr);
    if (dstBufAddr != srcBufAddr) {
        callAssureTermination(srcStr);
        u32 scanAddr = readU32(srcStr);
        const u8 nullChar = readGlobalU8(kNullCharAddr);

        s32 len = 0;
        u8 ch = readU8(botw::guest_to_host<const u8>(scanAddr));
        if (ch != nullChar) {
            for (;;) {
                ++len;
                ++scanAddr;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                ch = readU8(botw::guest_to_host<const u8>(scanAddr));
                if (ch == nullChar)
                    break;
            }
        }

        const s32 bufSize = static_cast<s32>(readU32(offsetPtr(dstStr, 8)));
        if (len >= bufSize)
            len = bufSize - 1;

        botw::abi::call<void>(kFnOSBlockMove, dstBufAddr, srcBufAddr, static_cast<u32>(len), 0u);
        writeU8(botw::guest_to_host<u8>(dstBufAddr + static_cast<u32>(len)), nullChar);
    }

    writeU32(offsetPtr(dstStr, 4), kFixedSafeString6FinalVtable);
}

inline void lookupMessageByLiteral(u32 keyStrGuestAddr, u8* msgText) {
    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    u8* keyStr = keyStrBuf.ptr()->data();
    initSafeString(keyStr, keyStrGuestAddr);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), keyStr,
                          msgText);
}

inline void setPaneTextIfPresent(u8* self, s32 paneFieldOffset, u32 paneNameGuestAddr,
                                 u8* msgText) {
    if (u8* pane = readGuestPtr(offsetPtr(self, paneFieldOffset)); pane != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> paneNameBuf;
        u8* paneName = paneNameBuf.ptr()->data();
        initSafeString(paneName, paneNameGuestAddr);
        botw::abi::call<void>(kFnSetPaneMessage, pane, paneName, msgText);
    }
}

inline bool safeStringsEqual(u8* lhsStr, u8* rhsStr) {
    callAssureTermination(lhsStr);
    callAssureTermination(lhsStr);
    const u32 lhsFirst = readU32(lhsStr);
    callAssureTermination(rhsStr);
    const u32 rhsFirst = readU32(rhsStr);
    if (lhsFirst == rhsFirst)
        return true;

    u32 scanLhs = readU32(lhsStr);
    u32 scanRhs = readU32(rhsStr);
    const u8 nullChar = readGlobalU8(kNullCharAddr);
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 a = readU8(botw::guest_to_host<const u8>(scanLhs));
        const u8 b = readU8(botw::guest_to_host<const u8>(scanRhs));
        ++scanLhs;
        ++scanRhs;
        if (a != b)
            return false;
        if (a == nullChar)
            return true;
    }
    return false;
}

inline void setupTwoBtnEquipPopupImpl(u8* self, u8* itemNameStr, const TwoBtnPopupStrings& cfg) {
    botw::GuestLocal<std::array<u8, 8>> byamlIterBuf;
    botw::GuestLocal<std::array<u8, 8>> msgTextBuf;
    botw::GuestLocal<std::array<u8, 20>> cancelKeyBuf;

    u8* byamlIter = byamlIterBuf.ptr()->data();
    u8* msgText = msgTextBuf.ptr()->data();
    u8* cancelKey = cancelKeyBuf.ptr()->data();

    botw::abi::call<void>(kFnByamlIterCtor, byamlIter);
    callAssureTermination(itemNameStr);
    botw::abi::call<void>(kFnActorInfoGetIter, readGlobalPtr(kActorInfoDataPtrAddr), byamlIter,
                          readGuestPtr(itemNameStr), 1u);

    u8 canUse = 0u;
    if (u8* playerMgr = readGlobalPtr(kPlayerMgrPtrAddr); playerMgr != nullptr) {
        if (u8* player = botw::abi::call<u8*>(kFnGetPlayer, playerMgr); player != nullptr) {
            const u32 flagRes = botw::abi::call<u32>(kFnPlayerFlag3384, player);
            canUse = static_cast<u8>((flagRes ^ 1u) & 0xffu);
        }
    }

    callLayoutSetFrame(self, readGlobalF32(kFrame5F32Addr));

    u8 canEquip = 0u;
    if (botw::abi::call<u32>(kFnPouchCheckEquip, readGlobalPtr(kPouchMgrPtrAddr)) != 0u &&
        canUse != 0u && botw::abi::call<u32>(kFnCheckByamlEquipable, self, byamlIter) != 0u) {
        canEquip = 1u;
    }

    const u8 isUnequip = hasActorTag(byamlIter, kTagEquipUnequip) ? 1u : 0u;

    writeU32(offsetPtr(self, 0x1bc4), 0x5cu);
    writeU32(offsetPtr(self, 0x1bc8), 0x5bu);

    u32 blocked = 0u;
    if (isUnequip != 0u) {
        blocked = botw::abi::call<u32>(kFnGetFlag861c, 0u);
    } else {
        blocked = botw::abi::call<u32>(kFnGetFlagadfc, 0u);
    }
    botw::abi::call<void>(kFnMsgStringCtor, msgText);

    if (hasActorTag(byamlIter, kTagSpecialEquip)) {
        lookupMessageByLiteral(cfg.label6Addr, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 6u);
    } else if (isUnequip != 0u) {
        lookupMessageByLiteral(cfg.label5Addr, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 5u);
    } else {
        lookupMessageByLiteral(cfg.label4Addr, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 4u);
    }

    initFixedSafeString6(cancelKey, cfg.cancelKeyAddr);

    setPaneTextIfPresent(self, 0x1b90, cfg.btnPaneAddr, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), cancelKey,
                          msgText);
    setPaneTextIfPresent(self, 0x1b8c, cfg.btnPaneAddr, msgText);

    if (readGuestPtr(offsetPtr(self, 0x1ba8)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bac)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb0)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb4)) != nullptr) {
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb4)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x64u, 1u);
        const u32 btn1Disabled = (canEquip != 0u && blocked == 0u) ? 0u : 1u;
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x124u, btn1Disabled);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x64u, 1u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x124u, 0u);
    }
}

inline void setupTwoBtnFoodBranch(u8* self, f32 frame5, u32 primaryKeyAddr, u8 canEatOrHold) {
    constexpr u32 kStrCancelKey = 0x10256ebcu;
    constexpr u32 kStrBtnPane = 0x10256ed4u;

    botw::GuestLocal<std::array<u8, 8>> msgTextBuf;
    botw::GuestLocal<std::array<u8, 20>> key1Buf;
    botw::GuestLocal<std::array<u8, 20>> key2Buf;

    u8* msgText = msgTextBuf.ptr()->data();
    u8* key1 = key1Buf.ptr()->data();
    u8* key2 = key2Buf.ptr()->data();

    callLayoutSetFrame(self, frame5);
    writeU32(offsetPtr(self, 0x1bc4), 0x5cu);
    writeU32(offsetPtr(self, 0x1bc8), 0x5bu);
    const u32 blocked = botw::abi::call<u32>(kFnGetFlag7824, 0u);
    botw::abi::call<void>(kFnMsgStringCtor, msgText);

    initFixedSafeString6(key1, primaryKeyAddr);
    initFixedSafeString6(key2, kStrCancelKey);

    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), key1,
                          msgText);
    setPaneTextIfPresent(self, 0x1b90, kStrBtnPane, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), key2,
                          msgText);
    setPaneTextIfPresent(self, 0x1b8c, kStrBtnPane, msgText);

    if (readGuestPtr(offsetPtr(self, 0x1ba8)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bac)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb0)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb4)) != nullptr) {
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb4)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x64u, 1u);
        const u32 btn1Disabled = (canEatOrHold != 0u && blocked == 0u) ? 0u : 1u;
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x124u, btn1Disabled);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x64u, 1u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x124u, 0u);
    }
}

} // namespace detail_ksysUnit03038740
#endif

void setupPouchEquipDropPopup_0303236c(u8* self, u8* itemNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03038740;

    constexpr u32 kStrLabel6 = 0x10256d88u;
    constexpr u32 kStrLabel5 = 0x10256d90u;
    constexpr u32 kStrLabel4 = 0x10256d98u;
    constexpr u32 kStrDropKey = 0x10256da0u;
    constexpr u32 kStrCancelKey = 0x10256da8u;
    constexpr u32 kStrBtnPane = 0x10256db0u;

    botw::GuestLocal<std::array<u8, 8>> byamlIterBuf;
    botw::GuestLocal<std::array<u8, 8>> msgTextBuf;
    botw::GuestLocal<std::array<u8, 20>> midKeyBuf;
    botw::GuestLocal<std::array<u8, 20>> cancelKeyBuf;

    u8* byamlIter = byamlIterBuf.ptr()->data();
    u8* msgText = msgTextBuf.ptr()->data();
    u8* midKey = midKeyBuf.ptr()->data();
    u8* cancelKey = cancelKeyBuf.ptr()->data();

    botw::abi::call<void>(kFnByamlIterCtor, byamlIter);
    callAssureTermination(itemNameStr);
    botw::abi::call<void>(kFnActorInfoGetIter, readGlobalPtr(kActorInfoDataPtrAddr), byamlIter,
                          readGuestPtr(itemNameStr), 1u);

    const u8 isUnequip = hasActorTag(byamlIter, kTagEquipUnequip) ? 1u : 0u;

    u8 canDropBase = 0u;
    u8 canUse = 0u;
    if (u8* playerMgr = readGlobalPtr(kPlayerMgrPtrAddr); playerMgr != nullptr) {
        if (u8* player = botw::abi::call<u8*>(kFnGetPlayer, playerMgr); player != nullptr) {
            const u32 dropFlag = botw::abi::call<u32>(kFnPlayerFlag3f00, player);
            canDropBase = static_cast<u8>((dropFlag ^ 1u) & 0xffu);
            const u32 useFlag = botw::abi::call<u32>(kFnPlayerFlag3384, player);
            canUse = static_cast<u8>((useFlag ^ 1u) & 0xffu);
        }
    }

    callLayoutSetFrame(self, readGlobalF32(kFrame6F32Addr));

    const u32 itemCount =
        botw::abi::call<u32>(kFnCountPouchItem, readGlobalPtr(kPouchMgrPtrAddr), itemNameStr, 1u);
    const bool isZeroCount = (itemCount == 0u);

    u8 canEquip = 0u;
    if (botw::abi::call<u32>(kFnPouchCheckEquip, readGlobalPtr(kPouchMgrPtrAddr)) != 0u &&
        canUse != 0u && !isZeroCount &&
        botw::abi::call<u32>(kFnCheckByamlEquipable, self, byamlIter) != 0u) {
        canEquip = 1u;
    }

    u8 canDrop = 0u;
    if (!isZeroCount && canDropBase != 0u &&
        botw::abi::call<u32>(kFnPouchCheckDrop, readGlobalPtr(kPouchMgrPtrAddr)) != 0u) {
        if (!hasActorTag(byamlIter, kTagNoDrop) &&
            botw::abi::call<u32>(kFnCheckSystemBlocked) == 0u &&
            botw::abi::call<u32>(kFnCheckFieldBlocked, readGlobalPtr(kFieldMgrPtrAddr)) == 0u) {
            canDrop = 1u;
        }
    }

    writeU32(offsetPtr(self, 0x1bc4), 0x5du);
    writeU32(offsetPtr(self, 0x1bc8), 0x5bu);

    u32 blockedEquip = 0u;
    u32 blockedDrop = 0u;
    if (isUnequip != 0u) {
        blockedEquip = botw::abi::call<u32>(kFnGetFlag861c, 0u);
        blockedDrop = botw::abi::call<u32>(kFnGetFlag7814, 0u);
    } else {
        blockedEquip = botw::abi::call<u32>(kFnGetFlagadfc, 0u);
        blockedDrop = botw::abi::call<u32>(kFnGetFlag7814, 0u);
    }
    botw::abi::call<void>(kFnMsgStringCtor, msgText);

    if (hasActorTag(byamlIter, kTagSpecialEquip)) {
        lookupMessageByLiteral(kStrLabel6, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 6u);
    } else if (isUnequip != 0u) {
        lookupMessageByLiteral(kStrLabel5, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 5u);
    } else {
        lookupMessageByLiteral(kStrLabel4, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 4u);
    }

    initFixedSafeString6(midKey, kStrDropKey);
    initFixedSafeString6(cancelKey, kStrCancelKey);

    setPaneTextIfPresent(self, 0x1b94, kStrBtnPane, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), midKey,
                          msgText);
    setPaneTextIfPresent(self, 0x1b90, kStrBtnPane, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), cancelKey,
                          msgText);
    setPaneTextIfPresent(self, 0x1b8c, kStrBtnPane, msgText);

    if (readGuestPtr(offsetPtr(self, 0x1ba8)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bac)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb0)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb4)) != nullptr) {
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb4)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x64u, 1u);
        const u32 btn2Disabled = (canEquip != 0u && blockedEquip == 0u) ? 0u : 1u;
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x124u, btn2Disabled);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x64u, 1u);
        const u32 btn1Disabled = (canDrop != 0u && blockedDrop == 0u) ? 0u : 1u;
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x124u, btn1Disabled);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x64u, 1u);
    }
#else
    (void)self;
    (void)itemNameStr;
#endif
}

void setupPouchEquipTwoBtnPopupA_030329bc(u8* self, u8* itemNameStr) {
#if BOTW_GUEST_LAYOUT
    detail_ksysUnit03038740::setupTwoBtnEquipPopupImpl(
        self, itemNameStr, detail_ksysUnit03038740::kTwoBtnPopupAStrings);
#else
    (void)self;
    (void)itemNameStr;
#endif
}

void setupPouchEquipThreeBtnPopup_03032e1c(u8* self, u8* itemNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03038740;

    constexpr u32 kStrLabel6 = 0x10256decu;
    constexpr u32 kStrLabel5 = 0x10256df4u;
    constexpr u32 kStrLabel4 = 0x10256dfcu;
    constexpr u32 kStrMidKey = 0x10256e04u;
    constexpr u32 kStrCancelKey = 0x10256e0cu;
    constexpr u32 kStrBtnPane = 0x10256e14u;

    botw::GuestLocal<std::array<u8, 8>> byamlIterBuf;
    botw::GuestLocal<std::array<u8, 8>> msgTextBuf;
    botw::GuestLocal<std::array<u8, 20>> midKeyBuf;
    botw::GuestLocal<std::array<u8, 20>> cancelKeyBuf;

    u8* byamlIter = byamlIterBuf.ptr()->data();
    u8* msgText = msgTextBuf.ptr()->data();
    u8* midKey = midKeyBuf.ptr()->data();
    u8* cancelKey = cancelKeyBuf.ptr()->data();

    botw::abi::call<void>(kFnByamlIterCtor, byamlIter);
    callAssureTermination(itemNameStr);
    botw::abi::call<void>(kFnActorInfoGetIter, readGlobalPtr(kActorInfoDataPtrAddr), byamlIter,
                          readGuestPtr(itemNameStr), 1u);

    u8 canUse = 0u;
    if (u8* playerMgr = readGlobalPtr(kPlayerMgrPtrAddr); playerMgr != nullptr) {
        if (u8* player = botw::abi::call<u8*>(kFnGetPlayer, playerMgr); player != nullptr) {
            const u32 flagRes = botw::abi::call<u32>(kFnPlayerFlag3384, player);
            canUse = static_cast<u8>((flagRes ^ 1u) & 0xffu);
        }
    }

    callLayoutSetFrame(self, readGlobalF32(kFrame6F32Addr));

    u8 canEquip = 0u;
    if (botw::abi::call<u32>(kFnPouchCheckEquip, readGlobalPtr(kPouchMgrPtrAddr)) != 0u &&
        canUse != 0u && botw::abi::call<u32>(kFnCheckByamlEquipable, self, byamlIter) != 0u) {
        canEquip = 1u;
    }

    const u8 isUnequip = hasActorTag(byamlIter, kTagEquipUnequip) ? 1u : 0u;

    writeU32(offsetPtr(self, 0x1bc4), 0x5du);
    writeU32(offsetPtr(self, 0x1bc8), 0x5bu);

    u32 blocked = 0u;
    if (isUnequip != 0u) {
        blocked = botw::abi::call<u32>(kFnGetFlag861c, 0u);
    } else {
        blocked = botw::abi::call<u32>(kFnGetFlagadfc, 0u);
    }
    botw::abi::call<void>(kFnMsgStringCtor, msgText);

    if (hasActorTag(byamlIter, kTagSpecialEquip)) {
        lookupMessageByLiteral(kStrLabel6, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 6u);
    } else if (isUnequip != 0u) {
        lookupMessageByLiteral(kStrLabel5, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 5u);
    } else {
        lookupMessageByLiteral(kStrLabel4, msgText);
        writeU32(offsetPtr(self, 0x1bcc), 4u);
    }

    initFixedSafeString6(midKey, kStrMidKey);
    initFixedSafeString6(cancelKey, kStrCancelKey);

    setPaneTextIfPresent(self, 0x1b94, kStrBtnPane, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), midKey,
                          msgText);
    setPaneTextIfPresent(self, 0x1b90, kStrBtnPane, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), cancelKey,
                          msgText);
    setPaneTextIfPresent(self, 0x1b8c, kStrBtnPane, msgText);

    if (readGuestPtr(offsetPtr(self, 0x1ba8)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bac)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb0)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb4)) != nullptr) {
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb4)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x64u, 1u);
        const u32 btn2Disabled = (canEquip != 0u && blocked == 0u) ? 0u : 1u;
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x124u, btn2Disabled);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x64u, 1u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x124u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x64u, 1u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x124u, 0u);
    }
#else
    (void)self;
    (void)itemNameStr;
#endif
}

void setupPouchEquipTwoBtnPopupB_0303339c(u8* self, u8* itemNameStr) {
#if BOTW_GUEST_LAYOUT
    detail_ksysUnit03038740::setupTwoBtnEquipPopupImpl(
        self, itemNameStr, detail_ksysUnit03038740::kTwoBtnPopupBStrings);
#else
    (void)self;
    (void)itemNameStr;
#endif
}

void setupPouchFoodActionPopup_03035024(u8* self, u8* itemNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03038740;

    constexpr u32 kStrSpecialFoodKey = 0x10256eb4u;
    constexpr u32 kStrCancelKey = 0x10256ebcu;
    constexpr u32 kStrEatKey = 0x10256ec4u;
    constexpr u32 kStrHoldKey = 0x10256eccu;
    constexpr u32 kStrBtnPane = 0x10256ed4u;
    constexpr u32 kStrSpecialItemName = 0x10256ee0u;

    botw::GuestLocal<std::array<u8, 8>> byamlIterBuf;
    u8* byamlIter = byamlIterBuf.ptr()->data();

    botw::abi::call<void>(kFnByamlIterCtor, byamlIter);
    callAssureTermination(itemNameStr);
    botw::abi::call<void>(kFnActorInfoGetIter, readGlobalPtr(kActorInfoDataPtrAddr), byamlIter,
                          readGuestPtr(itemNameStr), 1u);

    const u32 itemType = botw::abi::call<u32>(kFnClassifyPouchItem, itemNameStr, byamlIter);

    u8 canUse = 0u;
    u8 canEatOrHold = 0u;
    if (u8* playerMgr = readGlobalPtr(kPlayerMgrPtrAddr); playerMgr != nullptr) {
        if (u8* player = botw::abi::call<u8*>(kFnGetPlayer, playerMgr); player != nullptr) {
            const u32 flagRes = botw::abi::call<u32>(kFnPlayerFlag3e0c, player);
            canUse = static_cast<u8>((flagRes ^ 1u) & 0xffu);
            canEatOrHold = 1u;
            if (itemType < 4u) {
                const u32 flags = readU32(offsetPtr(player, 0x8e8));
                canEatOrHold = static_cast<u8>((((flags >> 2u) & 1u) ^ 1u) & 0xffu);
            }
        }
    }

    if (readGuestPtr(offsetPtr(self, 0x1ba0)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1ba4)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1b9c)) != nullptr) {
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba0)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba4)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1b9c)), 0x64u, 0u);
    }

    const u32 validIter = botw::abi::call<u32>(kFnByamlIterIsValid, byamlIter);
    const f32 frame5 = readGlobalF32(kFrame5F32Addr);
    const bool isSpecialFood =
        validIter != 0u &&
        botw::abi::call<u32>(kFnActorInfoHasTag, readGlobalPtr(kActorInfoDataPtrAddr), byamlIter,
                             kTagSpecialFood) != 0u;

    if (isSpecialFood) {
        setupTwoBtnFoodBranch(self, frame5, kStrSpecialFoodKey, canEatOrHold);
        return;
    }

    if (static_cast<s32>(itemType) >= 4 || itemType == 2u) {
        setupTwoBtnFoodBranch(self, frame5, kStrEatKey, canEatOrHold);
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> msgTextBuf;
    botw::GuestLocal<std::array<u8, 20>> key1Buf;
    botw::GuestLocal<std::array<u8, 20>> key2Buf;
    botw::GuestLocal<std::array<u8, 20>> key3Buf;

    u8* msgText = msgTextBuf.ptr()->data();
    u8* key1 = key1Buf.ptr()->data();
    u8* key2 = key2Buf.ptr()->data();
    u8* key3 = key3Buf.ptr()->data();

    callLayoutSetFrame(self, readGlobalF32(kFrame6F32Addr));
    writeU32(offsetPtr(self, 0x1bc4), 0x5du);
    writeU32(offsetPtr(self, 0x1bc8), 0x5bu);

    u32 blockedEat = botw::abi::call<u32>(kFnGetFlag7824, 0u);
    u8 holdBlocked = 1u;
    if (botw::abi::call<u32>(kFnGetFlagad6c, 0u) == 0u &&
        botw::abi::call<u32>(kFnCheckSystemBlocked) == 0u) {
        holdBlocked = 0u;
    }

    const u8 hasNoHoldTag = hasActorTag(byamlIter, kTagNoHold) ? 1u : 0u;

    if (botw::abi::call<u32>(kFnCheckSpecialContext) != 0u) {
        botw::GuestLocal<std::array<u8, 8>> cmpStrBuf;
        u8* cmpStr = cmpStrBuf.ptr()->data();
        initSafeString(cmpStr, kStrSpecialItemName);
        if (safeStringsEqual(itemNameStr, cmpStr)) {
            blockedEat = 1u;
            holdBlocked = 1u;
        } else if (itemType == 0u) {
            blockedEat = 1u;
        }
    }
    botw::abi::call<void>(kFnMsgStringCtor, msgText);

    initFixedSafeString6(key1, kStrEatKey);
    initFixedSafeString6(key2, kStrHoldKey);
    initFixedSafeString6(key3, kStrCancelKey);

    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), key1,
                          msgText);
    setPaneTextIfPresent(self, 0x1b94, kStrBtnPane, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), key2,
                          msgText);
    setPaneTextIfPresent(self, 0x1b90, kStrBtnPane, msgText);
    botw::abi::call<void>(kFnLookupMessageText, botw::guest_to_host<u8>(kMsgArchiveAddr), key3,
                          msgText);
    setPaneTextIfPresent(self, 0x1b8c, kStrBtnPane, msgText);

    if (readGuestPtr(offsetPtr(self, 0x1ba8)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bac)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb0)) != nullptr &&
        readGuestPtr(offsetPtr(self, 0x1bb4)) != nullptr) {
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb4)), 0x64u, 0u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x64u, 1u);
        const u32 btn2Disabled = (canEatOrHold != 0u && blockedEat == 0u) ? 0u : 1u;
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bb0)), 0x124u, btn2Disabled);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x64u, 1u);
        const u32 btn1Disabled =
            (canUse != 0u && (holdBlocked | hasNoHoldTag) == 0u && canEatOrHold != 0u) ? 0u : 1u;
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1bac)), 0x124u, btn1Disabled);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x64u, 1u);
        callButtonVfn(readGuestPtr(offsetPtr(self, 0x1ba8)), 0x124u, 0u);
    }
#else
    (void)self;
    (void)itemNameStr;
#endif
}

BOTW_EXPORT(0x0303236c, &setupPouchEquipDropPopup_0303236c);
BOTW_EXPORT(0x030329bc, &setupPouchEquipTwoBtnPopupA_030329bc);
BOTW_EXPORT(0x03032e1c, &setupPouchEquipThreeBtnPopup_03032e1c);
BOTW_EXPORT(0x0303339c, &setupPouchEquipTwoBtnPopupB_0303339c);
BOTW_EXPORT(0x03035024, &setupPouchFoodActionPopup_03035024);

} // namespace ksys
