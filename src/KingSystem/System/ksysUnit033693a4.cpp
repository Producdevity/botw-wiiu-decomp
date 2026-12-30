#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033693a4 {

constexpr u32 kVtableActorCollisionSound = 0x102b562cu;
constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kVtableParamQuery = 0x102b52b0u;

constexpr u32 kAddrZeroF32 = 0x102b5484u;
constexpr u32 kAddrOneF32 = 0x102b54c0u;
constexpr u32 kAddrSplashScaleF32 = 0x102b550cu;
constexpr u32 kAddrDefaultInfoF32 = 0x102b5510u;
constexpr u32 kAddrSpecialMatScaleF32 = 0x102b5574u;
constexpr u32 kAddrTangentScaleF32 = 0x102b5578u;
constexpr u32 kAddrMinContactSpeedF32 = 0x102b557cu;
constexpr u32 kAddrDefaultVec3 = 0x10549dd0u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kAddrStrSub1 = 0x102b5490u;
constexpr u32 kAddrStrSub2 = 0x102b5488u;
constexpr u32 kAddrStrSub3 = 0x102b5498u;
constexpr u32 kAddrStrParamInit = 0x102b54a0u;
constexpr u32 kAddrStrMatCheck = 0x102b5514u;
constexpr u32 kAddrStrImpactCheck1 = 0x102b5528u;
constexpr u32 kAddrStrImpactCheck2 = 0x102b5534u;
constexpr u32 kAddrStrImpactKey1 = 0x102b554cu;
constexpr u32 kAddrStrImpactKey2 = 0x102b555cu;
constexpr u32 kAddrStrBodyLayer16 = 0x102b5580u;
constexpr u32 kAddrStrBodyLayer7 = 0x102b559cu;
constexpr u32 kAddrStrMat19Actor = 0x102b55b8u;
constexpr u32 kAddrStrSlideUpdateKey = 0x102b55d4u;
constexpr u32 kAddrStrSlideStartKey = 0x102b55ecu;

constexpr u32 kAddrSoundSystemPtr = 0x1046dd70u;
constexpr u32 kAddrActorInfoMgrPtr = 0x1046ca84u;
constexpr u32 kAddrSoundTablePtr = 0x10470684u;
constexpr u32 kAddrFlagE0ff = 0x1046e0ffu;
constexpr u32 kAddrFlagE10a = 0x1046e10au;

constexpr u32 kFnAlloc = 0x0308e578u;
constexpr u32 kFnActorInfoHasTag = 0x0310e844u;
constexpr u32 kFnActorInfoGetName = 0x0310f5d8u;
constexpr u32 kFnInitSubObj = 0x0333b888u;
constexpr u32 kFnDtorSubObj = 0x0333bcecu;
constexpr u32 kFnGetMatName = 0x0333bd50u;
constexpr u32 kFnCheckContactActive = 0x03364e08u;
constexpr u32 kFnCanPlayMat19 = 0x03365634u;
constexpr u32 kFnCheckMat19Limit = 0x03365708u;
constexpr u32 kFnPlayMat19Sound = 0x03365824u;
constexpr u32 kFnGetSpeedScale = 0x03365ac0u;
constexpr u32 kFnGetVolumeGain = 0x03365b4cu;
constexpr u32 kFnPrepareSoundParam = 0x03365b70u;
constexpr u32 kFnFillSoundInfo = 0x03365c34u;
constexpr u32 kFnResolveImpactId = 0x03365c74u;
constexpr u32 kFnResolveSlideId1 = 0x03367318u;
constexpr u32 kFnResolveSlideId2 = 0x03367670u;
constexpr u32 kFnBaseCtor = 0x03369c98u;
constexpr u32 kFnGetSplashParam = 0x0336d090u;
constexpr u32 kFnNotifyImpact = 0x033719f4u;
constexpr u32 kFnPlaySplashSound = 0x03371d88u;
constexpr u32 kFnStartImpactHandle = 0x03376528u;
constexpr u32 kFnStartSlideHandle = 0x03376754u;
constexpr u32 kFnPlaySoundWithInfo = 0x0337692cu;
constexpr u32 kFnStartSlideSubHandle = 0x03376be0u;
constexpr u32 kFnGetImpactThresh = 0x033789ccu;
constexpr u32 kFnGetBoostScale = 0x03378a14u;
constexpr u32 kFnGetMat19Thresh2 = 0x03378a20u;
constexpr u32 kFnGetMat19Thresh1 = 0x03378a2cu;
constexpr u32 kFnGetMat19Cooldown = 0x03378a38u;
constexpr u32 kFnGetFirstContactSpeed = 0x03378a50u;
constexpr u32 kFnLimiterCanPlay = 0x03378f4cu;
constexpr u32 kFnLimiterRegister = 0x033793acu;
constexpr u32 kFnGetGlobalNameStr = 0x0338c614u;
constexpr u32 kFnGetBodyLayer = 0x03487148u;
constexpr u32 kFnGetBodyPos = 0x034898ecu;
constexpr u32 kFnGetBodyMass = 0x0348cd20u;
constexpr u32 kFnLookupTableRow = 0x03576890u;
constexpr u32 kFnGetImpactPitch = 0x03576a4cu;
constexpr u32 kFnGetImpactVol = 0x03576a8cu;
constexpr u32 kFnGetSlidePitch = 0x03576c0cu;
constexpr u32 kFnGetSlideVol = 0x03576c4cu;
constexpr u32 kFnGetSlideSpeedScale = 0x03576c8cu;
constexpr u32 kFnAttachHandleActor = 0x0359c1ecu;
constexpr u32 kFnGetHandlePos = 0x03b8f1a4u;
constexpr u32 kFnPlayParamSound = 0x03b911c4u;
constexpr u32 kFnQueryParamSound = 0x03b9f900u;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnZeroMem = 0x04211384u;

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* base, u32 offset) { return *guestConstOffset(base, offset); }

inline s8 readGuestS8(const u8* base, u32 offset) {
    return static_cast<s8>(readGuestU8(base, offset));
}

inline u16 readGuestU16(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return static_cast<u16>((static_cast<u16>(p[0]) << 8) | static_cast<u16>(p[1]));
}

inline u32 readGuestU32(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return (static_cast<u32>(p[0]) << 24) | (static_cast<u32>(p[1]) << 16) |
           (static_cast<u32>(p[2]) << 8) | static_cast<u32>(p[3]);
}

inline f32 readGuestF32(const u8* base, u32 offset) {
    return std::bit_cast<f32>(readGuestU32(base, offset));
}

inline u8* readGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<u8>(readGuestU32(base, offset));
}

inline void writeGuestU8(u8* base, u32 offset, u8 val) { *guestOffset(base, offset) = val; }

inline void writeGuestU16(u8* base, u32 offset, u16 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 8);
    p[1] = static_cast<u8>(val);
}

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 24);
    p[1] = static_cast<u8>(val >> 16);
    p[2] = static_cast<u8>(val >> 8);
    p[3] = static_cast<u8>(val);
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline f32 readGlobalF32(u32 addr) { return readGuestF32(botw::guest_to_host<const u8>(addr), 0u); }

inline u8* readGlobalPtr(u32 addr) { return readGuestPtr(botw::guest_to_host<const u8>(addr), 0u); }

inline f32 fsel(f32 cmp, f32 pos, f32 neg) { return cmp >= 0.0f ? pos : neg; }

inline bool isHandleValid(const u8* handleObj, u32 handleId) {
    return handleObj != nullptr && readGuestU32(handleObj, 0x0cu) == handleId;
}

inline void setHandlePos(u8* handleObj, const u8* pos) {
    writeGuestF32(handleObj, 0x7cu, readGuestF32(pos, 0x00u));
    writeGuestF32(handleObj, 0x80u, readGuestF32(pos, 0x04u));
    writeGuestU16(handleObj, 0x54u, static_cast<u16>(readGuestU16(handleObj, 0x54u) | 0x0100u));
    writeGuestF32(handleObj, 0x84u, readGuestF32(pos, 0x08u));
    writeGuestU16(handleObj, 0x56u, static_cast<u16>(readGuestU16(handleObj, 0x56u) | 0x0100u));
}

inline void setHandleVolume(u8* handleObj, f32 vol) {
    writeGuestF32(handleObj, 0x58u, vol);
    writeGuestU16(handleObj, 0x54u, static_cast<u16>(readGuestU16(handleObj, 0x54u) | 0x0001u));
    writeGuestU16(handleObj, 0x56u, static_cast<u16>(readGuestU16(handleObj, 0x56u) | 0x0001u));
}

inline void callSafeStringCheck(u8* safeStr) {
    u8* vtable = readGuestPtr(safeStr, 0x04u);
    u32 fnAddr = readGuestU32(vtable, 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline s32 calcSafeStringLength(u8* safeStr, u8 terminator) {
    callSafeStringCheck(safeStr);
    u32 strAddr = readGuestU32(safeStr, 0x00u);
    s32 len = 0;
    if (*botw::guest_to_host<const u8>(strAddr) != terminator) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                return 0;
            }
            strAddr += 1u;
            if (*botw::guest_to_host<const u8>(strAddr) == terminator) {
                break;
            }
        }
    }
    return len;
}

inline bool safeStringIncludes(u8* hayStr, u32 needleAddr) {
    botw::GuestLocal<std::array<u8, 8>> needleBuf;
    u8* needleStr = needleBuf.ptr()->data();
    writeGuestU32(needleStr, 0x00u, needleAddr);
    writeGuestU32(needleStr, 0x04u, kVtableSafeString);

    u8 terminator = readGlobalU8(kAddrNullChar);
    s32 hayLen = calcSafeStringLength(hayStr, terminator);
    s32 needleLen = calcSafeStringLength(needleStr, terminator);
    s32 maxIdx = hayLen - needleLen;
    if (maxIdx < 0) {
        return false;
    }

    u32 defaultCheckFn = readGuestU32(botw::guest_to_host<const u8>(kVtableSafeString), 0x1cu);
    botw::GuestLocal<std::array<u8, 8>> subBuf;
    u8* subStr = subBuf.ptr()->data();

    for (s32 idx = 0; idx <= maxIdx; ++idx) {
        u32 startAddr = readGuestU32(hayStr, 0x00u) + static_cast<u32>(idx);
        writeGuestU32(subStr, 0x00u, startAddr);
        writeGuestU32(subStr, 0x04u, kVtableSafeString);

        botw::abi::call<void>(defaultCheckFn, subStr);
        callSafeStringCheck(subStr);
        u32 subPtr = readGuestU32(subStr, 0x00u);
        callSafeStringCheck(needleStr);
        u32 needlePtr = readGuestU32(needleStr, 0x00u);

        if (subPtr == needlePtr || needleLen <= 0) {
            return true;
        }

        u32 pSub = readGuestU32(subStr, 0x00u);
        u32 pNeedle = readGuestU32(needleStr, 0x00u);
        bool matched = true;
        s32 rem = needleLen;
        while (true) {
            u8 cSub = *botw::guest_to_host<const u8>(pSub);
            u8 cNeedle = *botw::guest_to_host<const u8>(pNeedle);
            if (cSub != cNeedle) {
                matched = false;
                break;
            }
            if (cSub == terminator) {
                break;
            }
            --rem;
            if (rem == 0) {
                break;
            }
            pSub += 1u;
            pNeedle += 1u;
        }
        if (matched) {
            return true;
        }
    }
    return false;
}

inline bool safeStringEquals(u8* lhsStr, u32 rhsAddr) {
    botw::GuestLocal<std::array<u8, 8>> rhsBuf;
    u8* rhsStr = rhsBuf.ptr()->data();
    writeGuestU32(rhsStr, 0x00u, rhsAddr);
    writeGuestU32(rhsStr, 0x04u, kVtableSafeString);

    callSafeStringCheck(lhsStr);
    callSafeStringCheck(lhsStr);
    u32 lhsPtr = readGuestU32(lhsStr, 0x00u);
    callSafeStringCheck(rhsStr);
    u32 rhsPtr = readGuestU32(rhsStr, 0x00u);
    if (lhsPtr == rhsPtr) {
        return true;
    }

    u32 pLhs = readGuestU32(lhsStr, 0x00u);
    u32 pRhs = readGuestU32(rhsStr, 0x00u);
    u8 terminator = readGlobalU8(kAddrNullChar);
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        u8 cLhs = *botw::guest_to_host<const u8>(pLhs);
        u8 cRhs = *botw::guest_to_host<const u8>(pRhs);
        if (cLhs != cRhs) {
            return false;
        }
        if (cLhs == terminator) {
            return true;
        }
        pLhs += 1u;
        pRhs += 1u;
    }
    return false;
}

inline void readActorPosition(u8* self, u8* actor, u8* outPos) {
    writeGuestU32(outPos, 0x00u, readGuestU32(actor, 0x204u));
    writeGuestU32(outPos, 0x04u, readGuestU32(actor, 0x214u));
    writeGuestU32(outPos, 0x08u, readGuestU32(actor, 0x224u));
    if ((readGuestU16(self, 0x60u) & 0x0200u) != 0u) {
        u8* body = readGuestPtr(actor, 0xf4u);
        if (body != nullptr) {
            botw::abi::call<void>(kFnGetBodyPos, body, outPos);
        }
    }
}

inline void initSoundInfoBuffer(u8* info, f32 zero, f32 one) {
    writeGuestF32(info, 0x18u, one);
    writeGuestF32(info, 0x1cu, zero);
    writeGuestU32(info, 0x04u, 0u);
    writeGuestF32(info, 0x14u, readGlobalF32(kAddrDefaultInfoF32));
    writeGuestF32(info, 0x08u, one);
    writeGuestU8(info, 0x20u, 0u);
    writeGuestF32(info, 0x10u, one);
    writeGuestU32(info, 0x00u, 0u);
    writeGuestF32(info, 0x24u, zero);
    writeGuestF32(info, 0x0cu, one);
    botw::abi::call<void>(kFnInitSubObj, guestOffset(info, 0x28u));
    botw::abi::call<void>(kFnInitSubObj, guestOffset(info, 0x34u));
    writeGuestU32(info, 0x44u, 0u);
    writeGuestU32(info, 0x40u, 0u);
}

inline void applyGainToHandle(u8* handleSlot, f32 gain, f32 zero) {
    if (gain < zero) {
        return;
    }
    u8* handleObj = readGuestPtr(handleSlot, 0x00u);
    f32 curVol = isHandleValid(handleObj, readGuestU32(handleSlot, 0x04u))
                     ? readGuestF32(handleObj, 0x58u)
                     : zero;
    f32 scaled = static_cast<f32>(curVol * gain);
    if (isHandleValid(handleObj, readGuestU32(handleSlot, 0x04u))) {
        setHandleVolume(handleObj, fsel(scaled, scaled, zero));
    }
}

inline void clearHandleStopFlags(u8* handleSlot) {
    u8* handleObj = readGuestPtr(handleSlot, 0x00u);
    if (handleObj == nullptr) {
        return;
    }
    if (readGuestU32(handleObj, 0x0cu) == readGuestU32(handleSlot, 0x04u)) {
        writeGuestU32(handleObj, 0x00u, readGuestU32(handleObj, 0x00u) & ~0x00000002u);
        handleObj = readGuestPtr(handleSlot, 0x00u);
    }
    if (handleObj != nullptr) {
        writeGuestU32(handleObj, 0x00u, readGuestU32(handleObj, 0x00u) & ~0x00000008u);
    }
}

} // namespace detail_033693a4
#endif

u8* constructActorCollisionSound(u8* self, u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033693a4;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnAlloc, 0x80u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::abi::call<void>(kFnBaseCtor, self, actor);
    const f32 zero = readGlobalF32(kAddrZeroF32);
    writeGuestU32(self, 0x08u, kVtableActorCollisionSound);
    writeGuestF32(self, 0x10u, zero);
    writeGuestF32(self, 0x0cu, zero);

    u8* handleBlock = guestOffset(self, 0x14u);
    if (handleBlock == nullptr) {
        handleBlock = botw::abi::call<u8*>(kFnAlloc, 0x10u);
    }
    if (handleBlock != nullptr) {
        writeGuestU32(handleBlock, 0x04u, 0u);
        writeGuestU32(handleBlock, 0x08u, 0u);
        writeGuestU32(handleBlock, 0x00u, 0u);
        writeGuestU32(handleBlock, 0x0cu, 0u);
    }

    const u8* defaultVec = botw::guest_to_host<const u8>(kAddrDefaultVec3);
    writeGuestU32(self, 0x24u, readGuestU32(defaultVec, 0x00u));
    writeGuestU32(self, 0x28u, readGuestU32(defaultVec, 0x04u));
    writeGuestU32(self, 0x2cu, readGuestU32(defaultVec, 0x08u));
    writeGuestU32(self, 0x30u, readGuestU32(defaultVec, 0x00u));
    writeGuestU32(self, 0x34u, readGuestU32(defaultVec, 0x04u));
    writeGuestU32(self, 0x38u, readGuestU32(defaultVec, 0x08u));

    botw::abi::call<void>(kFnInitSubObj, guestOffset(self, 0x3cu));
    writeGuestF32(self, 0x4cu, zero);
    writeGuestU16(self, 0x52u, 0u);
    writeGuestF32(self, 0x48u, zero);
    writeGuestU16(self, 0x50u, 0u);
    botw::abi::call<void>(kFnZeroMem, guestOffset(self, 0x54u), 0x0cu);

    u8* flagsPtr = guestOffset(self, 0x60u);
    if (flagsPtr == nullptr) {
        flagsPtr = botw::abi::call<u8*>(kFnAlloc, 0x02u);
    }
    if (flagsPtr != nullptr) {
        writeGuestU16(flagsPtr, 0x00u, 0u);
    }

    u8* statePtr = guestOffset(self, 0x62u);
    if (statePtr == nullptr) {
        statePtr = botw::abi::call<u8*>(kFnAlloc, 0x01u);
    }
    if (statePtr != nullptr) {
        writeGuestU8(statePtr, 0x00u, 0u);
    }

    writeGuestU8(self, 0x68u, 0u);
    writeGuestU8(self, 0x65u, 0u);
    writeGuestU8(self, 0x66u, 0u);
    writeGuestU8(self, 0x63u, 0u);
    writeGuestU8(self, 0x67u, 0u);
    writeGuestU8(self, 0x64u, 0u);

    u8* extraPtr = guestOffset(self, 0x6cu);
    if (extraPtr == nullptr) {
        extraPtr = botw::abi::call<u8*>(kFnAlloc, 0x04u);
    }
    if (extraPtr != nullptr) {
        writeGuestU32(extraPtr, 0x00u, 0u);
    }

    writeGuestF32(self, 0x74u, zero);
    writeGuestF32(self, 0x7cu, zero);
    writeGuestF32(self, 0x70u, zero);
    writeGuestF32(self, 0x78u, zero);

    u8* ownerActor = readGuestPtr(self, 0x00u);
    bool hasCustomParam = false;
    u8* soundComp = readGuestPtr(ownerActor, 0x398u);
    if (soundComp != nullptr) {
        u8* paramBank = readGuestPtr(soundComp, 0x40u);
        if (paramBank != nullptr) {
            botw::GuestLocal<std::array<u8, 12>> paramBuf;
            u8* param = paramBuf.ptr()->data();
            writeGuestU8(param, 0x04u, 0u);
            writeGuestU32(param, 0x08u, kVtableParamQuery);
            writeGuestU32(param, 0x00u, 0u);
            botw::abi::call<void>(kFnQueryParamSound, paramBank, param,
                                  botw::guest_to_host<u8>(kAddrStrParamInit));
            hasCustomParam = (readGuestU32(param, 0x00u) != 0u);
        }
    }

    u16 initMask = hasCustomParam ? 0x0802u : 0x0002u;
    writeGuestU16(self, 0x60u, static_cast<u16>(readGuestU16(self, 0x60u) | initMask));

    ownerActor = readGuestPtr(self, 0x00u);
    if (safeStringIncludes(guestOffset(ownerActor, 0x04u), kAddrStrSub1)) {
        ownerActor = readGuestPtr(self, 0x00u);
        if (safeStringIncludes(guestOffset(ownerActor, 0x04u), kAddrStrSub2)) {
            writeGuestU16(self, 0x60u, static_cast<u16>(readGuestU16(self, 0x60u) | 0x0004u));
        }
    }

    ownerActor = readGuestPtr(self, 0x00u);
    if (safeStringIncludes(guestOffset(ownerActor, 0x04u), kAddrStrSub3)) {
        writeGuestU16(self, 0x60u, static_cast<u16>(readGuestU16(self, 0x60u) | 0x0200u));
    }

    writeGuestU32(self, 0x54u, 0u);
    writeGuestU32(self, 0x58u, 0u);
    writeGuestU32(self, 0x5cu, 0u);
    writeGuestU8(self, 0x62u, static_cast<u8>(readGuestU8(self, 0x62u) | 0x03u));
    return self;
#else
    (void)actor;
    return self;
#endif
}
BOTW_EXPORT(0x033645cc, &constructActorCollisionSound);

void updateSlideSubSound(u8* self, u8* actor, u8* mat, f32 speed, f32 slideParam, f32 wetRatio,
                         f32 volumeScale) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033693a4;

    u8* mainHandle = readGuestPtr(self, 0x14u);
    u32 mainId = readGuestU32(self, 0x18u);
    if (!isHandleValid(mainHandle, mainId)) {
        return;
    }

    u8* soundMgr = readGuestPtr(readGlobalPtr(kAddrSoundSystemPtr), 0x54u);
    if (soundMgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* pos = posBuf.ptr()->data();
    if (readGuestU32(mainHandle, 0x0cu) == mainId) {
        botw::abi::call<void>(kFnGetHandlePos, mainHandle, pos);
    }

    u16 flags = readGuestU16(self, 0x60u);
    const f32 zero = readGlobalF32(kAddrZeroF32);
    u8* subSlot = guestOffset(self, 0x1cu);

    if ((flags & 0x0001u) == 0u) {
        u8* soundComp = readGuestPtr(actor, 0x398u);
        if (soundComp == nullptr) {
            return;
        }
        u8* paramBank = readGuestPtr(soundComp, 0x44u);
        if (paramBank == nullptr) {
            return;
        }

        u8* subHandle = readGuestPtr(self, 0x1cu);
        if (!isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
            u8* limiter = readGuestPtr(soundMgr, 0xa0u);
            if (limiter != nullptr) {
                botw::GuestLocal<std::array<u8, 4>> typeBuf;
                writeGuestU32(typeBuf.ptr()->data(), 0u, 2u);
                if (botw::abi::call<u32>(kFnLimiterCanPlay, limiter, typeBuf.ptr()->data(), pos,
                                         0u) == 0u) {
                    return;
                }
            }

            botw::GuestLocal<std::array<u8, 12>> paramBuf;
            u8* param = paramBuf.ptr()->data();
            writeGuestU8(param, 0x04u, 0u);
            writeGuestU32(param, 0x08u, kVtableParamQuery);
            writeGuestU32(param, 0x00u, 0u);
            if (botw::abi::call<u32>(kFnQueryParamSound, paramBank, param,
                                     botw::guest_to_host<u8>(kAddrStrSlideUpdateKey)) != 0u) {
                botw::abi::call<void>(kFnPrepareSoundParam, self, actor, mat, speed);
                botw::abi::call<void>(kFnPlayParamSound, paramBank, param, subSlot);
            }

            subHandle = readGuestPtr(self, 0x1cu);
            if (!isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
                return;
            }
            clearHandleStopFlags(subSlot);
            if (limiter != nullptr) {
                botw::GuestLocal<std::array<u8, 4>> typeBuf;
                writeGuestU32(typeBuf.ptr()->data(), 0u, 2u);
                botw::abi::call<void>(kFnLimiterRegister, limiter, typeBuf.ptr()->data(), pos,
                                      subSlot);
            }
            subHandle = readGuestPtr(self, 0x1cu);
        }

        if (isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
            setHandlePos(subHandle, pos);
            subHandle = readGuestPtr(self, 0x1cu);
        }

        const f32 one = readGlobalF32(kAddrOneF32);
        f32 atten = one;
        if (wetRatio < one) {
            f32 diff = static_cast<f32>(one - wetRatio);
            atten = static_cast<f32>(diff * diff);
        } else {
            if (isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
                setHandleVolume(subHandle, zero);
                subHandle = readGuestPtr(self, 0x1cu);
            }
        }

        f32 vol = static_cast<f32>(volumeScale * atten);
        if (isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
            setHandleVolume(subHandle, fsel(vol, vol, zero));
        }
        botw::abi::call<void>(kFnAttachHandleActor, subSlot, actor);
        return;
    }

    u8* subHandle = readGuestPtr(self, 0x1cu);
    if (!isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
        u8* limiter = readGuestPtr(soundMgr, 0xa0u);
        if (limiter != nullptr) {
            botw::GuestLocal<std::array<u8, 4>> typeBuf;
            writeGuestU32(typeBuf.ptr()->data(), 0u, 2u);
            if (botw::abi::call<u32>(kFnLimiterCanPlay, limiter, typeBuf.ptr()->data(), pos, 0u) ==
                0u) {
                return;
            }
        }

        botw::abi::call<void>(kFnStartSlideSubHandle, soundMgr, subSlot, slideParam);
        subHandle = readGuestPtr(self, 0x1cu);
        if (!isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
            return;
        }
        clearHandleStopFlags(subSlot);
        if (limiter != nullptr) {
            botw::GuestLocal<std::array<u8, 4>> typeBuf;
            writeGuestU32(typeBuf.ptr()->data(), 0u, 2u);
            botw::abi::call<void>(kFnLimiterRegister, limiter, typeBuf.ptr()->data(), pos, subSlot);
        }
        subHandle = readGuestPtr(self, 0x1cu);
    }

    if (isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
        setHandlePos(subHandle, pos);
        subHandle = readGuestPtr(self, 0x1cu);
    }

    u8* curMain = readGuestPtr(self, 0x14u);
    f32 mainVol =
        isHandleValid(curMain, readGuestU32(self, 0x18u)) ? readGuestF32(curMain, 0x58u) : zero;
    if (isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
        setHandleVolume(subHandle, fsel(mainVol, mainVol, zero));
        subHandle = readGuestPtr(self, 0x1cu);
        curMain = readGuestPtr(self, 0x14u);
    }

    f32 mainPitch =
        isHandleValid(curMain, readGuestU32(self, 0x18u)) ? readGuestF32(curMain, 0x64u) : zero;
    if (isHandleValid(subHandle, readGuestU32(self, 0x20u))) {
        writeGuestF32(subHandle, 0x64u, fsel(mainPitch, mainPitch, zero));
        writeGuestU16(subHandle, 0x54u, static_cast<u16>(readGuestU16(subHandle, 0x54u) | 0x0004u));
        writeGuestU16(subHandle, 0x56u, static_cast<u16>(readGuestU16(subHandle, 0x56u) | 0x0004u));
    }

    botw::abi::call<void>(kFnAttachHandleActor, subSlot, actor);
#else
    (void)self;
    (void)actor;
    (void)mat;
    (void)speed;
    (void)slideParam;
    (void)wetRatio;
    (void)volumeScale;
#endif
}
BOTW_EXPORT(0x033679c8, &updateSlideSubSound);

void startSlideSound(u8* self, u8* actor, u8* contactData, u8* mat, f32 speed, f32 slideParam,
                     f32 extraParam) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033693a4;

    u16 flags = static_cast<u16>(readGuestU16(self, 0x60u) & 0xfffeu);
    writeGuestU16(self, 0x60u, flags);

    u8* mainSlot = guestOffset(self, 0x14u);
    if (isHandleValid(readGuestPtr(self, 0x14u), readGuestU32(self, 0x18u))) {
        return;
    }
    if ((flags & 0x2000u) != 0u) {
        return;
    }

    u8* soundMgr = readGuestPtr(readGlobalPtr(kAddrSoundSystemPtr), 0x54u);
    if (soundMgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* pos = posBuf.ptr()->data();
    readActorPosition(self, actor, pos);

    s32 activeCount =
        static_cast<s32>(readGuestU32(soundMgr, 0xbcu) + readGuestU32(soundMgr, 0xc0u));
    if (activeCount >= 3) {
        return;
    }

    u8* limiter = readGuestPtr(soundMgr, 0xa0u);
    if (limiter != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> typeBuf;
        writeGuestU32(typeBuf.ptr()->data(), 0u, 1u);
        if (botw::abi::call<u32>(kFnLimiterCanPlay, limiter, typeBuf.ptr()->data(), pos, 0u) ==
            0u) {
            return;
        }
    }

    callSafeStringCheck(guestOffset(actor, 0x04u));
    u32 nameId = botw::abi::call<u32>(kFnActorInfoGetName, readGlobalPtr(kAddrActorInfoMgrPtr),
                                      readGuestPtr(actor, 0x04u));
    botw::GuestLocal<std::array<u8, 8>> nameStrBuf;
    u8* nameStr = nameStrBuf.ptr()->data();
    writeGuestU32(nameStr, 0x00u, nameId);
    writeGuestU32(nameStr, 0x04u, kVtableSafeString);
    botw::GuestLocal<std::array<u8, 8>> rowBuf;
    u8* row = rowBuf.ptr()->data();
    botw::abi::call<void>(kFnLookupTableRow, readGlobalPtr(kAddrSoundTablePtr), row, nameStr);
    f32 tableSpeedScale =
        botw::abi::call<f32>(kFnGetSlideSpeedScale, readGlobalPtr(kAddrSoundTablePtr), row);

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 one = readGlobalF32(kAddrOneF32);
    f32 scaledSpeed = static_cast<f32>(speed * fsel(tableSpeedScale, tableSpeedScale, zero));

    u8* soundComp = readGuestPtr(actor, 0x398u);
    if (soundComp != nullptr) {
        u8* paramBank = readGuestPtr(soundComp, 0x44u);
        if (paramBank != nullptr &&
            !isHandleValid(readGuestPtr(self, 0x14u), readGuestU32(self, 0x18u))) {
            botw::GuestLocal<std::array<u8, 12>> paramBuf;
            u8* param = paramBuf.ptr()->data();
            writeGuestU8(param, 0x04u, 0u);
            writeGuestU32(param, 0x08u, kVtableParamQuery);
            writeGuestU32(param, 0x00u, 0u);
            if (botw::abi::call<u32>(kFnQueryParamSound, paramBank, param,
                                     botw::guest_to_host<u8>(kAddrStrSlideStartKey)) != 0u) {
                botw::abi::call<void>(kFnPrepareSoundParam, self, actor, mat, scaledSpeed);
                botw::abi::call<void>(kFnPlayParamSound, paramBank, param, mainSlot);
            }
        }
    }

    f32 subVolScale = one;
    if (isHandleValid(readGuestPtr(self, 0x14u), readGuestU32(self, 0x18u))) {
        f32 wetVal = (readGuestU8(actor, 0x437u) != 0u) ? readGuestF32(actor, 0x478u) : zero;
        botw::abi::call<void>(kFnStartSlideHandle, soundMgr, mainSlot, 0u, 0u, scaledSpeed, wetVal,
                              one, one);
        u8* mainHandle = readGuestPtr(self, 0x14u);
        if (isHandleValid(mainHandle, readGuestU32(self, 0x18u))) {
            setHandlePos(mainHandle, pos);
        }
        f32 gain = botw::abi::call<f32>(kFnGetVolumeGain, self, actor);
        applyGainToHandle(mainSlot, gain, zero);
        subVolScale = gain;
    } else {
        botw::GuestLocal<std::array<u8, 0x48>> infoBuf;
        u8* info = infoBuf.ptr()->data();
        initSoundInfoBuffer(info, zero, one);

        botw::abi::call<void>(kFnFillSoundInfo, self, info, contactData, mat, scaledSpeed,
                              slideParam, extraParam);
        writeGuestU32(info, 0x00u, 1u);
        f32 wetVal = (readGuestU8(actor, 0x437u) != 0u) ? readGuestF32(actor, 0x478u) : zero;
        writeGuestF32(info, 0x1cu, wetVal);

        callSafeStringCheck(guestOffset(actor, 0x04u));
        writeGuestU32(info, 0x44u, readGuestU32(actor, 0x04u));
        u32 actorFlags = readGuestU32(readGuestPtr(actor, 0x444u), 0x0cu);
        writeGuestU8(info, 0x20u, static_cast<u8>((actorFlags >> 3) & 1u));
        callSafeStringCheck(guestOffset(actor, 0x04u));
        u32 nameId2 = botw::abi::call<u32>(kFnActorInfoGetName, readGlobalPtr(kAddrActorInfoMgrPtr),
                                           readGuestPtr(actor, 0x04u));

        botw::GuestLocal<std::array<u8, 8>> nameStr2Buf;
        u8* nameStr2 = nameStr2Buf.ptr()->data();
        writeGuestU32(nameStr2, 0x00u, nameId2);
        writeGuestU32(nameStr2, 0x04u, kVtableSafeString);
        botw::GuestLocal<std::array<u8, 8>> row2Buf;
        u8* row2 = row2Buf.ptr()->data();
        botw::abi::call<void>(kFnLookupTableRow, readGlobalPtr(kAddrSoundTablePtr), row2, nameStr2);

        writeGuestU32(info, 0x00u, botw::abi::call<u32>(kFnResolveSlideId1, self, row2, actor));
        writeGuestU32(info, 0x04u, botw::abi::call<u32>(kFnResolveSlideId2, self, row2, actor));
        writeGuestF32(
            info, 0x10u,
            botw::abi::call<f32>(kFnGetSlidePitch, readGlobalPtr(kAddrSoundTablePtr), row2));
        f32 vol = botw::abi::call<f32>(kFnGetSlideVol, readGlobalPtr(kAddrSoundTablePtr), row2);
        f32 gain = botw::abi::call<f32>(kFnGetVolumeGain, self, actor);
        if (!(gain < zero)) {
            vol = static_cast<f32>(vol * gain);
        }
        subVolScale = vol;
        writeGuestF32(info, 0x0cu, vol);

        if ((readGuestU16(self, 0x60u) & 0x2000u) == 0u) {
            botw::abi::call<void>(kFnPlaySoundWithInfo, soundMgr, mainSlot, pos, info);
        }

        writeGuestU32(self, 0x3cu, readGuestU32(info, 0x34u));
        writeGuestU32(self, 0x40u, 0u);
        writeGuestU16(self, 0x60u, static_cast<u16>(readGuestU16(self, 0x60u) | 0x0001u));
        botw::abi::call<void>(kFnDtorSubObj, guestOffset(info, 0x34u), 2u);
        botw::abi::call<void>(kFnDtorSubObj, guestOffset(info, 0x28u), 2u);
    }

    clearHandleStopFlags(mainSlot);
    updateSlideSubSound(self, actor, mat, scaledSpeed, slideParam, readGuestF32(actor, 0x478u),
                        subVolScale);

    if (limiter != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> typeBuf;
        writeGuestU32(typeBuf.ptr()->data(), 0u, 1u);
        botw::abi::call<void>(kFnLimiterRegister, limiter, typeBuf.ptr()->data(), pos, mainSlot);
    }

    botw::abi::call<void>(kFnAttachHandleActor, mainSlot, actor);
    writeGuestU32(soundMgr, 0xc0u, readGuestU32(soundMgr, 0xc0u) + 1u);
#else
    (void)self;
    (void)actor;
    (void)contactData;
    (void)mat;
    (void)speed;
    (void)slideParam;
    (void)extraParam;
#endif
}
BOTW_EXPORT(0x03367ef8, &startSlideSound);

void playImpactSound(u8* self, u8* actor, u8* contactData, u8* mat, u32 isFirstContact, f32 speed,
                     f32 mass, f32 bodyVal, f32 deltaTime) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033693a4;

    u8* soundMgr = readGuestPtr(readGlobalPtr(kAddrSoundSystemPtr), 0x54u);
    if (soundMgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* pos = posBuf.ptr()->data();
    readActorPosition(self, actor, pos);

    if ((readGuestU32(mat, 0x00u) & 0x3fu) == 0x23u) {
        u32 splashParam =
            botw::abi::call<u32>(kFnGetSplashParam, readGlobalPtr(kAddrSoundSystemPtr), actor, 0u);
        botw::abi::call<void>(kFnPlaySplashSound, soundMgr, actor, pos, splashParam, 1u, mat,
                              -speed, readGlobalF32(kAddrSplashScaleF32));
        return;
    }

    u32 priorityFlag = 0u;
    u8* actorInfoMgr = readGlobalPtr(kAddrActorInfoMgrPtr);
    if (actorInfoMgr != nullptr) {
        callSafeStringCheck(guestOffset(actor, 0x04u));
        if (botw::abi::call<u32>(kFnActorInfoHasTag, actorInfoMgr, readGuestPtr(actor, 0x04u),
                                 0x289f28b5u) != 0u) {
            priorityFlag = 1u;
        }
    }

    u32 useLimiter = ((readGuestU16(self, 0x60u) & 0x0004u) == 0u) ? 1u : 0u;
    u8* limiter = readGuestPtr(soundMgr, 0xa0u);
    if (limiter != nullptr && useLimiter != 0u) {
        if (isFirstContact != 0u) {
            botw::GuestLocal<std::array<u8, 4>> typeBuf;
            writeGuestU32(typeBuf.ptr()->data(), 0u, 12u);
            if (botw::abi::call<u32>(kFnLimiterCanPlay, limiter, typeBuf.ptr()->data(), pos, 0u) ==
                0u) {
                return;
            }
        } else {
            if (readGlobalU8(kAddrFlagE0ff) != 0u) {
                u8* globalNameStr = botw::abi::call<u8*>(kFnGetGlobalNameStr);
                if (safeStringEquals(globalNameStr, kAddrStrImpactCheck1)) {
                    priorityFlag = 1u;
                }
            } else if (readGlobalU8(kAddrFlagE10a) != 0u) {
                if (safeStringEquals(guestOffset(actor, 0x04u), kAddrStrImpactCheck2)) {
                    priorityFlag = 1u;
                }
            }
            botw::GuestLocal<std::array<u8, 4>> typeBuf;
            writeGuestU32(typeBuf.ptr()->data(), 0u, 0u);
            if (botw::abi::call<u32>(kFnLimiterCanPlay, limiter, typeBuf.ptr()->data(), pos,
                                     priorityFlag) == 0u) {
                return;
            }
        }
    }

    botw::GuestLocal<std::array<u8, 8>> handle1Buf;
    botw::GuestLocal<std::array<u8, 8>> handle2Buf;
    u8* handle1 = handle1Buf.ptr()->data();
    u8* handle2 = handle2Buf.ptr()->data();
    writeGuestU32(handle1, 0x00u, 0u);
    writeGuestU32(handle1, 0x04u, 0u);
    writeGuestU32(handle2, 0x00u, 0u);
    writeGuestU32(handle2, 0x04u, 0u);

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 one = readGlobalF32(kAddrOneF32);
    bool playedPrimary = false;

    u8* soundComp = readGuestPtr(actor, 0x398u);
    if (soundComp != nullptr) {
        u8* paramBank = readGuestPtr(soundComp, 0x44u);
        if (paramBank != nullptr) {
            botw::GuestLocal<std::array<u8, 12>> param1Buf;
            u8* param1 = param1Buf.ptr()->data();
            writeGuestU8(param1, 0x04u, 0u);
            writeGuestU32(param1, 0x08u, kVtableParamQuery);
            writeGuestU32(param1, 0x00u, 0u);
            if (botw::abi::call<u32>(kFnQueryParamSound, paramBank, param1,
                                     botw::guest_to_host<u8>(kAddrStrImpactKey1)) != 0u) {
                botw::abi::call<void>(kFnPrepareSoundParam, self, actor, mat, speed);
                botw::abi::call<void>(kFnPlayParamSound, paramBank, param1, handle1);
            }

            if (readGuestPtr(handle1, 0x00u) != nullptr) {
                if (isHandleValid(readGuestPtr(handle1, 0x00u), readGuestU32(handle1, 0x04u))) {
                    botw::GuestLocal<std::array<u8, 12>> param2Buf;
                    u8* param2 = param2Buf.ptr()->data();
                    writeGuestU8(param2, 0x04u, 0u);
                    writeGuestU32(param2, 0x08u, kVtableParamQuery);
                    writeGuestU32(param2, 0x00u, 0u);
                    if (botw::abi::call<u32>(kFnQueryParamSound, paramBank, param2,
                                             botw::guest_to_host<u8>(kAddrStrImpactKey2)) != 0u) {
                        botw::abi::call<void>(kFnPrepareSoundParam, self, actor, mat, speed);
                        botw::abi::call<void>(kFnPlayParamSound, paramBank, param2, handle2);
                    }
                }

                if (isHandleValid(readGuestPtr(handle1, 0x00u), readGuestU32(handle1, 0x04u))) {
                    playedPrimary = true;
                    f32 wetVal =
                        (readGuestU8(actor, 0x437u) != 0u) ? readGuestF32(actor, 0x478u) : zero;
                    botw::abi::call<void>(kFnStartImpactHandle, soundMgr, handle1,
                                          guestOffset(self, 0x14u), 0u, 0u, speed, mass, bodyVal,
                                          wetVal, deltaTime, one, one);
                    if ((readGuestU16(self, 0x60u) & 0x0200u) != 0u) {
                        u8* h1 = readGuestPtr(handle1, 0x00u);
                        if (isHandleValid(h1, readGuestU32(handle1, 0x04u))) {
                            setHandlePos(h1, pos);
                        }
                    }

                    f32 gain = botw::abi::call<f32>(kFnGetVolumeGain, self, actor);
                    applyGainToHandle(handle1, gain, zero);

                    u8* h2 = readGuestPtr(handle2, 0x00u);
                    if (isHandleValid(h2, readGuestU32(handle2, 0x04u))) {
                        f32 atten = one;
                        if (wetVal > one) {
                            if (isHandleValid(h2, readGuestU32(handle2, 0x04u))) {
                                setHandleVolume(h2, zero);
                                h2 = readGuestPtr(handle2, 0x00u);
                            }
                        } else {
                            f32 diff = static_cast<f32>(one - wetVal);
                            atten = static_cast<f32>(diff * diff);
                        }
                        if (isHandleValid(h2, readGuestU32(handle2, 0x04u))) {
                            setHandleVolume(h2, fsel(atten, atten, zero));
                        }
                        if ((readGuestU16(self, 0x60u) & 0x0200u) != 0u) {
                            h2 = readGuestPtr(handle2, 0x00u);
                            if (isHandleValid(h2, readGuestU32(handle2, 0x04u))) {
                                setHandlePos(h2, pos);
                            }
                        }
                        applyGainToHandle(handle2, gain, zero);
                    }
                }
            }
        }
    }

    if (!playedPrimary) {
        botw::GuestLocal<std::array<u8, 0x48>> infoBuf;
        u8* info = infoBuf.ptr()->data();
        initSoundInfoBuffer(info, zero, one);

        botw::abi::call<void>(kFnFillSoundInfo, self, info, contactData, mat, speed, mass, bodyVal);
        writeGuestU32(info, 0x40u, botw::host_to_guest(guestOffset(self, 0x14u)));
        writeGuestU32(info, 0x00u, 0u);
        writeGuestF32(info, 0x24u, deltaTime);
        f32 wetVal = (readGuestU8(actor, 0x437u) != 0u) ? readGuestF32(actor, 0x478u) : zero;
        writeGuestF32(info, 0x1cu, wetVal);

        callSafeStringCheck(guestOffset(actor, 0x04u));
        writeGuestU32(info, 0x44u, readGuestU32(actor, 0x04u));
        u32 actorFlags = readGuestU32(readGuestPtr(actor, 0x444u), 0x0cu);
        writeGuestU8(info, 0x20u, static_cast<u8>((actorFlags >> 3) & 1u));
        callSafeStringCheck(guestOffset(actor, 0x04u));
        u32 nameId = botw::abi::call<u32>(kFnActorInfoGetName, readGlobalPtr(kAddrActorInfoMgrPtr),
                                          readGuestPtr(actor, 0x04u));

        botw::GuestLocal<std::array<u8, 8>> nameStrBuf;
        u8* nameStr = nameStrBuf.ptr()->data();
        writeGuestU32(nameStr, 0x00u, nameId);
        writeGuestU32(nameStr, 0x04u, kVtableSafeString);
        botw::GuestLocal<std::array<u8, 8>> rowBuf;
        u8* row = rowBuf.ptr()->data();
        botw::abi::call<void>(kFnLookupTableRow, readGlobalPtr(kAddrSoundTablePtr), row, nameStr);

        writeGuestU32(info, 0x04u, botw::abi::call<u32>(kFnResolveImpactId, self, row, actor));
        writeGuestF32(
            info, 0x10u,
            botw::abi::call<f32>(kFnGetImpactPitch, readGlobalPtr(kAddrSoundTablePtr), row));
        f32 vol = botw::abi::call<f32>(kFnGetImpactVol, readGlobalPtr(kAddrSoundTablePtr), row);
        f32 gain = botw::abi::call<f32>(kFnGetVolumeGain, self, actor);
        if (!(gain < zero)) {
            vol = static_cast<f32>(vol * gain);
        }
        writeGuestF32(info, 0x0cu, vol);
        botw::abi::call<void>(kFnPlaySoundWithInfo, soundMgr, handle1, pos, info);
        botw::abi::call<void>(kFnDtorSubObj, guestOffset(info, 0x34u), 2u);
        botw::abi::call<void>(kFnDtorSubObj, guestOffset(info, 0x28u), 2u);
    }

    if (!isHandleValid(readGuestPtr(handle1, 0x00u), readGuestU32(handle1, 0x04u)) &&
        !isHandleValid(readGuestPtr(handle2, 0x00u), readGuestU32(handle2, 0x04u))) {
        return;
    }

    u32 isSpecialMat = 0u;
    if ((readGuestU32(mat, 0x00u) & 0x3fu) == 8u) {
        u32 matNameAddr = botw::abi::call<u32>(kFnGetMatName, mat);
        botw::GuestLocal<std::array<u8, 8>> matStrBuf;
        u8* matStr = matStrBuf.ptr()->data();
        writeGuestU32(matStr, 0x00u, matNameAddr);
        writeGuestU32(matStr, 0x04u, kVtableSafeString);
        if (safeStringEquals(matStr, kAddrStrMatCheck)) {
            isSpecialMat = 1u;
        }
    }

    botw::abi::call<void>(kFnNotifyImpact, soundMgr, actor, pos, isSpecialMat, 1u, speed);

    if (limiter != nullptr && useLimiter != 0u) {
        botw::GuestLocal<std::array<u8, 4>> typeBuf;
        writeGuestU32(typeBuf.ptr()->data(), 0u, (isFirstContact != 0u) ? 12u : 0u);
        botw::abi::call<void>(kFnLimiterRegister, limiter, typeBuf.ptr()->data(), pos, handle1);
    }

    botw::abi::call<void>(kFnAttachHandleActor, handle1, actor);
    writeGuestU32(soundMgr, 0xbcu, readGuestU32(soundMgr, 0xbcu) + 1u);
#else
    (void)self;
    (void)actor;
    (void)contactData;
    (void)mat;
    (void)isFirstContact;
    (void)speed;
    (void)mass;
    (void)bodyVal;
    (void)deltaTime;
#endif
}
BOTW_EXPORT(0x03365fcc, &playImpactSound);

void onCollisionContact(u8* self, const u8* velVec, const u8* normVec, u8* body, u8* otherBody,
                        u8* contactData, u8* mat, f32 timeNow) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033693a4;

    if (botw::abi::call<u32>(kFnCheckContactActive, self) == 0u) {
        return;
    }
    if (readGuestS8(self, 0x63u) > 0) {
        return;
    }

    u16 flags = readGuestU16(self, 0x60u);
    if ((flags & 0x2000u) != 0u) {
        return;
    }
    if ((flags & 0x1000u) != 0u) {
        writeGuestU8(self, 0x66u, 0u);
        flags = static_cast<u16>(readGuestU16(self, 0x60u) & ~0x0008u);
        writeGuestU16(self, 0x60u, flags);
    }
    if ((flags & 0x0008u) != 0u) {
        return;
    }

    u8* actor = readGuestPtr(self, 0x00u);
    if (actor == nullptr) {
        return;
    }

    if (readGlobalU8(kAddrFlagE10a) != 0u) {
        if (botw::abi::call<u32>(kFnGetBodyLayer, body) == 0x10u) {
            if (!safeStringEquals(guestOffset(actor, 0x04u), kAddrStrBodyLayer16)) {
                return;
            }
        }
        if (botw::abi::call<u32>(kFnGetBodyLayer, body) == 0x07u) {
            if (!safeStringEquals(guestOffset(actor, 0x04u), kAddrStrBodyLayer7)) {
                return;
            }
        }
    }

    u8* soundMgr = readGuestPtr(readGlobalPtr(kAddrSoundSystemPtr), 0x54u);
    if (soundMgr == nullptr) {
        return;
    }

    f32 speedScale = readGlobalF32(kAddrOneF32);
    bool isSpecialMat19 = false;
    if ((readGuestU32(contactData, 0x00u) & 0x3fu) == 0x13u) {
        if (botw::abi::call<u32>(kFnCanPlayMat19, self) == 0u) {
            return;
        }
        if (safeStringEquals(guestOffset(actor, 0x04u), kAddrStrMat19Actor)) {
            speedScale = readGlobalF32(kAddrSpecialMatScaleF32);
        } else {
            isSpecialMat19 = true;
            if ((readGuestU16(self, 0x60u) & 0x0400u) == 0u) {
                u32 cooldown = botw::abi::call<u32>(kFnGetMat19Cooldown, soundMgr);
                writeGuestU8(self, 0x64u, static_cast<u8>(cooldown));
                writeGuestU16(self, 0x60u, static_cast<u16>(readGuestU16(self, 0x60u) | 0x0400u));
            }
        }
    }

    const f32 vx = readGuestF32(velVec, 0x00u);
    const f32 vy = readGuestF32(velVec, 0x04u);
    const f32 vz = readGuestF32(velVec, 0x08u);
    const f32 nx = readGuestF32(normVec, 0x00u);
    const f32 ny = readGuestF32(normVec, 0x04u);
    const f32 nz = readGuestF32(normVec, 0x08u);

    const f32 dotXY = static_cast<f32>(static_cast<f32>(vx * nx) + static_cast<f32>(vy * ny));
    const f32 dot = static_cast<f32>(
        std::fma(static_cast<f64>(vz), static_cast<f64>(nz), static_cast<f64>(dotXY)));
    const f32 projX = static_cast<f32>(nx * dot);
    const f32 projY = static_cast<f32>(ny * dot);
    const f32 projZ = static_cast<f32>(nz * dot);

    botw::GuestLocal<std::array<u8, 12>> tangentBuf;
    u8* tangent = tangentBuf.ptr()->data();
    writeGuestF32(tangent, 0x00u, static_cast<f32>(vx - projX));
    writeGuestF32(tangent, 0x04u, static_cast<f32>(vy - projY));
    writeGuestF32(tangent, 0x08u, static_cast<f32>(vz - projZ));

    const f32 absDot = std::fabs(dot);
    const f32 tangentLen = botw::abi::call<f32>(kFnVec3Length, tangent);
    const f32 scaledTangent = static_cast<f32>(tangentLen * readGlobalF32(kAddrTangentScaleF32));
    f32 speed = fsel(static_cast<f32>(scaledTangent - absDot), scaledTangent, absDot);

    u32 isFirstContact = 0u;
    if (readGuestS8(self, 0x68u) > 0) {
        f32 firstSpeed = botw::abi::call<f32>(kFnGetFirstContactSpeed, soundMgr);
        writeGuestU8(self, 0x68u, 0u);
        isFirstContact = 1u;
        writeGuestU8(self, 0x66u, 0u);
        speed = static_cast<f32>(firstSpeed * speedScale);
    } else {
        u16 curFlags = readGuestU16(self, 0x60u);
        if ((curFlags & 0x0040u) != 0u && (curFlags & 0x0004u) != 0u) {
            f32 minSpeed = readGlobalF32(kAddrMinContactSpeedF32);
            speed = fsel(static_cast<f32>(minSpeed - speed), minSpeed, speed);
        }
        speed = static_cast<f32>(speed * speedScale);
    }

    f32 mass = botw::abi::call<f32>(kFnGetBodyMass, body);
    u32 bodyVtableFn = readGuestU32(readGuestPtr(body, 0x0cu), 0x24u);
    f32 bodyVal = botw::abi::call<f32>(bodyVtableFn, body);

    if (isSpecialMat19) {
        f32 thresh1 = botw::abi::call<f32>(kFnGetMat19Thresh1, soundMgr);
        if (!(speed < thresh1) && readGuestS8(self, 0x66u) <= 0) {
            s8 cooldown = readGuestS8(self, 0x64u);
            if (cooldown <= 0 && cooldown != -128 &&
                botw::abi::call<u32>(kFnCheckMat19Limit, self, actor) != 0u) {
                writeGuestU8(self, 0x64u, 0x80u);
            } else {
                u32 resetCooldown = botw::abi::call<u32>(kFnGetMat19Cooldown, soundMgr);
                writeGuestU8(self, 0x64u, static_cast<u8>(resetCooldown));
            }
        }

        f32 thresh2 = botw::abi::call<f32>(kFnGetMat19Thresh2, soundMgr);
        if (!(speed < thresh2) && readGuestS8(self, 0x66u) <= 0 &&
            !(speed < readGuestF32(self, 0x4cu))) {
            botw::abi::call<void>(kFnPlayMat19Sound, self, actor, mat, body, speed);
            writeGuestF32(self, 0x4cu, speed);
        }
        writeGuestU8(self, 0x66u, 2u);
        writeGuestU16(self, 0x60u, static_cast<u16>(readGuestU16(self, 0x60u) | 0x0008u));
        return;
    }

    speed = static_cast<f32>(speed * botw::abi::call<f32>(kFnGetSpeedScale, self, actor));
    if ((readGuestU16(self, 0x60u) & 0x0020u) != 0u) {
        speed = static_cast<f32>(speed * botw::abi::call<f32>(kFnGetBoostScale, soundMgr));
    }

    f32 impactThresh = botw::abi::call<f32>(kFnGetImpactThresh, soundMgr);
    if (!(speed < impactThresh)) {
        if (readGuestS8(self, 0x66u) <= 0 || (readGuestU16(self, 0x60u) & 0x0020u) != 0u) {
            if (!(speed < readGuestF32(self, 0x4cu))) {
                f32 dt = static_cast<f32>(timeNow - readGuestF32(self, 0x10u));
                bool shouldPlay = true;
                if ((readGuestU8(self, 0x62u) & 0x01u) == 0u) {
                    u32 otherLayer = botw::abi::call<u32>(kFnGetBodyLayer, otherBody);
                    if (otherLayer == 2u || (otherLayer >= 8u && otherLayer <= 10u)) {
                        shouldPlay = false;
                    }
                }
                if (shouldPlay) {
                    playImpactSound(self, actor, contactData, mat, isFirstContact, speed, mass,
                                    bodyVal, dt);
                }
                s8 state66 = readGuestS8(self, 0x66u);
                writeGuestF32(self, 0x10u, timeNow);
                if (state66 <= 0) {
                    writeGuestU16(self, 0x60u,
                                  static_cast<u16>(readGuestU16(self, 0x60u) | 0x0080u));
                }
                writeGuestF32(self, 0x4cu, speed);
            }
        }
    }

    writeGuestU8(self, 0x66u, 2u);
    writeGuestU16(self, 0x60u, static_cast<u16>(readGuestU16(self, 0x60u) | 0x0008u));
#else
    (void)self;
    (void)velVec;
    (void)normVec;
    (void)body;
    (void)otherBody;
    (void)contactData;
    (void)mat;
    (void)timeNow;
#endif
}
BOTW_EXPORT(0x03366b40, &onCollisionContact);

} // namespace ksys
