#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02b04498 {

constexpr u32 kApproachF32Addr = 0x02034490u;
constexpr u32 kCheckRaftStateAddr = 0x02b00428u;
constexpr u32 kGetPlayerPosAddr = 0x02b62a40u;
constexpr u32 kGetActorBodyIdAddr = 0x02b6768cu;
constexpr u32 kInitCollisionMaskAddr = 0x02c1c428u;
constexpr u32 kGetWindDirAddr = 0x02e2a13cu;
constexpr u32 kGetWindParamsAddr = 0x02e2a208u;
constexpr u32 kCheckContactTagAddr = 0x030e7504u;
constexpr u32 kGetContactActorAddr = 0x0312a6e4u;
constexpr u32 kEmitEffectHandleAddr = 0x031abb78u;
constexpr u32 kDestroyContactRefAddr = 0x031f9d70u;
constexpr u32 kCheckContactWaterAddr = 0x03393850u;
constexpr u32 kHasActorTagAddr = 0x03394870u;
constexpr u32 kGetWorldPosAddr = 0x0344c0b8u;
constexpr u32 kIsBodyInWaterAddr = 0x0344f3ccu;
constexpr u32 kGetMotionTypeAddr = 0x0348609cu;
constexpr u32 kGetLinearVelAddr = 0x03488aecu;
constexpr u32 kGetAngularVelAddr = 0x03488b8cu;
constexpr u32 kGetCenterOfMassAddr = 0x034895d0u;
constexpr u32 kSetLinearVelAddr = 0x03489708u;
constexpr u32 kSetAngularVelAddr = 0x03489868u;
constexpr u32 kCalcTargetAngVelAddr = 0x0348bea8u;
constexpr u32 kApplyForceAtPosAddr = 0x0348c8fcu;
constexpr u32 kApplyForceAddr = 0x0348ca28u;
constexpr u32 kGetInvMassAddr = 0x0348cd20u;
constexpr u32 kSetLinearDampingAddr = 0x0348cfa4u;
constexpr u32 kIsBodyGroundedAddr = 0x0348e6f0u;
constexpr u32 kCheckBodyFlagAddr = 0x0348e95cu;
constexpr u32 kSetRayEndpointsAddr = 0x034c9e1cu;
constexpr u32 kGetRayHitPosAddr = 0x034c9f68u;
constexpr u32 kInitRayQueryAddr = 0x034cc1f8u;
constexpr u32 kDestroyRayQueryAddr = 0x034cc278u;
constexpr u32 kCastRayQueryAddr = 0x034cc2ccu;
constexpr u32 kBeginContactIterAddr = 0x034cefacu;
constexpr u32 kEndContactIterAddr = 0x034cf0b4u;
constexpr u32 kGetContactPointAddr = 0x034cf324u;
constexpr u32 kEmitSoundHandleAddr = 0x0359baa8u;
constexpr u32 kGetActorCenterAddr = 0x037988c4u;
constexpr u32 kFadeEffectHandleAddr = 0x03b95524u;
constexpr u32 kPreFadeEffectAAddr = 0x03b9f470u;
constexpr u32 kPreFadeEffectBAddr = 0x03ba12a8u;
constexpr u32 kVec3LengthAddr = 0x03c6fcf0u;
constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

constexpr u32 kWindMgrPtrAddr = 0x10467be0u;
constexpr u32 kWorldMgrPtrAddr = 0x1046cd00u;
constexpr u32 kXLinkMgrPtrAddr = 0x1046dd70u;
constexpr u32 kDeltaMgrPtrAddr = 0x1047c258u;
constexpr u32 kCoreSlotTblAddr = 0x1054aba0u;
constexpr u32 kAxisYVecAddr = 0x10549de8u;

constexpr u32 kBodyRttiFlagAddr = 0x10485e9cu;
constexpr u32 kBodyRttiDescAddr = 0x10486518u;
constexpr u32 kBodyRttiVtblAddr = 0x101a9f50u;

constexpr u32 kRaftActorTagHash = 0xb00b1821u;
constexpr u32 kEffectFadeTagAddr = 0x101a9fa8u;

constexpr u32 kConstZeroAddr = 0x101a9fecu;
constexpr u32 kConstHalfAddr = 0x101a9ff0u;
constexpr u32 kConstHeightMarginAddr = 0x101aa020u;
constexpr u32 kConstContactThreshAddr = 0x101aa024u;
constexpr u32 kConstThreeAddr = 0x101aa028u;
constexpr u32 kConstOneAddr = 0x101aa02cu;
constexpr u32 kConstDotScaleAddr = 0x101aa030u;
constexpr u32 kConstMaxVelActiveAddr = 0x101aa034u;
constexpr u32 kConstMaxVelIdleAddr = 0x101aa038u;
constexpr u32 kConstVelBlendAddr = 0x101aa03cu;
constexpr u32 kConstInvMassMaxAddr = 0x101aa040u;
constexpr u32 kConstInvMassClampAddr = 0x101aa044u;
constexpr u32 kConstForceMinAddr = 0x101aa048u;
constexpr u32 kConstForceMaxAddr = 0x101aa04cu;
constexpr u32 kConstWaterScaleAddr = 0x101aa050u;
constexpr u32 kConstNegInfDotAddr = 0x101aa054u;
constexpr u32 kConstAngDampAddr = 0x101aa058u;
constexpr u32 kConstAngBaseAddr = 0x101aa05cu;
constexpr u32 kConstAngSlopeAddr = 0x101aa060u;
constexpr u32 kConstAngMinAddr = 0x101aa064u;
constexpr u32 kConstRayLenAddr = 0x101aa068u;
constexpr u32 kEffectWaterHitAAddr = 0x101aa06cu;
constexpr u32 kEffectWaterHitBAddr = 0x101aa080u;
constexpr u32 kEffectWaterMissAddr = 0x101aa094u;
constexpr u32 kConstSoundMaxDiffAddr = 0x101aa0a8u;
constexpr u32 kConstSoundMinDiffAddr = 0x101aa0acu;
constexpr u32 kConstSoundBaseAAddr = 0x101aa0b0u;
constexpr u32 kConstSoundSlopeAAddr = 0x101aa0b4u;
constexpr u32 kConstSoundSlopeBAddr = 0x101aa0b8u;
constexpr u32 kConstSplashSpeedAddr = 0x101aa0bcu;
constexpr u32 kSoundStartNameAddr = 0x101aa0c0u;
constexpr u32 kSoundLoopNameAddr = 0x101aa0d0u;
constexpr u32 kSoundSplashNameAddr = 0x101aa0e4u;

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(GuestVec3, 0x0c);

inline u8* offsetGuest(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetGuest(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* base, s32 offset) { return *offsetGuest(base, offset); }

inline u32 readU32(const u8* base, s32 offset) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(offsetGuest(base, offset)));
}

inline s32 readS32(const u8* base, s32 offset) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(offsetGuest(base, offset)));
}

inline f32 readF32(const u8* base, s32 offset) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(offsetGuest(base, offset)));
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = value;
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u16 readGlobalU16(u32 addr) {
    return static_cast<u16>(*botw::guest_to_host<const botw::be<u16>>(addr));
}

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline void writeGlobalU16(u32 addr, u16 value) {
    *botw::guest_to_host<botw::be<u16>>(addr) = value;
}

inline void writeGlobalU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline void writeGlobalF32(u32 addr, f32 value) {
    *botw::guest_to_host<botw::be<f32>>(addr) = value;
}

inline f32 fsel(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return cond >= 0.0f ? ifGeZero : ifLtOrNan;
}

inline f32 invSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 cHalf = readGlobalF32(kConstHalfAddr);
    const f32 cThree = readGlobalF32(kConstThreeAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(cHalf));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refined = std::fmaf(-estSq, x, cThree);
    return refined * halfEst;
}

inline f32 getCoreDeltaTime() {
    const u32 mgr = readGlobalU32(kDeltaMgrPtrAddr);
    const u32 coreId = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 slot = readGlobalU32(kCoreSlotTblAddr + coreId * 4u);
    const u32 ptrAddr = (slot < 3u) ? (mgr + 192u + slot * 4u) : (mgr + 192u);
    return readGlobalF32(readGlobalU32(ptrAddr));
}

inline void writeSoundPosIfValid(u32 handlePtr, u32 handleId, u32 actorAddr) {
    const f32 px = readGlobalF32(actorAddr + 516u);
    const f32 py = readGlobalF32(actorAddr + 532u);
    const f32 pz = readGlobalF32(actorAddr + 548u);
    if (handlePtr != 0u && readGlobalU32(handlePtr + 12u) == handleId) {
        writeGlobalF32(handlePtr + 124u, px);
        writeGlobalF32(handlePtr + 128u, py);
        writeGlobalF32(handlePtr + 132u, pz);
        writeGlobalU16(handlePtr + 84u, static_cast<u16>(readGlobalU16(handlePtr + 84u) | 0x100u));
        writeGlobalU16(handlePtr + 86u, static_cast<u16>(readGlobalU16(handlePtr + 86u) | 0x100u));
    }
}

inline void updateEffectPosAndScale(u8* work, s32 handleOff, u32 effectNameAddr, f32 px, f32 py,
                                    f32 pz, f32 cOne, bool setScaleY, f32 scaleY) {
    u32 handlePtr = readU32(work, handleOff);
    u32 handleId = 0u;
    bool valid = false;
    if (handlePtr != 0u) {
        handleId = readU32(work, handleOff + 4);
        if (readGlobalU32(handlePtr + 12u) == handleId)
            valid = true;
    }
    if (!valid) {
        const u32 xlinkMgr = readGlobalU32(kXLinkMgrPtrAddr);
        const u64 ret = botw::abi::call<u64>(kEmitEffectHandleAddr, readGlobalU32(xlinkMgr + 24u),
                                             effectNameAddr);
        handlePtr = static_cast<u32>(ret >> 32u);
        handleId = static_cast<u32>(ret & 0xffffffffu);
        writeU32(work, handleOff, handlePtr);
        writeU32(work, handleOff + 4, handleId);
    }
    if (handlePtr == 0u || readGlobalU32(handlePtr + 12u) != readU32(work, handleOff + 4))
        return;

    writeGlobalF32(handlePtr + 100u, px);
    writeGlobalF32(handlePtr + 104u, py);
    writeGlobalF32(handlePtr + 108u, pz);
    writeGlobalF32(handlePtr + 112u, cOne);
    writeGlobalF32(handlePtr + 116u, cOne);
    writeGlobalF32(handlePtr + 120u, cOne);
    writeGlobalU32(handlePtr + 312u, readGlobalU32(handlePtr + 312u) | 4u);

    if (setScaleY) {
        const u32 curPtr = readU32(work, handleOff);
        if (curPtr != 0u && readGlobalU32(curPtr + 12u) == readU32(work, handleOff + 4)) {
            writeGlobalF32(curPtr + 196u, cOne);
            writeGlobalF32(curPtr + 200u, scaleY);
            writeGlobalU32(curPtr + 312u, readGlobalU32(curPtr + 312u) | 0x400u);
        }
    }
}

inline void fadeEffectIfValid(u8* work, s32 handleOff) {
    const u32 handlePtr = readU32(work, handleOff);
    if (handlePtr == 0u)
        return;
    const u32 handleId = readU32(work, handleOff + 4);
    if (readGlobalU32(handlePtr + 12u) != handleId)
        return;
    const u32 emitter = readGlobalU32(handlePtr + 16u);
    const u32 argA = readGlobalU32(readGlobalU32(handlePtr + 20u));
    botw::abi::call<void>(kPreFadeEffectAAddr, emitter, kEffectFadeTagAddr, argA);
    const u32 curPtr = readU32(work, handleOff);
    const u32 argB = readGlobalU32(readGlobalU32(curPtr + 20u));
    botw::abi::call<void>(kPreFadeEffectBAddr, emitter, curPtr, kEffectFadeTagAddr, argB);
    botw::abi::call<void>(kFadeEffectHandleAddr, readU32(work, handleOff));
}

} // namespace detail_02b04498
#endif

void checkRaftGrounded(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b04498;
    const u32 worldMgr = readGlobalU32(kWorldMgrPtrAddr);
    if (readGlobalU32(worldMgr + 144u) == 0u) {
        writeU32(self, 8, readU32(self, 8) | 0x100u);
        return;
    }

    const u32 actorAddr = readU32(self, 4);
    const u32 bodyAddr = readGlobalU32(actorAddr + 244u);
    bool flag22 = false;
    bool flag23 = false;

    if (bodyAddr != 0u) {
        const u32 contactAddr = readGlobalU32(bodyAddr + 100u);
        bool hasContacts = false;
        if (contactAddr != 0u && readGlobalU32(contactAddr + 8u) != 0u) {
            botw::GuestLocal<std::array<botw::be<u32>, 5>> checkIter;
            botw::abi::call<void>(kBeginContactIterAddr, checkIter.ptr(), contactAddr + 52u,
                                  readGlobalU32(contactAddr + 8u));
            hasContacts =
                static_cast<u32>((*checkIter.ptr())[0]) != static_cast<u32>((*checkIter.ptr())[2]);
        }
        if (!hasContacts) {
            writeU32(self, 8, readU32(self, 8) & 0xfffffeffu);
            writeU32(self, 8, readU32(self, 8) & 0xfffffdffu);
            return;
        }

        const u32 mgr144 = readGlobalU32(readGlobalU32(kWorldMgrPtrAddr) + 144u);
        const u32 mgrVtbl = readGlobalU32(mgr144);
        const u32 waterObj = botw::abi::call<u32>(readGlobalU32(mgrVtbl + 116u), mgr144);
        if (waterObj == 0u)
            return;
        const u32 subBody = readGlobalU32(waterObj + 8u);
        if (subBody == 0u)
            return;

        const u32 isSubWater = botw::abi::call<u32>(kIsBodyInWaterAddr, subBody);
        botw::GuestLocal<std::array<botw::be<u32>, 5>> itCur;
        botw::GuestLocal<std::array<botw::be<u32>, 5>> itEnd;
        botw::abi::call<void>(kBeginContactIterAddr, itCur.ptr(), contactAddr + 52u,
                              readGlobalU32(contactAddr + 8u));
        botw::abi::call<void>(kEndContactIterAddr, itEnd.ptr(), contactAddr + 52u,
                              readGlobalU32(contactAddr + 8u), 1u);

        const f32 cHeightMargin = readGlobalF32(kConstHeightMarginAddr);
        const f32 cContactThresh = readGlobalF32(kConstContactThreshAddr);

        while (static_cast<u32>((*itCur.ptr())[0]) != static_cast<u32>((*itEnd.ptr())[0])) {
            const u32 entryPtr = readGlobalU32(static_cast<u32>((*itCur.ptr())[0]));
            const u32 otherBody = readGlobalU32(entryPtr + 4u);
            const u32 otherOwner = readGlobalU32(otherBody + 96u);

            if (readGlobalU32(kBodyRttiFlagAddr) == 0u) {
                writeGlobalU32(kBodyRttiFlagAddr, 1u);
                writeGlobalU32(kBodyRttiDescAddr, kBodyRttiVtblAddr);
            }

            if (otherOwner != 0u) {
                const u32 ownerVtbl = readGlobalU32(otherOwner);
                const u32 rttiMatch = botw::abi::call<u32>(readGlobalU32(ownerVtbl + 12u),
                                                           otherOwner, kBodyRttiDescAddr);
                if (rttiMatch != 0u) {
                    botw::GuestLocal<std::array<u8, 12>> contactRefStorage;
                    u8* contactRef = contactRefStorage.ptr()->data();
                    contactRef[8] = 0u;
                    contactRef[0] = 0u;
                    writeU32(contactRef, 4, 0u);
                    botw::abi::call<void>(kGetContactActorAddr, otherOwner, contactRef);

                    bool hitEarly = false;
                    if (isSubWater != 0u &&
                        botw::abi::call<u32>(kCheckContactWaterAddr, contactRef) != 0u) {
                        const u32 curEntry = readGlobalU32(static_cast<u32>((*itCur.ptr())[0]));
                        if (readGlobalF32(curEntry + 24u) > cContactThresh) {
                            botw::GuestLocal<GuestVec3> contactPos;
                            botw::GuestLocal<GuestVec3> worldPos;
                            botw::abi::call<void>(kGetContactPointAddr, contactPos.ptr(),
                                                  itCur.ptr(), 0u);
                            botw::abi::call<void>(kGetWorldPosAddr, subBody, worldPos.ptr());
                            if (static_cast<f32>(contactPos.ptr()->y) <
                                static_cast<f32>(worldPos.ptr()->y) + cHeightMargin) {
                                hitEarly = true;
                            }
                        }
                    }

                    if (!hitEarly) {
                        bool shouldCheck = false;
                        if (botw::abi::call<u32>(kCheckRaftStateAddr, self) != 0u) {
                            shouldCheck = true;
                        } else if (readGlobalU8(readU32(self, 4) + 1079u) == 0u &&
                                   botw::abi::call<u32>(kIsBodyGroundedAddr, bodyAddr) == 0u) {
                            shouldCheck = true;
                        }

                        if (shouldCheck) {
                            bool passTag = false;
                            if (isSubWater != 0u) {
                                const u32 curEntry =
                                    readGlobalU32(static_cast<u32>((*itCur.ptr())[0]));
                                if (botw::abi::call<u32>(kGetMotionTypeAddr,
                                                         readGlobalU32(curEntry + 4u)) == 0u) {
                                    passTag = true;
                                }
                            }
                            if (!passTag && readU32(contactRef, 4) != 0u &&
                                botw::abi::call<u32>(kCheckContactTagAddr, contactRef) != 0u) {
                                passTag = true;
                            }
                            if (passTag) {
                                flag23 = true;
                                const u32 curEntry =
                                    readGlobalU32(static_cast<u32>((*itCur.ptr())[0]));
                                if (readGlobalF32(curEntry + 24u) > cContactThresh) {
                                    botw::GuestLocal<GuestVec3> contactPos;
                                    botw::GuestLocal<GuestVec3> worldPos;
                                    botw::abi::call<void>(kGetContactPointAddr, contactPos.ptr(),
                                                          itCur.ptr(), 0u);
                                    botw::abi::call<void>(kGetWorldPosAddr, subBody,
                                                          worldPos.ptr());
                                    if (static_cast<f32>(contactPos.ptr()->y) <
                                        static_cast<f32>(worldPos.ptr()->y) - cHeightMargin) {
                                        hitEarly = true;
                                    }
                                }
                            }
                        }
                    }

                    if (hitEarly) {
                        flag22 = true;
                        botw::abi::call<void>(kDestroyContactRefAddr, contactRef, 2u);
                        writeU32(self, 8, readU32(self, 8) | 0x100u);
                        if (flag22 || flag23)
                            writeU32(self, 8, readU32(self, 8) | 0x200u);
                        else
                            writeU32(self, 8, readU32(self, 8) & 0xfffffdffu);
                        return;
                    }
                    botw::abi::call<void>(kDestroyContactRefAddr, contactRef, 2u);
                }
            }

            u32 p = static_cast<u32>((*itCur.ptr())[0]);
            const u32 lim = static_cast<u32>((*itCur.ptr())[2]);
            do {
                p += 4u;
                (*itCur.ptr())[0] = p;
                if (p == lim)
                    break;
            } while ((readGlobalU8(readGlobalU32(p) + 68u) & 1u) != 0u);
        }
    }

    writeU32(self, 8, readU32(self, 8) & 0xfffffeffu);
    if (flag22 || flag23)
        writeU32(self, 8, readU32(self, 8) | 0x200u);
    else
        writeU32(self, 8, readU32(self, 8) & 0xfffffdffu);
#else
    (void)self;
#endif
}

void applyRaftWindForce(u8* self, u8* work) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b04498;
    const u32 actorAddr = readU32(self, 4);
    const u32 bodyAddr = readGlobalU32(actorAddr + 244u);
    if (bodyAddr == 0u)
        return;

    botw::GuestLocal<std::array<botw::be<f32>, 2>> windParams;
    botw::abi::call<void>(kGetWindParamsAddr, readGlobalU32(kWindMgrPtrAddr), windParams.ptr());

    botw::GuestLocal<GuestVec3> applyPos;
    botw::GuestLocal<u8> useCenterForce;
    *useCenterForce.ptr() = 1u;
    const u32 selfVtbl = readU32(self, 0);
    botw::abi::call<void>(readGlobalU32(selfVtbl + 92u), self, applyPos.ptr(),
                          useCenterForce.ptr());

    botw::GuestLocal<GuestVec3> linVel;
    botw::abi::call<void>(kGetLinearVelAddr, bodyAddr, linVel.ptr());

    const u32 windDirAddr = botw::abi::call<u32>(kGetWindDirAddr, readGlobalU32(kWindMgrPtrAddr));
    const f32 windX = readGlobalF32(windDirAddr + 0u);
    const f32 windY = readGlobalF32(windDirAddr + 4u);
    const f32 windZ = readGlobalF32(windDirAddr + 8u);

    const f32 wp0 = static_cast<f32>((*windParams.ptr())[0]);
    const f32 wp1 = static_cast<f32>((*windParams.ptr())[1]);
    const f32 workScale = readF32(work, 400);

    const f32 vx = static_cast<f32>(linVel.ptr()->x);
    const f32 vy = static_cast<f32>(linVel.ptr()->y);
    const f32 vz = static_cast<f32>(linVel.ptr()->z);

    f32 forceX = ((windX - static_cast<f32>(applyPos.ptr()->x)) * wp1) * workScale - vx * wp0;
    f32 forceY = ((windY - static_cast<f32>(applyPos.ptr()->y)) * wp1) * workScale - vy * wp0;
    f32 forceZ = ((windZ - static_cast<f32>(applyPos.ptr()->z)) * wp1) * workScale - vz * wp0;

    f32 prevVx = readF32(work, 348);
    f32 prevVy = readF32(work, 352);
    f32 prevVz = readF32(work, 356);

    const f32 cZero = readGlobalF32(kConstZeroAddr);
    const f32 cHalf = readGlobalF32(kConstHalfAddr);

    f32 prevSpeed = std::fmaf(prevVz, prevVz, std::fmaf(prevVx, prevVx, prevVy * prevVy));
    if (prevSpeed > cZero) {
        const f32 inv = invSqrt(prevSpeed);
        prevVx *= inv;
        prevVy *= inv;
        prevVz *= inv;
        prevSpeed *= inv;
    }

    const f32 velDot = std::fmaf(vz, prevVz, (vx * prevVx) + (vy * prevVy));
    const u32 isGrounded = botw::abi::call<u32>(kIsBodyGroundedAddr, bodyAddr);

    const f32 cThresh = readGlobalF32(kConstContactThreshAddr);
    const f32 cOne = readGlobalF32(kConstOneAddr);
    const f32 cDotScale = readGlobalF32(kConstDotScaleAddr);

    if (isGrounded == 0u && (readF32(work, 352) - vy) > cHalf) {
        const f32 dt = getCoreDeltaTime();
        botw::abi::call<void>(kApproachF32Addr, offsetGuest(work, 396), cOne, cThresh * dt);
        writeU32(self, 8, readU32(self, 8) | 0x10u);
        writeU32(self, 8, readU32(self, 8) & 0xffffffdfu);
    } else if (velDot < prevSpeed * cDotScale) {
        const f32 dt = getCoreDeltaTime();
        botw::abi::call<void>(kApproachF32Addr, offsetGuest(work, 396), cZero, cThresh * dt);
        writeU32(self, 8, readU32(self, 8) & 0xffffffefu);
        writeU32(self, 8, readU32(self, 8) & 0xffffffdfu);
    } else {
        const f32 dt = getCoreDeltaTime();
        botw::abi::call<void>(kApproachF32Addr, offsetGuest(work, 396), cOne, cThresh * dt);
        writeU32(self, 8, readU32(self, 8) & 0xffffffefu);
        writeU32(self, 8, readU32(self, 8) | 0x20u);
    }

    const f32 blendVal = readF32(work, 396);
    f32 curVx = vx;
    f32 curVy = vy;
    f32 curVz = vz;
    f32 speed = std::fmaf(curVz, curVz, std::fmaf(curVx, curVx, curVy * curVy));
    if (speed > cZero) {
        const f32 inv = invSqrt(speed);
        curVx *= inv;
        curVy *= inv;
        curVz *= inv;
        speed *= inv;
    }

    const s32 state1180 = static_cast<s32>(readGlobalU32(readU32(self, 4) + 1180u));
    const f32 maxSpeed = (state1180 > 0) ? readGlobalF32(kConstMaxVelActiveAddr)
                                         : readGlobalF32(kConstMaxVelIdleAddr);
    const f32 clampedSpeed = fsel(speed - maxSpeed, maxSpeed, speed);
    f32 dampScale = fsel(blendVal - cThresh, blendVal, cThresh);
    const f32 finalSpeed = clampedSpeed * dampScale;
    linVel.ptr()->x = curVx * finalSpeed;
    linVel.ptr()->y = curVy * finalSpeed;
    linVel.ptr()->z = curVz * finalSpeed;

    botw::abi::call<void>(kSetLinearVelAddr, bodyAddr, linVel.ptr(),
                          readGlobalF32(kConstVelBlendAddr));

    f32 invMass = botw::abi::call<f32>(kGetInvMassAddr, bodyAddr);
    if (readGlobalF32(kConstInvMassMaxAddr) < std::fabs(invMass))
        invMass = readGlobalF32(kConstInvMassClampAddr);

    f32 hx = forceX;
    f32 hy = cZero;
    f32 hz = forceZ;
    f32 hLen = std::fmaf(hx, hx, hz * hz);
    if (hLen > cZero) {
        const f32 inv = invSqrt(hLen);
        hLen *= inv;
        dampScale = fsel(blendVal - cThresh, blendVal, cThresh);
        hx *= inv;
        hy *= inv;
        hz *= inv;
    }

    const f32 cForceMin = readGlobalF32(kConstForceMinAddr);
    const f32 cForceMax = readGlobalF32(kConstForceMaxAddr);
    if (hLen < cForceMin)
        hLen = cForceMin;
    else if (hLen > cForceMax)
        hLen = cForceMax;

    const f32 hScale = hLen * dampScale;
    forceX = hx * hScale;
    forceZ = hz * hScale;

    const f32 waterScale = (isGrounded != 0u) ? readGlobalF32(kConstWaterScaleAddr) : cOne;
    botw::GuestLocal<GuestVec3> finalForce;
    finalForce.ptr()->x = (forceX * waterScale) * invMass;
    finalForce.ptr()->y = (forceY * waterScale) * invMass;
    finalForce.ptr()->z = (forceZ * waterScale) * invMass;

    if (*useCenterForce.ptr() != 0u)
        botw::abi::call<void>(kApplyForceAddr, bodyAddr, finalForce.ptr());
    else
        botw::abi::call<void>(kApplyForceAtPosAddr, bodyAddr, finalForce.ptr(), applyPos.ptr());

    botw::abi::call<void>(kGetLinearVelAddr, bodyAddr, offsetGuest(work, 348));
#else
    (void)self;
    (void)work;
#endif
}

void updateRaftAngularVelocity(u8* self, u8* work) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b04498;
    const u32 actorAddr = readU32(self, 4);
    if (static_cast<s32>(readGlobalU32(actorAddr + 1180u)) > 0)
        return;

    const u32 bodyAddr = readGlobalU32(actorAddr + 244u);
    if (bodyAddr == 0u)
        return;

    const u32 motionType = botw::abi::call<u32>(kGetMotionTypeAddr, bodyAddr);
    if (botw::abi::call<u32>(kHasActorTagAddr, readU32(self, 4), kRaftActorTagHash) != 0u)
        return;
    if (motionType == 2u || motionType == 1u)
        return;
    if (botw::abi::call<u32>(kCheckBodyFlagAddr, bodyAddr, 1u) != 0u)
        return;

    botw::GuestLocal<GuestVec3> curAngVel;
    botw::abi::call<void>(kGetAngularVelAddr, bodyAddr, curAngVel.ptr());
    botw::GuestLocal<GuestVec3> curLinVel;
    botw::abi::call<void>(kGetLinearVelAddr, bodyAddr, curLinVel.ptr());

    const u32 playerPosAddr = botw::abi::call<u32>(kGetPlayerPosAddr);
    const f32 targetX = readGlobalF32(playerPosAddr + 0u);
    const f32 targetZ = readGlobalF32(playerPosAddr + 8u);
    const u32 curActorAddr = readU32(self, 4);

    f32 toX = targetX - readGlobalF32(curActorAddr + 516u);
    f32 toZ = targetZ - readGlobalF32(curActorAddr + 548u);
    const f32 cZero = readGlobalF32(kConstZeroAddr);

    const f32 toLenSq = std::fmaf(toX, toX, toZ * toZ);
    if (toLenSq > cZero) {
        const f32 inv = invSqrt(toLenSq);
        toX *= inv;
        toZ *= inv;
    }

    const u32 mtxBase = readU32(self, 4) + 504u;
    f32 rightAxisX = readGlobalF32(mtxBase + 0u);
    f32 rightAxisZ = readGlobalF32(mtxBase + 32u);
    const f32 rightLenSq = std::fmaf(rightAxisX, rightAxisX, rightAxisZ * rightAxisZ);
    if (rightLenSq > cZero) {
        const f32 inv = invSqrt(rightLenSq);
        rightAxisX *= inv;
        rightAxisZ *= inv;
    }

    f32 fwdAxisX = readGlobalF32(mtxBase + 8u);
    f32 fwdAxisZ = readGlobalF32(mtxBase + 40u);
    const f32 fwdLenSq = std::fmaf(fwdAxisX, fwdAxisX, fwdAxisZ * fwdAxisZ);
    if (fwdLenSq > cZero) {
        const f32 inv = invSqrt(fwdLenSq);
        fwdAxisX *= inv;
        fwdAxisZ *= inv;
    }

    f32 bestDot = readGlobalF32(kConstNegInfDotAddr);
    if ((readU32(self, 8) & 0x800u) == 0u) {
        const f32 dotF = std::fmaf(toZ, fwdAxisZ, (toX * fwdAxisX) + (cZero * cZero));
        const f32 negDotF = -dotF;
        if (negDotF > bestDot) {
            bestDot = negDotF;
            writeU32(work, 344, 0u);
        }
        const f32 posDotF = -negDotF;
        if (posDotF > bestDot) {
            bestDot = posDotF;
            writeU32(work, 344, 1u);
        }
    }
    if ((readU32(self, 8) & 0x1000u) == 0u) {
        const f32 dotR = std::fmaf(toZ, rightAxisZ, (toX * rightAxisX) + (cZero * cZero));
        const f32 negDotR = -dotR;
        if (negDotR > bestDot) {
            bestDot = negDotR;
            writeU32(work, 344, 2u);
        }
        const f32 posDotR = -negDotR;
        if (posDotR > bestDot) {
            writeU32(work, 344, 3u);
        }
    }

    const u32 dirIdx = readU32(work, 344);
    f32 fwdX = 0.0f;
    f32 fwdY = 0.0f;
    f32 fwdZ = 0.0f;
    if (dirIdx == 0u) {
        fwdX = -toX;
        fwdY = cZero;
        fwdZ = -toZ;
    } else if (dirIdx == 1u) {
        fwdX = toX;
        fwdY = cZero;
        fwdZ = toZ;
    } else if (dirIdx == 2u) {
        fwdX = toZ;
        fwdY = cZero;
        fwdZ = -toX;
    } else if (dirIdx == 3u) {
        fwdX = -toZ;
        fwdY = cZero;
        fwdZ = toX;
    }

    f32 rightX = fwdZ;
    f32 rightY = cZero;
    f32 rightZ = -fwdX;

    const f32 axisYX = readGlobalF32(kAxisYVecAddr + 0u);
    const f32 axisYY = readGlobalF32(kAxisYVecAddr + 4u);
    const f32 axisYZ = readGlobalF32(kAxisYVecAddr + 8u);
    f32 upX = axisYX;
    f32 upY = axisYY;
    f32 upZ = axisYZ;

    if ((readU32(self, 8) & 0x2000u) != 0u) {
        const f32 col1X = readGlobalF32(mtxBase + 4u);
        const f32 col1Y = readGlobalF32(mtxBase + 20u);
        const f32 col1Z = readGlobalF32(mtxBase + 36u);
        const f32 upDot = std::fmaf(col1Z, axisYZ, (col1X * axisYX) + (col1Y * axisYY));
        if (upDot < cZero) {
            upX = -axisYX;
            upY = -axisYY;
            upZ = -axisYZ;
            if (dirIdx == 0u || dirIdx == 1u) {
                rightX = -rightX;
                rightY = -rightY;
                rightZ = -rightZ;
            } else if (dirIdx == 2u || dirIdx == 3u) {
                fwdX = -fwdX;
                fwdY = -fwdY;
                fwdZ = -fwdZ;
            }
        }
    }

    botw::GuestLocal<GuestVec3> comPos;
    comPos.ptr()->x = fwdZ;
    comPos.ptr()->y = cZero;
    comPos.ptr()->z = -fwdX;
    botw::abi::call<void>(kGetCenterOfMassAddr, comPos.ptr(), bodyAddr);

    botw::GuestLocal<std::array<botw::be<f32>, 12>> targetMtx;
    auto& m = *targetMtx.ptr();
    m[0] = rightX;
    m[1] = upX;
    m[2] = fwdX;
    m[3] = static_cast<f32>(comPos.ptr()->x);
    m[4] = rightY;
    m[5] = upY;
    m[6] = fwdY;
    m[7] = static_cast<f32>(comPos.ptr()->y);
    m[8] = rightZ;
    m[9] = upZ;
    m[10] = fwdZ;
    m[11] = static_cast<f32>(comPos.ptr()->z);

    botw::GuestLocal<GuestVec3> targetAngVel;
    botw::abi::call<void>(kCalcTargetAngVelAddr, bodyAddr, targetAngVel.ptr(), targetMtx.ptr());

    f32 deltaX = static_cast<f32>(targetAngVel.ptr()->x) - static_cast<f32>(curAngVel.ptr()->x);
    f32 deltaY = static_cast<f32>(targetAngVel.ptr()->y) - static_cast<f32>(curAngVel.ptr()->y);
    f32 deltaZ = static_cast<f32>(targetAngVel.ptr()->z) - static_cast<f32>(curAngVel.ptr()->z);

    if ((readU32(self, 8) & 0x10u) == 0u) {
        const f32 cDamp = readGlobalF32(kConstAngDampAddr);
        const f32 sideX = toZ;
        const f32 sideY = cZero;
        const f32 sideZ = -toX;
        const f32 lvX = static_cast<f32>(curLinVel.ptr()->x);
        const f32 lvY = static_cast<f32>(curLinVel.ptr()->y);
        const f32 lvZ = static_cast<f32>(curLinVel.ptr()->z);

        deltaX -= (sideX * lvY) * cDamp;
        deltaY -= (sideY * lvY) * cDamp;
        deltaZ -= (sideZ * lvY) * cDamp;

        const f32 sideDot = std::fmaf(sideZ, lvZ, (sideX * lvX) + (sideY * lvY));
        deltaX += (axisYX * sideDot) * cDamp;
        deltaY += (axisYY * sideDot) * cDamp;
        deltaZ += (axisYZ * sideDot) * cDamp;
    }

    const f32 blend = std::fmaf(readGlobalF32(kConstAngSlopeAddr), readF32(work, 396),
                                readGlobalF32(kConstAngBaseAddr));
    const f32 dt = getCoreDeltaTime();

    f32 nx = static_cast<f32>(curAngVel.ptr()->x) + (deltaX * dt) * blend;
    f32 ny = static_cast<f32>(curAngVel.ptr()->y) + (deltaY * dt) * blend;
    f32 nz = static_cast<f32>(curAngVel.ptr()->z) + (deltaZ * dt) * blend;

    f32 nLen = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    if (nLen > cZero) {
        const f32 inv = invSqrt(nLen);
        nLen *= inv;
        nx *= inv;
        ny *= inv;
        nz *= inv;
    }

    const f32 cAngMin = readGlobalF32(kConstAngMinAddr);
    const f32 cAngMax = readGlobalF32(kConstWaterScaleAddr);
    if (nLen < cAngMin)
        nLen = cAngMin;
    else if (nLen > cAngMax)
        nLen = cAngMax;

    targetAngVel.ptr()->x = nx * nLen;
    targetAngVel.ptr()->y = ny * nLen;
    targetAngVel.ptr()->z = nz * nLen;
    botw::abi::call<void>(kSetAngularVelAddr, bodyAddr, targetAngVel.ptr(),
                          readGlobalF32(kConstVelBlendAddr));

    const u32 contactAddr = readGlobalU32(bodyAddr + 100u);
    if (contactAddr != 0u && readGlobalU32(contactAddr + 8u) != 0u) {
        botw::GuestLocal<std::array<botw::be<u32>, 5>> endIter;
        botw::abi::call<void>(kBeginContactIterAddr, endIter.ptr(), contactAddr + 52u,
                              readGlobalU32(contactAddr + 8u));
    }

    botw::abi::call<void>(kSetLinearDampingAddr, bodyAddr, cZero);
#else
    (void)self;
    (void)work;
#endif
}

void updateRaftWaterEffect(u8* self, u8* work) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b04498;
    botw::GuestLocal<GuestVec3> origin;
    botw::abi::call<void>(kGetActorCenterAddr, readU32(self, 4), origin.ptr());

    const f32 rayLen = readGlobalF32(kConstRayLenAddr);
    botw::GuestLocal<GuestVec3> rayDir;
    rayDir.ptr()->x = (-readGlobalF32(kAxisYVecAddr + 0u)) * rayLen;
    rayDir.ptr()->y = (-readGlobalF32(kAxisYVecAddr + 4u)) * rayLen;
    rayDir.ptr()->z = (-readGlobalF32(kAxisYVecAddr + 8u)) * rayLen;

    f32 hitX = static_cast<f32>(origin.ptr()->x) + static_cast<f32>(rayDir.ptr()->x);
    f32 hitY = static_cast<f32>(origin.ptr()->y) + static_cast<f32>(rayDir.ptr()->y);
    f32 hitZ = static_cast<f32>(origin.ptr()->z) + static_cast<f32>(rayDir.ptr()->z);

    botw::GuestLocal<botw::be<u32>> maskFlag;
    *maskFlag.ptr() = 15u;
    const u32 bodyId = botw::abi::call<u32>(kGetActorBodyIdAddr, readU32(self, 4), 0u);

    botw::GuestLocal<std::array<u8, 156>> rayQuery;
    botw::abi::call<void>(kInitRayQueryAddr, rayQuery.ptr(), bodyId, maskFlag.ptr());
    botw::abi::call<void>(kInitCollisionMaskAddr, rayQuery.ptr());
    botw::abi::call<void>(kSetRayEndpointsAddr, rayQuery.ptr(), origin.ptr(), rayDir.ptr());
    const u32 hit = botw::abi::call<u32>(kCastRayQueryAddr, rayQuery.ptr(), 0u);

    const f32 cOne = readGlobalF32(kConstOneAddr);
    if (hit != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        botw::abi::call<void>(kGetRayHitPosAddr, rayQuery.ptr(), hitPos.ptr());
        hitX = static_cast<f32>(hitPos.ptr()->x);
        hitY = static_cast<f32>(hitPos.ptr()->y);
        hitZ = static_cast<f32>(hitPos.ptr()->z);

        updateEffectPosAndScale(work, 296, kEffectWaterHitAAddr, hitX, hitY, hitZ, cOne, false,
                                0.0f);
        updateEffectPosAndScale(work, 304, kEffectWaterHitBAddr, static_cast<f32>(origin.ptr()->x),
                                static_cast<f32>(origin.ptr()->y),
                                static_cast<f32>(origin.ptr()->z), cOne, true,
                                static_cast<f32>(origin.ptr()->y) - hitY);
        fadeEffectIfValid(work, 312);
    } else {
        updateEffectPosAndScale(work, 312, kEffectWaterMissAddr, static_cast<f32>(origin.ptr()->x),
                                static_cast<f32>(origin.ptr()->y),
                                static_cast<f32>(origin.ptr()->z), cOne, true,
                                static_cast<f32>(origin.ptr()->y) - hitY);
        fadeEffectIfValid(work, 296);
        fadeEffectIfValid(work, 304);
    }

    botw::abi::call<void>(kDestroyRayQueryAddr, rayQuery.ptr(), 2u);
#else
    (void)self;
    (void)work;
#endif
}

void updateRaftSoundEffect(u8* self, u8* work) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b04498;
    u32 loopPtr = readU32(work, 320);
    u32 loopId = 0u;
    bool hasLoop = false;
    if (loopPtr != 0u) {
        loopId = readU32(work, 324);
        if (readGlobalU32(loopPtr + 12u) == loopId)
            hasLoop = true;
    }

    if (!hasLoop) {
        const u32 xlinkSub = readGlobalU32(readGlobalU32(kXLinkMgrPtrAddr) + 24u);
        const u64 loopRet =
            botw::abi::call<u64>(kEmitSoundHandleAddr, xlinkSub, kSoundLoopNameAddr, 0u);
        loopPtr = static_cast<u32>(loopRet >> 32u);
        loopId = static_cast<u32>(loopRet & 0xffffffffu);
        writeU32(work, 320, loopPtr);
        writeU32(work, 324, loopId);

        if ((readU32(self, 8) & 8u) == 0u) {
            const u64 startRet =
                botw::abi::call<u64>(kEmitSoundHandleAddr, xlinkSub, kSoundStartNameAddr, 0u);
            writeSoundPosIfValid(static_cast<u32>(startRet >> 32u),
                                 static_cast<u32>(startRet & 0xffffffffu), readU32(self, 4));
            writeU32(self, 8, readU32(self, 8) | 8u);
        }

        loopPtr = readU32(work, 320);
        if (loopPtr != 0u)
            loopId = readU32(work, 324);
    }

    if (loopPtr != 0u && readGlobalU32(loopPtr + 12u) == loopId) {
        writeSoundPosIfValid(loopPtr, loopId, readU32(self, 4));

        const f32 curSpeed = botw::abi::call<f32>(kVec3LengthAddr, readU32(self, 4) + 604u);
        const f32 refSpeed = botw::abi::call<f32>(kVec3LengthAddr, offsetGuest(work, 328));
        const f32 diff = curSpeed - refSpeed;
        const f32 cMinDiff = readGlobalF32(kConstSoundMinDiffAddr);
        const f32 cMaxDiff = readGlobalF32(kConstSoundMaxDiffAddr);
        f32 clamped = diff;
        if (diff < cMinDiff)
            clamped = cMinDiff;
        else if (clamped > cMaxDiff)
            clamped = cMaxDiff;

        const f32 ratio = clamped / cMaxDiff;
        const f32 cZero = readGlobalF32(kConstZeroAddr);
        f32 paramA = readGlobalF32(kConstSoundBaseAAddr);
        f32 paramB = readGlobalF32(kConstOneAddr);
        if (diff < cZero) {
            paramB = std::fmaf(readGlobalF32(kConstSoundSlopeBAddr), ratio, paramB);
        } else {
            paramA = std::fmaf(readGlobalF32(kConstSoundSlopeAAddr), ratio, paramA);
            paramB = std::fmaf(paramB, ratio, paramB);
        }

        u32 curPtr = readU32(work, 320);
        if (curPtr != 0u) {
            if (readGlobalU32(curPtr + 12u) == readU32(work, 324)) {
                writeGlobalF32(curPtr + 88u, fsel(paramA, paramA, cZero));
                writeGlobalU16(curPtr + 84u, static_cast<u16>(readGlobalU16(curPtr + 84u) | 1u));
                writeGlobalU16(curPtr + 86u, static_cast<u16>(readGlobalU16(curPtr + 86u) | 1u));
                curPtr = readU32(work, 320);
            }
            if (curPtr != 0u && readGlobalU32(curPtr + 12u) == readU32(work, 324)) {
                writeGlobalF32(curPtr + 100u, fsel(paramB, paramB, cZero));
                writeGlobalU16(curPtr + 84u, static_cast<u16>(readGlobalU16(curPtr + 84u) | 4u));
                writeGlobalU16(curPtr + 86u, static_cast<u16>(readGlobalU16(curPtr + 86u) | 4u));
            }
        }
    }

    const f32 endSpeed = botw::abi::call<f32>(kVec3LengthAddr, readU32(self, 4) + 604u);
    if (endSpeed < readGlobalF32(kConstSplashSpeedAddr))
        return;

    if (readS32(work, 340) <= 0) {
        const u32 xlinkSub = readGlobalU32(readGlobalU32(kXLinkMgrPtrAddr) + 24u);
        const u64 splashRet =
            botw::abi::call<u64>(kEmitSoundHandleAddr, xlinkSub, kSoundSplashNameAddr, 0u);
        writeSoundPosIfValid(static_cast<u32>(splashRet >> 32u),
                             static_cast<u32>(splashRet & 0xffffffffu), readU32(self, 4));
    }
    writeU32(work, 340, 8u);
#else
    (void)self;
    (void)work;
#endif
}

BOTW_EXPORT(0x02b005d4, &checkRaftGrounded);
BOTW_EXPORT(0x02b00a90, &applyRaftWindForce);
BOTW_EXPORT(0x02b01218, &updateRaftAngularVelocity);
BOTW_EXPORT(0x02b0261c, &updateRaftWaterEffect);
BOTW_EXPORT(0x02b02b58, &updateRaftSoundEffect);

} // namespace uking
