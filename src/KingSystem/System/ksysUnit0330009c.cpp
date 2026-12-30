#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_0330009c {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kHalfFloatAddr = 0x102ac7f4u;
constexpr u32 kOneFloatAddr = 0x102ac7f8u;
constexpr u32 kZeroFloatAddr = 0x102ac7fcu;
constexpr u32 kHeightScaleAddr = 0x102ac834u;
constexpr u32 kIkParamAAddr = 0x102ac838u;
constexpr u32 kAxisNegOneAddr = 0x102ac83cu;
constexpr u32 kLimitCAddr = 0x102ac840u;
constexpr u32 kLimitBAddr = 0x102ac844u;
constexpr u32 kIkParamBAddr = 0x102ac848u;
constexpr u32 kIkLimitFrontBAddr = 0x102ac84cu;
constexpr u32 kIkLimitFrontAAddr = 0x102ac850u;
constexpr u32 kLimitARearAddr = 0x102ac854u;
constexpr u32 kIkLimitRearBAddr = 0x102ac858u;
constexpr u32 kIkLimitRearAAddr = 0x102ac85cu;

constexpr u32 kStopTagStrAddr = 0x102ac96cu;
constexpr u32 kRateTagStrAddr = 0x102ac97cu;
constexpr u32 kMinRateFloatAddr = 0x102acadcu;
constexpr u32 kDefaultAnimFloatAddr = 0x102acae0u;

constexpr u32 kUpVecAddr = 0x10549de8u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kAnimStateTableAddr = 0x1054d810u;

constexpr u32 kFnInitBoneHelper = 0x032f6b7cu;
constexpr u32 kFnCheckControllerInput = 0x032f9420u;
constexpr u32 kFnPostUpdateAS = 0x032f9850u;
constexpr u32 kFnCreateIkSolver = 0x03464be4u;
constexpr u32 kFnStopAnimSlot = 0x0370d910u;
constexpr u32 kFnStartAnim = 0x0370dcf8u;
constexpr u32 kFnStartAnimBlend = 0x0370dcfcu;
constexpr u32 kFnSyncAnimLayer = 0x0370e0acu;
constexpr u32 kFnCheckAnimState = 0x0370e3bcu;
constexpr u32 kFnGetAnimName = 0x0370e458u;
constexpr u32 kFnSetAnimRate = 0x0370e720u;
constexpr u32 kFnCheckAnimTag = 0x03712d8cu;
constexpr u32 kFnFindBoneIndex = 0x03985f28u;

struct SafeStringLocal {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(SafeStringLocal, 0x08);
BOTW_CHECK_OFFSET(SafeStringLocal, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(SafeStringLocal, vtblAddr, 0x04);

struct LimbInitDesc {
    u32 boneName0Addr;
    u32 boneName1Addr;
    u32 boneName2Addr;
    u32 endBoneNameAddr;
    u32 ikAxisZAddr;
    u32 ikLimitAAddr;
    u32 ikLimitBAddr;
    u32 poleXAddr;
    u32 limitAAddr;
};

constexpr std::array<LimbInitDesc, 4> kLimbInitDescs = {{
    {0x102ac860u, 0x102ac868u, 0x102ac870u, 0x102ac8c4u, kAxisNegOneAddr, kIkLimitFrontAAddr,
     kIkLimitFrontBAddr, kAxisNegOneAddr, kHalfFloatAddr},
    {0x102ac878u, 0x102ac880u, 0x102ac888u, 0x102ac8d0u, kAxisNegOneAddr, kIkLimitFrontAAddr,
     kIkLimitFrontBAddr, kOneFloatAddr, kHalfFloatAddr},
    {0x102ac890u, 0x102ac898u, 0x102ac8a0u, 0x102ac8dcu, kOneFloatAddr, kIkLimitRearAAddr,
     kIkLimitRearBAddr, kAxisNegOneAddr, kLimitARearAddr},
    {0x102ac8a8u, 0x102ac8b0u, 0x102ac8b8u, 0x102ac8e8u, kOneFloatAddr, kIkLimitRearAAddr,
     kIkLimitRearBAddr, kOneFloatAddr, kLimitARearAddr},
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

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void writePtr(u8* ptr, const void* value) {
    writeU32(ptr, value != nullptr ? botw::host_to_guest(value) : 0u);
}

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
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

inline u8* getSlotNamePtr(u8* self, u32 slot) {
    return addGuestOffset(self, slot < 3u ? (0x38u + slot * 8u) : 0x38u);
}

inline bool safeStringEquals(u8* lhs, u8* rhs) {
    vcallSafeStr<void>(lhs, 0x1cu);
    vcallSafeStr<void>(lhs, 0x1cu);
    const u32 lhsCstrAddr = readU32(lhs);
    vcallSafeStr<void>(rhs, 0x1cu);
    const u32 rhsCstrAddr = readU32(rhs);
    if (lhsCstrAddr == rhsCstrAddr) {
        return true;
    }

    const u8 nullChar = readGuestU8(kNullCharAddr);
    u32 curL = lhsCstrAddr;
    u32 curR = rhsCstrAddr;
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        const u8 chL = *botw::guest_to_host<const u8>(curL);
        const u8 chR = *botw::guest_to_host<const u8>(curR);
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
    return safeStringEquals(layer1Name, getSlotNamePtr(self, slot));
}

inline void stopAnimSlotWithLayer1(u8* self, u32 slot) {
    botw::GuestLocal<SafeStringLocal> tagStr{};
    tagStr->cstrAddr = readGuestU32(kStopTagStrAddr);
    tagStr->vtblAddr = readGuestU32(kStopTagStrAddr + 4u);
    if (callS32(kFnCheckAnimTag, readPtr(self), 0u, slot, tagStr.ptr()) != 0) {
        callVoid(kFnStopAnimSlot, readPtr(self), 0u, slot, 1u);
    }

    const u16 flags = readU16(addGuestOffsetConst(self, 0x36u));
    if (((flags >> 6) & 1u) != 1u) {
        return;
    }

    bool stopLayer1 = false;
    if (((flags >> 7) & 1u) != 0u) {
        stopLayer1 = true;
    } else {
        u8* const layer1Name = callPtr(kFnGetAnimName, readPtr(self), 1u, slot);
        const u8 nullChar = readGuestU8(kNullCharAddr);
        if (*readPtr(layer1Name) == nullChar ||
            safeStringEquals(layer1Name, getSlotNamePtr(self, slot))) {
            stopLayer1 = true;
        }
    }

    if (stopLayer1) {
        tagStr->cstrAddr = readGuestU32(kStopTagStrAddr);
        tagStr->vtblAddr = readGuestU32(kStopTagStrAddr + 4u);
        if (callS32(kFnCheckAnimTag, readPtr(self), 1u, slot, tagStr.ptr()) != 0) {
            callVoid(kFnStopAnimSlot, readPtr(self), 1u, slot, 1u);
        }
        vcallSafeStr<void>(getSlotNamePtr(self, slot), 0x14u, guestPtr(kEmptySafeStringAddr));
    }
}

} // namespace detail_0330009c
#endif

namespace ksys {

u32 initQuadrupedFootIk_032f705c(u8* self, const u8* initParam, u8* heap, f32 heightScale) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0330009c;

    const f32 scaledOffsetY = readGuestF32(kHeightScaleAddr) * heightScale;
    const u32 modelAddr = readU32(addGuestOffsetConst(initParam, 0x00u));
    writeU32(addGuestOffset(self, 0x184u), modelAddr);
    writeU32(addGuestOffset(self, 0x190u), readU32(addGuestOffsetConst(initParam, 0x04u)));
    writeU32(addGuestOffset(self, 0x194u), readU32(addGuestOffsetConst(initParam, 0x08u)));
    writeU32(addGuestOffset(self, 0x198u), readU32(addGuestOffsetConst(initParam, 0x0cu)));
    writeU32(addGuestOffset(self, 0x188u), 0x400u);

    const u32 zeroBits = readGuestU32(kZeroFloatAddr);
    const u32 upXBits = readGuestU32(kUpVecAddr + 0x00u);
    const u32 upYBits = readGuestU32(kUpVecAddr + 0x04u);
    const u32 upZBits = readGuestU32(kUpVecAddr + 0x08u);
    const u32 ikParamABits = readGuestU32(kIkParamAAddr);
    const u32 ikParamBBits = readGuestU32(kIkParamBAddr);
    const u32 limitBBits = readGuestU32(kLimitBAddr);
    const u32 limitCBits = readGuestU32(kLimitCAddr);

    botw::GuestLocal<std::array<u8, 0x4cu>> ikDescLocal{};
    botw::GuestLocal<SafeStringLocal> boneNameLocal{};
    botw::GuestLocal<botw::be<s32>> boneIdxLocal{};

    for (u32 idx = 0u; idx < 4u; ++idx) {
        const u32 off4 = idx * 4u;
        const u32 off12 = idx * 12u;
        const u32 off20 = idx * 20u;
        const LimbInitDesc& desc = kLimbInitDescs[idx];

        writeU32(addGuestOffset(self, 0x14u + off4), zeroBits);
        writeU32(addGuestOffset(self, 0x24u + off4), zeroBits);
        writeU32(addGuestOffset(self, 0x114u + off12 + 0x00u), zeroBits);
        writeU32(addGuestOffset(self, 0x114u + off12 + 0x04u), zeroBits);
        writeU32(addGuestOffset(self, 0x114u + off12 + 0x08u), zeroBits);
        writeU32(addGuestOffset(self, 0x144u + off12 + 0x00u), upXBits);
        writeU32(addGuestOffset(self, 0x144u + off12 + 0x04u), upYBits);
        writeU32(addGuestOffset(self, 0x144u + off12 + 0x08u), upZBits);

        u8* const ikDesc = ikDescLocal.ptr()->data();
        writeU32(addGuestOffset(ikDesc, 0x00u), readU32(addGuestOffsetConst(initParam, 0x00u)));
        writeU32(addGuestOffset(ikDesc, 0x04u), zeroBits);
        writeU32(addGuestOffset(ikDesc, 0x08u), zeroBits);
        writeU32(addGuestOffset(ikDesc, 0x0cu), readGuestU32(desc.ikAxisZAddr));
        writeU32(addGuestOffset(ikDesc, 0x10u), desc.boneName0Addr);
        writeU32(addGuestOffset(ikDesc, 0x14u), desc.boneName1Addr);
        writeU32(addGuestOffset(ikDesc, 0x18u), desc.boneName2Addr);
        writeU32(addGuestOffset(ikDesc, 0x1cu), 0u);
        writeU32(addGuestOffset(ikDesc, 0x20u), readGuestU32(desc.ikLimitAAddr));
        writeU32(addGuestOffset(ikDesc, 0x24u), readGuestU32(desc.ikLimitBAddr));
        writeU8(addGuestOffset(ikDesc, 0x28u), 0u);
        writeU8(addGuestOffset(ikDesc, 0x29u), 0u);
        writeU32(addGuestOffset(ikDesc, 0x2cu), ikParamABits);
        writeU32(addGuestOffset(ikDesc, 0x30u), ikParamBBits);
        writeU32(addGuestOffset(ikDesc, 0x34u), upXBits);
        writeU32(addGuestOffset(ikDesc, 0x38u), upYBits);
        writeU32(addGuestOffset(ikDesc, 0x3cu), upZBits);
        writeU32(addGuestOffset(ikDesc, 0x40u), upXBits);
        writeU32(addGuestOffset(ikDesc, 0x44u), upYBits);
        writeU32(addGuestOffset(ikDesc, 0x48u), upZBits);

        boneNameLocal->cstrAddr = desc.endBoneNameAddr;
        boneNameLocal->vtblAddr = kSafeStringVtblAddr;
        const s32 boneIdx = callS32(
            kFnFindBoneIndex, readPtr(addGuestOffsetConst(initParam, 0x00u)), boneNameLocal.ptr());
        *boneIdxLocal.ptr() = boneIdx;

        writeU32(addGuestOffset(self, 0x34u + off12 + 0x00u), readGuestU32(desc.poleXAddr));
        writeU32(addGuestOffset(self, 0x34u + off12 + 0x04u), zeroBits);
        writeU32(addGuestOffset(self, 0x34u + off12 + 0x08u), zeroBits);
        writeU32(addGuestOffset(self, 0x64u + off4), readGuestU32(desc.limitAAddr));
        writeU32(addGuestOffset(self, 0x74u + off4), limitBBits);
        writeU32(addGuestOffset(self, 0x84u + off4), limitCBits);
        writeU32(addGuestOffset(self, 0x94u + off12 + 0x00u), zeroBits);
        writeF32(addGuestOffset(self, 0x94u + off12 + 0x04u), scaledOffsetY);
        writeU32(addGuestOffset(self, 0x94u + off12 + 0x08u), zeroBits);

        u8* const ikObj = callPtr(kFnCreateIkSolver, ikDesc, heap);
        writePtr(addGuestOffset(self, 0x04u + off4), ikObj);

        callVoid(kFnInitBoneHelper, addGuestOffset(self, 0xc4u + off20),
                 readPtr(addGuestOffsetConst(initParam, 0x00u)), addGuestOffset(ikObj, 0x54u),
                 boneIdxLocal.ptr(), heap);
        writeU32(addGuestOffset(self, 0x174u + off4), zeroBits);
    }

    writeU32(addGuestOffset(self, 0x188u), readU32(addGuestOffsetConst(self, 0x188u)) | 0x20u);
    return 1u;
#else
    (void)self;
    (void)initParam;
    (void)heap;
    (void)heightScale;
    return 1u;
#endif
}

void updateAnimState_032f9ce4(u8* self, f32 rate) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0330009c;

    const u8 nextMode = readU8(addGuestOffsetConst(self, 0x07u));
    const u8 curMode = readU8(addGuestOffsetConst(self, 0x05u));
    const f32 minRate = readGuestF32(kMinRateFloatAddr);

    if (curMode == nextMode) {
        s32 slot = 0;
        if (curMode == 0u) {
            slot = callS32(kFnCheckControllerInput, self);
        } else {
            slot = static_cast<s32>(static_cast<s8>(readU8(addGuestOffsetConst(self, 0x22u))));
        }
        if (!(rate < minRate)) {
            botw::GuestLocal<SafeStringLocal> rateTag{};
            rateTag->cstrAddr = readGuestU32(kRateTagStrAddr);
            rateTag->vtblAddr = readGuestU32(kRateTagStrAddr + 4u);
            callVoid(kFnSetAnimRate, readPtr(self), 0u, static_cast<u32>(slot), rateTag.ptr(),
                     rate);
        }
        callVoid(kFnPostUpdateAS, self);
        return;
    }

    const s8 nextSlotS8 =
        static_cast<s8>(3 - static_cast<s32>(readU8(addGuestOffsetConst(self, 0x22u))));
    writeU8(addGuestOffset(self, 0x05u), nextMode);
    writeU8(addGuestOffset(self, 0x22u), static_cast<u8>(nextSlotS8));

    u32 slot = static_cast<u32>(static_cast<s32>(nextSlotS8));
    if (nextMode == 0u) {
        slot = static_cast<u32>(callS32(kFnCheckControllerInput, self));
    }

    if (!(rate < minRate)) {
        const u8 stateIdx = readU8(addGuestOffsetConst(self, 0x04u));
        const u8 modeIdx = readU8(addGuestOffsetConst(self, 0x05u));
        u32 tableAddr = kAnimStateTableAddr;
        if (stateIdx < 6u) {
            tableAddr += static_cast<u32>(stateIdx) * 0xdcu;
        }
        if (modeIdx < 5u) {
            tableAddr += static_cast<u32>(modeIdx) * 0x2cu;
        }
        u8* const targetName = guestPtr(tableAddr);

        u8* const curName = callPtr(kFnGetAnimName, readPtr(self), 0u, slot);
        bool needPlay = !safeStringEquals(curName, targetName);
        if (!needPlay) {
            needPlay = (callS32(kFnCheckAnimState, readPtr(self), 0u, slot) != 0);
        }

        if (needPlay) {
            const f32 animVal = readGuestF32(kDefaultAnimFloatAddr);
            callVoid(kFnStartAnim, readPtr(self), targetName, 0u, slot, 1u, animVal, animVal);
            if (shouldSyncLayer1(self, slot, readGuestU8(kNullCharAddr))) {
                callVoid(kFnStartAnim, readPtr(self), targetName, 1u, slot, 1u, animVal, animVal);
                callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, slot, slot);
                vcallSafeStr<void>(getSlotNamePtr(self, slot), 0x14u, targetName);
            }
        }

        botw::GuestLocal<SafeStringLocal> rateTag{};
        rateTag->cstrAddr = readGuestU32(kRateTagStrAddr);
        rateTag->vtblAddr = readGuestU32(kRateTagStrAddr + 4u);
        callVoid(kFnSetAnimRate, readPtr(self), 0u, slot, rateTag.ptr(), rate);
    }

    if (slot == 0u) {
        stopAnimSlotWithLayer1(self, 1u);
        stopAnimSlotWithLayer1(self, 2u);
    } else {
        stopAnimSlotWithLayer1(self, 0u);
        const u32 altSlot =
            static_cast<u32>(static_cast<s32>(static_cast<s8>(3 - static_cast<s32>(slot))));
        stopAnimSlotWithLayer1(self, altSlot);
    }

    callVoid(kFnPostUpdateAS, self);
#else
    (void)self;
    (void)rate;
#endif
}

void playAnimSlot0_032ff5a8(u8* self, u8* name) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0330009c;

    s32 slot = 0;
    if (readU8(addGuestOffsetConst(self, 0x05u)) == 0u) {
        slot = callS32(kFnCheckControllerInput, self);
    } else {
        slot = static_cast<s32>(static_cast<s8>(readU8(addGuestOffsetConst(self, 0x22u))));
    }

    u8* const curName = callPtr(kFnGetAnimName, readPtr(self), 0u, static_cast<u32>(slot));
    const u8 nullChar = readGuestU8(kNullCharAddr);
    const f32 animVal = readGuestF32(kDefaultAnimFloatAddr);

    if (*readPtr(curName) == nullChar || slot == 0) {
        callVoid(kFnStartAnim, readPtr(self), name, 0u, 0u, 1u, animVal, animVal);
        if (shouldSyncLayer1(self, 0u, nullChar)) {
            callVoid(kFnStartAnim, readPtr(self), name, 1u, 0u, 1u, animVal, animVal);
            callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, 0u, 0u);
            vcallSafeStr<void>(getSlotNamePtr(self, 0u), 0x14u, name);
        }
    } else {
        callVoid(kFnStartAnimBlend, readPtr(self), name, 0u, 0u, 0u, static_cast<u32>(slot));
        if (shouldSyncLayer1(self, 0u, nullChar)) {
            callVoid(kFnStartAnimBlend, readPtr(self), name, 1u, 1u, 0u, static_cast<u32>(slot));
            callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, 0u, 0u);
            vcallSafeStr<void>(getSlotNamePtr(self, 0u), 0x14u, name);
        }
    }
#else
    (void)self;
    (void)name;
#endif
}

void playAnimTransition_0330106c(u8* self, u8* name, u32 dstLayer, u32 srcLayer, u32 dstSlot,
                                 u32 srcSlot) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0330009c;

    u8* const srcName = callPtr(kFnGetAnimName, readPtr(self), srcLayer, srcSlot);
    const u8 nullChar = readGuestU8(kNullCharAddr);
    const f32 animVal = readGuestF32(kDefaultAnimFloatAddr);

    if (*readPtr(srcName) == nullChar || (dstLayer == srcLayer && dstSlot == srcSlot)) {
        callVoid(kFnStartAnim, readPtr(self), name, dstLayer, dstSlot, 1u, animVal, animVal);
        if (dstLayer == 0u && shouldSyncLayer1(self, dstSlot, nullChar)) {
            callVoid(kFnStartAnim, readPtr(self), name, 1u, dstSlot, 1u, animVal, animVal);
            callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, dstSlot, dstSlot);
            vcallSafeStr<void>(getSlotNamePtr(self, dstSlot), 0x14u, name);
        }
    } else {
        callVoid(kFnStartAnimBlend, readPtr(self), name, dstLayer, srcLayer, dstSlot, srcSlot);
        if (dstLayer == 0u && srcLayer == 0u && shouldSyncLayer1(self, dstSlot, nullChar)) {
            callVoid(kFnStartAnimBlend, readPtr(self), name, 1u, 1u, dstSlot, srcSlot);
            callVoid(kFnSyncAnimLayer, readPtr(self), 1u, 0u, dstSlot, dstSlot);
            vcallSafeStr<void>(getSlotNamePtr(self, dstSlot), 0x14u, name);
        }
    }
#else
    (void)self;
    (void)name;
    (void)dstLayer;
    (void)srcLayer;
    (void)dstSlot;
    (void)srcSlot;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x032f705c, &ksys::initQuadrupedFootIk_032f705c);
BOTW_EXPORT(0x032f9ce4, &ksys::updateAnimState_032f9ce4);
BOTW_EXPORT(0x032ff5a8, &ksys::playAnimSlot0_032ff5a8);
BOTW_EXPORT(0x0330106c, &ksys::playAnimTransition_0330106c);
