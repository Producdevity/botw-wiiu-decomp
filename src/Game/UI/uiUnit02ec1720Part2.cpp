// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace uking {

namespace detail_uiUnit02ec1720Part2 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kActorInfoDataPtrAddr = 0x1046ca84u;
constexpr u32 kActorHasTagAddr = 0x0310e844u;
constexpr u32 kClassifyPouchItemTypeAddr = 0x02eae914u;
constexpr u32 kResolveItemAliasAddr = 0x02eae904u;
constexpr u32 kCountPouchItemAddr = 0x02eaf158u;
constexpr u32 kRefreshTabsAddr = 0x02eb2884u;
constexpr u32 kRefreshEquippedAddr = 0x02eb3460u;

constexpr u32 kTagStackable = 0x9b44906fu;
constexpr u32 kTagIgnored = 0x17919f47u;

constexpr u32 kKorokSeedNameAddr = 0x1052c260u;
constexpr u32 kSpiritOrbNameAddr = 0x1052c268u;
constexpr u32 kChampionUrboNameAddr = 0x1052c278u;
constexpr u32 kChampionMiphaNameAddr = 0x1052c280u;
constexpr u32 kChampionRevaliNameAddr = 0x1052c288u;
constexpr u32 kChampionDarukNameAddr = 0x1052c290u;
constexpr u32 kChampionUrboPlusNameAddr = 0x1052c298u;
constexpr u32 kChampionMiphaPlusNameAddr = 0x1052c2a0u;
constexpr u32 kChampionRevaliPlusNameAddr = 0x1052c2a8u;
constexpr u32 kChampionDarukPlusNameAddr = 0x1052c2b0u;

constexpr u32 kMaxStringCompareLen = 0x80001u;

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

void writeSafeStringRef(u32 strObjAddr, u32 cstrAddr) {
    writeGuestU32(strObjAddr + 0x00u, cstrAddr);
    writeGuestU32(strObjAddr + 0x04u, kSafeStringVtable);
}

void assureSafeStringTermination(u32 strObjAddr) {
    const u32 vtable = readGuestU32(strObjAddr + 0x04u);
    const u32 fn = readGuestU32(vtable + 0x1cu);
    botw::abi::call<void>(fn, toHostPtr(strObjAddr));
}

bool safeStringEquals(u32 lhsAddr, u32 rhsAddr) {
    assureSafeStringTermination(lhsAddr);
    assureSafeStringTermination(lhsAddr);
    const u32 lhsCStrFirst = readGuestU32(lhsAddr);
    assureSafeStringTermination(rhsAddr);
    const u32 rhsCStr = readGuestU32(rhsAddr);
    if (lhsCStrFirst == rhsCStr) {
        return true;
    }
    const u8 nulByte = readGuestU8(kNullCharAddr);
    u32 lhsCursor = readGuestU32(lhsAddr);
    u32 rhsCursor = rhsCStr;
    for (u32 remaining = kMaxStringCompareLen; remaining != 0u; --remaining) {
        const u8 lhsCh = readGuestU8(lhsCursor);
        const u8 rhsCh = readGuestU8(rhsCursor);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nulByte) {
            return true;
        }
        ++lhsCursor;
        ++rhsCursor;
    }
    return false;
}

bool actorHasTag(u32 strObjAddr, u32 tagHash) {
    assureSafeStringTermination(strObjAddr);
    return botw::abi::call<u32>(kActorHasTagAddr, toHostPtr(readGuestU32(kActorInfoDataPtrAddr)),
                                toHostPtr(readGuestU32(strObjAddr)), tagHash) != 0u;
}

u32 nextListNode(u32 nodeAddr, u32 listHeadAddr) {
    const u32 nodeOffset = readGuestU32(listHeadAddr + 0x0cu);
    const u32 nextLink = readGuestU32(nodeAddr + nodeOffset + 0x04u);
    if (nextLink == listHeadAddr) {
        return 0u;
    }
    return nextLink - nodeOffset;
}

#endif // BOTW_GUEST_LAYOUT

} // namespace detail_uiUnit02ec1720Part2

s32 countPouchItem_02eaf158(u8* self, u8* itemName, u32 includeEquipped) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02ec1720Part2;

    const u32 selfAddr = toGuestAddr(self);
    const u32 itemNameAddr = toGuestAddr(itemName);

    const u32 itemType =
        botw::abi::call<u32>(kClassifyPouchItemTypeAddr, toHostPtr(itemNameAddr), 0u);
    if (itemType > 9u) {
        return 0;
    }

    const u32 listHeadAddr = selfAddr + 0x4cu;
    botw::GuestLocal<std::array<u8, 0x10>> localStr{};
    const u32 resolvedStrAddr = toGuestAddr(localStr.ptr()->data());
    writeSafeStringRef(resolvedStrAddr, kNullCharAddr);
    botw::abi::call<void>(kResolveItemAliasAddr, toHostPtr(resolvedStrAddr),
                          toHostPtr(itemNameAddr), 0u);

    const u32 headsBase = selfAddr + 0x37cecu;
    u32 headSlotOffset = 0u;
    if (itemType == 0u) {
        headSlotOffset = 0x00u;
    } else if (itemType == 3u) {
        headSlotOffset = 0x08u;
    } else if (itemType == 1u || itemType == 2u) {
        headSlotOffset = 0x04u;
    } else if (itemType == 8u) {
        headSlotOffset = 0x14u;
    } else if (itemType == 9u) {
        headSlotOffset = 0x18u;
    } else if (static_cast<s32>(itemType) < 7) {
        headSlotOffset = 0x0cu;
    } else {
        headSlotOffset = 0x10u;
    }

    const u32 slotPtrAddr = headsBase + headSlotOffset;
    if (readGuestU32(slotPtrAddr) == 0u) {
        return 0;
    }
    if (readGuestU32(readGuestU32(slotPtrAddr)) == 0u) {
        return 0;
    }
    u32 nodeAddr = readGuestU32(readGuestU32(slotPtrAddr));

    if (itemType == 2u) {
        while (nodeAddr != 0u) {
            const s32 nodeType = readGuestS32(nodeAddr + 0x08u);
            if (nodeType >= 2) {
                if (nodeType > 2) {
                    return 0;
                }
                break;
            }
            nodeAddr = nextListNode(nodeAddr, listHeadAddr);
        }
    }

    const bool isStackable = actorHasTag(resolvedStrAddr, kTagStackable);
    if (!isStackable) {
        s32 count = 0;
        while (nodeAddr != 0u) {
            if (safeStringEquals(resolvedStrAddr, nodeAddr + 0x18u)) {
                if (readGuestU8(nodeAddr + 0x15u) != 0u &&
                    (includeEquipped != 0u || readGuestU8(nodeAddr + 0x14u) == 0u)) {
                    ++count;
                }
            }
            nodeAddr = nextListNode(nodeAddr, listHeadAddr);
        }
        return count;
    }

    while (nodeAddr != 0u) {
        if (safeStringEquals(resolvedStrAddr, nodeAddr + 0x18u)) {
            return readGuestS32(nodeAddr + 0x10u);
        }
        nodeAddr = nextListNode(nodeAddr, listHeadAddr);
    }
    return 0;
#else
    (void)self;
    (void)itemName;
    (void)includeEquipped;
    return 0;
#endif
}

void addPouchItem_02eb3df0(u8* self, u8* itemName, s32 itemType, u8* listHead, s32 value,
                           u32 equipped, u8* modifierData, u32 isFromSave) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02ec1720Part2;

    const u32 selfAddr = toGuestAddr(self);
    const u32 itemNameAddr = toGuestAddr(itemName);
    const u32 listHeadAddr = toGuestAddr(listHead);
    const u32 modifierDataAddr = toGuestAddr(modifierData);

    if (actorHasTag(itemNameAddr, kTagIgnored)) {
        return;
    }

    const u32 headsBase = selfAddr + 0x37cecu;

    if (itemType == 9) {
        if (!actorHasTag(itemNameAddr, kTagStackable)) {
            u32 nodeAddr = 0u;
            const u32 keySlotAddr = headsBase + 0x18u;
            if (readGuestU32(keySlotAddr) != 0u && readGuestU32(readGuestU32(keySlotAddr)) != 0u) {
                nodeAddr = readGuestU32(readGuestU32(keySlotAddr));
            }
            while (nodeAddr != 0u && readGuestS32(nodeAddr + 0x08u) == 9) {
                if (readGuestU8(nodeAddr + 0x15u) != 0u &&
                    safeStringEquals(nodeAddr + 0x18u, itemNameAddr)) {
                    return;
                }
                nodeAddr = nextListNode(nodeAddr, listHeadAddr);
            }
        }
    } else if (itemType == 0 && botw::abi::call<u32>(0x03084748u, toHostPtr(itemNameAddr)) != 0u) {
        u32 nodeAddr = 0u;
        if (readGuestU32(headsBase) != 0u && readGuestU32(readGuestU32(headsBase)) != 0u) {
            nodeAddr = readGuestU32(readGuestU32(headsBase));
        }
        while (nodeAddr != 0u && readGuestS32(nodeAddr + 0x08u) == 0) {
            if (readGuestU8(nodeAddr + 0x15u) != 0u &&
                safeStringEquals(nodeAddr + 0x18u, itemNameAddr)) {
                const f32 rechargeTimer = botw::abi::call<f32>(0x02e1a1c0u, 0u);
                const f32 zeroThreshold = readGuestF32(0x1021b680u);
                if (rechargeTimer > zeroThreshold) {
                    writeGuestU8(nodeAddr + 0x14u, 0u);
                    writeGuestU32(nodeAddr + 0x10u, 0u);
                    nodeAddr = 0u;
                } else if (readGuestS32(nodeAddr + 0x10u) <= 0) {
                    writeGuestU32(nodeAddr + 0x10u, static_cast<u32>(value));
                    if (value <= 0) {
                        nodeAddr = 0u;
                    }
                }
                const u8 nulByte = readGuestU8(kNullCharAddr);
                writeGuestU32(headsBase + 0x1acu, nodeAddr);
                writeGuestU8(headsBase + 0x230u, 0u);
                writeGuestU32(headsBase + 0x228u, 0xffffffffu);
                writeGuestU8(headsBase + 0x231u, 0u);
                writeGuestU32(headsBase + 0x22cu, 0u);
                writeGuestU32(headsBase + 0x224u, 0xffffffffu);
                writeGuestU8(readGuestU32(headsBase + 0x234u), nulByte);
                writeGuestU32(headsBase + 0x280u, 0u);
                writeGuestU32(headsBase + 0x284u, 0u);
                writeGuestU32(headsBase + 0x288u, 0u);
                writeGuestU32(headsBase + 0x28cu, readGuestU32(0x1052c528u));
                writeGuestU32(headsBase + 0x290u, readGuestU32(0x1052c52cu));
                return;
            }
            nodeAddr = nextListNode(nodeAddr, listHeadAddr);
        }
    }

    if (itemType != -1) {
        botw::abi::call<void>(0x02eb0a70u, toHostPtr(selfAddr), itemType, toHostPtr(itemNameAddr),
                              toHostPtr(listHeadAddr), value, equipped, toHostPtr(modifierDataAddr),
                              isFromSave);
        botw::abi::call<void>(0x02eb3d38u, toHostPtr(selfAddr), 1u);
        botw::abi::call<void>(kRefreshTabsAddr, toHostPtr(selfAddr), toHostPtr(listHeadAddr));
        botw::abi::call<void>(kRefreshEquippedAddr, toHostPtr(selfAddr), toHostPtr(listHeadAddr));

        if (safeStringEquals(itemNameAddr, kKorokSeedNameAddr)) {
            const s32 total = botw::abi::call<s32>(kCountPouchItemAddr, toHostPtr(selfAddr),
                                                   toHostPtr(itemNameAddr), 1u);
            botw::abi::call<void>(0x02e19a14u, total, 0u);
        } else if (safeStringEquals(itemNameAddr, kSpiritOrbNameAddr)) {
            const s32 total = botw::abi::call<s32>(kCountPouchItemAddr, toHostPtr(selfAddr),
                                                   toHostPtr(itemNameAddr), 1u);
            botw::abi::call<void>(0x02e1860cu, total, 0u);
        }
    }

    botw::GuestLocal<std::array<u8, 0x10>> aliasBuf{};
    const u32 aliasStrAddr = toGuestAddr(aliasBuf.ptr()->data());
    writeSafeStringRef(aliasStrAddr, kNullCharAddr);
    botw::abi::call<void>(kResolveItemAliasAddr, toHostPtr(aliasStrAddr), toHostPtr(itemNameAddr),
                          0u);
    botw::abi::call<void>(0x02e1d570u, toHostPtr(aliasStrAddr), 1u, 0u);
    botw::abi::call<void>(0x02e1d57cu, toHostPtr(aliasStrAddr), 1u, 0u);
#else
    (void)self;
    (void)itemName;
    (void)itemType;
    (void)listHead;
    (void)value;
    (void)equipped;
    (void)modifierData;
    (void)isFromSave;
#endif
}

u8 isChampionAbilityEnabled_02ebdd4c(u8* self, u8* abilityName) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02ec1720Part2;

    const u32 selfAddr = toGuestAddr(self);
    const u32 nameAddr = toGuestAddr(abilityName);
    const u32 slotsBase = selfAddr + 0x37ef4u;

    if (safeStringEquals(nameAddr, kChampionUrboNameAddr) ||
        safeStringEquals(nameAddr, kChampionUrboPlusNameAddr)) {
        if (const u32 itemAddr = readGuestU32(slotsBase + 0x08u); itemAddr != 0u) {
            return readGuestU8(itemAddr + 0x14u);
        }
    }

    if (safeStringEquals(nameAddr, kChampionMiphaNameAddr) ||
        safeStringEquals(nameAddr, kChampionMiphaPlusNameAddr)) {
        if (const u32 itemAddr = readGuestU32(slotsBase + 0x00u); itemAddr != 0u) {
            return readGuestU8(itemAddr + 0x14u);
        }
    }

    if (safeStringEquals(nameAddr, kChampionRevaliNameAddr) ||
        safeStringEquals(nameAddr, kChampionRevaliPlusNameAddr)) {
        if (const u32 itemAddr = readGuestU32(slotsBase + 0x04u); itemAddr != 0u) {
            return readGuestU8(itemAddr + 0x14u);
        }
    }

    if (safeStringEquals(nameAddr, kChampionDarukNameAddr) ||
        safeStringEquals(nameAddr, kChampionDarukPlusNameAddr)) {
        if (const u32 itemAddr = readGuestU32(slotsBase + 0x0cu); itemAddr != 0u) {
            return readGuestU8(itemAddr + 0x14u);
        }
    }

    return 0u;
#else
    (void)self;
    (void)abilityName;
    return 0u;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02eaf158, &uking::countPouchItem_02eaf158);
BOTW_EXPORT(0x02eb3df0, &uking::addPouchItem_02eb3df0);
BOTW_EXPORT(0x02ebdd4c, &uking::isChampionAbilityEnabled_02ebdd4c);
