#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace detail_02ec1720 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kEmptyArmorKeyAddr = 0x1021b71cu;
constexpr u32 kRecordKeyCookConsumeAddr = 0x1021b7b4u;

constexpr u32 kArmorEquipMgrGlobalAddr = 0x10463708u;
constexpr u32 kActorInfoMgrGlobalAddr = 0x1046ca84u;
constexpr u32 kRecordMgrGlobalAddr = 0x1046fefcu;

constexpr u32 kProfileStr0Addr = 0x1052c200u;
constexpr u32 kProfileStr1Addr = 0x1052c208u;
constexpr u32 kProfileStr2Addr = 0x1052c210u;
constexpr u32 kProfileStr3Addr = 0x1052c218u;
constexpr u32 kProfileStr4Addr = 0x1052c220u;
constexpr u32 kProfileStr5Addr = 0x1052c228u;
constexpr u32 kProfileStr6Addr = 0x1052c230u;
constexpr u32 kProfileStr7Addr = 0x1052c238u;
constexpr u32 kProfileStr8Addr = 0x1052c240u;
constexpr u32 kProfileStr9Addr = 0x1052c248u;
constexpr u32 kProfileStr10Addr = 0x1052c250u;

constexpr u32 kUnequipArmorSlotAddr = 0x02a164c4u;

constexpr u32 kResolveItemNameAddr = 0x02eae904u;
constexpr u32 kRebuildCategoryHeadsAddr = 0x02eb2884u;
constexpr u32 kRebuildTabDataAddr = 0x02eb3460u;
constexpr u32 kEraseItemNodeAddr = 0x02eb6220u;

constexpr u32 kFindActorInfoEntryAddr = 0x0310e564u;
constexpr u32 kActorInfoHasTagAddr = 0x0310e678u;
constexpr u32 kActorInfoGetBoolAddr = 0x0310e844u;
constexpr u32 kResolveEntryInfoAddr = 0x0310f0f8u;
constexpr u32 kResolveEntryByNameAddr = 0x0310f1a0u;
constexpr u32 kNotifyRecordAddr = 0x034de3d0u;
constexpr u32 kInitByamlIterAddr = 0x0396bd98u;
constexpr u32 kCopyByamlIterAddr = 0x0396bf1cu;
constexpr u32 kByamlIterIsValidAddr = 0x0396bf60u;

constexpr u32 kTagHashSpecialType2 = 0x19f6c13au;
constexpr u32 kTagHashCookA = 0x30a3552eu;
constexpr u32 kTagHashKeyItem = 0x4850af43u;
constexpr u32 kTagHashCookB = 0x812ee444u;
constexpr u32 kTagHashStackable = 0x9b44906fu;
constexpr u32 kTagHashCategory10 = 0xf535e420u;

constexpr u32 kMaxBoundedStringLen = 0x80001u;
constexpr s32 kRecipeEntryCount = 3;
constexpr s32 kRecipeEntryStride = 0x50;
constexpr s32 kRecipeCountOffset = 0x4c;

constexpr s32 kCategoryHeadsOff = 0x37cec;

struct ProfileTypeEntry {
    u32 strAddr;
    s32 result;
};

constexpr std::array<ProfileTypeEntry, 9> kItemTypeProfiles = {{
    {kProfileStr0Addr, 0},
    {kProfileStr1Addr, 0},
    {kProfileStr2Addr, 0},
    {kProfileStr3Addr, 1},
    {kProfileStr4Addr, 3},
    {kProfileStr5Addr, 4},
    {kProfileStr6Addr, 5},
    {kProfileStr7Addr, 6},
    {kProfileStr10Addr, 9},
}};

constexpr std::array<ProfileTypeEntry, 8> kItemCategoryProfiles = {{
    {kProfileStr0Addr, 0},
    {kProfileStr1Addr, 1},
    {kProfileStr2Addr, 2},
    {kProfileStr3Addr, 3},
    {kProfileStr4Addr, 4},
    {kProfileStr5Addr, 5},
    {kProfileStr6Addr, 6},
    {kProfileStr7Addr, 7},
}};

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

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<botw::be<s32>*>(ptr) = val; }

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return guestPtr(botw::abi::call<u32>(target, std::forward<Args>(args)...));
}

template <typename Ret, typename... Args> inline Ret vcallAt(u8* vtbl, u32 offset, Args&&... args) {
    return botw::abi::call<Ret>(readU32(ptrAdd(vtbl, static_cast<s32>(offset))),
                                std::forward<Args>(args)...);
}

inline s32 wrappingAdd(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) + static_cast<u32>(rhs));
}

inline s32 wrappingSub(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) - static_cast<u32>(rhs));
}

inline s32 wrappingNeg(s32 value) { return static_cast<s32>(0u - static_cast<u32>(value)); }

inline s32 wrappingMul(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) * static_cast<u32>(rhs));
}

inline s32 convertFloatToS32Trunc(f32 value) {
    if (std::isnan(value)) {
        return std::numeric_limits<s32>::min();
    }
    const f64 widened = static_cast<f64>(value);
    if (widened >= 2147483647.0) {
        return std::numeric_limits<s32>::max();
    }
    if (widened <= -2147483648.0) {
        return std::numeric_limits<s32>::min();
    }
    return static_cast<s32>(widened);
}

inline void initSafeString(u8* dst, u32 strAddr) {
    writeU32(ptrAdd(dst, 0x00), strAddr);
    writeU32(ptrAdd(dst, 0x04), kSafeStringVtblAddr);
}

inline void assureTermination(u8* safeStr) {
    vcallAt<void>(readPtr(ptrAdd(safeStr, 0x04)), 0x1cu, safeStr);
}

inline bool safeStrEquals(u8* lhs, u8* rhs, u8 nul) {
    assureTermination(lhs);
    assureTermination(lhs);
    const u8* lhsData = readPtr(lhs);
    assureTermination(rhs);
    const u8* rhsData = readPtr(rhs);
    if (lhsData == rhsData) {
        return true;
    }
    for (u32 idx = 0; idx < kMaxBoundedStringLen; ++idx) {
        const u8 chL = readU8(lhsData);
        const u8 chR = readU8(rhsData);
        if (chL != chR) {
            return false;
        }
        if (chL == nul) {
            return true;
        }
        lhsData = ptrAddConst(lhsData, 1);
        rhsData = ptrAddConst(rhsData, 1);
    }
    return false;
}

inline void notifyRecordKey(u32 keyAddr, u8* itemNameStr) {
    botw::GuestLocal<std::array<u8, 0x08>> keyStr;
    initSafeString(keyStr.ptr()->data(), keyAddr);
    callVoid(kNotifyRecordAddr, readGuestPtr(kRecordMgrGlobalAddr), keyStr.ptr()->data(),
             itemNameStr);
}

inline u8* nextListNode(u8* itemList, u8* node) {
    const u32 linkOff = readU32(ptrAdd(itemList, 0x0c));
    const u32 nextLink = readU32(guestPtr(guestAddrOf(node) + linkOff + 4u));
    if (nextLink == guestAddrOf(itemList)) {
        return nullptr;
    }
    return guestPtr(nextLink - linkOff);
}

inline s32 getWeaponModifierBonus(u8* modifier) {
    if (modifier == nullptr) {
        return 0;
    }
    return (readU32(ptrAdd(modifier, 0x00)) & 2u) != 0u ? readS32(ptrAdd(modifier, 0x04)) : 0;
}

inline void consumeStackableCount(u8* node, s32* remaining) {
    const s32 nodeCount = readS32(ptrAdd(node, 0x10));
    const s32 rem = *remaining;
    const s32 diff = wrappingSub(nodeCount, rem);
    if (diff < 0) {
        *remaining = wrappingNeg(diff);
    } else {
        *remaining = wrappingSub(rem, nodeCount);
    }
    writeS32(ptrAdd(node, 0x10), diff);
}

inline void unequipArmorType(u32 slot) {
    botw::GuestLocal<std::array<u8, 0x08>> emptyKey;
    initSafeString(emptyKey.ptr()->data(), kEmptyArmorKeyAddr);
    callVoid(kUnequipArmorSlotAddr, readGuestPtr(kArmorEquipMgrGlobalAddr), slot,
             emptyKey.ptr()->data());
}

#endif

} // namespace detail_02ec1720

namespace uking {

s32 classifyPouchItemType_02eae914(u8* name, u8* iter) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ec1720;

    botw::GuestLocal<std::array<u8, 0x08>> resolvedName;
    initSafeString(resolvedName.ptr()->data(), kNullCharAddr);
    callVoid(kResolveItemNameAddr, resolvedName.ptr()->data(), name, iter);

    botw::GuestLocal<std::array<u8, 0x08>> entryIter;
    callVoid(kInitByamlIterAddr, entryIter.ptr()->data());

    bool foundViaIter = false;
    if (iter != nullptr && callS32(kByamlIterIsValidAddr, iter) != 0) {
        const u8 nul = readGuestU8(kNullCharAddr);
        if (safeStrEquals(resolvedName.ptr()->data(), name, nul)) {
            callVoid(kCopyByamlIterAddr, entryIter.ptr()->data(), iter);
            foundViaIter = true;
        }
    }

    if (!foundViaIter) {
        assureTermination(resolvedName.ptr()->data());
        if (callS32(kFindActorInfoEntryAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                    entryIter.ptr()->data(), readPtr(resolvedName.ptr()->data()), 1u) == 0) {
            return -1;
        }
    }

    if (callS32(kActorInfoHasTagAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                entryIter.ptr()->data(), kTagHashSpecialType2) != 0) {
        return 2;
    }

    botw::GuestLocal<std::array<u8, 0x04>> profilePtrSlot;
    if (callS32(kResolveEntryInfoAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                profilePtrSlot.ptr()->data(), entryIter.ptr()->data()) == 0) {
        return -1;
    }

    botw::GuestLocal<std::array<u8, 0x08>> profileStr;
    initSafeString(profileStr.ptr()->data(), readU32(profilePtrSlot.ptr()->data()));
    assureTermination(profileStr.ptr()->data());

    const u8 nul = readGuestU8(kNullCharAddr);
    for (const auto& entry : kItemTypeProfiles) {
        if (safeStrEquals(profileStr.ptr()->data(), guestPtr(entry.strAddr), nul)) {
            return entry.result;
        }
    }

    if (callS32(kActorInfoHasTagAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                entryIter.ptr()->data(), kTagHashCookA) != 0 ||
        callS32(kActorInfoHasTagAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                entryIter.ptr()->data(), kTagHashCookB) != 0) {
        return 8;
    }

    if (callS32(kActorInfoHasTagAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                entryIter.ptr()->data(), kTagHashKeyItem) != 0) {
        return 9;
    }

    return 7;
#else
    (void)name;
    (void)iter;
    return -1;
#endif
}

s32 classifyPouchItemCategory_02eb02f4(u8* name) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ec1720;

    assureTermination(name);
    botw::GuestLocal<std::array<u8, 0x04>> profilePtrSlot;
    if (callS32(kResolveEntryByNameAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                profilePtrSlot.ptr()->data(), readPtr(name)) == 0) {
        return -1;
    }

    botw::GuestLocal<std::array<u8, 0x08>> profileStr;
    initSafeString(profileStr.ptr()->data(), readU32(profilePtrSlot.ptr()->data()));
    assureTermination(profileStr.ptr()->data());

    const u8 nul = readGuestU8(kNullCharAddr);
    for (const auto& entry : kItemCategoryProfiles) {
        if (safeStrEquals(profileStr.ptr()->data(), guestPtr(entry.strAddr), nul)) {
            return entry.result;
        }
    }

    if (!safeStrEquals(profileStr.ptr()->data(), guestPtr(kProfileStr8Addr), nul) &&
        !safeStrEquals(profileStr.ptr()->data(), guestPtr(kProfileStr9Addr), nul)) {
        return 8;
    }

    botw::GuestLocal<std::array<u8, 0x08>> entryIter;
    callVoid(kInitByamlIterAddr, entryIter.ptr()->data());
    assureTermination(name);
    if (callS32(kFindActorInfoEntryAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                entryIter.ptr()->data(), readPtr(name), 1u) != 0) {
        if (callS32(kActorInfoHasTagAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                    entryIter.ptr()->data(), kTagHashCategory10) != 0) {
            return 10;
        }
        if (callS32(kActorInfoHasTagAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                    entryIter.ptr()->data(), kTagHashKeyItem) != 0) {
            return 9;
        }
    }

    return 8;
#else
    (void)name;
    return -1;
#endif
}

u32 removeCookIngredients_02ebbb5c(u8* self, u8* itemList, u8* recipe, s32 count,
                                   u8* preferredNode) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ec1720;

    u8* curNode = nullptr;
    for (s32 cat = 1; cat < 6; ++cat) {
        if (cat == 2) {
            continue;
        }
        u8* const slotPtr = readPtr(ptrAdd(self, kCategoryHeadsOff + cat * 4));
        if (slotPtr != nullptr && readPtr(slotPtr) != nullptr) {
            curNode = readPtr(slotPtr);
            break;
        }
    }

    std::array<s32, kRecipeEntryCount> remaining = {{
        wrappingMul(readS32(ptrAdd(recipe, kRecipeCountOffset)), count),
        wrappingMul(readS32(ptrAdd(recipe, kRecipeEntryStride + kRecipeCountOffset)), count),
        wrappingMul(readS32(ptrAdd(recipe, kRecipeEntryStride * 2 + kRecipeCountOffset)), count),
    }};

    u8* pendingErase = nullptr;
    if (curNode != nullptr) {
        const u8 nul = readGuestU8(kNullCharAddr);

        while (curNode != nullptr) {
            if (pendingErase != nullptr) {
                notifyRecordKey(kRecordKeyCookConsumeAddr, ptrAdd(pendingErase, 0x18));
                callVoid(kEraseItemNodeAddr, self, itemList, pendingErase);
                pendingErase = nullptr;
            }

            if (remaining[0] <= 0 && remaining[1] <= 0 && remaining[2] <= 0) {
                break;
            }

            const s32 nodeType = readS32(ptrAdd(curNode, 0x08));
            if (nodeType == 2 || nodeType >= 4) {
                u8* const nodeName = ptrAdd(curNode, 0x18);
                for (s32 idx = 0; idx < kRecipeEntryCount; ++idx) {
                    if (remaining[static_cast<u32>(idx)] <= 0) {
                        continue;
                    }
                    u8* const recipeName = ptrAdd(recipe, idx * kRecipeEntryStride);
                    if (!safeStrEquals(recipeName, nodeName, nul)) {
                        continue;
                    }

                    assureTermination(nodeName);
                    const bool isStackable =
                        callS32(kActorInfoGetBoolAddr, readGuestPtr(kActorInfoMgrGlobalAddr),
                                readPtr(nodeName), kTagHashStackable) != 0;
                    if (isStackable) {
                        consumeStackableCount(curNode, &remaining[static_cast<u32>(idx)]);
                        if (readS32(ptrAdd(curNode, 0x10)) <= 0) {
                            pendingErase = curNode;
                        }
                        break;
                    }

                    if (preferredNode != nullptr) {
                        if (idx == 0 && preferredNode == curNode) {
                            remaining[0] = wrappingSub(remaining[0], 1);
                            pendingErase = curNode;
                            break;
                        }
                    } else {
                        remaining[static_cast<u32>(idx)] =
                            wrappingSub(remaining[static_cast<u32>(idx)], 1);
                        pendingErase = curNode;
                        break;
                    }
                }
            }

            curNode = nextListNode(itemList, curNode);
        }

        if (pendingErase != nullptr) {
            notifyRecordKey(kRecordKeyCookConsumeAddr, ptrAdd(pendingErase, 0x18));
            callVoid(kEraseItemNodeAddr, self, itemList, pendingErase);
        }
    }

    callVoid(kRebuildCategoryHeadsAddr, self, itemList);
    callVoid(kRebuildTabDataAddr, self, itemList);
    return 1u;
#else
    (void)self;
    (void)itemList;
    (void)recipe;
    (void)count;
    (void)preferredNode;
    return 1u;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02eae914, &uking::classifyPouchItemType_02eae914);
BOTW_EXPORT(0x02eb02f4, &uking::classifyPouchItemCategory_02eb02f4);
BOTW_EXPORT(0x02ebbb5c, &uking::removeCookIngredients_02ebbb5c);
