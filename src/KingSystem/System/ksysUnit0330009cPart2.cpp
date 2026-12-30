#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_0330009c_part2 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kStopTagStrAddr = 0x102ac96cu;
constexpr u32 kInterruptTagStrAddr = 0x102ac974u;
constexpr u32 kRateTagStrAddr = 0x102ac97cu;
constexpr u32 kPhaseTagStrAddr = 0x102ac984u;
constexpr u32 kDurationTagStrAddr = 0x102ac994u;
constexpr u32 kFrameCountTagStrAddr = 0x102ac99cu;
constexpr u32 kTriggerTagStrAddr = 0x102ac9a4u;

constexpr u32 kZeroFloatAddr = 0x102acadcu;
constexpr u32 kDefaultAnimFloatAddr = 0x102acae0u;
constexpr u32 kOneFloatAddr = 0x102acae4u;
constexpr u32 kHalfFloatAddr = 0x102acae8u;
constexpr u32 kFramesPerSecFloatAddr = 0x102acaecu;
constexpr u32 kEventFrameAAttrAddr = 0x102acaf0u;
constexpr u32 kEventFrameBAttrAddr = 0x102acaf4u;

constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kResetAnimStrAddr = 0x1054d5e8u;
constexpr u32 kPrioritySpecialAnimStrAddr = 0x1054d620u;
constexpr u32 kOverlayAnimStrAddr = 0x1054d6a8u;
constexpr u32 kStopAnimAStrAddr = 0x1054d6b0u;
constexpr u32 kStopAnimBStrAddr = 0x1054d6b8u;
constexpr u32 kIdleCheckAnimStrAddr = 0x1054d708u;
constexpr u32 kPhaseRangeAAddr = 0x1054d800u;
constexpr u32 kPhaseRangeBAddr = 0x1054d808u;
constexpr u32 kAnimStateTableAddr = 0x1054d810u;

constexpr u32 kFnSafeStringAssign = 0x030b0cb8u;
constexpr u32 kFnCheckControllerInput = 0x032f9420u;
constexpr u32 kFnFinalizeUpdate = 0x032f94e0u;
constexpr u32 kFnPostUpdateAS = 0x032f9850u;
constexpr u32 kFnResetAnimController = 0x032f9914u;
constexpr u32 kFnUpdateAnimState = 0x032f9ce4u;
constexpr u32 kFnClearPendingAnim = 0x032fdfbcu;
constexpr u32 kFnSafeStringDtor = 0x03300164u;
constexpr u32 kFnSafeStringEquals = 0x03300178u;
constexpr u32 kFnTestFlagBit = 0x03300260u;
constexpr u32 kFnIsFlagBitClear = 0x03300274u;
constexpr u32 kFnGetStateRow = 0x03300458u;
constexpr u32 kFnGetModeEntry = 0x0330046cu;
constexpr u32 kFnGetCachedSlotName = 0x033006c0u;
constexpr u32 kFnStopAnimSlotOpt = 0x03300874u;
constexpr u32 kFnSetSlotBlendWeight = 0x03300ae8u;
constexpr u32 kFnStopAnimSlotForce = 0x03300b84u;
constexpr u32 kFnPlayAnimSimple = 0x03300df4u;
constexpr u32 kFnPlayAnimTransition = 0x0330106cu;
constexpr u32 kFnIsPhaseInRange = 0x03301764u;
constexpr u32 kFnRemapTransitionPhase = 0x033017b4u;
constexpr u32 kFnGetNormalizedPhase = 0x0330180cu;
constexpr u32 kFnSelectSubAnimName = 0x033032fcu;
constexpr u32 kFnStopAnimSlot = 0x0370d910u;
constexpr u32 kFnStartAnim = 0x0370dcf8u;
constexpr u32 kFnStartAnimBlend = 0x0370dcfcu;
constexpr u32 kFnSyncAnimLayer = 0x0370e0acu;
constexpr u32 kFnCheckAnimState = 0x0370e3bcu;
constexpr u32 kFnCheckAnimFrameEvent = 0x0370e3f4u;
constexpr u32 kFnGetAnimName = 0x0370e458u;
constexpr u32 kFnSyncAnimFrame = 0x0370e494u;
constexpr u32 kFnSetAnimNormalizedFrame = 0x0370e50cu;
constexpr u32 kFnSetAnimRate = 0x0370e720u;
constexpr u32 kFnSetAnimLayerWeight = 0x0370e78cu;
constexpr u32 kFnCheckAnimTrigger = 0x0370f324u;
constexpr u32 kFnGetAnimTagFloat = 0x03712cfcu;
constexpr u32 kFnCheckAnimTag = 0x03712d8cu;
constexpr u32 kFnSetAnimParamFloat = 0x03713060u;
constexpr u32 kFnSetChannelBitMask = 0x03713120u;
constexpr u32 kFnAdvanceBlendTimer = 0x0379241cu;
constexpr u32 kFnDestroyObjectArray = 0x0420cd64u;

struct SafeStringLocal {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(SafeStringLocal, 0x08);
BOTW_CHECK_OFFSET(SafeStringLocal, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(SafeStringLocal, vtblAddr, 0x04);

struct PhaseRangeLocal {
    botw::be<u32> startBits;
    botw::be<u32> endBits;
};
BOTW_CHECK_SIZE(PhaseRangeLocal, 0x08);
BOTW_CHECK_OFFSET(PhaseRangeLocal, startBits, 0x00);
BOTW_CHECK_OFFSET(PhaseRangeLocal, endBits, 0x04);

struct AnimPriorityEntry {
    u32 animNameAddr;
    s32 priority;
    bool useCachedFirstVtbl;
};

constexpr std::array<AnimPriorityEntry, 34> kAnimPriorityEntries = {{
    {0x1054d6b0u, 20, false}, {0x1054d6b8u, 20, false}, {0x1054d6c0u, 15, false},
    {0x1054d658u, 15, false}, {0x1054d6f8u, 10, false}, {0x1054d628u, 10, false},
    {0x1054d640u, 10, false}, {0x1054d648u, 10, false}, {0x1054d650u, 10, false},
    {0x1054d710u, 10, false}, {0x1054d6e8u, 9, false},  {0x1054d6a0u, 8, false},
    {0x1054d698u, 7, false},  {0x1054d620u, 5, true},   {0x1054d638u, 5, false},
    {0x1054d6c8u, 5, false},  {0x1054d6d0u, 5, false},  {0x1054d660u, 3, false},
    {0x1054d670u, 3, false},  {0x1054d678u, 3, false},  {0x1054d688u, 3, false},
    {0x1054d690u, 3, false},  {0x1054d680u, 3, false},  {0x1054d600u, 3, false},
    {0x1054d618u, 3, false},  {0x1054d5f0u, 2, false},  {0x1054d5f8u, 2, false},
    {0x1054d608u, 2, false},  {0x1054d610u, 2, false},  {0x1054d6a8u, 2, false},
    {0x1054d6f0u, 1, false},  {0x1054d6d8u, 1, false},  {0x1054d6e0u, 1, false},
    {0x1054d708u, 0, false},
}};

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffsetConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU16(u8* ptr, u16 value) { *reinterpret_cast<botw::be<u16>*>(ptr) = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 addr, Args&&... args) {
    return botw::abi::call<f32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallSafeStr(u8* obj, u32 slotOffset, Args&&... args) {
    u8* const vtbl = readPtr(addGuestOffsetConst(obj, 0x04u));
    const u32 fnAddr = readU32(addGuestOffsetConst(vtbl, slotOffset));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline bool compareCStrings(u32 curL, u32 curR, u8 nullChar) {
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        const u8 chL = readGuestU8(curL);
        const u8 chR = readGuestU8(curR);
        if (chL != chR) {
            return false;
        }
        if (chL == nullChar) {
            return true;
        }
        ++curL;
        ++curR;
    }
    return false;
}

inline bool safeStringEquals(u8* lhs, u8* rhs, u8 nullChar) {
    vcallSafeStr<void>(lhs, 0x1cu);
    vcallSafeStr<void>(lhs, 0x1cu);
    const u32 lhsCstrBefore = readU32(lhs);
    vcallSafeStr<void>(rhs, 0x1cu);
    const u32 rhsCstr = readU32(rhs);
    if (lhsCstrBefore == rhsCstr) {
        return true;
    }
    return compareCStrings(readU32(lhs), readU32(rhs), nullChar);
}

inline bool safeStringEqualsWithVtbl(u8* lhs, u8* rhs, u32 rhsVtblAddr, u8 nullChar) {
    vcallSafeStr<void>(lhs, 0x1cu);
    vcallSafeStr<void>(lhs, 0x1cu);
    const u32 lhsCstrBefore = readU32(lhs);
    const u32 rhsFnAddr = readGuestU32(rhsVtblAddr + 0x1cu);
    botw::abi::call<void>(rhsFnAddr, rhs);
    const u32 rhsCstr = readU32(rhs);
    if (lhsCstrBefore == rhsCstr) {
        return true;
    }
    return compareCStrings(readU32(lhs), readU32(rhs), nullChar);
}

inline u8* getSlotNamePtr(u8* self, u32 slot) {
    return addGuestOffset(self, slot < 3u ? (0x38u + slot * 8u) : 0x38u);
}

inline s32 getCurrentSlotS32(const u8* self) {
    return static_cast<s32>(static_cast<s8>(readU8(addGuestOffsetConst(self, 0x22u))));
}

inline s32 getAlternateSlotS32(const u8* self) {
    return static_cast<s32>(
        static_cast<s8>(3 - static_cast<s32>(readU8(addGuestOffsetConst(self, 0x22u)))));
}

inline s32 checkTagOnSlot(u8* self, u32 layer, u32 slot, u32 tagAddr) {
    botw::GuestLocal<SafeStringLocal> tagStr{};
    tagStr->cstrAddr = readGuestU32(tagAddr);
    tagStr->vtblAddr = readGuestU32(tagAddr + 4u);
    return callS32(kFnCheckAnimTag, readPtr(self), layer, slot, tagStr.ptr());
}

inline f32 getTagFloatOnSlot(u8* self, u32 layer, u32 slot, u32 tagAddr) {
    botw::GuestLocal<SafeStringLocal> tagStr{};
    tagStr->cstrAddr = readGuestU32(tagAddr);
    tagStr->vtblAddr = readGuestU32(tagAddr + 4u);
    return callF32(kFnGetAnimTagFloat, readPtr(self), layer, slot, tagStr.ptr());
}

inline void setRateOnSlot(u8* self, u32 layer, u32 slot, f32 rate) {
    botw::GuestLocal<SafeStringLocal> tagStr{};
    tagStr->cstrAddr = readGuestU32(kRateTagStrAddr);
    tagStr->vtblAddr = readGuestU32(kRateTagStrAddr + 4u);
    callVoid(kFnSetAnimRate, readPtr(self), layer, slot, tagStr.ptr(), rate);
}

inline bool shouldSyncLayer1(u8* self, u32 slot, u8 nullChar) {
    const u16 flags = readU16(addGuestOffsetConst(self, 0x36u));
    if (((flags >> 6) & 1u) != 1u) {
        return false;
    }
    if (((flags >> 7) & 1u) != 0u) {
        return true;
    }
    u8* const layer1Name = callPtr(kFnGetAnimName, readPtr(self), 1u, slot);
    if (*readPtr(layer1Name) == nullChar) {
        return true;
    }
    return safeStringEquals(layer1Name, getSlotNamePtr(self, slot), nullChar);
}

inline void stopAnimSlotWithLayer1(u8* self, u32 slot, u8 nullChar) {
    if (checkTagOnSlot(self, 0u, slot, kStopTagStrAddr) != 0) {
        callVoid(kFnStopAnimSlot, readPtr(self), 0u, slot, 1u);
    }

    if (shouldSyncLayer1(self, slot, nullChar)) {
        if (checkTagOnSlot(self, 1u, slot, kStopTagStrAddr) != 0) {
            callVoid(kFnStopAnimSlot, readPtr(self), 1u, slot, 1u);
        }
        vcallSafeStr<void>(getSlotNamePtr(self, slot), 0x14u, guestPtr(kEmptySafeStringAddr));
    }
}

inline void playPendingAnimOnSlot0(u8* self, u8 nullChar, f32 defaultAnimVal) {
    s32 slot = 0;
    if (readU8(addGuestOffsetConst(self, 0x05u)) == 0u) {
        slot = callS32(kFnCheckControllerInput, self);
    } else {
        slot = getCurrentSlotS32(self);
    }

    u8* const curSlotName = callPtr(kFnGetAnimName, readPtr(self), 0u, static_cast<u32>(slot));
    u8* const pendingName = addGuestOffset(self, 0x2cu);
    if (*readPtr(curSlotName) == nullChar || slot == 0) {
        callVoid(kFnStartAnim, readPtr(self), pendingName, 0u, 0u, 1u, defaultAnimVal,
                 defaultAnimVal);
        if (shouldSyncLayer1(self, 0u, nullChar)) {
            callVoid(kFnStartAnim, readPtr(self), pendingName, 1u, 0u, 1u, defaultAnimVal,
                     defaultAnimVal);
            callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, 0u, 0u);
            vcallSafeStr<void>(getSlotNamePtr(self, 0u), 0x14u, pendingName);
        }
    } else {
        callVoid(kFnStartAnimBlend, readPtr(self), pendingName, 0u, 0u, 0u, static_cast<u32>(slot));
        if (shouldSyncLayer1(self, 0u, nullChar)) {
            callVoid(kFnStartAnimBlend, readPtr(self), pendingName, 1u, 1u, 0u,
                     static_cast<u32>(slot));
            callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, 0u, 0u);
            vcallSafeStr<void>(getSlotNamePtr(self, 0u), 0x14u, pendingName);
        }
    }
}

inline void finalizeUpdate(u8* self, botw::GuestLocal<std::array<SafeStringLocal, 3>>& curNames) {
    callVoid(kFnDestroyObjectArray, curNames.ptr(), 3u, 8u, kFnSafeStringDtor, 0u, 0u);
    callVoid(kFnFinalizeUpdate, self);
}

inline void setLayerWeightsForCurrentSlot(u8* self, f32 weight) {
    const u32 curSlot = static_cast<u32>(getCurrentSlotS32(self));
    const u16 flags = readU16(addGuestOffsetConst(self, 0x36u));
    u8* const asCtrl = readPtr(self);
    callVoid(kFnSetAnimLayerWeight, asCtrl, 0u, curSlot, weight);
    if (((flags >> 6) & 1u) != 0u) {
        callVoid(kFnSetAnimLayerWeight, asCtrl, 1u, curSlot, weight);
    }
}

} // namespace detail_0330009c_part2
#endif

namespace ksys {

void updateAnimController_032fa8c8(u8* self, u32 isSubAnimActive, u32 forceStopSlots,
                                   f32 speedScale, f32 rateScale) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0330009c_part2;

    botw::GuestLocal<std::array<SafeStringLocal, 3>> curNames{};
    for (u32 idx = 0u; idx < 3u; ++idx) {
        u8* const slotName = callPtr(kFnGetAnimName, readPtr(self), 0u, idx);
        (*curNames.ptr())[idx].vtblAddr = kSafeStringVtblAddr;
        (*curNames.ptr())[idx].cstrAddr = readU32(slotName);
    }

    if (((readU16(addGuestOffsetConst(self, 0x36u)) >> 3) & 1u) != 0u) {
        finalizeUpdate(self, curNames);
        return;
    }

    u8* const slot0CurName = reinterpret_cast<u8*>(curNames.ptr());
    vcallSafeStr<void>(slot0CurName, 0x1cu);
    vcallSafeStr<void>(slot0CurName, 0x1cu);
    const u32 slot0BeforeStopA = readU32(slot0CurName);
    vcallSafeStr<void>(guestPtr(kStopAnimAStrAddr), 0x1cu);
    if (slot0BeforeStopA == readGuestU32(kStopAnimAStrAddr)) {
        callVoid(kFnResetAnimController, self, 1u, 1u);
        finalizeUpdate(self, curNames);
        return;
    }

    const u8 nullChar = readGuestU8(kNullCharAddr);
    if (compareCStrings(readU32(slot0CurName), readGuestU32(kStopAnimAStrAddr), nullChar) ||
        safeStringEquals(slot0CurName, guestPtr(kStopAnimBStrAddr), nullChar)) {
        callVoid(kFnResetAnimController, self, 1u, 1u);
        finalizeUpdate(self, curNames);
        return;
    }

    u32 cancelFlag = 0u;
    if (checkTagOnSlot(self, 0u, 0u, kInterruptTagStrAddr) == 0 &&
        ((readU16(addGuestOffsetConst(self, 0x36u)) >> 4) & 1u) != 0u) {
        cancelFlag = 1u;
    }

    u32 overrideFlag = 0u;
    const s32 tagRes2 = checkTagOnSlot(self, 0u, 0u, kInterruptTagStrAddr);
    const u16 flagsBeforeClear = readU16(addGuestOffsetConst(self, 0x36u));
    if (tagRes2 == 0 && ((flagsBeforeClear >> 5) & 1u) != 0u) {
        overrideFlag = 1u;
    }

    writeU16(addGuestOffset(self, 0x36u), static_cast<u16>(flagsBeforeClear & 0xffcfu));

    bool isOverlayAnim = false;
    const s32 animEnded = callS32(kFnCheckAnimState, readPtr(self), 0u, 0u);
    const f32 defaultAnimVal = readGuestF32(kDefaultAnimFloatAddr);

    if (animEnded != 0) {
        const s32 hasStopTag = checkTagOnSlot(self, 0u, 0u, kStopTagStrAddr);
        const u16 flags = readU16(addGuestOffsetConst(self, 0x36u));
        writeU16(addGuestOffset(self, 0x36u), static_cast<u16>(flags | 0x04u));
        if (hasStopTag != 0 && ((flags >> 2) & 1u) == 0u) {
            finalizeUpdate(self, curNames);
            return;
        }
    } else {
        writeU16(addGuestOffset(self, 0x36u),
                 static_cast<u16>(readU16(addGuestOffsetConst(self, 0x36u)) & 0xfffbu));

        if (safeStringEquals(slot0CurName, guestPtr(kOverlayAnimStrAddr), nullChar)) {
            isOverlayAnim = true;
        } else if (safeStringEquals(slot0CurName, guestPtr(kResetAnimStrAddr), nullChar)) {
            writeU8(addGuestOffset(self, 0x04u), 0u);
            writeU8(addGuestOffset(self, 0x05u), 0u);
            stopAnimSlotWithLayer1(self, 1u, nullChar);
            stopAnimSlotWithLayer1(self, 2u, nullChar);
        } else {
            bool handledIdleCheck = false;
            if (safeStringEquals(slot0CurName, guestPtr(kIdleCheckAnimStrAddr), nullChar) &&
                *readPtr(addGuestOffsetConst(self, 0x2cu)) == nullChar) {
                handledIdleCheck = true;
                writeU8(addGuestOffset(self, 0x04u), 0u);
                writeU8(addGuestOffset(self, 0x05u), 0u);
                stopAnimSlotWithLayer1(self, 1u, nullChar);
                stopAnimSlotWithLayer1(self, 2u, nullChar);
                if (readU8(addGuestOffsetConst(self, 0x07u)) == 0u) {
                    finalizeUpdate(self, curNames);
                    return;
                }
            }

            if (!handledIdleCheck) {
                const bool activeMatchesSlot0 =
                    (*readPtr(addGuestOffsetConst(self, 0x24u)) != nullChar) &&
                    safeStringEquals(slot0CurName, addGuestOffset(self, 0x24u), nullChar);

                if (!activeMatchesSlot0) {
                    const u32 effectiveCancel =
                        (overrideFlag != 0u || cancelFlag != 0u) ? 1u : cancelFlag;
                    const s32 tagRes = checkTagOnSlot(self, 0u, 0u, kInterruptTagStrAddr);
                    callVoid(kFnResetAnimController, self, (effectiveCancel ^ 1u) & 0xffu,
                             (static_cast<u32>(tagRes) ^ 1u) & 0xffu);
                    callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x24u),
                             guestPtr(kEmptySafeStringAddr));
                    writeU8(addGuestOffset(self, 0x34u), 0u);
                    callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x2cu),
                             guestPtr(kEmptySafeStringAddr));
                    writeU8(addGuestOffset(self, 0x35u), 0u);
                    if (effectiveCancel == 0u) {
                        finalizeUpdate(self, curNames);
                        return;
                    }
                } else {
                    const s32 activePrio =
                        static_cast<s32>(static_cast<s8>(readU8(addGuestOffsetConst(self, 0x34u))));
                    const s32 pendingPrio =
                        static_cast<s32>(static_cast<s8>(readU8(addGuestOffsetConst(self, 0x35u))));
                    if (*readPtr(addGuestOffsetConst(self, 0x2cu)) != nullChar &&
                        pendingPrio >= activePrio) {
                        playPendingAnimOnSlot0(self, nullChar, defaultAnimVal);
                        callVoid(kFnResetAnimController, self, 1u, 0u);
                        callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x24u),
                                 addGuestOffset(self, 0x2cu));
                        writeU8(addGuestOffset(self, 0x34u),
                                readU8(addGuestOffsetConst(self, 0x35u)));
                        callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x2cu),
                                 guestPtr(kEmptySafeStringAddr));
                        writeU8(addGuestOffset(self, 0x35u), 0u);
                        finalizeUpdate(self, curNames);
                        return;
                    }
                    if (cancelFlag == 0u) {
                        finalizeUpdate(self, curNames);
                        return;
                    }
                }
            }
        }
    }

    if (*readPtr(addGuestOffsetConst(self, 0x2cu)) != nullChar) {
        playPendingAnimOnSlot0(self, nullChar, defaultAnimVal);
        callVoid(kFnResetAnimController, self, 1u, 0u);
        callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x24u), addGuestOffset(self, 0x2cu));
        writeU8(addGuestOffset(self, 0x34u), readU8(addGuestOffsetConst(self, 0x35u)));
        callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x2cu), guestPtr(kEmptySafeStringAddr));
        const u16 flags = readU16(addGuestOffsetConst(self, 0x36u));
        writeU8(addGuestOffset(self, 0x35u), 0u);
        if (((flags >> 9) & 1u) != 0u) {
            writeU16(addGuestOffset(self, 0x36u), static_cast<u16>((flags | 0x400u) & 0xfdffu));
        } else {
            writeU16(addGuestOffset(self, 0x36u), static_cast<u16>(flags & 0xf9ffu));
        }
        finalizeUpdate(self, curNames);
        return;
    }

    callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x24u), guestPtr(kEmptySafeStringAddr));
    const f32 oneVal = readGuestF32(kOneFloatAddr);
    const f32 halfVal = readGuestF32(kHalfFloatAddr);
    const f32 zeroVal = readGuestF32(kZeroFloatAddr);
    writeU8(addGuestOffset(self, 0x34u), 0u);

    const u8 initialSubState = readU8(addGuestOffsetConst(self, 0x20u));
    if (initialSubState <= 2u && !(readF32(addGuestOffsetConst(self, 0x14u)) < zeroVal) &&
        readU32(addGuestOffsetConst(self, 0x10u)) != 0u) {
        callVoid(kFnUpdateAnimState, self, rateScale * readF32(addGuestOffsetConst(self, 0x18u)));
        stopAnimSlotWithLayer1(self, 0u, nullChar);

        u8* const subAnimObj = readPtr(addGuestOffsetConst(self, 0x10u));
        const f32 curTimer = readF32(addGuestOffsetConst(self, 0x14u));
        const f32 maxTimer = readF32(addGuestOffsetConst(subAnimObj, 0x40u));
        const f32 baseOffset = readF32(addGuestOffsetConst(subAnimObj, 0x38u));

        if (!(curTimer < maxTimer)) {
            callVoid(kFnStopAnimSlotForce, self, 0u, static_cast<u32>(getAlternateSlotS32(self)));
            callVoid(kFnSetSlotBlendWeight, self, readPtr(self),
                     static_cast<u32>(getCurrentSlotS32(self)), oneVal);
            writeU8(addGuestOffset(self, 0x20u), 1u);
            writeF32(addGuestOffset(self, 0x14u), defaultAnimVal);
            finalizeUpdate(self, curNames);
            return;
        }

        botw::GuestLocal<botw::be<u32>> modeLocal{};
        *modeLocal.ptr() = static_cast<u32>(readU8(addGuestOffsetConst(self, 0x05u)));
        u8* const targetSubAnim = callPtr(kFnSelectSubAnimName, subAnimObj, modeLocal.ptr());
        const s32 altSlot = getAlternateSlotS32(self);
        u8* const curAltSlotName = addGuestOffset(slot0CurName, static_cast<u32>(altSlot) * 8u);

        if (!safeStringEquals(curAltSlotName, targetSubAnim, nullChar)) {
            const u32 isGtHalf = (readF32(addGuestOffsetConst(self, 0x1cu)) > halfVal) ? 1u : 0u;
            callVoid(kFnSetChannelBitMask, readPtr(self), 0x42u, 0x13u, isGtHalf, 0u);

            const s32 curSlot = getCurrentSlotS32(self);
            const u16 flags = readU16(addGuestOffsetConst(self, 0x36u));
            const u32 dstSlot = static_cast<u32>(static_cast<s32>(static_cast<s8>(3 - curSlot)));
            if (isGtHalf != 0u) {
                writeU16(addGuestOffset(self, 0x36u), static_cast<u16>(flags | 0x100u));
            } else {
                writeU16(addGuestOffset(self, 0x36u), static_cast<u16>(flags & 0xfeffu));
            }
            callVoid(kFnStartAnim, readPtr(self), targetSubAnim, 0u, dstSlot, 1u, defaultAnimVal,
                     defaultAnimVal);

            if (shouldSyncLayer1(self, dstSlot, nullChar)) {
                callVoid(kFnStartAnim, readPtr(self), targetSubAnim, 1u, dstSlot, 1u,
                         defaultAnimVal, defaultAnimVal);
                callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, dstSlot, dstSlot);
                vcallSafeStr<void>(getSlotNamePtr(self, dstSlot), 0x14u, targetSubAnim);
            }
        }

        const f32 frameCount = getTagFloatOnSlot(
            self, 0u, static_cast<u32>(getAlternateSlotS32(self)), kFrameCountTagStrAddr);
        const f32 normFrame = (baseOffset - readF32(addGuestOffsetConst(self, 0x14u))) / frameCount;
        callVoid(kFnSetAnimNormalizedFrame, readPtr(self), 0u,
                 static_cast<u32>(getAlternateSlotS32(self)), normFrame);

        const f32 weightCur = readF32(addGuestOffsetConst(self, 0x14u)) / maxTimer;
        callVoid(kFnSetSlotBlendWeight, self, readPtr(self),
                 static_cast<u32>(getCurrentSlotS32(self)), weightCur);

        const f32 weightAlt = oneVal - (readF32(addGuestOffsetConst(self, 0x14u)) / maxTimer);
        callVoid(kFnSetSlotBlendWeight, self, readPtr(self),
                 static_cast<u32>(getAlternateSlotS32(self)), weightAlt);

        writeF32(addGuestOffset(self, 0x14u), defaultAnimVal);
        writeU8(addGuestOffset(self, 0x20u), 2u);
        finalizeUpdate(self, curNames);
        return;
    }

    u8 subState = readU8(addGuestOffsetConst(self, 0x20u));
    writeF32(addGuestOffset(self, 0x14u), defaultAnimVal);
    writeF32(addGuestOffset(self, 0x18u), oneVal);

    if (static_cast<u32>(subState) - 2u < 3u) {
        if (isSubAnimActive != 0u && readU32(addGuestOffsetConst(self, 0x10u)) != 0u) {
            callVoid(kFnUpdateAnimState, self, defaultAnimVal);
            callVoid(kFnStopAnimSlotForce, self, 0u, 0u);

            if (readU8(addGuestOffsetConst(self, 0x20u)) < 3u) {
                const u32 isGtHalf =
                    (readF32(addGuestOffsetConst(self, 0x1cu)) > halfVal) ? 1u : 0u;
                callVoid(kFnSetChannelBitMask, readPtr(self), 0x42u, 0x13u, isGtHalf, 0u);
                const u8 swappedSlot =
                    static_cast<u8>(3 - static_cast<s32>(readU8(addGuestOffsetConst(self, 0x22u))));
                writeU8(addGuestOffset(self, 0x22u), swappedSlot);
                const s32 prevSlot =
                    static_cast<s32>(static_cast<s8>(3 - static_cast<s32>(swappedSlot)));
                callVoid(kFnStopAnimSlotOpt, self, 0u, static_cast<u32>(prevSlot), 0u);
                callVoid(kFnSetSlotBlendWeight, self, readPtr(self),
                         static_cast<u32>(getCurrentSlotS32(self)), oneVal);
                writeU8(addGuestOffset(self, 0x20u), 3u);
            }

            botw::GuestLocal<botw::be<u32>> modeLocal{};
            *modeLocal.ptr() = static_cast<u32>(readU8(addGuestOffsetConst(self, 0x05u)));
            u8* const targetSubAnim = callPtr(
                kFnSelectSubAnimName, readPtr(addGuestOffsetConst(self, 0x10u)), modeLocal.ptr());
            u8* const curSlotNamePtr = callPtr(kFnGetCachedSlotName, curNames.ptr(),
                                               static_cast<u32>(getCurrentSlotS32(self)));
            if (callS32(kFnSafeStringEquals, curSlotNamePtr, targetSubAnim) == 0) {
                callVoid(kFnPlayAnimSimple, self, targetSubAnim, 0u,
                         static_cast<u32>(getCurrentSlotS32(self)));
                u8* const subAnimObj = readPtr(addGuestOffsetConst(self, 0x10u));
                const f32 frameCount = getTagFloatOnSlot(
                    self, 0u, static_cast<u32>(getCurrentSlotS32(self)), kFrameCountTagStrAddr);
                const f32 normFrame = readF32(addGuestOffsetConst(subAnimObj, 0x38u)) / frameCount;
                callVoid(kFnSetAnimNormalizedFrame, readPtr(self), 0u,
                         static_cast<u32>(getCurrentSlotS32(self)), normFrame);
            }

            bool shouldFreeze = (readU8(addGuestOffsetConst(self, 0x20u)) == 4u);
            if (!shouldFreeze) {
                botw::GuestLocal<SafeStringLocal> triggerTag{};
                triggerTag->cstrAddr = readGuestU32(kTriggerTagStrAddr);
                triggerTag->vtblAddr = readGuestU32(kTriggerTagStrAddr + 4u);
                if (callS32(kFnCheckAnimTrigger, readPtr(self), 0x37u, 0u, 0u,
                            static_cast<u32>(getCurrentSlotS32(self)), triggerTag.ptr(), 1u) != 0) {
                    shouldFreeze = true;
                }
            }

            if (shouldFreeze) {
                setRateOnSlot(self, 0u, static_cast<u32>(getCurrentSlotS32(self)), zeroVal);
                writeU8(addGuestOffset(self, 0x20u), 4u);
            } else {
                const f32 duration = getTagFloatOnSlot(
                    self, 0u, static_cast<u32>(getCurrentSlotS32(self)), kDurationTagStrAddr);
                u8* const subAnimObj = readPtr(addGuestOffsetConst(self, 0x10u));
                const f32 paramA = readF32(addGuestOffsetConst(subAnimObj, 0x10u));
                const f32 paramB = readF32(addGuestOffsetConst(subAnimObj, 0x14u));
                const f32 paramC = readF32(addGuestOffsetConst(subAnimObj, 0x18u));
                const f32 scaleDenom = paramC / (paramA * paramB);
                const f32 targetDist = readF32(addGuestOffsetConst(subAnimObj, 0x48u));
                const f32 fps = readGuestF32(kFramesPerSecFloatAddr);
                const f32 computedRate = ((targetDist / fps) / duration) / scaleDenom;
                setRateOnSlot(self, 0u, static_cast<u32>(getCurrentSlotS32(self)), computedRate);
            }
            finalizeUpdate(self, curNames);
            return;
        }

        subState = (subState < 3u) ? 0u : 5u;
        writeU8(addGuestOffset(self, 0x20u), subState);
        writeU32(addGuestOffset(self, 0x10u), 0u);
    }

    if (subState == 5u) {
        if (callS32(kFnCheckAnimState, readPtr(self), 0u,
                    static_cast<u32>(getCurrentSlotS32(self))) == 0) {
            setRateOnSlot(self, 0u, static_cast<u32>(getCurrentSlotS32(self)),
                          speedScale * rateScale);
            finalizeUpdate(self, curNames);
            return;
        }
        callVoid(kFnSetAnimParamFloat, readPtr(self), 1u, 0u, zeroVal);
        callVoid(kFnSetAnimParamFloat, readPtr(self), 9u, 0u, zeroVal);
    }

    const u8 initialMode = readU8(addGuestOffsetConst(self, 0x05u));
    writeU8(addGuestOffset(self, 0x20u), 0u);
    const s32 prevSlot =
        (initialMode == 0u) ? callS32(kFnCheckControllerInput, self) : getCurrentSlotS32(self);

    u8 curMode = 0u;
    u8 nextMode = 0u;
    bool needTransitionCheck = false;

    if (readU8(addGuestOffsetConst(self, 0x04u)) != readU8(addGuestOffsetConst(self, 0x06u))) {
        writeU8(addGuestOffset(self, 0x04u), readU8(addGuestOffsetConst(self, 0x06u)));
        writeU8(addGuestOffset(self, 0x05u), readU8(addGuestOffsetConst(self, 0x07u)));
        callVoid(kFnStopAnimSlotForce, self, 0u, static_cast<u32>(getAlternateSlotS32(self)));
        curMode = readU8(addGuestOffsetConst(self, 0x05u));
        nextMode = readU8(addGuestOffsetConst(self, 0x07u));
        needTransitionCheck = (curMode != nextMode);
    } else {
        curMode = readU8(addGuestOffsetConst(self, 0x05u));
        nextMode = readU8(addGuestOffsetConst(self, 0x07u));
        if (curMode != nextMode) {
            const s32 bit1Set = callS32(kFnTestFlagBit, addGuestOffset(self, 0x36u), 1u);
            if ((bit1Set == 0 && nextMode == 0u) || curMode == 0u) {
                writeU8(addGuestOffset(self, 0x05u), nextMode);
                callVoid(kFnStopAnimSlotForce, self, 0u,
                         static_cast<u32>(getAlternateSlotS32(self)));
                nextMode = readU8(addGuestOffsetConst(self, 0x07u));
                curMode = readU8(addGuestOffsetConst(self, 0x05u));
                needTransitionCheck = (curMode != nextMode);
            } else {
                needTransitionCheck = true;
            }
        } else if (forceStopSlots != 0u) {
            callVoid(kFnStopAnimSlotForce, self, 0u, static_cast<u32>(getCurrentSlotS32(self)));
            callVoid(kFnStopAnimSlotForce, self, 0u, static_cast<u32>(getAlternateSlotS32(self)));
            curMode = readU8(addGuestOffsetConst(self, 0x05u));
            nextMode = readU8(addGuestOffsetConst(self, 0x07u));
            needTransitionCheck = (curMode != nextMode);
        }
    }

    if (needTransitionCheck) {
        if (nextMode == 0u) {
            const f32 phase = getTagFloatOnSlot(self, 0u, static_cast<u32>(getCurrentSlotS32(self)),
                                                kPhaseTagStrAddr);
            nextMode = readU8(addGuestOffsetConst(self, 0x07u));
            bool applyNextMode = true;
            if (nextMode < 2u) {
                botw::GuestLocal<PhaseRangeLocal> rangeA{};
                rangeA->startBits = readGuestU32(kPhaseRangeAAddr);
                rangeA->endBits = readGuestU32(kPhaseRangeAAddr + 4u);
                if (callS32(kFnIsPhaseInRange, rangeA.ptr(), phase) == 0) {
                    botw::GuestLocal<PhaseRangeLocal> rangeB{};
                    rangeB->startBits = readGuestU32(kPhaseRangeBAddr);
                    rangeB->endBits = readGuestU32(kPhaseRangeBAddr + 4u);
                    if (callS32(kFnIsPhaseInRange, rangeB.ptr(), phase) == 0) {
                        applyNextMode = false;
                    }
                }
            }
            if (applyNextMode) {
                curMode = nextMode;
                writeU8(addGuestOffset(self, 0x05u), curMode);
            } else {
                curMode = readU8(addGuestOffsetConst(self, 0x05u));
            }
        } else {
            const f32 blendT = readF32(addGuestOffsetConst(self, 0x08u)) /
                               readF32(addGuestOffsetConst(self, 0x0cu));
            if (!(blendT < oneVal)) {
                callVoid(kFnStopAnimSlotOpt, self, 0u, static_cast<u32>(getCurrentSlotS32(self)),
                         0u);
                const u8 swappedSlot =
                    static_cast<u8>(3 - static_cast<s32>(readU8(addGuestOffsetConst(self, 0x22u))));
                const s32 newSlot = static_cast<s32>(static_cast<s8>(swappedSlot));
                writeU8(addGuestOffset(self, 0x22u), swappedSlot);
                callVoid(kFnSetSlotBlendWeight, self, readPtr(self), static_cast<u32>(newSlot),
                         oneVal);
                writeU8(addGuestOffset(self, 0x05u), readU8(addGuestOffsetConst(self, 0x07u)));
                callVoid(kFnAdvanceBlendTimer, addGuestOffset(self, 0x08u), oneVal);
                writeU8(addGuestOffset(self, 0x21u), 0u);
                finalizeUpdate(self, curNames);
                return;
            }

            if (!(blendT > zeroVal)) {
                u8* const row = callPtr(kFnGetStateRow, guestPtr(kAnimStateTableAddr),
                                        static_cast<u32>(readU8(addGuestOffsetConst(self, 0x04u))));
                u8* const entry = callPtr(kFnGetModeEntry, row, static_cast<u32>(nextMode));
                callVoid(kFnPlayAnimTransition, self, entry, 0u, 0u,
                         static_cast<u32>(getAlternateSlotS32(self)), static_cast<u32>(prevSlot));
            }

            const f32 durAlt = getTagFloatOnSlot(
                self, 0u, static_cast<u32>(getAlternateSlotS32(self)), kDurationTagStrAddr);
            const f32 durCur = getTagFloatOnSlot(
                self, 0u, static_cast<u32>(getCurrentSlotS32(self)), kDurationTagStrAddr);

            f32 delta = zeroVal;
            if (durCur != zeroVal) {
                delta = blendT * ((durAlt / durCur) - oneVal);
            }
            const f32 blendedRate = (speedScale * rateScale) * (delta + oneVal);
            setRateOnSlot(self, 0u, static_cast<u32>(getCurrentSlotS32(self)), blendedRate);

            callVoid(kFnSetSlotBlendWeight, self, readPtr(self),
                     static_cast<u32>(getCurrentSlotS32(self)), oneVal - blendT);
            callVoid(kFnSetSlotBlendWeight, self, readPtr(self),
                     static_cast<u32>(getAlternateSlotS32(self)), blendT);

            u8* const asCtrl = readPtr(self);
            const f32 curPhase =
                callF32(kFnGetNormalizedPhase, asCtrl, static_cast<u32>(getCurrentSlotS32(self)));
            const f32 remappedPhase = callF32(kFnRemapTransitionPhase, self, curPhase);
            callVoid(kFnSetAnimNormalizedFrame, asCtrl, 0u,
                     static_cast<u32>(getAlternateSlotS32(self)), remappedPhase);

            callVoid(kFnAdvanceBlendTimer, addGuestOffset(self, 0x08u), oneVal);
            writeU8(addGuestOffset(self, 0x21u), 0u);
            finalizeUpdate(self, curNames);
            return;
        }
    }

    if (callS32(kFnIsFlagBitClear, addGuestOffset(self, 0x36u), 2u) != 0 && curMode == 0u) {
        finalizeUpdate(self, curNames);
        return;
    }

    u8* const stateRow = callPtr(kFnGetStateRow, guestPtr(kAnimStateTableAddr),
                                 static_cast<u32>(readU8(addGuestOffsetConst(self, 0x04u))));
    u8* const targetAnim = callPtr(kFnGetModeEntry, stateRow, static_cast<u32>(curMode));

    const s32 dstSlot =
        (curMode == 0u) ? callS32(kFnCheckControllerInput, self) : getCurrentSlotS32(self);
    u8* const cachedDstName =
        callPtr(kFnGetCachedSlotName, curNames.ptr(), static_cast<u32>(dstSlot));
    bool needPlay = (callS32(kFnSafeStringEquals, cachedDstName, targetAnim) == 0);
    if (!needPlay) {
        needPlay = (callS32(kFnCheckAnimState, readPtr(self), 0u, static_cast<u32>(dstSlot)) != 0);
    }
    if (needPlay) {
        callVoid(kFnPlayAnimTransition, self, targetAnim, 0u, 0u, static_cast<u32>(dstSlot),
                 static_cast<u32>(prevSlot));
    }

    setRateOnSlot(self, 0u, static_cast<u32>(dstSlot), speedScale * rateScale);

    if (dstSlot == 0) {
        callVoid(kFnStopAnimSlotOpt, self, 0u, 1u, prevSlot != 1 ? 1u : 0u);
        callVoid(kFnStopAnimSlotOpt, self, 0u, 2u, prevSlot != 2 ? 1u : 0u);
    } else {
        if (!isOverlayAnim || readU8(addGuestOffsetConst(self, 0x21u)) == 0u) {
            callVoid(kFnStopAnimSlotOpt, self, 0u, 0u, prevSlot != 0 ? 1u : 0u);
        }
        const s32 altSlot = static_cast<s32>(static_cast<s8>(3 - dstSlot));
        callVoid(kFnStopAnimSlotOpt, self, 0u, static_cast<u32>(altSlot),
                 prevSlot != altSlot ? 1u : 0u);
    }

    const u8 overlayState = readU8(addGuestOffsetConst(self, 0x21u));
    if (overlayState == 1u) {
        u8* const cachedSlot0 = callPtr(kFnGetCachedSlotName, curNames.ptr(), 0u);
        if (callS32(kFnSafeStringEquals, cachedSlot0, guestPtr(kOverlayAnimStrAddr)) != 0) {
            writeU8(addGuestOffset(self, 0x21u), 2u);
        } else {
            bool eventHit = callS32(kFnCheckAnimFrameEvent, readPtr(self), 0u,
                                    static_cast<u32>(getCurrentSlotS32(self)),
                                    readGuestF32(kEventFrameAAttrAddr)) != 0;
            if (!eventHit) {
                eventHit = callS32(kFnCheckAnimFrameEvent, readPtr(self), 0u,
                                   static_cast<u32>(getCurrentSlotS32(self)),
                                   readGuestF32(kEventFrameBAttrAddr)) != 0;
            }
            if (eventHit) {
                callVoid(kFnPlayAnimSimple, self, guestPtr(kOverlayAnimStrAddr), 0u, 0u);
                callVoid(kFnSetSlotBlendWeight, self, readPtr(self), 0u, oneVal);
                setLayerWeightsForCurrentSlot(self, zeroVal);
                u8* const asCtrl = readPtr(self);
                callVoid(kFnSyncAnimFrame, asCtrl, asCtrl, 0u, 0u, 0u,
                         static_cast<u32>(getCurrentSlotS32(self)));
                writeU8(addGuestOffset(self, 0x21u), 2u);
            } else {
                setLayerWeightsForCurrentSlot(self, oneVal);
            }
        }
        finalizeUpdate(self, curNames);
        return;
    }

    if (overlayState == 2u) {
        if (callS32(kFnSafeStringEquals, curNames.ptr(), guestPtr(kOverlayAnimStrAddr)) == 0) {
            callVoid(kFnPostUpdateAS, self);
        } else {
            bool eventHit = callS32(kFnCheckAnimFrameEvent, readPtr(self), 0u, 0u,
                                    readGuestF32(kEventFrameAAttrAddr)) != 0;
            if (!eventHit) {
                eventHit = callS32(kFnCheckAnimFrameEvent, readPtr(self), 0u, 0u,
                                   readGuestF32(kEventFrameBAttrAddr)) != 0;
            }
            if (eventHit) {
                callVoid(kFnStopAnimSlotForce, self, 0u, 0u);
                callVoid(kFnPostUpdateAS, self);
            } else {
                u8* const asCtrl = readPtr(self);
                callVoid(kFnSyncAnimFrame, asCtrl, asCtrl, 0u, 0u, 0u,
                         static_cast<u32>(getCurrentSlotS32(self)));
            }
        }
        finalizeUpdate(self, curNames);
        return;
    }

    setLayerWeightsForCurrentSlot(self, oneVal);
    finalizeUpdate(self, curNames);
#else
    (void)self;
    (void)isSubAnimActive;
    (void)forceStopSlots;
    (void)speedScale;
    (void)rateScale;
#endif
}

u32 requestAnimByPriority_032fe034(u8* self, u8* animName, u32 setBitFlag) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0330009c_part2;

    vcallSafeStr<void>(animName, 0x1cu);
    vcallSafeStr<void>(animName, 0x1cu);
    u8* const specialAnimObj = guestPtr(kPrioritySpecialAnimStrAddr);
    const u32 firstVtblAddr = readU32(addGuestOffsetConst(specialAnimObj, 0x04u));
    const u32 firstFnAddr = readGuestU32(firstVtblAddr + 0x1cu);
    const u32 lhsBeforeFirst = readU32(animName);
    botw::abi::call<void>(firstFnAddr, specialAnimObj);

    bool isFirstMatch = false;
    if (lhsBeforeFirst == readU32(specialAnimObj)) {
        isFirstMatch = true;
    } else {
        const u8 initialNullChar = readGuestU8(kNullCharAddr);
        isFirstMatch = compareCStrings(readU32(animName), readU32(specialAnimObj), initialNullChar);
    }

    vcallSafeStr<void>(animName, 0x1cu);
    vcallSafeStr<void>(animName, 0x1cu);
    u8* const resetAnimObj = guestPtr(kResetAnimStrAddr);
    const u32 lhsBeforeReset = readU32(animName);
    vcallSafeStr<void>(resetAnimObj, 0x1cu);
    if (lhsBeforeReset == readU32(resetAnimObj)) {
        callVoid(kFnClearPendingAnim, self, 0u);
        return 1u;
    }

    const u8 nullChar = readGuestU8(kNullCharAddr);
    if (compareCStrings(readU32(animName), readU32(resetAnimObj), nullChar)) {
        callVoid(kFnClearPendingAnim, self, 0u);
        return 1u;
    }

    if (isFirstMatch && readU8(addGuestOffsetConst(self, 0x05u)) < 3u) {
        return 0u;
    }

    s32 priority = 0;
    for (const AnimPriorityEntry& entry : kAnimPriorityEntries) {
        u8* const entryObj = guestPtr(entry.animNameAddr);
        const bool matched =
            entry.useCachedFirstVtbl
                ? safeStringEqualsWithVtbl(animName, entryObj, firstVtblAddr, nullChar)
                : safeStringEquals(animName, entryObj, nullChar);
        if (matched) {
            priority = entry.priority;
            break;
        }
    }

    const s32 currentPriority =
        static_cast<s32>(static_cast<s8>(readU8(addGuestOffsetConst(self, 0x35u))));
    if (!(priority < currentPriority)) {
        callVoid(kFnSafeStringAssign, addGuestOffset(self, 0x2cu), animName);
        writeU8(addGuestOffset(self, 0x35u), static_cast<u8>(priority));
        if (isFirstMatch) {
            writeU8(addGuestOffset(self, 0x23u), readU8(addGuestOffsetConst(self, 0x05u)));
        }
    }

    const u16 flags = readU16(addGuestOffsetConst(self, 0x36u));
    const u16 updatedFlags =
        (setBitFlag != 0u) ? static_cast<u16>(flags | 0x200u) : static_cast<u16>(flags & 0xfdffu);
    writeU16(addGuestOffset(self, 0x36u), updatedFlags);
    return 1u;
#else
    (void)self;
    (void)animName;
    (void)setBitFlag;
    return 1u;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x032fa8c8, &ksys::updateAnimController_032fa8c8);
BOTW_EXPORT(0x032fe034, &ksys::requestAnimByPriority_032fe034);
