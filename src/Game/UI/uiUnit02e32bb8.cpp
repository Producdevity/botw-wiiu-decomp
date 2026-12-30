#include <array>
#include <cstdint>

#include "botw/abi.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_uiUnit02e32bb8 {

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kFixedSafeString32VtableAddr = 0x1021302cu;
constexpr u32 kFixedSafeString64VtableAAddr = 0x10213064u;
constexpr u32 kFixedSafeString64VtableBAddr = 0x10213094u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kActorInfoMgrPtrAddr = 0x1046ca84u;
constexpr u32 kHeapHolderPtrAddr = 0x10463f6cu;
constexpr u32 kActorFactoryPtrAddr = 0x1047c2b8u;
constexpr u32 kEmptyStringPtrAddr = 0x10549fecu;

constexpr u32 kTypeInfoInitFlagAddr = 0x10485cd8u;
constexpr u32 kTypeInfoStorageAddr = 0x10485cdcu;
constexpr u32 kTypeInfoValueAddr = 0x1021310cu;
constexpr u32 kActorParamVtableAddr = 0x1021311cu;

constexpr u32 kDefaultFloatZeroAddr = 0x102131d4u;
constexpr u32 kDefaultFloatOneAddr = 0x102131d8u;
constexpr u32 kDefaultPreviewScaleAddr = 0x102131e4u;

constexpr u32 kSuffixStrAddr = 0x10213220u;
constexpr u32 kFormatAppendSuffixAddr = 0x10213224u;
constexpr u32 kEquipCatHeadAddr = 0x10213250u;
constexpr u32 kEquipCatUpperAddr = 0x1021325cu;
constexpr u32 kEquipCatLowerAddr = 0x10213268u;
constexpr u32 kEquipCatSlot3Addr = 0x1021322cu;
constexpr u32 kEquipCatSlot4Addr = 0x10213238u;
constexpr u32 kEquipCatSlot5Addr = 0x10213244u;

constexpr u32 kUnequipPrefixAddr = 0x10213274u;
constexpr u32 kParamKeyFlag1Addr = 0x1021327cu;
constexpr u32 kParamKeyModeAddr = 0x10213280u;
constexpr u32 kUnequipShieldNameAddr = 0x10213284u;
constexpr u32 kParamKeyFlag0Addr = 0x10213298u;
constexpr u32 kWeaponCatBowAddr = 0x102132a4u;
constexpr u32 kUnequipWeaponNameAddr = 0x102132b0u;
constexpr u32 kUnequipBowNameAddr = 0x102132c8u;
constexpr u32 kWeaponCatShieldAddr = 0x102132dcu;

constexpr u32 kProfileSubArmorAddr = 0x102132ecu;
constexpr u32 kProfileSubWeaponAddr = 0x102132f4u;
constexpr u32 kSpecialItem1Addr = 0x102132fcu;
constexpr u32 kSpecialItem2Addr = 0x10213310u;
constexpr u32 kSubWeaponBowAddr = 0x10213324u;
constexpr u32 kSpecialItem0Addr = 0x10213338u;
constexpr u32 kSpecialItem3Addr = 0x1021334cu;
constexpr u32 kSpecialItem4Addr = 0x10213364u;
constexpr u32 kSpecialItem5Addr = 0x1021337cu;
constexpr u32 kSubWeaponSwordAddr = 0x1021338cu;
constexpr u32 kSubWeaponShieldAddr = 0x102133a4u;

constexpr u32 kMotionSkipNameAddr = 0x102133b8u;
constexpr u32 kBowAnimCheckNameAddr = 0x102133c0u;
constexpr u32 kWeaponSubTypeLswordAddr = 0x102133c4u;

constexpr u32 kSpecialPreviewItemAddr = 0x1021343cu;
constexpr u32 kSpecialPreviewProfileAddr = 0x1021344cu;

constexpr u32 kFnResolveEntryByNameAddr = 0x0310f1a0u;
constexpr u32 kFnGetArmorTagTypeAddr = 0x0310d91cu;
constexpr u32 kFnGetArmorTagFlagAddr = 0x0310d944u;
constexpr u32 kFnHasActorTagHashAddr = 0x0310e844u;
constexpr u32 kFnGetPrimaryLinkedActorStateAddr = 0x03290720u;
constexpr u32 kFnDispatchActorHandleCheckBAddr = 0x03290af8u;
constexpr u32 kFnDispatchActorHandleCheckAAddr = 0x03290868u;
constexpr u32 kFnGetModelPartNameAddr = 0x03290258u;
constexpr u32 kFnGetModelPartColorAddr = 0x032900c0u;
constexpr u32 kFnSetModelPartAddr = 0x0328fb78u;
constexpr u32 kFnFormatFixedSafeString32Addr = 0x02e33170u;
constexpr u32 kFnAssureTerminationBufAddr = 0x030b0fbcu;
constexpr u32 kFnSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kFnOsBlockMoveAddr = 0x04004fd0u;

constexpr u32 kFnInitActionHandleAddr = 0x0378dca0u;
constexpr u32 kFnDestroyActionHandleAddr = 0x0378da14u;
constexpr u32 kFnDispatchActorActionCAddr = 0x0294caa0u;
constexpr u32 kFnClearEquipSlotAddr = 0x0378c734u;
constexpr u32 kFnUnequipActorSlotAddr = 0x0200816cu;
constexpr u32 kFnSendPreviewEventAddr = 0x037d6ab8u;
constexpr u32 kFnIsEquipSlotValidAddr = 0x0378da88u;
constexpr u32 kFnAcquireActorLockAddr = 0x0378d87cu;
constexpr u32 kFnResolveActorHandleAddr = 0x0378d8dcu;
constexpr u32 kFnSetActorHandlePtrAddr = 0x031f9dc0u;
constexpr u32 kFnReleaseActorLockAddr = 0x030bb69cu;
constexpr u32 kFnGetActorNameStrAddr = 0x030e0578u;
constexpr u32 kFnGetActorSubTypeStrAddr = 0x030e04c8u;
constexpr u32 kFnDestroyActorHandleAddr = 0x031f9d70u;
constexpr u32 kFnInitActorParamMapAddr = 0x031f9818u;
constexpr u32 kFnAddActorParamEntryAddr = 0x031f9870u;
constexpr u32 kFnResolveActorAndDispatchAddr = 0x037b5e8cu;
constexpr u32 kFnGetCurrentAnimNameAddr = 0x0370e458u;
constexpr u32 kFnResetLinkedActorStateAddr = 0x02e32220u;

constexpr s32 kMaxSafeStringLen = 0x80000;

struct GuestSafeString {
    botw::be<u32> str_ptr;
    botw::be<u32> vtable_ptr;
};

struct GuestFixedSafeString32 {
    botw::be<u32> str_ptr;
    botw::be<u32> vtable_ptr;
    botw::be<s32> buf_size;
    std::array<u8, 32> buf;
};

struct GuestFixedSafeString64 {
    botw::be<u32> str_ptr;
    botw::be<u32> vtable_ptr;
    botw::be<s32> buf_size;
    std::array<u8, 68> buf;
};

struct GuestActorHandle {
    u8 valid_flag;
    std::array<u8, 3> pad_01;
    botw::be<u32> actor_ptr;
    u8 extra_flag;
    std::array<u8, 3> pad_09;
};

struct GuestActionParam {
    botw::be<s32> action_type;
    botw::be<u32> field_04;
    std::array<botw::be<u32>, 6> float_bits;
    std::array<u8, 12> handle_buf;
    botw::be<u32> scale_a_bits;
    botw::be<u32> scale_b_bits;
    botw::be<s32> field_34;
    u8 field_38;
    std::array<u8, 3> pad_39;
    botw::be<u32> field_3c;
};

struct GuestSpawnParamHolder {
    botw::be<u32> header;
    std::array<u8, 196> param_map;
    botw::be<u32> vtable_ptr;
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

inline void writeU8At(u8* base, s32 offset, u8 value) { *offsetBytes(base, offset) = value; }

inline u32 readGlobalU32(u32 guestAddr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(guestAddr));
}

inline void writeGlobalU32(u32 guestAddr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(guestAddr) = value;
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

inline s32 calcSafeStringLength(u32 strGuestAddr, u8 terminator, bool* outOverflow = nullptr) {
    const u8* ptr = botw::guest_to_host<const u8>(strGuestAddr);
    s32 len = 0;
    while (*ptr != terminator) {
        ++len;
        ++ptr;
        if (len > kMaxSafeStringLen) {
            if (outOverflow != nullptr) {
                *outOverflow = true;
            }
            return 0;
        }
    }
    if (outOverflow != nullptr) {
        *outOverflow = false;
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

inline bool safeStringContains(u8* haystack, u32 needleGuestAddr, u8 terminator) {
    botw::GuestLocal<GuestSafeString> needle;
    needle.ptr()->str_ptr = needleGuestAddr;
    needle.ptr()->vtable_ptr = kSafeStringVtableAddr;

    callAssureTermination(haystack);
    const s32 hayLen = calcSafeStringLength(readU32At(haystack, 0), terminator);
    callAssureTermination(reinterpret_cast<u8*>(needle.ptr()));
    const s32 needleLen = calcSafeStringLength(static_cast<u32>(needle.ptr()->str_ptr), terminator);

    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0) {
        return false;
    }

    botw::GuestLocal<GuestSafeString> slice;
    for (s32 start = 0; start <= maxStart; ++start) {
        slice.ptr()->str_ptr = readU32At(haystack, 0) + static_cast<u32>(start);
        slice.ptr()->vtable_ptr = kSafeStringVtableAddr;
        callDefaultAssureTermination(reinterpret_cast<u8*>(slice.ptr()));
        callAssureTermination(reinterpret_cast<u8*>(slice.ptr()));
        const u32 slicePtr = static_cast<u32>(slice.ptr()->str_ptr);
        callAssureTermination(reinterpret_cast<u8*>(needle.ptr()));
        const u32 needlePtr = static_cast<u32>(needle.ptr()->str_ptr);

        if (slicePtr == needlePtr || needleLen <= 0) {
            return true;
        }
        const u8* lhsCur = botw::guest_to_host<const u8>(slicePtr);
        const u8* rhsCur = botw::guest_to_host<const u8>(needlePtr);
        if (*lhsCur == *rhsCur) {
            s32 rem = needleLen;
            for (;;) {
                if (*lhsCur == terminator) {
                    return true;
                }
                --rem;
                if (rem == 0) {
                    return true;
                }
                ++lhsCur;
                ++rhsCur;
                if (*lhsCur != *rhsCur) {
                    break;
                }
            }
        }
    }
    return false;
}

inline u8* callGetEquipArray(u8* actor) {
    const u32 vtable = readU32At(actor, 0xe8);
    const u32 fnAddr = readGlobalU32(vtable + 0x314u);
    return botw::abi::call<u8*>(fnAddr, actor);
}

inline void resolveEquippedActorHandle(u8* actor, u32 slotIndex, GuestActorHandle* outHandle) {
    outHandle->valid_flag = 0;
    outHandle->actor_ptr = 0u;
    outHandle->extra_flag = 0;

    u8* equipArray = callGetEquipArray(actor);
    u8* entryPtr =
        (slotIndex < 6u) ? offsetBytes(equipArray, static_cast<s32>(slotIndex * 16u)) : equipArray;
    if (botw::abi::call<s32>(kFnIsEquipSlotValidAddr, entryPtr) == 0) {
        return;
    }

    u8* handleEntry =
        (slotIndex < 6u) ? offsetBytes(equipArray, static_cast<s32>(slotIndex * 16u)) : equipArray;
    if (readS32At(handleEntry, 4) == -1) {
        botw::abi::call<void>(kFnSetActorHandlePtrAddr, outHandle, static_cast<u8*>(nullptr));
        return;
    }

    u8* lockOwner = botw::abi::call<u8*>(kFnAcquireActorLockAddr, readU32At(handleEntry, 0));
    u8* resolved =
        botw::abi::call<u8*>(kFnResolveActorHandleAddr, readU32At(handleEntry, 0),
                             readU32At(handleEntry, 4), static_cast<u32>(readU8At(handleEntry, 8)));

    if (resolved != nullptr) {
        if (readGlobalU32(kTypeInfoInitFlagAddr) == 0u) {
            writeGlobalU32(kTypeInfoInitFlagAddr, 1u);
            writeGlobalU32(kTypeInfoStorageAddr, kTypeInfoValueAddr);
        }
        const u32 vtable = readU32At(resolved, 0xe8);
        const u32 rttiFn = readGlobalU32(vtable + 0x0cu);
        const s32 matches =
            botw::abi::call<s32>(rttiFn, resolved, botw::guest_to_host<u8>(kTypeInfoStorageAddr));
        if (matches == 0) {
            resolved = nullptr;
        }
        botw::abi::call<void>(kFnSetActorHandlePtrAddr, outHandle, resolved);
    }

    if (lockOwner != nullptr) {
        botw::abi::call<void>(kFnReleaseActorLockAddr, lockOwner);
    }
}

inline void dispatchActorPreviewAction(u8* actor, s32 actionId) {
    botw::GuestLocal<GuestActionParam> action;
    const u32 zeroBits = readGlobalU32(kDefaultFloatZeroAddr);
    const u32 oneBits = readGlobalU32(kDefaultFloatOneAddr);

    action.ptr()->action_type = -1;
    action.ptr()->field_04 = 0u;
    for (u32 i = 0; i < 6u; ++i) {
        action.ptr()->float_bits[i] = zeroBits;
    }
    botw::abi::call<void>(kFnInitActionHandleAddr, action.ptr()->handle_buf.data());
    action.ptr()->scale_a_bits = oneBits;
    action.ptr()->scale_b_bits = oneBits;
    action.ptr()->field_34 = -1;
    action.ptr()->field_38 = 0;
    action.ptr()->field_3c = 0u;
    action.ptr()->action_type = actionId;

    botw::abi::call<void>(kFnDispatchActorActionCAddr, actor, 2u, action.ptr());
    botw::abi::call<void>(kFnDestroyActionHandleAddr, action.ptr()->handle_buf.data());
}

inline void sendPreviewEvent(u8* self, u8* actor, u32 eventId) {
    botw::GuestLocal<botw::be<u32>> eventLocal;
    *eventLocal.ptr() = eventId;
    botw::abi::call<void>(kFnSendPreviewEventAddr, offsetBytes(self, 0x110),
                          readU32At(actor, 0x3d8), eventLocal.ptr(), 0u, 1u);
}

inline void setAllWeaponVisibility(u8* self, u8 swordHidden, u8 shieldHidden, u8 bowHidden) {
    u8* actor = botw::guest_to_host<u8>(readU32At(self, 0x28));
    u8* equip = callGetEquipArray(actor);
    writeU8At(equip, 0x0c, swordHidden);
    actor = botw::guest_to_host<u8>(readU32At(self, 0x28));
    equip = callGetEquipArray(actor);
    writeU8At(equip, 0x1c, shieldHidden);
    actor = botw::guest_to_host<u8>(readU32At(self, 0x28));
    equip = callGetEquipArray(actor);
    writeU8At(equip, 0x2c, bowHidden);
}

} // namespace detail_uiUnit02e32bb8
#endif

void applyArmorPreviewPart02e2c9f8(u8* self, u8* itemNameStr, u32 applyFlag) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e32bb8;

    if (readU32At(self, 0x50) == 0u || readU32At(self, 0x28) == 0u) {
        return;
    }

    callAssureTermination(itemNameStr);
    botw::GuestLocal<botw::be<u32>> categoryOut;
    const s32 found =
        botw::abi::call<s32>(kFnResolveEntryByNameAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                             categoryOut.ptr(), readU32At(itemNameStr, 0));
    if (found == 0) {
        return;
    }

    botw::GuestLocal<GuestSafeString> categoryStr;
    categoryStr.ptr()->str_ptr = static_cast<u32>(*categoryOut.ptr());
    categoryStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    botw::GuestLocal<GuestSafeString> cmpStr;
    cmpStr.ptr()->str_ptr = kEquipCatHeadAddr;
    cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    const u8 terminator = readNullChar();
    u32 partSlot = 0u;

    if (isSafeStringEqual(reinterpret_cast<u8*>(categoryStr.ptr()),
                          reinterpret_cast<u8*>(cmpStr.ptr()), terminator, true)) {
        partSlot = 0u;
        callAssureTermination(itemNameStr);
        const s32 tagType = botw::abi::call<s32>(
            kFnGetArmorTagTypeAddr, readGlobalU32(kActorInfoMgrPtrAddr), readU32At(itemNameStr, 0));
        if (tagType == 2) {
            const s32 checkRes =
                botw::abi::call<s32>(kFnDispatchActorHandleCheckBAddr, readU32At(self, 0x50));
            bool needsSuffix = false;
            if (checkRes > 0) {
                botw::GuestLocal<GuestSafeString> suffixStr;
                suffixStr.ptr()->str_ptr = kSuffixStrAddr;
                suffixStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
                callDefaultAssureTermination(reinterpret_cast<u8*>(suffixStr.ptr()));
                const u32 suffixPtr = static_cast<u32>(suffixStr.ptr()->str_ptr);

                bool suffixOverflow = false;
                const s32 suffixLen = calcSafeStringLength(suffixPtr, terminator, &suffixOverflow);
                if (!suffixOverflow && suffixLen != 0) {
                    const u32 savedNamePtr = readU32At(itemNameStr, 0);
                    callAssureTermination(itemNameStr);
                    const s32 nameLen = calcSafeStringLength(readU32At(itemNameStr, 0), terminator);
                    if (nameLen < suffixLen) {
                        needsSuffix = true;
                    } else if (suffixLen > 0) {
                        const u8* tail = botw::guest_to_host<const u8>(
                            savedNamePtr + static_cast<u32>(nameLen - suffixLen));
                        const u8* suf = botw::guest_to_host<const u8>(suffixPtr);
                        for (s32 i = 0; i < suffixLen; ++i) {
                            if (tail[i] != suf[i]) {
                                needsSuffix = true;
                                break;
                            }
                        }
                    }
                }
            }

            if (needsSuffix) {
                callAssureTermination(itemNameStr);
                botw::GuestLocal<GuestFixedSafeString32> formattedStr;
                botw::abi::call<void>(kFnFormatFixedSafeString32Addr, formattedStr.ptr(),
                                      kFormatAppendSuffixAddr, readU32At(itemNameStr, 0));
                callAssureTermination(reinterpret_cast<u8*>(formattedStr.ptr()));
                const u32 heapHolder = readGlobalU32(kHeapHolderPtrAddr);
                botw::abi::call<void>(kFnSetModelPartAddr, readU32At(self, 0x50), 0u,
                                      static_cast<u32>(formattedStr.ptr()->str_ptr),
                                      readU32At(self, 0xac), readGlobalU32(heapHolder + 0x10u),
                                      applyFlag);
                writeU32At(self, 0xac, 0xffffffffu);
                return;
            }
        }
    } else {
        cmpStr.ptr()->str_ptr = kEquipCatUpperAddr;
        cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
        if (isSafeStringEqual(reinterpret_cast<u8*>(categoryStr.ptr()),
                              reinterpret_cast<u8*>(cmpStr.ptr()), terminator)) {
            partSlot = 1u;
            const s32 state =
                botw::abi::call<s32>(kFnGetPrimaryLinkedActorStateAddr, readU32At(self, 0x50));
            if (state != 0) {
                callAssureTermination(itemNameStr);
                const s32 tagFlag = botw::abi::call<s32>(kFnGetArmorTagFlagAddr,
                                                         readGlobalU32(kActorInfoMgrPtrAddr),
                                                         readU32At(itemNameStr, 0));

                botw::GuestLocal<GuestFixedSafeString32> headPartStr;
                headPartStr.ptr()->str_ptr = botw::host_to_guest(headPartStr.ptr()->buf.data());
                headPartStr.ptr()->vtable_ptr = kBufferedSafeStringVtableAddr;
                headPartStr.ptr()->buf_size = 32;
                botw::abi::call<void>(kFnAssureTerminationBufAddr, headPartStr.ptr());
                *botw::guest_to_host<u8>(static_cast<u32>(headPartStr.ptr()->str_ptr)) = terminator;
                headPartStr.ptr()->vtable_ptr = kFixedSafeString32VtableAddr;

                botw::abi::call<void>(kFnGetModelPartNameAddr, readU32At(self, 0x50), 0u,
                                      headPartStr.ptr());

                bool needAppendSuffix = false;
                if (tagFlag > 0) {
                    const s32 checkA = botw::abi::call<s32>(kFnDispatchActorHandleCheckAAddr,
                                                            readU32At(self, 0x50));
                    if (checkA == 2) {
                        botw::GuestLocal<GuestSafeString> suffixStr;
                        suffixStr.ptr()->str_ptr = kSuffixStrAddr;
                        suffixStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
                        callDefaultAssureTermination(reinterpret_cast<u8*>(suffixStr.ptr()));
                        const u32 suffixPtr = static_cast<u32>(suffixStr.ptr()->str_ptr);

                        bool suffixOverflow = false;
                        const s32 suffixLen =
                            calcSafeStringLength(suffixPtr, terminator, &suffixOverflow);
                        if (!suffixOverflow && suffixLen != 0) {
                            const u32 savedHeadPtr = static_cast<u32>(headPartStr.ptr()->str_ptr);
                            callAssureTermination(reinterpret_cast<u8*>(headPartStr.ptr()));
                            const s32 headLen = calcSafeStringLength(
                                static_cast<u32>(headPartStr.ptr()->str_ptr), terminator);
                            if (headLen < suffixLen) {
                                needAppendSuffix = true;
                            } else if (suffixLen > 0) {
                                const u8* tail = botw::guest_to_host<const u8>(
                                    savedHeadPtr + static_cast<u32>(headLen - suffixLen));
                                const u8* suf = botw::guest_to_host<const u8>(suffixPtr);
                                for (s32 i = 0; i < suffixLen; ++i) {
                                    if (tail[i] != suf[i]) {
                                        needAppendSuffix = true;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }

                if (needAppendSuffix) {
                    botw::GuestLocal<GuestSafeString> suffixStr;
                    suffixStr.ptr()->str_ptr = kSuffixStrAddr;
                    suffixStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

                    const u32 dstBase = static_cast<u32>(headPartStr.ptr()->str_ptr);
                    callAssureTermination(reinterpret_cast<u8*>(headPartStr.ptr()));
                    const s32 curLen = calcSafeStringLength(
                        static_cast<u32>(headPartStr.ptr()->str_ptr), terminator);
                    const s32 clampedPos = (curLen < 0) ? 0 : curLen;

                    callAssureTermination(reinterpret_cast<u8*>(suffixStr.ptr()));
                    s32 copyLen = calcSafeStringLength(static_cast<u32>(suffixStr.ptr()->str_ptr),
                                                       terminator);
                    const s32 remaining =
                        static_cast<s32>(headPartStr.ptr()->buf_size) - clampedPos;
                    if (remaining <= copyLen) {
                        copyLen = remaining - 1;
                    }
                    if (copyLen > 0) {
                        callAssureTermination(reinterpret_cast<u8*>(suffixStr.ptr()));
                        botw::abi::call<void>(kFnOsBlockMoveAddr,
                                              dstBase + static_cast<u32>(clampedPos),
                                              static_cast<u32>(suffixStr.ptr()->str_ptr),
                                              static_cast<u32>(copyLen), 0u);
                        if (clampedPos + copyLen > curLen) {
                            *botw::guest_to_host<u8>(
                                dstBase + static_cast<u32>(clampedPos + copyLen)) = terminator;
                        }
                    }

                    callAssureTermination(reinterpret_cast<u8*>(headPartStr.ptr()));
                    const u32 updatedHeadPtr = static_cast<u32>(headPartStr.ptr()->str_ptr);
                    const u32 headColor =
                        botw::abi::call<u32>(kFnGetModelPartColorAddr, readU32At(self, 0x50), 0u);
                    const u32 heapHolder = readGlobalU32(kHeapHolderPtrAddr);
                    botw::abi::call<void>(kFnSetModelPartAddr, readU32At(self, 0x50), 0u,
                                          updatedHeadPtr, headColor,
                                          readGlobalU32(heapHolder + 0x10u), 0u);
                } else {
                    bool needStripSuffix = false;
                    if (tagFlag == 0) {
                        botw::GuestLocal<GuestSafeString> suffixStr;
                        suffixStr.ptr()->str_ptr = kSuffixStrAddr;
                        suffixStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
                        callDefaultAssureTermination(reinterpret_cast<u8*>(suffixStr.ptr()));
                        const u32 suffixPtr = static_cast<u32>(suffixStr.ptr()->str_ptr);

                        bool suffixOverflow = false;
                        const s32 suffixLen =
                            calcSafeStringLength(suffixPtr, terminator, &suffixOverflow);
                        if (suffixOverflow || suffixLen == 0) {
                            needStripSuffix = true;
                        } else {
                            const u32 savedHeadPtr = static_cast<u32>(headPartStr.ptr()->str_ptr);
                            callAssureTermination(reinterpret_cast<u8*>(headPartStr.ptr()));
                            const s32 headLen = calcSafeStringLength(
                                static_cast<u32>(headPartStr.ptr()->str_ptr), terminator);
                            if (headLen >= suffixLen) {
                                bool allMatch = true;
                                const u8* tail = botw::guest_to_host<const u8>(
                                    savedHeadPtr + static_cast<u32>(headLen - suffixLen));
                                const u8* suf = botw::guest_to_host<const u8>(suffixPtr);
                                for (s32 i = 0; i < suffixLen; ++i) {
                                    if (tail[i] != suf[i]) {
                                        allMatch = false;
                                        break;
                                    }
                                }
                                if (allMatch) {
                                    needStripSuffix = true;
                                }
                            }
                        }
                    }

                    if (needStripSuffix) {
                        botw::GuestLocal<GuestSafeString> suffixStr;
                        suffixStr.ptr()->str_ptr = kSuffixStrAddr;
                        suffixStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

                        callAssureTermination(reinterpret_cast<u8*>(headPartStr.ptr()));
                        const s32 headLen = calcSafeStringLength(
                            static_cast<u32>(headPartStr.ptr()->str_ptr), terminator);
                        callAssureTermination(reinterpret_cast<u8*>(suffixStr.ptr()));
                        const s32 suffixLen = calcSafeStringLength(
                            static_cast<u32>(suffixStr.ptr()->str_ptr), terminator);

                        if (suffixLen <= headLen) {
                            const s32 trimPos = headLen - suffixLen;
                            botw::GuestLocal<GuestSafeString> tailStr;
                            tailStr.ptr()->str_ptr = static_cast<u32>(headPartStr.ptr()->str_ptr) +
                                                     static_cast<u32>(trimPos);
                            tailStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

                            callDefaultAssureTermination(reinterpret_cast<u8*>(tailStr.ptr()));
                            callAssureTermination(reinterpret_cast<u8*>(tailStr.ptr()));
                            const u32 tailPtr = static_cast<u32>(tailStr.ptr()->str_ptr);
                            callAssureTermination(reinterpret_cast<u8*>(suffixStr.ptr()));
                            const u32 sufPtr = static_cast<u32>(suffixStr.ptr()->str_ptr);

                            bool matched = true;
                            if (tailPtr != sufPtr && suffixLen > 0) {
                                const u8* lhsCur = botw::guest_to_host<const u8>(tailPtr);
                                const u8* rhsCur = botw::guest_to_host<const u8>(sufPtr);
                                for (s32 rem = suffixLen; rem != 0; --rem) {
                                    if (*lhsCur != *rhsCur) {
                                        matched = false;
                                        break;
                                    }
                                    if (*lhsCur == terminator) {
                                        break;
                                    }
                                    ++lhsCur;
                                    ++rhsCur;
                                }
                            }
                            if (matched) {
                                *botw::guest_to_host<u8>(
                                    static_cast<u32>(headPartStr.ptr()->str_ptr) +
                                    static_cast<u32>(trimPos)) = terminator;
                            }
                        }

                        callAssureTermination(reinterpret_cast<u8*>(headPartStr.ptr()));
                        const u32 updatedHeadPtr = static_cast<u32>(headPartStr.ptr()->str_ptr);
                        const u32 headColor = botw::abi::call<u32>(kFnGetModelPartColorAddr,
                                                                   readU32At(self, 0x50), 0u);
                        const u32 heapHolder = readGlobalU32(kHeapHolderPtrAddr);
                        botw::abi::call<void>(kFnSetModelPartAddr, readU32At(self, 0x50), 0u,
                                              updatedHeadPtr, headColor,
                                              readGlobalU32(heapHolder + 0x10u), 0u);
                    }
                }
            }
        } else {
            static constexpr std::array<u32, 4> kExtraCategories = {
                kEquipCatLowerAddr,
                kEquipCatSlot3Addr,
                kEquipCatSlot4Addr,
                kEquipCatSlot5Addr,
            };
            bool matchedExtra = false;
            for (u32 idx = 0; idx < kExtraCategories.size(); ++idx) {
                cmpStr.ptr()->str_ptr = kExtraCategories[idx];
                cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
                if (isSafeStringEqual(reinterpret_cast<u8*>(categoryStr.ptr()),
                                      reinterpret_cast<u8*>(cmpStr.ptr()), terminator)) {
                    callAssureTermination(itemNameStr);
                    const u32 heapHolder = readGlobalU32(kHeapHolderPtrAddr);
                    botw::abi::call<void>(kFnSetModelPartAddr, readU32At(self, 0x50), idx + 2u,
                                          readU32At(itemNameStr, 0), readU32At(self, 0xac),
                                          readGlobalU32(heapHolder + 0x10u), applyFlag);
                    writeU32At(self, 0xac, 0xffffffffu);
                    matchedExtra = true;
                    break;
                }
            }
            if (!matchedExtra) {
                return;
            }
            return;
        }
    }

    callAssureTermination(itemNameStr);
    const u32 heapHolder = readGlobalU32(kHeapHolderPtrAddr);
    botw::abi::call<void>(kFnSetModelPartAddr, readU32At(self, 0x50), partSlot,
                          readU32At(itemNameStr, 0), readU32At(self, 0xac),
                          readGlobalU32(heapHolder + 0x10u), applyFlag);
    writeU32At(self, 0xac, 0xffffffffu);
#else
    static_cast<void>(self);
    static_cast<void>(itemNameStr);
    static_cast<void>(applyFlag);
#endif
}

void equipWeaponPreviewItem02e2d670(u8* self, u8* itemNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e32bb8;

    if (readU32At(self, 0x28) == 0u) {
        return;
    }

    const u32 defaultScaleBits = readGlobalU32(kDefaultPreviewScaleAddr);
    writeU32At(self, 0x144, defaultScaleBits);
    writeU32At(self, 0x13c, defaultScaleBits);
    writeU32At(self, 0x140, defaultScaleBits);

    const u8 terminator = readNullChar();
    u32 weaponSlot = 0u;

    if (safeStringContains(itemNameStr, kUnequipPrefixAddr, terminator)) {
        botw::GuestLocal<GuestSafeString> cmpStr;
        cmpStr.ptr()->str_ptr = kUnequipWeaponNameAddr;
        cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
        if (isSafeStringEqual(itemNameStr, reinterpret_cast<u8*>(cmpStr.ptr()), terminator)) {
            weaponSlot = 0u;
        } else {
            cmpStr.ptr()->str_ptr = kUnequipBowNameAddr;
            cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
            if (isSafeStringEqual(itemNameStr, reinterpret_cast<u8*>(cmpStr.ptr()), terminator)) {
                weaponSlot = 2u;
                dispatchActorPreviewAction(botw::guest_to_host<u8>(readU32At(self, 0x28)), 5);
            } else {
                cmpStr.ptr()->str_ptr = kUnequipShieldNameAddr;
                cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
                if (isSafeStringEqual(itemNameStr, reinterpret_cast<u8*>(cmpStr.ptr()),
                                      terminator)) {
                    weaponSlot = 1u;
                }
            }
        }

        u8* slotBase = offsetBytes(self, 0x38);
        u8* slotEntry = offsetBytes(slotBase, static_cast<s32>(weaponSlot * 8u));
        if (readU32At(slotEntry, 0) != 0u || readU8At(slotEntry, 4) != 0) {
            u8* clearTarget = (weaponSlot < 3u) ? slotEntry : slotBase;
            botw::abi::call<void>(kFnClearEquipSlotAddr, clearTarget);
        }

        botw::abi::call<void>(kFnUnequipActorSlotAddr, readU32At(self, 0x28), weaponSlot);
        u8* actor = botw::guest_to_host<u8>(readU32At(self, 0x28));
        if (readU8At(actor, 0x54) == 1 && ((readU32At(actor, 0x64) >> 2u) & 1u) == 0u) {
            sendPreviewEvent(self, actor, 0x04000003u);
        }
        return;
    }

    callAssureTermination(itemNameStr);
    botw::GuestLocal<botw::be<u32>> categoryOut;
    const s32 found =
        botw::abi::call<s32>(kFnResolveEntryByNameAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                             categoryOut.ptr(), readU32At(itemNameStr, 0));

    if (found != 0) {
        botw::GuestLocal<GuestSafeString> categoryStr;
        categoryStr.ptr()->str_ptr = static_cast<u32>(*categoryOut.ptr());
        categoryStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

        botw::GuestLocal<GuestSafeString> cmpStr;
        cmpStr.ptr()->str_ptr = kWeaponCatBowAddr;
        cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
        if (isSafeStringEqual(reinterpret_cast<u8*>(categoryStr.ptr()),
                              reinterpret_cast<u8*>(cmpStr.ptr()), terminator, true)) {
            weaponSlot = 2u;
        } else {
            cmpStr.ptr()->str_ptr = kWeaponCatShieldAddr;
            cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
            if (isSafeStringEqual(reinterpret_cast<u8*>(categoryStr.ptr()),
                                  reinterpret_cast<u8*>(cmpStr.ptr()), terminator)) {
                weaponSlot = 1u;
            } else {
                weaponSlot = 0u;
            }
        }
    }

    botw::GuestLocal<GuestActorHandle> equippedHandle;
    resolveEquippedActorHandle(botw::guest_to_host<u8>(readU32At(self, 0x28)), weaponSlot,
                               equippedHandle.ptr());

    if (static_cast<u32>(equippedHandle.ptr()->actor_ptr) != 0u) {
        u8* equippedNameStr = botw::abi::call<u8*>(kFnGetActorNameStrAddr, equippedHandle.ptr());
        if (isSafeStringEqual(equippedNameStr, itemNameStr, terminator)) {
            u8* actor = botw::guest_to_host<u8>(readU32At(self, 0x28));
            if (readU8At(actor, 0x54) == 1 && ((readU32At(actor, 0x64) >> 2u) & 1u) == 0u) {
                sendPreviewEvent(self, actor, 0x04000002u);
            }
            botw::abi::call<void>(kFnDestroyActorHandleAddr, equippedHandle.ptr(), 2u);
            return;
        }
    }

    u8* slotBase = offsetBytes(self, 0x38);
    u8* slotEntry =
        (weaponSlot < 3u) ? offsetBytes(slotBase, static_cast<s32>(weaponSlot * 8u)) : slotBase;
    if (readU32At(slotEntry, 0) != 0u || readU8At(slotEntry, 4) != 0) {
        botw::abi::call<void>(kFnClearEquipSlotAddr, slotEntry);
    }

    botw::GuestLocal<GuestSpawnParamHolder> paramHolder;
    paramHolder.ptr()->header = 0u;
    paramHolder.ptr()->vtable_ptr = kActorParamVtableAddr;
    botw::abi::call<void>(kFnInitActorParamMapAddr, paramHolder.ptr()->param_map.data());

    botw::GuestLocal<u8> flagZero;
    *flagZero.ptr() = 0;
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr.ptr()->str_ptr = kParamKeyFlag0Addr;
    keyStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
    botw::abi::call<void>(kFnAddActorParamEntryAddr, paramHolder.ptr()->param_map.data(),
                          flagZero.ptr(), keyStr.ptr(), 1u, 3u);

    botw::GuestLocal<u8> flagOne;
    *flagOne.ptr() = 1;
    keyStr.ptr()->str_ptr = kParamKeyFlag1Addr;
    keyStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
    botw::abi::call<void>(kFnAddActorParamEntryAddr, paramHolder.ptr()->param_map.data(),
                          flagOne.ptr(), keyStr.ptr(), 1u, 3u);

    botw::GuestLocal<botw::be<u32>> modeVal;
    *modeVal.ptr() = 2u;
    keyStr.ptr()->str_ptr = kParamKeyModeAddr;
    keyStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
    botw::abi::call<void>(kFnAddActorParamEntryAddr, paramHolder.ptr()->param_map.data(),
                          modeVal.ptr(), keyStr.ptr(), 4u, 0u);

    callAssureTermination(itemNameStr);
    const u32 itemNamePtr = readU32At(itemNameStr, 0);
    const u32 heapHolder = readGlobalU32(kHeapHolderPtrAddr);
    botw::abi::call<void>(kFnResolveActorAndDispatchAddr, readGlobalU32(kActorFactoryPtrAddr),
                          itemNamePtr, readGlobalU32(heapHolder + 0x10u), slotEntry,
                          paramHolder.ptr(), 0u, 2u);

    botw::abi::call<void>(kFnDestroyActorHandleAddr, equippedHandle.ptr(), 2u);
#else
    static_cast<void>(self);
    static_cast<void>(itemNameStr);
#endif
}

void equipPreviewItem02e2e1a0(u8* self, u8* itemNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e32bb8;

    const u8 terminator = readNullChar();

    static constexpr std::array<u32, 6> kSpecialArmorNames = {
        kSpecialItem0Addr, kSpecialItem1Addr, kSpecialItem2Addr,
        kSpecialItem3Addr, kSpecialItem4Addr, kSpecialItem5Addr,
    };

    botw::GuestLocal<GuestSafeString> cmpStr;
    for (u32 addr : kSpecialArmorNames) {
        cmpStr.ptr()->str_ptr = addr;
        cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
        if (isSafeStringEqual(itemNameStr, reinterpret_cast<u8*>(cmpStr.ptr()), terminator)) {
            applyArmorPreviewPart02e2c9f8(self, itemNameStr, 1u);
            return;
        }
    }

    static constexpr std::array<u32, 3> kWeaponSubstrings = {
        kSubWeaponSwordAddr,
        kSubWeaponBowAddr,
        kSubWeaponShieldAddr,
    };

    for (u32 subAddr : kWeaponSubstrings) {
        if (safeStringContains(itemNameStr, subAddr, terminator)) {
            equipWeaponPreviewItem02e2d670(self, itemNameStr);
            return;
        }
    }

    callAssureTermination(itemNameStr);
    botw::GuestLocal<botw::be<u32>> profileOut;
    botw::abi::call<void>(kFnResolveEntryByNameAddr, readGlobalU32(kActorInfoMgrPtrAddr),
                          profileOut.ptr(), readU32At(itemNameStr, 0));

    botw::GuestLocal<GuestFixedSafeString32> profileStr;
    botw::abi::call<void>(kFnFormatFixedSafeString32Addr, profileStr.ptr(),
                          static_cast<u32>(*profileOut.ptr()));

    if (safeStringContains(reinterpret_cast<u8*>(profileStr.ptr()), kProfileSubArmorAddr,
                           terminator)) {
        applyArmorPreviewPart02e2c9f8(self, itemNameStr, 1u);
        return;
    }

    if (safeStringContains(reinterpret_cast<u8*>(profileStr.ptr()), kProfileSubWeaponAddr,
                           terminator)) {
        equipWeaponPreviewItem02e2d670(self, itemNameStr);
        return;
    }
#else
    static_cast<void>(self);
    static_cast<void>(itemNameStr);
#endif
}

void updatePreviewWeaponPose02e2ee9c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e32bb8;

    if (readU32At(self, 0x28) == 0u) {
        return;
    }

    u8* actor = botw::guest_to_host<u8>(readU32At(self, 0x28));
    u8* animNameStr =
        botw::abi::call<u8*>(kFnGetCurrentAnimNameAddr, readU32At(actor, 0x394), 0u, 0u);

    botw::GuestLocal<GuestSafeString> skipStr;
    skipStr.ptr()->str_ptr = kMotionSkipNameAddr;
    skipStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    const u8 terminator = readNullChar();
    if (isSafeStringEqual(animNameStr, reinterpret_cast<u8*>(skipStr.ptr()), terminator)) {
        return;
    }

    actor = botw::guest_to_host<u8>(readU32At(self, 0x28));
    botw::GuestLocal<GuestSafeString> subTypeStr;
    subTypeStr.ptr()->str_ptr = readGlobalU32(kEmptyStringPtrAddr);
    subTypeStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    const s32 poseMode = readS32At(self, 0xb0);
    bool hasEquippedActor = false;

    if (readU8At(actor, 0x838) == 0 && poseMode < 3) {
        botw::GuestLocal<GuestActorHandle> equippedHandle;
        resolveEquippedActorHandle(actor, static_cast<u32>(poseMode), equippedHandle.ptr());
        hasEquippedActor = (static_cast<u32>(equippedHandle.ptr()->actor_ptr) != 0u);
        if (hasEquippedActor) {
            u8* actorSubType =
                botw::abi::call<u8*>(kFnGetActorSubTypeStrAddr, equippedHandle.ptr());
            botw::abi::call<void>(kFnSafeStringAssignAddr, subTypeStr.ptr(), actorSubType);
        }
        botw::abi::call<void>(kFnDestroyActorHandleAddr, equippedHandle.ptr(), 2u);
    }

    if (!hasEquippedActor) {
        setAllWeaponVisibility(self, 1, 1, 1);
        dispatchActorPreviewAction(botw::guest_to_host<u8>(readU32At(self, 0x28)), 5);
        return;
    }

    const u32 activeMode = readU32At(self, 0xb0);
    if (activeMode == 0u) {
        botw::GuestLocal<GuestSafeString> lswordStr;
        lswordStr.ptr()->str_ptr = kWeaponSubTypeLswordAddr;
        lswordStr.ptr()->vtable_ptr = kSafeStringVtableAddr;
        if (isSafeStringEqual(reinterpret_cast<u8*>(subTypeStr.ptr()),
                              reinterpret_cast<u8*>(lswordStr.ptr()), terminator)) {
            setAllWeaponVisibility(self, 0, 0, 1);
        } else {
            setAllWeaponVisibility(self, 0, 1, 1);
        }
        dispatchActorPreviewAction(botw::guest_to_host<u8>(readU32At(self, 0x28)), 5);
        return;
    }

    if (activeMode == 1u) {
        u8* curActor = botw::guest_to_host<u8>(readU32At(self, 0x28));
        writeU8At(callGetEquipArray(curActor), 0x1c, 0);
        curActor = botw::guest_to_host<u8>(readU32At(self, 0x28));
        writeU8At(callGetEquipArray(curActor), 0x0c, 1);
        curActor = botw::guest_to_host<u8>(readU32At(self, 0x28));
        writeU8At(callGetEquipArray(curActor), 0x2c, 1);
        dispatchActorPreviewAction(botw::guest_to_host<u8>(readU32At(self, 0x28)), 5);
        return;
    }

    if (activeMode != 2u) {
        return;
    }

    setAllWeaponVisibility(self, 1, 1, 0);

    botw::GuestLocal<GuestSafeString> bowAnimSrc;
    bowAnimSrc.ptr()->str_ptr = kBowAnimCheckNameAddr;
    bowAnimSrc.ptr()->vtable_ptr = kSafeStringVtableAddr;

    botw::GuestLocal<GuestFixedSafeString64> bowAnimBuf;
    bowAnimBuf.ptr()->str_ptr = botw::host_to_guest(bowAnimBuf.ptr()->buf.data());
    bowAnimBuf.ptr()->vtable_ptr = kBufferedSafeStringVtableAddr;
    bowAnimBuf.ptr()->buf_size = 64;
    botw::abi::call<void>(kFnAssureTerminationBufAddr, bowAnimBuf.ptr());
    bowAnimBuf.ptr()->vtable_ptr = kFixedSafeString64VtableAAddr;

    const u32 dstPtr = static_cast<u32>(bowAnimBuf.ptr()->str_ptr);
    callAssureTermination(reinterpret_cast<u8*>(bowAnimSrc.ptr()));
    const u32 srcPtr = static_cast<u32>(bowAnimSrc.ptr()->str_ptr);
    if (dstPtr != srcPtr) {
        callAssureTermination(reinterpret_cast<u8*>(bowAnimSrc.ptr()));
        s32 copyLen = calcSafeStringLength(static_cast<u32>(bowAnimSrc.ptr()->str_ptr), terminator);
        const s32 cap = static_cast<s32>(bowAnimBuf.ptr()->buf_size);
        if (copyLen >= cap) {
            copyLen = cap - 1;
        }
        botw::abi::call<void>(kFnOsBlockMoveAddr, dstPtr, srcPtr, static_cast<u32>(copyLen), 0u);
        *botw::guest_to_host<u8>(dstPtr + static_cast<u32>(copyLen)) = terminator;
    }

    bowAnimBuf.ptr()->vtable_ptr = kFixedSafeString64VtableBAddr;
    u8* curActor = botw::guest_to_host<u8>(readU32At(self, 0x28));
    const u32 actorVtable = readU32At(curActor, 0xe8);
    const u32 checkFn = readGlobalU32(actorVtable + 0x52cu);
    const s32 hasBowAnim = botw::abi::call<s32>(checkFn, curActor, bowAnimBuf.ptr());

    dispatchActorPreviewAction(botw::guest_to_host<u8>(readU32At(self, 0x28)),
                               hasBowAnim != 0 ? 3 : 5);
#else
    static_cast<void>(self);
#endif
}

void triggerPreviewItemReaction02e32380(u8* self, u8* itemNamePtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e32bb8;

    if (readU32At(self, 0x28) == 0u) {
        return;
    }

    setAllWeaponVisibility(self, 1, 1, 1);
    dispatchActorPreviewAction(botw::guest_to_host<u8>(readU32At(self, 0x28)), 5);

    botw::GuestLocal<GuestSafeString> itemStr;
    itemStr.ptr()->str_ptr = botw::host_to_guest(itemNamePtr);
    itemStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    botw::GuestLocal<GuestSafeString> cmpStr;
    cmpStr.ptr()->str_ptr = kSpecialPreviewItemAddr;
    cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    const u8 terminator = readNullChar();
    if (isSafeStringEqual(reinterpret_cast<u8*>(itemStr.ptr()), reinterpret_cast<u8*>(cmpStr.ptr()),
                          terminator, true)) {
        sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000096u);
        return;
    }

    const u32 actorInfoMgr = readGlobalU32(kActorInfoMgrPtrAddr);
    if (actorInfoMgr == 0u) {
        sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000092u);
        return;
    }

    if (botw::abi::call<s32>(kFnHasActorTagHashAddr, actorInfoMgr, itemNamePtr, 0xe1dde8d1u) != 0) {
        botw::abi::call<void>(kFnResetLinkedActorStateAddr, self);
        return;
    }

    if (botw::abi::call<s32>(kFnHasActorTagHashAddr, actorInfoMgr, itemNamePtr, 0xd75da434u) != 0) {
        sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000097u);
        return;
    }

    if (botw::abi::call<s32>(kFnHasActorTagHashAddr, actorInfoMgr, itemNamePtr, 0xb1a90330u) != 0) {
        sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000095u);
        return;
    }

    if (botw::abi::call<s32>(kFnHasActorTagHashAddr, actorInfoMgr, itemNamePtr, 0x0a98fabbu) != 0) {
        sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000094u);
        return;
    }

    if (botw::abi::call<s32>(kFnHasActorTagHashAddr, actorInfoMgr, itemNamePtr, 0xbc852122u) != 0) {
        sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000093u);
        return;
    }

    botw::GuestLocal<botw::be<u32>> profileOut;
    botw::abi::call<void>(kFnResolveEntryByNameAddr, actorInfoMgr, profileOut.ptr(), itemNamePtr);

    botw::GuestLocal<GuestSafeString> profileStr;
    profileStr.ptr()->str_ptr = static_cast<u32>(*profileOut.ptr());
    profileStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    cmpStr.ptr()->str_ptr = kSpecialPreviewProfileAddr;
    cmpStr.ptr()->vtable_ptr = kSafeStringVtableAddr;

    if (isSafeStringEqual(reinterpret_cast<u8*>(profileStr.ptr()),
                          reinterpret_cast<u8*>(cmpStr.ptr()), terminator, true)) {
        sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000093u);
        return;
    }

    sendPreviewEvent(self, botw::guest_to_host<u8>(readU32At(self, 0x28)), 0x08000092u);
#else
    static_cast<void>(self);
    static_cast<void>(itemNamePtr);
#endif
}

} // namespace uking

BOTW_EXPORT(0x02e2c9f8, &uking::applyArmorPreviewPart02e2c9f8);
BOTW_EXPORT(0x02e2d670, &uking::equipWeaponPreviewItem02e2d670);
BOTW_EXPORT(0x02e2e1a0, &uking::equipPreviewItem02e2e1a0);
BOTW_EXPORT(0x02e2ee9c, &uking::updatePreviewWeaponPose02e2ee9c);
BOTW_EXPORT(0x02e32380, &uking::triggerPreviewItemReaction02e32380);
