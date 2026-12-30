#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_act0270712c {

constexpr u32 kCheckSubActorB3cLt5Addr = 0x024b3f50u;
constexpr u32 kArrowHelper026fcd0cAddr = 0x026fcd0cu;
constexpr u32 kArrowHelper026fcde0Addr = 0x026fcde0u;
constexpr u32 kArrowHelper026fcf10Addr = 0x026fcf10u;
constexpr u32 kArrowHelper026fd094Addr = 0x026fd094u;
constexpr u32 kArrowHelper026fd0a4Addr = 0x026fd0a4u;
constexpr u32 kArrowHelper026fd0fcAddr = 0x026fd0fcu;
constexpr u32 kArrowHelper026fd1f4Addr = 0x026fd1f4u;
constexpr u32 kArrowHelper026fd248Addr = 0x026fd248u;
constexpr u32 kCheckActorAlertFlagAddr = 0x026fd298u;
constexpr u32 kArrowHelper026fd38cAddr = 0x026fd38cu;
constexpr u32 kArrowHelper026fd3e0Addr = 0x026fd3e0u;
constexpr u32 kArrowHelper026fd458Addr = 0x026fd458u;
constexpr u32 kArrowHelper026fd4ecAddr = 0x026fd4ecu;
constexpr u32 kArrowHelper026fd55cAddr = 0x026fd55cu;
constexpr u32 kArrowHelper02700c74Addr = 0x02700c74u;
constexpr u32 kArrowRaycast02700cbcAddr = 0x02700cbcu;
constexpr u32 kInlineParamElemCtorAddr = 0x02707394u;
constexpr u32 kInlineParamElemDtorAddr = 0x02707430u;
constexpr u32 kQueryWaterHeightAddr = 0x02b636b4u;
constexpr u32 kInitRigidBodyIterAddr = 0x02b7162cu;
constexpr u32 kGetContactInfoAddr = 0x02c19904u;
constexpr u32 kHasContactInfoAddr = 0x02c19940u;
constexpr u32 kAcquirePlayerHandleAddr = 0x02d41c94u;
constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kReleaseLockAddr = 0x030bb69cu;
constexpr u32 kQueryActorStateAAddr = 0x030e005cu;
constexpr u32 kGetActorSubPtrAAddr = 0x030e3a9cu;
constexpr u32 kGetLinkedActorNameAddr = 0x030e4f2cu;
constexpr u32 kInlineParamAddIntAddr = 0x030ec67cu;
constexpr u32 kInlineParamAddFloatAddr = 0x030ec75cu;
constexpr u32 kInlineParamAddVec3Addr = 0x030ec7dcu;
constexpr u32 kInlineParamAddBoolAddr = 0x030ec860u;
constexpr u32 kInlineParamAddPtrAddr = 0x030ec8d0u;
constexpr u32 kCheckInCameraFrustumAddr = 0x03191d34u;
constexpr u32 kActorHandleDtorAddr = 0x031f9d70u;
constexpr u32 kActorHandleAssignAddr = 0x031f9dc0u;
constexpr u32 kMaterialMaskCtorAddr = 0x0333b888u;
constexpr u32 kMaterialMaskDtorAddr = 0x0333bcecu;
constexpr u32 kCheckActorTagAddr = 0x03394870u;
constexpr u32 kQueryActorLinkAAddr = 0x0339488cu;
constexpr u32 kQueryActorStatus6334Addr = 0x03396334u;
constexpr u32 kQueryActorStatus6614Addr = 0x03396614u;
constexpr u32 kQueryActorStatus695cAddr = 0x0339695cu;
constexpr u32 kQueryActorStatusBAddr = 0x033969b8u;
constexpr u32 kQueryActorLinkDAddr = 0x033976b4u;
constexpr u32 kQueryActorStatus7b08Addr = 0x03397b08u;
constexpr u32 kQueryActorStatusDAddr = 0x03397b64u;
constexpr u32 kQueryActorStatus7c80Addr = 0x03397c80u;
constexpr u32 kQueryActorStatusGAddr = 0x03398658u;
constexpr u32 kRigidBodyResetAddr = 0x03485e4cu;
constexpr u32 kRigidBodySetPosAddr = 0x03486cd4u;
constexpr u32 kRigidBodySetVelAddr = 0x03489708u;
constexpr u32 kRigidBodySetAngAddr = 0x0348cfa4u;
constexpr u32 kStartAsAnimAddr = 0x0370dcf8u;
constexpr u32 kGetAsAnimNameAddr = 0x0370e458u;
constexpr u32 kGetParentActorAddr = 0x0378af6cu;
constexpr u32 kRigidBodyLockAddr = 0x0378d87cu;
constexpr u32 kRigidBodyGetActorAddr = 0x0378d8dcu;
constexpr u32 kRigidBodyIterResetAddr = 0x0378da14u;
constexpr u32 kRigidBodyIterHasNextAddr = 0x0378da88u;
constexpr u32 kCheckRigidBodyStaticAddr = 0x0378dbbcU;
constexpr u32 kRigidBodyIterCtorAddr = 0x0378dca0u;
constexpr u32 kGetContactActorAddr = 0x0378de50u;
constexpr u32 kSetActorFlagAddr = 0x0379c1b4u;
constexpr u32 kChangeChildActionAddr = 0x037b8284u;
constexpr u32 kIsCurrentChildActionAddr = 0x037b82e8u;
constexpr u32 kCheckInAreaAddr = 0x037c25f0u;
constexpr u32 kConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kDestroyArrayAddr = 0x0420cd64u;
constexpr u32 kCosDoubleAddr = 0x04210d48u;

constexpr u32 kRttiTypeActorBaseAddr = 0x1011a2a8u;
constexpr u32 kRttiTypeArrowAddr = 0x1011a300u;
constexpr u32 kRttiTypeShieldAddr = 0x1011a310u;

constexpr u32 kFloatZeroAddr = 0x1011a380u;
constexpr u32 kFloatAnimRateAddr = 0x1011a384u;
constexpr u32 kFloatSlideScaleAddr = 0x1011a388u;
constexpr u32 kFloatOneAddr = 0x1011a38cu;
constexpr u32 kFloatHalfAddr = 0x1011a41cu;
constexpr u32 kFloatThreeAddr = 0x1011a420u;
constexpr u32 kFloatVelScaleAddr = 0x1011a424u;
constexpr u32 kFloatDistScaleAddr = 0x1011a528u;
constexpr u32 kFloatBounceOffsetAddr = 0x1011a66cu;
constexpr u32 kFloatBounceAngleAddr = 0x1011a670u;
constexpr u32 kFloatEmbedAngleAddr = 0x1011a680u;
constexpr u32 kFloatAlertEmbedDistAddr = 0x1011a684u;

constexpr u32 kStrParamLifeAddr = 0x1011a428u;
constexpr u32 kStrParamAttackAddr = 0x1011a430u;
constexpr u32 kStrParamPowerAddr = 0x1011a438u;
constexpr u32 kStrParamGravityAddr = 0x1011a440u;
constexpr u32 kStrAnimShootAddr = 0x1011a448u;
constexpr u32 kStrParamAttrAddr = 0x1011a450u;
constexpr u32 kStrActionNormalAddr = 0x1011a458u;
constexpr u32 kStrParamUsePosAddr = 0x1011a460u;
constexpr u32 kStrParamFlag2Addr = 0x1011a470u;
constexpr u32 kStrParamZeroVecAddr = 0x1011a47cu;
constexpr u32 kStrParamTargetPtrAddr = 0x1011a488u;
constexpr u32 kStrParamStartPosAddr = 0x1011a494u;
constexpr u32 kStrParamDragAddr = 0x1011a4a0u;
constexpr u32 kStrParamSpeedAAddr = 0x1011a4acu;
constexpr u32 kStrParamTargetVecAddr = 0x1011a4b8u;
constexpr u32 kStrParamVelAddr = 0x1011a4c4u;
constexpr u32 kStrParamGravity2Addr = 0x1011a4d0u;
constexpr u32 kStrParamWindAddr = 0x1011a4dcu;
constexpr u32 kStrParamSpeedBAddr = 0x1011a4ecu;
constexpr u32 kStrActionHomingAddr = 0x1011a4f8u;

constexpr u32 kStrChildFlying1Addr = 0x1011a52cu;
constexpr u32 kStrChildOther3Addr = 0x1011a534u;
constexpr u32 kStrChildFlying2Addr = 0x1011a53cu;
constexpr u32 kStrChildOther1Addr = 0x1011a54cu;
constexpr u32 kStrChildFlying3Addr = 0x1011a558u;
constexpr u32 kStrChildOther2Addr = 0x1011a568u;
constexpr u32 kStrParentAnim3Addr = 0x1011a578u;
constexpr u32 kStrSelfAnimWaitAddr = 0x1011a580u;
constexpr u32 kStrChildHoldAddr = 0x1011a584u;
constexpr u32 kStrParentAnim1Addr = 0x1011a58cu;
constexpr u32 kStrChildSkip1Addr = 0x1011a594u;
constexpr u32 kStrParentAnim2Addr = 0x1011a59cu;
constexpr u32 kStrSelfAnimDrawAddr = 0x1011a5acu;
constexpr u32 kStrChildSkip2Addr = 0x1011a5b8u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kSafeStringNullCharAddr = 0x10263a00u;
constexpr u32 kGlobalAreaMgrPtrAddr = 0x1047c318u;
constexpr u32 kRttiGuardActorBaseAddr = 0x10485cd8u;
constexpr u32 kRttiObjActorBaseAddr = 0x10485cdcu;
constexpr u32 kRttiGuardShield2Addr = 0x10486320u;
constexpr u32 kRttiObjShield2Addr = 0x10486324u;
constexpr u32 kRttiGuardArrowAddr = 0x104864c8u;
constexpr u32 kRttiObjArrowAddr = 0x104864ccu;
constexpr u32 kRttiObjShield1Addr = 0x104867b8u;
constexpr u32 kRttiGuardShield1Addr = 0x104867bcu;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;

constexpr u32 kMaxSafeStringLen = 0x80000u;

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(Vec3fRaw, 0x0c);

struct SafeStringRaw {
    botw::be<u32> strAddr;
    botw::be<u32> vtableAddr;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct ActorHandleRaw {
    u8 flag0;
    u8 pad1[3];
    botw::be<u32> ptr;
    u8 flag8;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(ActorHandleRaw, 0x0c);

struct RigidBodyIterRaw {
    botw::be<u32> bodyPtr;
    botw::be<s32> index;
    u8 flag8;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(RigidBodyIterRaw, 0x0c);

struct InlineParamPackRaw {
    std::array<u8, 0x680> elements;
    botw::be<u32> count;
};
BOTW_CHECK_SIZE(InlineParamPackRaw, 0x684);

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* guestAddrToPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 target = readU32(ptr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<botw::be<u16>*>(ptr) = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

inline Vec3fRaw readVec3(const u8* ptr) {
    Vec3fRaw v;
    v.x = readF32(ptr);
    v.y = readF32(addOffset(const_cast<u8*>(ptr), 0x04u));
    v.z = readF32(addOffset(const_cast<u8*>(ptr), 0x08u));
    return v;
}

inline void writeVec3(u8* ptr, const Vec3fRaw& v) {
    writeF32(ptr, static_cast<f32>(v.x));
    writeF32(addOffset(ptr, 0x04u), static_cast<f32>(v.y));
    writeF32(addOffset(ptr, 0x08u), static_cast<f32>(v.z));
}

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

inline bool checkActorRtti(u8* actor, u32 guardAddr, u32 objAddr, u32 typeAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(objAddr, typeAddr);
    }
    if (actor == nullptr) {
        return false;
    }
    const u32 vtable = readU32(addOffset(actor, 0xe8u));
    return callGuest<u32>(readGuestU32(vtable + 0x0cu), actor, guestAddrToPtr(objAddr)) != 0u;
}

inline void callAssureTerm(u8* safeStrPtr) {
    const u32 vtable = readU32(addOffset(safeStrPtr, 0x04u));
    callGuest<void>(readGuestU32(vtable + 0x1cu), safeStrPtr);
}

inline bool safeStringEqualsLiteral(u8* lhsPtr, u32 literalAddr) {
    botw::GuestLocal<SafeStringRaw> rhs;
    rhs->strAddr = literalAddr;
    rhs->vtableAddr = kSafeStringVtableAddr;
    callAssureTerm(lhsPtr);
    callAssureTerm(lhsPtr);
    const u32 lhsAddr = readU32(lhsPtr);
    callAssureTerm(reinterpret_cast<u8*>(rhs.ptr()));
    const u32 rhsAddr = static_cast<u32>(rhs->strAddr);
    if (lhsAddr == rhsAddr) {
        return true;
    }
    const u8 nul = readGuestU8(kSafeStringNullCharAddr);
    u8* lhs = guestAddrToPtr(lhsAddr);
    u8* rhsChars = guestAddrToPtr(rhsAddr);
    for (u32 rem = kMaxSafeStringLen + 1u; rem != 0u; --rem) {
        const u8 c1 = readU8(lhs);
        const u8 c2 = readU8(rhsChars);
        if (c1 != c2) {
            return false;
        }
        if (c1 == nul) {
            return true;
        }
        lhs = addOffset(lhs, 1u);
        rhsChars = addOffset(rhsChars, 1u);
    }
    return false;
}

inline bool isChildAction(u8* self, u32 nameAddr) {
    botw::GuestLocal<SafeStringRaw> nameStr;
    nameStr->strAddr = nameAddr;
    nameStr->vtableAddr = kSafeStringVtableAddr;
    return callGuest<u32>(kIsCurrentChildActionAddr, self, nameStr.ptr()) != 0u;
}

inline f32 invSqrtNewton(f32 x) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 half = readGuestF32(kFloatHalfAddr);
    const f32 three = readGuestF32(kFloatThreeAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 refine = -std::fmaf(estSq, x, -three);
    return refine * halfEst;
}

inline bool applyBounceContact(u8* self, const u8* contactInfo, f32 bounceOffset, f32 bounceAngle) {
    writeVec3(addOffset(self, 0x20u), readVec3(contactInfo));
    u8* actor = readPtr(self);
    const f32 fx = readF32(addOffset(actor, 0x200u));
    const f32 fy = readF32(addOffset(actor, 0x210u));
    const f32 fz = readF32(addOffset(actor, 0x220u));
    const f32 nx = readF32(addOffset(const_cast<u8*>(contactInfo), 0x0cu));
    const f32 ny = readF32(addOffset(const_cast<u8*>(contactInfo), 0x10u));
    const f32 nz = readF32(addOffset(const_cast<u8*>(contactInfo), 0x14u));

    const f32 absDot = std::fabs(std::fmaf(fz, nz, fx * nx + fy * ny));
    const f64 cosVal = callGuest<f64>(kCosDoubleAddr, static_cast<f64>(bounceAngle));
    if (static_cast<f64>(absDot) > cosVal) {
        return false;
    }

    writeF32(addOffset(self, 0x2cu), -nx);
    writeF32(addOffset(self, 0x30u), -ny);
    writeF32(addOffset(self, 0x34u), -nz);
    writeF32(addOffset(self, 0x20u), readF32(contactInfo) + nx * bounceOffset);
    writeF32(addOffset(self, 0x24u),
             readF32(addOffset(const_cast<u8*>(contactInfo), 0x04u)) + ny * bounceOffset);
    writeF32(addOffset(self, 0x28u),
             readF32(addOffset(const_cast<u8*>(contactInfo), 0x08u)) + nz * bounceOffset);
    return true;
}

} // namespace detail_act0270712c
#endif

namespace uking {

void launchArrow026fd5b0(u8* self) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
#else
    using namespace detail_act0270712c;

    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, kRttiGuardArrowAddr, kRttiObjArrowAddr, kRttiTypeArrowAddr)) {
        const u32 vtable = readU32(addOffset(self, 0x0cu));
        callGuest<void>(readGuestU32(vtable + 0x114u), self);
        return;
    }

    u8* shootParams = addOffset(actor, 0x850u);
    if (readU8(addOffset(actor, 0x89cu)) != 0u) {
        writeU16(addOffset(actor, 0x90cu), readU16(addOffset(actor, 0x90cu)) | 0x100u);
        writeU32(addOffset(actor, 0x8d8u), readU32(addOffset(shootParams, 0x40u)));
    } else {
        writeU16(addOffset(actor, 0x90cu), readU16(addOffset(actor, 0x90cu)) & 0xfeffu);
    }

    const f32 speedScale = readF32(addOffset(shootParams, 0x30u));
    Vec3fRaw originPos;
    if (readU8(addOffset(shootParams, 0x49u)) != 0u) {
        originPos = readVec3(shootParams);
    } else {
        originPos.x = readF32(addOffset(actor, 0x204u));
        originPos.y = readF32(addOffset(actor, 0x214u));
        originPos.z = readF32(addOffset(actor, 0x224u));
    }

    botw::GuestLocal<Vec3fRaw> targetPos;
    *targetPos = readVec3(addOffset(shootParams, 0x0cu));

    f32 dx = static_cast<f32>(targetPos->x) - static_cast<f32>(originPos.x);
    f32 dy = static_cast<f32>(targetPos->y) - static_cast<f32>(originPos.y);
    f32 dz = static_cast<f32>(targetPos->z) - static_cast<f32>(originPos.z);

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 lenSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (lenSq > zeroF) {
        const f32 invLen = invSqrtNewton(lenSq);
        dx *= invLen;
        dy *= invLen;
        dz *= invLen;
    }

    botw::GuestLocal<InlineParamPackRaw> paramPack;
    callGuest<void>(kConstructArrayAddr, paramPack.ptr(), 0x20u, 0x34u, kInlineParamElemCtorAddr);
    paramPack->count = 0u;

    const f32 initSpeed = readF32(addOffset(shootParams, 0x18u)) * speedScale;
    botw::GuestLocal<Vec3fRaw> velVec;
    velVec->x = dx * initSpeed;
    velVec->y = dy * initSpeed;
    velVec->z = dz * initSpeed;

    const f32 gravity1 = readF32(addOffset(shootParams, 0x1cu));
    const f32 gravity2 = readF32(addOffset(shootParams, 0x20u)) * speedScale;

    botw::GuestLocal<SafeStringRaw> keyStr;
    keyStr->vtableAddr = kSafeStringVtableAddr;

    keyStr->strAddr = kStrParamVelAddr;
    callGuest<void>(kInlineParamAddVec3Addr, paramPack.ptr(), velVec.ptr(), keyStr.ptr(),
                    0xffffffffu);

    keyStr->strAddr = kStrParamGravityAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, gravity1);

    keyStr->strAddr = kStrParamGravity2Addr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, gravity2);

    keyStr->strAddr = kStrParamStartPosAddr;
    callGuest<void>(kInlineParamAddVec3Addr, paramPack.ptr(), targetPos.ptr(), keyStr.ptr(),
                    0xffffffffu);

    keyStr->strAddr = kStrParamUsePosAddr;
    callGuest<void>(kInlineParamAddBoolAddr, paramPack.ptr(),
                    static_cast<u32>(readU8(addOffset(shootParams, 0x49u))), keyStr.ptr(),
                    0xffffffffu);

    callGuest<void>(kArrowHelper026fd1f4Addr, self,
                    static_cast<u32>(readU8(addOffset(shootParams, 0x49u))));

    const f32 lifeVal = readF32(addOffset(shootParams, 0x24u));
    const f32 dragVal = readF32(addOffset(shootParams, 0x28u));
    const f32 windVal = readF32(addOffset(shootParams, 0x2cu));

    keyStr->strAddr = kStrParamLifeAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, lifeVal);

    keyStr->strAddr = kStrParamDragAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, dragVal);

    keyStr->strAddr = kStrParamWindAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, windVal);

    s32 bonusAttack = 0;
    u8* curActor = readPtr(self);
    u8* equipMgr = readPtr(addOffset(readPtr(addOffset(curActor, 0x39cu)), 0x78u));
    if (equipMgr != nullptr) {
        u8* equipMgr2 = readPtr(addOffset(readPtr(addOffset(curActor, 0x39cu)), 0x78u));
        const u32 slotCount = readU32(addOffset(equipMgr2, 0x240u));
        u8* slotPtr = readPtr(addOffset(equipMgr2, 0x244u));
        if (slotCount > 0x21u) {
            slotPtr = addOffset(slotPtr, 0x84u);
        }
        if (readU32(slotPtr) != 0u) {
            u8* equipMgr3 = readPtr(addOffset(readPtr(addOffset(curActor, 0x39cu)), 0x78u));
            const u32 slotCount2 = readU32(addOffset(equipMgr3, 0x240u));
            u8* slotPtr2 = readPtr(addOffset(equipMgr3, 0x244u));
            if (slotCount2 > 0x21u) {
                slotPtr2 = addOffset(slotPtr2, 0x84u);
            }
            const s32 bowAtk = readS32(addOffset(readPtr(slotPtr2), 0x7cu));
            bonusAttack = static_cast<s32>(static_cast<f32>(static_cast<f64>(bowAtk)) *
                                           readF32(addOffset(shootParams, 0x34u)));
        }
    }

    const s32 baseAtk = static_cast<s32>(readF32(addOffset(shootParams, 0x38u)));
    s32 totalAttack =
        static_cast<s32>(static_cast<f32>(static_cast<f64>(baseAtk + bonusAttack)) * speedScale);
    if (callGuest<u32>(readGuestU32(readU32(addOffset(self, 0x0cu)) + 0x134u), self) != 0u) {
        totalAttack = static_cast<s32>(readF32(addOffset(shootParams, 0x38u)));
    }

    const f32 powerVal = speedScale * readF32(addOffset(shootParams, 0x3cu));
    writeF32(addOffset(self, 0xb4u), powerVal);

    u32 attrFlags = readU32(addOffset(shootParams, 0x44u));
    if (callGuest<u32>(kArrowHelper026fd248Addr, self) == 0u &&
        callGuest<u32>(kArrowHelper026fcde0Addr, self) != 0u) {
        attrFlags |= 0x200u;
    }
    if (callGuest<u32>(kCheckActorTagAddr, readPtr(self), 0x5e27ef10u) != 0u) {
        attrFlags |= 0x08000000u;
    }

    const f32 speedA = callGuest<f32>(kArrowHelper026fd094Addr, self, attrFlags);
    const f32 speedB = callGuest<f32>(kArrowHelper026fd0a4Addr, self);
    const u32 flag2 = callGuest<u32>(kArrowHelper026fd0fcAddr, self);

    keyStr->strAddr = kStrParamAttackAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu,
                    static_cast<f32>(static_cast<f64>(totalAttack)));

    keyStr->strAddr = kStrParamPowerAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, powerVal);

    keyStr->strAddr = kStrParamSpeedAAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, speedA);

    keyStr->strAddr = kStrParamSpeedBAddr;
    callGuest<void>(kInlineParamAddFloatAddr, paramPack.ptr(), keyStr.ptr(), 0xffffffffu, speedB);

    keyStr->strAddr = kStrParamAttrAddr;
    callGuest<void>(kInlineParamAddIntAddr, paramPack.ptr(), attrFlags, keyStr.ptr(), 0xffffffffu);

    keyStr->strAddr = kStrParamFlag2Addr;
    callGuest<void>(kInlineParamAddIntAddr, paramPack.ptr(), flag2, keyStr.ptr(), 0xffffffffu);

    keyStr->strAddr = kStrParamZeroVecAddr;
    callGuest<void>(kInlineParamAddVec3Addr, paramPack.ptr(), guestAddrToPtr(kZeroVec3Addr),
                    keyStr.ptr(), 0xffffffffu);

    writeU8(addOffset(self, 0xb8u), readU8(addOffset(shootParams, 0x4eu)));
    if (callGuest<u32>(kCheckActorAlertFlagAddr, self) != 0u) {
        writeU8(addOffset(self, 0xb8u), 0u);
    }

    u8* rigidBody = readPtr(addOffset(actor, 0xf4u));
    if (rigidBody != nullptr) {
        callGuest<void>(kRigidBodySetVelAddr, rigidBody, guestAddrToPtr(kZeroVec3Addr),
                        readGuestF32(kFloatVelScaleAddr));
        callGuest<void>(kRigidBodySetPosAddr, rigidBody, addOffset(readPtr(self), 0x1f8u), 1u);
        callGuest<void>(kRigidBodySetAngAddr, rigidBody, zeroF);
        callGuest<void>(kRigidBodyResetAddr, rigidBody);
    }

    u8* actorSub = readPtr(addOffset(readPtr(self), 0x3b0u));
    if (actorSub != nullptr) {
        writeU16(addOffset(actorSub, 0x26u), readU16(addOffset(actorSub, 0x26u)) | 1u);
    }

    callGuest<void>(kSetActorFlagAddr, readPtr(self), 0x2cu, 1u);
    callGuest<void>(kArrowHelper026fcd0cAddr, self, 1u);

    if ((readU16(addOffset(actor, 0x90cu)) & 2u) != 0u) {
        callGuest<void>(kArrowHelper026fcd0cAddr, self, 0u);
        writeU8(addOffset(self, 0x90u), 1u);
        callGuest<void>(kArrowHelper026fd3e0Addr, self, 1u);
        if (callGuest<u32>(kArrowHelper026fcde0Addr, self) != 0u) {
            callGuest<void>(kArrowHelper026fd458Addr, self);
        }
    } else {
        if (callGuest<u32>(readGuestU32(readU32(addOffset(self, 0x0cu)) + 0x134u), self) != 0u) {
            callGuest<void>(kArrowHelper026fd38cAddr, self);
        }
        callGuest<void>(kArrowHelper026fd3e0Addr, self, 1u);
        if (callGuest<u32>(kArrowHelper026fcde0Addr, self) != 0u) {
            callGuest<void>(kArrowHelper026fd458Addr, self);
        }
    }

    callGuest<void>(kArrowHelper026fcf10Addr, self, 1u);
    if (callGuest<u32>(kCheckActorAlertFlagAddr, self) != 0u) {
        u8* asList = readPtr(addOffset(readPtr(self), 0x394u));
        if (asList != nullptr) {
            const f32 animRate = readGuestF32(kFloatAnimRateAddr);
            botw::GuestLocal<SafeStringRaw> animStr;
            animStr->strAddr = kStrAnimShootAddr;
            animStr->vtableAddr = kSafeStringVtableAddr;
            callGuest<void>(kStartAsAnimAddr, asList, animStr.ptr(), 0u, 0u, 1u, animRate,
                            animRate);
        }
        callGuest<void>(kArrowHelper026fd4ecAddr, self, 1u);
    } else {
        if (callGuest<u32>(kArrowHelper026fd248Addr, self) != 0u) {
            u8* actorCur = readPtr(self);
            u8* subObj = callGuest<u8*>(readGuestU32(readU32(addOffset(actorCur, 0xe8u)) + 0x30cu),
                                        actorCur);
            if (subObj != nullptr) {
                writeU32(addOffset(subObj, 0x08u), readU32(addOffset(subObj, 0x08u)) | 0x20u);
            }
        }
        callGuest<void>(kArrowHelper026fd4ecAddr, self, 1u);
    }

    if (readU8(addOffset(actor, 0x89bu)) != 0u) {
        keyStr->strAddr = kStrParamTargetPtrAddr;
        callGuest<void>(kInlineParamAddPtrAddr, paramPack.ptr(),
                        readPtr(addOffset(shootParams, 0x50u)), keyStr.ptr(), 0xffffffffu);

        keyStr->strAddr = kStrParamTargetVecAddr;
        callGuest<void>(kInlineParamAddVec3Addr, paramPack.ptr(), addOffset(shootParams, 0x54u),
                        keyStr.ptr(), 0xffffffffu);

        callGuest<void>(kChangeChildActionAddr, self, guestAddrToPtr(kStrActionHomingAddr),
                        paramPack.ptr());
    } else {
        callGuest<void>(kChangeChildActionAddr, self, guestAddrToPtr(kStrActionNormalAddr),
                        paramPack.ptr());
    }

    callGuest<void>(kArrowHelper026fd55cAddr, self);
    callGuest<void>(kDestroyArrayAddr, paramPack.ptr(), 0x20u, 0x34u, kInlineParamElemDtorAddr, 0u,
                    0u);
#endif
}

u32 checkArrowOutOfRange026fe5e4(u8* self) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    return 0u;
#else
    using namespace detail_act0270712c;

    botw::GuestLocal<ActorHandleRaw> playerHandle;
    playerHandle->flag0 = 0u;
    playerHandle->ptr = 0u;
    playerHandle->flag8 = 0u;
    callGuest<void>(kAcquirePlayerHandleAddr, playerHandle.ptr());

    if (static_cast<u32>(playerHandle->ptr) != 0u) {
        u8* playerMtx = callGuest<u8*>(kGetActorSubPtrAAddr, playerHandle.ptr());
        const f32 zeroF = readGuestF32(kFloatZeroAddr);
        const f32 px = readF32(addOffset(playerMtx, 0x0cu));
        const f32 pz = readF32(addOffset(playerMtx, 0x2cu));

        u8* actor = readPtr(self);
        botw::GuestLocal<Vec3fRaw> actorPos;
        actorPos->x = readF32(addOffset(actor, 0x204u));
        actorPos->y = readF32(addOffset(actor, 0x214u));
        actorPos->z = readF32(addOffset(actor, 0x224u));

        const f32 dx = px - static_cast<f32>(actorPos->x);
        const f32 dz = pz - static_cast<f32>(actorPos->z);
        const f32 distSqRaw = std::fmaf(dx, dx, dz * dz);
        f32 distSq = 0.0f;
        if (distSqRaw > zeroF) {
            const f32 len = invSqrtNewton(distSqRaw) * distSqRaw;
            distSq = len * len;
        } else {
            const f32 scaled = zeroF * distSqRaw;
            distSq = scaled * scaled;
        }

        const f32 limitDist = readF32(addOffset(self, 0xb4u)) * readGuestF32(kFloatDistScaleAddr);
        const f32 limitDistSq = limitDist * limitDist;

        const bool isFlying = isChildAction(self, kStrChildFlying1Addr) ||
                              isChildAction(self, kStrChildFlying2Addr) ||
                              isChildAction(self, kStrChildFlying3Addr);
        if (isFlying) {
            if (!(distSq > limitDistSq)) {
                if (callGuest<u32>(kCheckInAreaAddr, readPtr(guestAddrToPtr(kGlobalAreaMgrPtrAddr)),
                                   actorPos.ptr(), 0u) == 0u) {
                    botw::GuestLocal<botw::be<f32>> waterY;
                    *waterY = zeroF;
                    if (callGuest<u32>(kQueryWaterHeightAddr, waterY.ptr(), actorPos.ptr()) == 2u &&
                        static_cast<f32>(actorPos->y) < static_cast<f32>(*waterY)) {
                        callGuest<void>(readGuestU32(readU32(addOffset(self, 0x0cu)) + 0x144u),
                                        self, readPtr(self));
                        callGuest<void>(kActorHandleDtorAddr, playerHandle.ptr(), 2u);
                        return 1u;
                    }
                }
            } else {
                if (callGuest<u32>(kCheckInCameraFrustumAddr, actorPos.ptr(),
                                   readGuestF32(kFloatOneAddr)) == 0u) {
                    callGuest<void>(readGuestU32(readU32(addOffset(self, 0x0cu)) + 0x144u), self,
                                    readPtr(self));
                    callGuest<void>(kActorHandleDtorAddr, playerHandle.ptr(), 2u);
                    return 1u;
                }
            }
        } else {
            const bool isOther = isChildAction(self, kStrChildOther1Addr) ||
                                 isChildAction(self, kStrChildOther2Addr) ||
                                 isChildAction(self, kStrChildOther3Addr);
            if (isOther && limitDistSq < distSq) {
                callGuest<void>(readGuestU32(readU32(addOffset(self, 0x0cu)) + 0x144u), self,
                                readPtr(self));
                callGuest<void>(kActorHandleDtorAddr, playerHandle.ptr(), 2u);
                return 1u;
            }
        }
    }

    callGuest<void>(kActorHandleDtorAddr, playerHandle.ptr(), 2u);
    return 0u;
#endif
}

void syncArrowBowAnim026fe9f0(u8* self) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
#else
    using namespace detail_act0270712c;

    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return;
    }
    u8* asList = readPtr(addOffset(actor, 0x394u));
    if (asList == nullptr || callGuest<u32>(kCheckActorTagAddr, actor, 0x5e27ef10u) == 0u) {
        return;
    }

    const f32 animRate = readGuestF32(kFloatAnimRateAddr);
    if (isChildAction(self, kStrChildHoldAddr)) {
        u8* parentActor = callGuest<u8*>(kGetParentActorAddr, actor);
        if (!checkActorRtti(parentActor, kRttiGuardActorBaseAddr, kRttiObjActorBaseAddr,
                            kRttiTypeActorBaseAddr)) {
            return;
        }
        u8* parentAsList = readPtr(addOffset(parentActor, 0x394u));
        if (parentAsList == nullptr) {
            return;
        }

        botw::GuestLocal<SafeStringRaw> parentAnim;
        parentAnim->strAddr = readU32(callGuest<u8*>(kGetAsAnimNameAddr, parentAsList, 0u, 0u));
        parentAnim->vtableAddr = kSafeStringVtableAddr;

        botw::GuestLocal<SafeStringRaw> selfAnim;
        selfAnim->strAddr = readU32(callGuest<u8*>(kGetAsAnimNameAddr, asList, 0u, 0u));
        selfAnim->vtableAddr = kSafeStringVtableAddr;

        if (safeStringEqualsLiteral(reinterpret_cast<u8*>(parentAnim.ptr()), kStrParentAnim1Addr)) {
            if (!safeStringEqualsLiteral(reinterpret_cast<u8*>(selfAnim.ptr()),
                                         kStrSelfAnimDrawAddr)) {
                botw::GuestLocal<SafeStringRaw> drawStr;
                drawStr->strAddr = kStrSelfAnimDrawAddr;
                drawStr->vtableAddr = kSafeStringVtableAddr;
                callGuest<void>(kStartAsAnimAddr, asList, drawStr.ptr(), 0u, 0u, 1u, animRate,
                                animRate);
                return;
            }
        }

        if (safeStringEqualsLiteral(reinterpret_cast<u8*>(parentAnim.ptr()), kStrParentAnim2Addr)) {
            if (!safeStringEqualsLiteral(reinterpret_cast<u8*>(selfAnim.ptr()),
                                         kStrSelfAnimDrawAddr)) {
                botw::GuestLocal<SafeStringRaw> drawStr;
                drawStr->strAddr = kStrSelfAnimDrawAddr;
                drawStr->vtableAddr = kSafeStringVtableAddr;
                callGuest<void>(kStartAsAnimAddr, asList, drawStr.ptr(), 0u, 0u, 1u, animRate,
                                animRate);
                return;
            }
        }

        if (safeStringEqualsLiteral(reinterpret_cast<u8*>(parentAnim.ptr()), kStrParentAnim3Addr)) {
            if (!safeStringEqualsLiteral(reinterpret_cast<u8*>(selfAnim.ptr()),
                                         kStrSelfAnimWaitAddr)) {
                botw::GuestLocal<SafeStringRaw> waitStr;
                waitStr->strAddr = kStrSelfAnimWaitAddr;
                waitStr->vtableAddr = kSafeStringVtableAddr;
                callGuest<void>(kStartAsAnimAddr, asList, waitStr.ptr(), 0u, 0u, 1u, animRate,
                                animRate);
                return;
            }
        }
        return;
    }

    if (!isChildAction(self, kStrChildSkip1Addr) && !isChildAction(self, kStrChildSkip2Addr)) {
        botw::GuestLocal<SafeStringRaw> selfAnim;
        selfAnim->strAddr = readU32(callGuest<u8*>(kGetAsAnimNameAddr, asList, 0u, 0u));
        selfAnim->vtableAddr = kSafeStringVtableAddr;
        if (!safeStringEqualsLiteral(reinterpret_cast<u8*>(selfAnim.ptr()), kStrSelfAnimWaitAddr)) {
            botw::GuestLocal<SafeStringRaw> waitStr;
            waitStr->strAddr = kStrSelfAnimWaitAddr;
            waitStr->vtableAddr = kSafeStringVtableAddr;
            callGuest<void>(kStartAsAnimAddr, asList, waitStr.ptr(), 0u, 0u, 1u, animRate,
                            animRate);
        }
    }
#endif
}

u32 evaluateArrowContact027003c0(u8* self, u8* outResultCode) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)outResultCode;
    return 0u;
#else
    using namespace detail_act0270712c;

    if (callGuest<u32>(kHasContactInfoAddr, readPtr(self)) == 0u) {
        return 0u;
    }
    u8* contactInfo = callGuest<u8*>(kGetContactInfoAddr, readPtr(self), 0u);
    if (contactInfo == nullptr) {
        return 0u;
    }

    u8* bodyObj = addOffset(contactInfo, 0x34u);
    if (callGuest<u32>(kQueryActorStatusGAddr, bodyObj) != 0u) {
        return 0u;
    }

    const f32 bounceOffset = readGuestF32(kFloatBounceOffsetAddr);
    const f32 bounceAngle = readGuestF32(kFloatBounceAngleAddr);

    if (callGuest<u32>(kCheckRigidBodyStaticAddr, bodyObj, 0u) != 0u) {
        if (callGuest<u32>(kQueryActorStatusBAddr, bodyObj) == 0u &&
            callGuest<u32>(kQueryActorStatusDAddr, bodyObj) == 0u) {
            if ((callGuest<u32>(kQueryActorLinkDAddr, bodyObj) != 0u &&
                 callGuest<u32>(kQueryActorLinkAAddr, bodyObj, 0x170cf1e2u) != 0u) ||
                callGuest<u32>(kQueryActorLinkAAddr, bodyObj, 0x2ad7fb13u) != 0u ||
                callGuest<u32>(kQueryActorLinkAAddr, bodyObj, 0xd4fbe3b2u) != 0u) {
                if (!applyBounceContact(self, contactInfo, bounceOffset, bounceAngle)) {
                    return 0u;
                }
                if (callGuest<u32>(kQueryActorLinkAAddr, bodyObj, 0x2ad7fb13u) == 0u) {
                    if (outResultCode != nullptr) {
                        writeU32(outResultCode, 2u);
                    }
                    return 1u;
                }
                if (outResultCode != nullptr) {
                    writeU32(outResultCode, 3u);
                }
                if (callGuest<u32>(kQueryActorLinkAAddr, bodyObj, 0x2aef50f2u) != 0u) {
                    callGuest<void>(kSafeStringAssignAddr, addOffset(self, 0x38u),
                                    addOffset(contactInfo, 0x44u));
                }
                return 1u;
            }
            return 0u;
        }
        if (outResultCode != nullptr) {
            writeU32(outResultCode, 1u);
        }
        writeVec3(addOffset(self, 0x20u), readVec3(contactInfo));
        return 0u;
    }

    u8* hitActor = callGuest<u8*>(kGetContactActorAddr, bodyObj, 0u, 0u);
    if (!checkActorRtti(hitActor, kRttiGuardActorBaseAddr, kRttiObjActorBaseAddr,
                        kRttiTypeActorBaseAddr) ||
        readU32(addOffset(hitActor, 0x330u)) == 0u) {
        return 0u;
    }

    if (callGuest<u32>(kQueryActorStatus6334Addr, hitActor) == 0u) {
        const bool isShield = checkActorRtti(hitActor, kRttiGuardShield1Addr, kRttiObjShield1Addr,
                                             kRttiTypeShieldAddr);
        if (callGuest<u32>(kQueryActorStatus695cAddr, hitActor) == 0u &&
            callGuest<u32>(kQueryActorStatus7b08Addr, hitActor) == 0u &&
            callGuest<u32>(kQueryActorStatus7c80Addr, hitActor) == 0u &&
            callGuest<u32>(kQueryActorStatus6614Addr, hitActor) == 0u &&
            callGuest<u32>(kQueryActorLinkAAddr, bodyObj, 0xd4ce3b04u) == 0u && !isShield) {
            if (outResultCode != nullptr) {
                writeU32(outResultCode, 5u);
            }
            if (!applyBounceContact(self, contactInfo, bounceOffset, bounceAngle)) {
                return 0u;
            }
            if (callGuest<u32>(kQueryActorLinkAAddr, bodyObj, 0xd4fbe3b2u) == 0u) {
                return 0u;
            }
            if (outResultCode != nullptr) {
                writeU32(outResultCode, 3u);
                callGuest<void>(kSafeStringAssignAddr, addOffset(self, 0x38u),
                                addOffset(contactInfo, 0x44u));
                return 1u;
            }
            return 1u;
        }
        if (outResultCode != nullptr) {
            writeU32(outResultCode, 1u);
        }
        writeVec3(addOffset(self, 0x20u), readVec3(contactInfo));
        return 0u;
    }

    if (callGuest<u32>(kCheckActorAlertFlagAddr, self) == 0u &&
        callGuest<u32>(readGuestU32(readU32(addOffset(self, 0x0cu)) + 0x134u), self) == 0u) {
        if (checkActorRtti(hitActor, kRttiGuardShield2Addr, kRttiObjShield2Addr,
                           kRttiTypeShieldAddr) &&
            callGuest<u32>(readGuestU32(readU32(addOffset(hitActor, 0xe8u)) + 0x534u), hitActor) !=
                0u) {
            botw::GuestLocal<RigidBodyIterRaw> iter;
            callGuest<void>(kRigidBodyIterCtorAddr, iter.ptr());
            callGuest<void>(kInitRigidBodyIterAddr, iter.ptr(), hitActor);
            if (callGuest<u32>(kRigidBodyIterHasNextAddr, iter.ptr()) != 0u) {
                botw::GuestLocal<ActorHandleRaw> linkedHandle;
                linkedHandle->flag0 = 0u;
                linkedHandle->ptr = 0u;
                linkedHandle->flag8 = 0u;
                botw::GuestLocal<std::array<u8, 40>> matMask;
                u32 gotName = 0u;
                if (static_cast<s32>(iter->index) == -1) {
                    callGuest<void>(kActorHandleAssignAddr, linkedHandle.ptr(), nullptr);
                    callGuest<void>(kMaterialMaskCtorAddr, matMask.ptr());
                    gotName =
                        callGuest<u32>(kGetLinkedActorNameAddr, linkedHandle.ptr(), matMask.ptr());
                } else {
                    u8* lockObj = callGuest<u8*>(kRigidBodyLockAddr,
                                                 guestAddrToPtr(static_cast<u32>(iter->bodyPtr)));
                    u8* linkedActor = callGuest<u8*>(
                        kRigidBodyGetActorAddr, guestAddrToPtr(static_cast<u32>(iter->bodyPtr)),
                        static_cast<s32>(iter->index), static_cast<u32>(iter->flag8));
                    if (linkedActor != nullptr) {
                        if (!checkActorRtti(linkedActor, kRttiGuardActorBaseAddr,
                                            kRttiObjActorBaseAddr, kRttiTypeActorBaseAddr)) {
                            linkedActor = nullptr;
                        }
                        callGuest<void>(kActorHandleAssignAddr, linkedHandle.ptr(), linkedActor);
                    }
                    if (lockObj != nullptr) {
                        callGuest<void>(kReleaseLockAddr, lockObj);
                    }
                    callGuest<void>(kMaterialMaskCtorAddr, matMask.ptr());
                    gotName =
                        callGuest<u32>(kGetLinkedActorNameAddr, linkedHandle.ptr(), matMask.ptr());
                }

                if (gotName != 0u &&
                    callGuest<u32>(kCheckSubActorB3cLt5Addr, linkedHandle.ptr()) != 0u &&
                    (readU32(matMask.ptr()->data()) & 0x3fu) == 7u) {
                    u8* mtx = callGuest<u8*>(kGetActorSubPtrAAddr, linkedHandle.ptr());
                    writeU32(addOffset(self, 0x20u), readU32(addOffset(mtx, 0x0cu)));
                    writeU32(addOffset(self, 0x24u), readU32(addOffset(mtx, 0x1cu)));
                    writeU32(addOffset(self, 0x28u), readU32(addOffset(mtx, 0x2cu)));
                    writeU32(outResultCode, 4u);
                    callGuest<void>(kQueryActorStateAAddr, linkedHandle.ptr(),
                                    addOffset(self, 0x110u));
                    callGuest<void>(kMaterialMaskDtorAddr, matMask.ptr(), 2u);
                    callGuest<void>(kActorHandleDtorAddr, linkedHandle.ptr(), 2u);
                    callGuest<void>(kRigidBodyIterResetAddr, iter.ptr());
                    return 1u;
                }
                callGuest<void>(kMaterialMaskDtorAddr, matMask.ptr(), 2u);
                callGuest<void>(kActorHandleDtorAddr, linkedHandle.ptr(), 2u);
            }
            callGuest<void>(kRigidBodyIterResetAddr, iter.ptr());
        }
    }

    if (outResultCode != nullptr) {
        writeU32(outResultCode, 0u);
    }
    writeVec3(addOffset(self, 0x20u), readVec3(contactInfo));
    return 0u;
#endif
}

u32 checkArrowEmbedHit02701068(u8* self) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    return 0u;
#else
    using namespace detail_act0270712c;

    u8* actor = readPtr(self);
    f32 dx = readF32(addOffset(actor, 0x200u));
    f32 dy = readF32(addOffset(actor, 0x210u));
    f32 dz = readF32(addOffset(actor, 0x220u));

    const f32 halfVal = readGuestF32(kFloatHalfAddr);
    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 lenSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (lenSq > zeroF) {
        const f32 invLen = invSqrtNewton(lenSq);
        dx *= invLen;
        dy *= invLen;
        dz *= invLen;
    }

    botw::GuestLocal<Vec3fRaw> rayDir;
    rayDir->x = dx * zeroF;
    rayDir->y = dy * zeroF;
    rayDir->z = dz * zeroF;

    botw::GuestLocal<std::array<u8, 40>> matMask;
    callGuest<void>(kMaterialMaskCtorAddr, matMask.ptr());

    botw::GuestLocal<botw::be<u32>> hitType;
    botw::GuestLocal<botw::be<u32>> hitFlag;
    *hitType = 0u;
    *hitFlag = 0u;
    callGuest<void>(kRigidBodyIterResetAddr, addOffset(self, 0x110u));

    botw::GuestLocal<Vec3fRaw> hitPos;
    botw::GuestLocal<Vec3fRaw> hitNormal;
    if (callGuest<u32>(kArrowRaycast02700cbcAddr, self, rayDir.ptr(), hitPos.ptr(), hitNormal.ptr(),
                       matMask.ptr(), hitType.ptr(), hitFlag.ptr()) == 0u) {
        callGuest<void>(kMaterialMaskDtorAddr, matMask.ptr(), 2u);
        return 0u;
    }

    const Vec3fRaw savedHitPos = *hitPos;
    u8* actor2 = readPtr(self);
    const f32 fx = readF32(addOffset(actor2, 0x200u));
    const f32 fy = readF32(addOffset(actor2, 0x210u));
    const f32 fz = readF32(addOffset(actor2, 0x220u));
    const f32 nx = static_cast<f32>(hitNormal->x);
    const f32 ny = static_cast<f32>(hitNormal->y);
    const f32 nz = static_cast<f32>(hitNormal->z);

    const f32 absDot = std::fabs(std::fmaf(fz, nz, fx * nx + fy * ny));
    const f32 embedAngle = readGuestF32(kFloatEmbedAngleAddr);
    const f64 cosVal = callGuest<f64>(kCosDoubleAddr, static_cast<f64>(embedAngle));

    if (static_cast<f64>(absDot) > cosVal) {
        writeF32(addOffset(self, 0x20u), static_cast<f32>(hitPos->x) - fx * halfVal);
        writeF32(addOffset(self, 0x24u), static_cast<f32>(hitPos->y) - fy * halfVal);
        writeF32(addOffset(self, 0x28u), static_cast<f32>(hitPos->z) - fz * halfVal);
    } else {
        const f64 cosVal2 = callGuest<f64>(kCosDoubleAddr, static_cast<f64>(embedAngle));
        const f32 ratio = absDot / static_cast<f32>(cosVal2);
        const f32 slide =
            readGuestF32(kFloatSlideScaleAddr) * (readGuestF32(kFloatOneAddr) - ratio);
        const f32 adjX = static_cast<f32>(hitPos->x) - nx * slide;
        const f32 adjY = static_cast<f32>(hitPos->y) - ny * slide;
        const f32 adjZ = static_cast<f32>(hitPos->z) - nz * slide;

        const f32 outX = adjX - fx * halfVal;
        const f32 outY = adjY - fy * halfVal;
        const f32 outZ = adjZ - fz * halfVal;
        writeF32(addOffset(self, 0x20u), outX);
        writeF32(addOffset(self, 0x24u), outY);
        writeF32(addOffset(self, 0x28u), outZ);

        u8* actor3 = readPtr(self);
        f32 ddx = outX - readF32(addOffset(actor3, 0x204u));
        f32 ddy = outY - readF32(addOffset(actor3, 0x214u));
        f32 ddz = outZ - readF32(addOffset(actor3, 0x224u));
        const f32 dLenSq = std::fmaf(ddz, ddz, std::fmaf(ddx, ddx, ddy * ddy));
        if (dLenSq > zeroF) {
            const f32 invLen = invSqrtNewton(dLenSq);
            ddx *= invLen;
            ddy *= invLen;
            ddz *= invLen;
        }
        const f32 alignDot = std::fmaf(ddz, fz, ddx * fx + ddy * fy);
        if (alignDot < zeroF) {
            u8* actor4 = readPtr(self);
            writeF32(addOffset(self, 0x20u), readF32(addOffset(actor4, 0x204u)) + fx * halfVal);
            writeF32(addOffset(self, 0x24u), readF32(addOffset(actor4, 0x214u)) + fy * halfVal);
            writeF32(addOffset(self, 0x28u), readF32(addOffset(actor4, 0x224u)) + fz * halfVal);
        }
    }

    const u32 flagVal = static_cast<u32>(*hitFlag);
    writeU32(addOffset(self, 0x10cu), flagVal);
    if (flagVal != 0u) {
        u8* actorX = readPtr(self);
        s32 gx = (static_cast<s32>(readF32(addOffset(actorX, 0x204u))) + 5000) / 1000;
        if (gx < 0) {
            gx = 0;
        } else if (gx > 9) {
            gx = 9;
        }
        writeU32(addOffset(self, 0x134u), static_cast<u32>(gx));

        u8* actorZ = readPtr(self);
        s32 gz = (static_cast<s32>(readF32(addOffset(actorZ, 0x224u))) + 4000) / 1000;
        if (gz < 0) {
            gz = 0;
        } else if (gz > 7) {
            gz = 7;
        }
        writeU32(addOffset(self, 0x138u), static_cast<u32>(gz));
    }

    if (callGuest<u32>(kCheckActorAlertFlagAddr, self) == 0u) {
        if (callGuest<u32>(readGuestU32(readU32(addOffset(self, 0x0cu)) + 0x134u), self) != 0u ||
            static_cast<u32>(*hitType) == 3u) {
            callGuest<void>(kMaterialMaskDtorAddr, matMask.ptr(), 2u);
            return 0u;
        }
        const u32 res = callGuest<u32>(kArrowHelper02700c74Addr, self, matMask.ptr());
        callGuest<void>(kMaterialMaskDtorAddr, matMask.ptr(), 2u);
        return res;
    }

    const f32 alertDist = readGuestF32(kFloatAlertEmbedDistAddr);
    writeF32(addOffset(self, 0x20u), static_cast<f32>(savedHitPos.x) - fx * alertDist);
    writeF32(addOffset(self, 0x24u), static_cast<f32>(savedHitPos.y) - fy * alertDist);
    writeF32(addOffset(self, 0x28u), static_cast<f32>(savedHitPos.z) - fz * alertDist);

    callGuest<void>(kMaterialMaskDtorAddr, matMask.ptr(), 2u);
    return 1u;
#endif
}

} // namespace uking

BOTW_EXPORT(0x026fd5b0, &uking::launchArrow026fd5b0);
BOTW_EXPORT(0x026fe5e4, &uking::checkArrowOutOfRange026fe5e4);
BOTW_EXPORT(0x026fe9f0, &uking::syncArrowBowAnim026fe9f0);
BOTW_EXPORT(0x027003c0, &uking::evaluateArrowContact027003c0);
BOTW_EXPORT(0x02701068, &uking::checkArrowEmbedHit02701068);
