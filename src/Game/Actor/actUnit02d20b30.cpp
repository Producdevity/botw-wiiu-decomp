// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace uking::detail_02d20b30 {

struct SafeStringView {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);
BOTW_CHECK_OFFSET(SafeStringView, cstr, 0x00);
BOTW_CHECK_OFFSET(SafeStringView, vtbl, 0x04);

struct ProcLinkView {
    botw::gptr<u8> handle;
    botw::be<u32> id;
    u8 flag;
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ProcLinkView, 0x0c);
BOTW_CHECK_OFFSET(ProcLinkView, handle, 0x00);
BOTW_CHECK_OFFSET(ProcLinkView, id, 0x04);
BOTW_CHECK_OFFSET(ProcLinkView, flag, 0x08);

struct ActorAccessView {
    u8 acquired;
    BOTW_PAD(0x01, 0x03);
    botw::gptr<u8> proc;
    u8 accessed;
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ActorAccessView, 0x0c);
BOTW_CHECK_OFFSET(ActorAccessView, acquired, 0x00);
BOTW_CHECK_OFFSET(ActorAccessView, proc, 0x04);
BOTW_CHECK_OFFSET(ActorAccessView, accessed, 0x08);

#if BOTW_GUEST_LAYOUT
constexpr u32 kMaxSafeStringCmpBytes = 0x80001u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kAngleMaskAddr = 0x1031c9f4u;
constexpr u32 kTargetMgrAddr = 0x1046ce48u;
constexpr u32 kActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kActorRttiSlotAddr = 0x10485cdcu;
constexpr u32 kActorRttiVtblAddr = 0x101dfe4cu;

constexpr u32 kConstZeroAddr = 0x101e0114u;
constexpr u32 kConstActionTimerAddr = 0x101e0118u;
constexpr u32 kConstOneAddr = 0x101e011cu;
constexpr u32 kConstSubState7ThreshAddr = 0x101e0120u;
constexpr u32 kConstSpeedThreshAddr = 0x101e02f0u;
constexpr u32 kConstActionInitVecAddr = 0x101e0328u;
constexpr u32 kConstGroundThreshAddr = 0x101e039cu;
constexpr u32 kConstHalfAddr = 0x101e03a4u;
constexpr u32 kConstThreeAddr = 0x101e03a8u;
constexpr u32 kConstTargetVyThreshAddr = 0x101e0654u;

constexpr u32 kAsStrAction032cAddr = 0x101e032cu;
constexpr u32 kActionStr0330Addr = 0x101e0330u;
constexpr u32 kAsStrAction0338Addr = 0x101e0338u;
constexpr u32 kAsStrAction034cAddr = 0x101e034cu;
constexpr u32 kActionStr0360Addr = 0x101e0360u;

constexpr u32 kStateStr058cAddr = 0x101e058cu;
constexpr u32 kAsStr0594Addr = 0x101e0594u;
constexpr u32 kSensorStr05a4Addr = 0x101e05a4u;
constexpr u32 kAsStr05b0Addr = 0x101e05b0u;
constexpr u32 kAsStr05c0Addr = 0x101e05c0u;
constexpr u32 kStateStr05d0Addr = 0x101e05d0u;
constexpr u32 kAsStr05f4Addr = 0x101e05f4u;

constexpr u32 kStateStr0658Addr = 0x101e0658u;
constexpr u32 kStateStr0660Addr = 0x101e0660u;
constexpr u32 kStateStr066cAddr = 0x101e066cu;
constexpr u32 kStateStr0678Addr = 0x101e0678u;
constexpr u32 kStateStr068cAddr = 0x101e068cu;
constexpr u32 kStateStr069cAddr = 0x101e069cu;

constexpr u32 kCheckModeConditionAddr = 0x02007b0cu;
constexpr u32 kReadSubActorState938Addr = 0x024b3850u;
constexpr u32 kConsumeItemEntryAddr = 0x02b785d8u;
constexpr u32 kTransitionStateAddr = 0x02d0a544u;
constexpr u32 kHandleSpecialAction22Addr = 0x02d0c484u;
constexpr u32 kTryEnterTurnStateAddr = 0x02d0cc80u;
constexpr u32 kUpdateApproachParamsAddr = 0x02d0e084u;
constexpr u32 kUpdateApproachModeAddr = 0x02d0e1f4u;
constexpr u32 kGetPlayerModeStringAddr = 0x02d331b4u;
constexpr u32 kCheckPlayerSpecialAAddr = 0x02d353e0u;
constexpr u32 kCheckPlayerSpecialBAddr = 0x02d43414u;
constexpr u32 kPlayActionWithTimerAddr = 0x02d4b14cu;
constexpr u32 kSetActorSensorBoundsAddr = 0x02d4b8bcu;
constexpr u32 kQueryPlayerFacingAngleAddr = 0x02d5a5d8u;
constexpr u32 kCheckPlayerSub7BlockedAddr = 0x02d60824u;
constexpr u32 kSetPlayerTargetAngleAddr = 0x02d66930u;
constexpr u32 kCheckAngleWithinWindowAddr = 0x02d69d4cu;
constexpr u32 kUpdateTargetAndItemStateAddr = 0x02d6cb54u;
constexpr u32 kCheckPlayerItemLockAddr = 0x02d7e714u;
constexpr u32 kUpdatePlayerSubStateAddr = 0x02d82368u;
constexpr u32 kCheckPlayerDisabledAddr = 0x02d8a680u;
constexpr u32 kCheckPlayerStateD468Addr = 0x02d8d468u;
constexpr u32 kCheckPlayerStateD4d0Addr = 0x02d8d4d0u;
constexpr u32 kCheckPlayerFlag840Bit23Addr = 0x02d8f970u;
constexpr u32 kResetPlayerModeFlagsAddr = 0x02d955ccu;
constexpr u32 kCheckPlayerModeActiveAddr = 0x02d955e8u;
constexpr u32 kSetPlayerModeVariantAddr = 0x02d96b78u;
constexpr u32 kClearPlayerSubStateAddr = 0x02d97c40u;
constexpr u32 kFinishPlayerMode8f68Addr = 0x02d98f68u;
constexpr u32 kClearPlayerMode91f8Addr = 0x02d991f8u;
constexpr u32 kCheckPlayerModeAf44Addr = 0x02d9af44u;
constexpr u32 kCheckPlayerAltTargetAddr = 0x02da2a88u;
constexpr u32 kCheckInputHeldAddr = 0x02de4280u;
constexpr u32 kCheckInputTriggeredAddr = 0x02de42bcu;
constexpr u32 kLookupItemInfoAddr = 0x030731f8u;
constexpr u32 kNotifyActionIdAddr = 0x03073758u;
constexpr u32 kAtanIdxAddr = 0x030ab9a0u;
constexpr u32 kReleaseProcLockAddr = 0x030bb69cu;
constexpr u32 kGetAccessActorNameAddr = 0x030e0578u;
constexpr u32 kGetTargetBaseDistAddr = 0x030e27d8u;
constexpr u32 kGetTargetWorldMtxAddr = 0x030e3a9cu;
constexpr u32 kGetTargetPositionAddr = 0x030e425cu;
constexpr u32 kIsTargetListEmptyAddr = 0x031726fcu;
constexpr u32 kGetTargetLinkCondAddr = 0x03172720u;
constexpr u32 kGetTargetLinkAtAddr = 0x031727e4u;
constexpr u32 kGetTargetLinkCountAddr = 0x031728f8u;
constexpr u32 kClearTargetEntryAddr = 0x031729e8u;
constexpr u32 kGetActiveTargetLinkAddr = 0x03172c48u;
constexpr u32 kDestroyActorAccessAddr = 0x031f9d70u;
constexpr u32 kSetAccessActorAddr = 0x031f9dc0u;
constexpr u32 kQueryBodyVelocityAddr = 0x033503bcu;
constexpr u32 kQueryActorStatusBAddr = 0x033969b8u;
constexpr u32 kQueryActorStatusFAddr = 0x0339822cu;
constexpr u32 kQueryTargetRelativeVecAddr = 0x0344a890u;
constexpr u32 kCheckAsSlotActiveAddr = 0x0370e3bcu;
constexpr u32 kGetAsSlotStringAddr = 0x0370e458u;
constexpr u32 kSendAsEventStringAddr = 0x0370ee34u;
constexpr u32 kAcquireProcLockAddr = 0x0378d87cu;
constexpr u32 kResolveProcLinkAddr = 0x0378d8dcu;
constexpr u32 kDestroyProcLinkAddr = 0x0378da14u;
constexpr u32 kInitProcLinkAddr = 0x0378dca0u;
constexpr u32 kAdvanceTimerAddr = 0x037924b4u;
constexpr u32 kGetTargetObjectAddr = 0x037966a8u;
constexpr u32 kCheckStateKeyActiveAddr = 0x037b82e8u;
constexpr u32 kAbsI64Addr = 0x037cd5bcu;
constexpr u32 kApproxCosScalarAddr = 0x04210d48u;
constexpr u32 kApproxAtan2ScalarAddr = 0x04210e90u;

constexpr u32 kActorVtableOffset = 0xe8u;
constexpr u32 kSafeStringVtableOffset = 0x04u;
constexpr u32 kAssureTermSlotOffset = 0x1cu;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    botw::be<u32> value{};
    std::memcpy(&value, botw::guest_to_host<const void>(addr), sizeof(value));
    return static_cast<u32>(value);
}

inline void writeGuestU32(u32 addr, u32 value) {
    const botw::be<u32> beValue(value);
    std::memcpy(botw::guest_to_host<void>(addr), &beValue, sizeof(beValue));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* base, u32 offset) { return *addGuestOffset(base, offset); }

inline void writeU8(u8* base, u32 offset, u8 value) { *addGuestOffset(base, offset) = value; }

inline u32 readU32(const u8* base, u32 offset) {
    botw::be<u32> value{};
    std::memcpy(&value, addGuestOffset(base, offset), sizeof(value));
    return static_cast<u32>(value);
}

inline s32 readS32(const u8* base, u32 offset) { return static_cast<s32>(readU32(base, offset)); }

inline f32 readF32(const u8* base, u32 offset) { return std::bit_cast<f32>(readU32(base, offset)); }

inline void writeU32(u8* base, u32 offset, u32 value) {
    const botw::be<u32> beValue(value);
    std::memcpy(addGuestOffset(base, offset), &beValue, sizeof(beValue));
}

inline void writeF32(u8* base, u32 offset, f32 value) {
    writeU32(base, offset, std::bit_cast<u32>(value));
}

inline u8* readPtr(const u8* base, u32 offset) { return guestPtr(readU32(base, offset)); }

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 addr, Args&&... args) {
    return botw::abi::call<u32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s64 callS64(u32 addr, Args&&... args) {
    return botw::abi::call<s64>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 addr, Args&&... args) {
    return botw::abi::call<f32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 addr, Args&&... args) {
    return botw::abi::call<f64>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(u8* object, u32 vtableOffset, u32 slotOffset, Args&&... args) {
    const u32 vtableAddr = readU32(object, vtableOffset);
    const u32 fnAddr = readGuestU32(vtableAddr + slotOffset);
    return botw::abi::call<R>(fnAddr, object, std::forward<Args>(args)...);
}

inline bool safeStringEquals(u8* lhs, u8* rhs) {
    vcallAt<void>(lhs, kSafeStringVtableOffset, kAssureTermSlotOffset);
    vcallAt<void>(lhs, kSafeStringVtableOffset, kAssureTermSlotOffset);
    const u32 lhsAddr = readU32(lhs, 0x00u);
    vcallAt<void>(rhs, kSafeStringVtableOffset, kAssureTermSlotOffset);
    const u32 rhsAddr = readU32(rhs, 0x00u);
    if (lhsAddr == rhsAddr) {
        return true;
    }

    const u8 terminator = readGuestU8(kEmptyCharAddr);
    const u8* lhsBytes = botw::guest_to_host<const u8>(readU32(lhs, 0x00u));
    const u8* rhsBytes = botw::guest_to_host<const u8>(readU32(rhs, 0x00u));
    for (u32 idx = 0u; idx < kMaxSafeStringCmpBytes; ++idx) {
        const u8 chLeft = lhsBytes[idx];
        const u8 chRight = rhsBytes[idx];
        if (chLeft != chRight) {
            return false;
        }
        if (chLeft == terminator) {
            return true;
        }
    }
    return false;
}

inline bool matchesAsSlotName(u8* player, u32 slot, u32 subSlot, u32 literalAddr) {
    botw::GuestLocal<SafeStringView> expected;
    expected->cstr = guestPtr(literalAddr);
    expected->vtbl = kSafeStringVtblAddr;
    u8* const actual = callPtr(kGetAsSlotStringAddr, readPtr(player, 0x394u), slot, subSlot);
    return safeStringEquals(actual, reinterpret_cast<u8*>(expected.ptr()));
}

inline bool hasStateKey(u8* state, u32 literalAddr) {
    botw::GuestLocal<SafeStringView> key;
    key->cstr = guestPtr(literalAddr);
    key->vtbl = kSafeStringVtblAddr;
    return callS32(kCheckStateKeyActiveAddr, state, key.ptr()) != 0;
}

inline bool canTriggerActionInput(u8* player) {
    return callS32(kCheckInputHeldAddr, readPtr(player, 0x1298u), 0xdu) != 0 &&
           vcallAt<s32>(player, kActorVtableOffset, 0x654u) == 0 &&
           ((readU32(player, 0x840u) >> 13u) & 1u) == 0u &&
           vcallAt<s32>(player, kActorVtableOffset, 0x594u) == 0;
}

inline bool matchesTargetLinkCondition(u8* targetMgr) {
    botw::GuestLocal<ProcLinkView> link;
    callVoid(kInitProcLinkAddr, link.ptr());
    bool matched = false;
    if (callS32(kGetTargetLinkCondAddr, targetMgr, 1u, 0u, link.ptr()) != 0 &&
        (callS32(kQueryActorStatusBAddr, link.ptr()) != 0 ||
         callS32(kQueryActorStatusFAddr, link.ptr()) != 0)) {
        matched = true;
    }
    callVoid(kDestroyProcLinkAddr, link.ptr());
    return matched;
}

inline u8* castActorProc(u8* proc) {
    if (readGuestU32(kActorRttiGuardAddr) == 0u) {
        writeGuestU32(kActorRttiSlotAddr, kActorRttiVtblAddr);
        writeGuestU32(kActorRttiGuardAddr, 1u);
    }
    if (vcallAt<s32>(proc, kActorVtableOffset, 0x0cu, guestPtr(kActorRttiSlotAddr)) == 0) {
        return nullptr;
    }
    return proc;
}

inline u8* resolveActiveTargetAccess(ActorAccessView* access, ProcLinkView* link) {
    access->acquired = 0u;
    access->proc = nullptr;
    access->accessed = 0u;
    if (static_cast<s32>(link->id) == -1) {
        callVoid(kSetAccessActorAddr, access, nullptr);
        return nullptr;
    }

    u8* const handle = static_cast<u8*>(link->handle);
    u8* const lock = callPtr(kAcquireProcLockAddr, handle);
    u8* proc = callPtr(kResolveProcLinkAddr, static_cast<u8*>(link->handle),
                       static_cast<u32>(link->id), static_cast<u32>(link->flag));
    if (proc != nullptr) {
        proc = castActorProc(proc);
        callVoid(kSetAccessActorAddr, access, proc);
    }
    return lock;
}

inline bool isFacingDiffBlocked(u8* player, u32 angleMask) {
    botw::GuestLocal<std::array<u8, 12>> buf;
    u8* const facingAngle = buf.ptr()->data() + 0x00u;
    u8* const diffAngle = buf.ptr()->data() + 0x04u;
    u8* const limitAngle = buf.ptr()->data() + 0x08u;

    callVoid(kQueryPlayerFacingAngleAddr, player, facingAngle);
    writeU32(diffAngle, 0x00u,
             (readU32(player, 0x16a0u) - readU32(facingAngle, 0x00u)) & angleMask);
    writeU32(limitAngle, 0x00u, angleMask & 0x20000000u);
    return callS32(kCheckAngleWithinWindowAddr, player, diffAngle, limitAngle) != 0;
}

inline f32 invSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

inline u32 calcTargetAngle2D(f32 dx, f32 dz, f32 zero) {
    if (dz == zero && dx == zero) {
        return 0u;
    }
    if (!(dz < zero)) {
        if (!(dx < zero)) {
            if (!(dz < dx)) {
                return static_cast<u32>(callS32(kAtanIdxAddr, dx / dz));
            }
            return 0x40000000u - static_cast<u32>(callS32(kAtanIdxAddr, dz / dx));
        }
        if (!(dz < -dx)) {
            return static_cast<u32>(-callS32(kAtanIdxAddr, -(dx / dz)));
        }
        return 0xc0000000u + static_cast<u32>(callS32(kAtanIdxAddr, -(dz / dx)));
    }
    if (!(dx < zero)) {
        if (!(-dz < dx)) {
            return 0x80000000u - static_cast<u32>(callS32(kAtanIdxAddr, -(dx / dz)));
        }
        return 0x40000000u + static_cast<u32>(callS32(kAtanIdxAddr, -(dz / dx)));
    }
    if (!(dz > dx)) {
        return 0x80000000u + static_cast<u32>(callS32(kAtanIdxAddr, dx / dz));
    }
    return 0xc0000000u - static_cast<u32>(callS32(kAtanIdxAddr, dz / dx));
}

inline void sendAsEvent(u8* player, u32 literalAddr) {
    botw::GuestLocal<SafeStringView> eventStr;
    eventStr->cstr = guestPtr(literalAddr);
    eventStr->vtbl = kSafeStringVtblAddr;
    callVoid(kSendAsEventStringAddr, readPtr(player, 0x394u), 0x2cu, eventStr.ptr(), 0u);
}

inline void initVec3FromBits(u8* vec, u32 fillBits) {
    writeU32(vec, 0x00u, fillBits);
    writeU32(vec, 0x04u, fillBits);
    writeU32(vec, 0x08u, fillBits);
}

inline bool isModeStringEqual(u8* player, u32 fieldOffset, u32 modeIndex) {
    return safeStringEquals(addGuestOffset(player, fieldOffset),
                            callPtr(kGetPlayerModeStringAddr, player, modeIndex));
}

inline bool tryFlipAndEnterTurn(u8* state, u32 angleMask) {
    botw::GuestLocal<std::array<u8, 4>> angleBuf;
    u8* const player = readPtr(state, 0x00u);
    writeU32(angleBuf.ptr()->data(), 0x00u, (readU32(player, 0x16b0u) + 0x80000000u) & angleMask);
    callVoid(kSetPlayerTargetAngleAddr, player, angleBuf.ptr()->data());
    return callS32(kTryEnterTurnStateAddr, state) != 0;
}
#endif

} // namespace uking::detail_02d20b30

namespace uking {

u32 updatePlayerStanceOrMode_02d11d2c(u8* state) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d20b30;

    u8* player = readPtr(state, 0x00u);
    if (((readU32(player, 0x83cu) >> 20u) & 1u) != 0u) {
        return 0u;
    }
    if (callS32(kCheckPlayerModeActiveAddr, player) == 0) {
        return 0u;
    }

    player = readPtr(state, 0x00u);
    if (isModeStringEqual(player, 0x91cu, 3u)) {
        return 0u;
    }

    player = readPtr(state, 0x00u);
    const bool isMode1 = isModeStringEqual(player, 0x91cu, 1u);
    if (isMode1) {
        const s32 subMode = readS32(readPtr(state, 0x00u), 0x914u);
        if (subMode == 1 || subMode == 2) {
            return 0u;
        }
    }

    bool shouldCheckState = (callS32(kCheckModeConditionAddr, readPtr(state, 0x00u)) != 0);
    if (shouldCheckState) {
        player = readPtr(state, 0x00u);
        if (((readU32(player, 0x8dcu) >> 28u) & 1u) != 0u) {
            if (vcallAt<s32>(player, kActorVtableOffset, 0x714u) == 0) {
                player = readPtr(state, 0x00u);
                if (readU8(player, 0x901u) == 0u) {
                    if (((readU32(player, 0x840u) >> 10u) & 1u) != 0u) {
                        u8* const targetMgr = readGuestPtr(kTargetMgrAddr);
                        bool hasEntry = false;
                        bool matched = false;
                        if (callS32(kIsTargetListEmptyAddr, targetMgr, 1u) == 0) {
                            botw::GuestLocal<ProcLinkView> link;
                            callVoid(kInitProcLinkAddr, link.ptr());
                            hasEntry =
                                (callS32(kGetTargetLinkCondAddr, readGuestPtr(kTargetMgrAddr), 1u,
                                         0u, link.ptr()) != 0);
                            if (hasEntry && (callS32(kQueryActorStatusBAddr, link.ptr()) != 0 ||
                                             callS32(kQueryActorStatusFAddr, link.ptr()) != 0)) {
                                matched = true;
                            }
                            callVoid(kDestroyProcLinkAddr, link.ptr());
                        }
                        if (callS32(kCheckInputHeldAddr, readPtr(readPtr(state, 0x00u), 0x1298u),
                                    0xdu) == 0 ||
                            (hasEntry && !matched)) {
                            u8* const curPlayer = readPtr(state, 0x00u);
                            writeU32(curPlayer, 0x840u, readU32(curPlayer, 0x840u) & ~0x400u);
                        }
                    } else if (((readU32(player, 0x83cu) >> 3u) & 1u) != 0u &&
                               canTriggerActionInput(player) &&
                               !matchesAsSlotName(readPtr(state, 0x00u), 2u, 0u, kAsStr05b0Addr) &&
                               !matchesAsSlotName(readPtr(state, 0x00u), 2u, 0u, kAsStr05c0Addr)) {
                        u8* const targetMgr = readGuestPtr(kTargetMgrAddr);
                        bool setVariant = false;
                        if (targetMgr != nullptr) {
                            if (callS32(kIsTargetListEmptyAddr, targetMgr, 1u) != 0 ||
                                matchesTargetLinkCondition(targetMgr)) {
                                setVariant = true;
                            }
                        }
                        if (setVariant || isModeStringEqual(readPtr(state, 0x00u), 0x91cu, 1u)) {
                            callVoid(kSetPlayerModeVariantAddr, readPtr(state, 0x00u), 2u);
                        }
                    }

                    player = readPtr(state, 0x00u);
                    if (((readU32(player, 0x83cu) >> 3u) & 1u) == 0u ||
                        (((readU32(player, 0x840u) >> 8u) & 1u) != 0u &&
                         readU8(player, 0x901u) == 0u)) {
                        callVoid(kResetPlayerModeFlagsAddr, player);
                    } else if (vcallAt<s32>(player, kActorVtableOffset, 0x704u) == 0) {
                        if (matchesAsSlotName(readPtr(state, 0x00u), 3u, 0u, kAsStr0594Addr)) {
                            if (callS32(kCheckAsSlotActiveAddr,
                                        readPtr(readPtr(state, 0x00u), 0x394u), 3u, 0u) != 0) {
                                callVoid(kSetActorSensorBoundsAddr, readPtr(state, 0x00u),
                                         guestPtr(kSensorStr05a4Addr));
                            }
                        } else if (callS32(kCheckInputTriggeredAddr,
                                           readPtr(readPtr(state, 0x00u), 0x1298u), 0xdu) != 0) {
                            callVoid(kSetActorSensorBoundsAddr, readPtr(state, 0x00u),
                                     guestPtr(kAsStr0594Addr));
                            u8* const curPlayer = readPtr(state, 0x00u);
                            writeU32(curPlayer, 0x844u, readU32(curPlayer, 0x844u) | 0x80000000u);
                        }

                        if (canTriggerActionInput(readPtr(state, 0x00u))) {
                            if (canTriggerActionInput(readPtr(state, 0x00u)) &&
                                callS32(kCheckInputTriggeredAddr,
                                        readPtr(readPtr(state, 0x00u), 0x1298u), 5u) != 0 &&
                                vcallAt<s32>(readPtr(state, 0x00u), kActorVtableOffset, 0x70cu) ==
                                    0) {
                                const u32 flags = readU32(readPtr(state, 0x00u), 0x8dcu);
                                const u32 nextState = ((flags >> 1u) & 1u) == 0u
                                                          ? kStateStr058cAddr
                                                          : kStateStr05d0Addr;
                                callVoid(kTransitionStateAddr, state, guestPtr(nextState), 0u);
                                return 1u;
                            }
                        } else {
                            callVoid(kResetPlayerModeFlagsAddr, readPtr(state, 0x00u));
                        }
                    } else {
                        callVoid(kResetPlayerModeFlagsAddr, readPtr(state, 0x00u));
                    }
                } else {
                    callVoid(kResetPlayerModeFlagsAddr, player);
                    callVoid(kClearPlayerMode91f8Addr, readPtr(state, 0x00u));
                }
            } else {
                callVoid(kResetPlayerModeFlagsAddr, readPtr(state, 0x00u));
                callVoid(kClearPlayerMode91f8Addr, readPtr(state, 0x00u));
            }
        } else {
            callVoid(kResetPlayerModeFlagsAddr, player);
            callVoid(kClearPlayerMode91f8Addr, readPtr(state, 0x00u));
        }
    } else {
        callVoid(kResetPlayerModeFlagsAddr, readPtr(state, 0x00u));
        callVoid(kClearPlayerMode91f8Addr, readPtr(state, 0x00u));
    }

    player = readPtr(state, 0x00u);
    if (((readU32(player, 0x83cu) >> 3u) & 1u) == 0u) {
        if (!isModeStringEqual(player, 0x948u, 2u)) {
            return 0u;
        }
        player = readPtr(state, 0x00u);
    }
    if (isModeStringEqual(player, 0x91cu, 1u)) {
        return 0u;
    }
    if (callS32(kCheckPlayerModeAf44Addr, readPtr(state, 0x00u)) == 0 &&
        canTriggerActionInput(readPtr(state, 0x00u))) {
        return 0u;
    }
    if (matchesAsSlotName(readPtr(state, 0x00u), 2u, 0u, kAsStr05f4Addr)) {
        return 0u;
    }

    player = readPtr(state, 0x00u);
    if (readS32(player, 0x16dcu) == 0x45) {
        callVoid(kNotifyActionIdAddr, 0x45u);
        player = readPtr(state, 0x00u);
    }
    callVoid(kFinishPlayerMode8f68Addr, player);
    return 0u;
#else
    (void)state;
    return 0u;
#endif
}

void initPlayerTargetApproach_02d0e20c(u8* state) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d20b30;

    u8* player = readPtr(state, 0x00u);
    if (readS32(player, 0x16dcu) == 0x54 && (callS32(kCheckPlayerSpecialAAddr, player) != 0 ||
                                             callS32(kCheckPlayerSpecialBAddr, player) != 0)) {
        callVoid(kNotifyActionIdAddr, readU32(readPtr(state, 0x00u), 0x16dcu));
    }

    const u32 zeroBits = readGuestU32(kConstZeroAddr);
    const u32 oneBits = readGuestU32(kConstOneAddr);
    const f32 zeroVal = std::bit_cast<f32>(zeroBits);
    const f32 speedThresh = readGuestF32(kConstSpeedThreshAddr);

    player = readPtr(state, 0x00u);
    writeU32(player, 0x1790u, zeroBits);
    writeU32(player, 0x1798u, oneBits);
    writeU32(player, 0x1794u, zeroBits);

    const u32 targetMode =
        (callS32(kCheckPlayerAltTargetAddr, readPtr(state, 0x00u)) != 0) ? 4u : 3u;
    writeU32(readPtr(state, 0x00u), 0x19b0u, targetMode);

    player = readPtr(state, 0x00u);
    writeU32(player, 0x17d8u, zeroBits);
    writeU32(player, 0x17dcu, zeroBits);
    writeU32(player, 0x17e0u, oneBits);

    const s32 setFlag23 = callS32(kCheckPlayerFlag840Bit23Addr, readPtr(state, 0x00u));
    player = readPtr(state, 0x00u);
    const u32 curFlags840 = readU32(player, 0x840u);
    writeU32(player, 0x840u,
             setFlag23 != 0 ? (curFlags840 | 0x00800000u) : (curFlags840 & ~0x00800000u));

    botw::GuestLocal<ActorAccessView> targetAccess{};
    targetAccess->acquired = 0u;
    targetAccess->proc = nullptr;
    targetAccess->accessed = 0u;

    u8* const targetMgr = readGuestPtr(kTargetMgrAddr);
    bool found = false;
    if (callS32(kIsTargetListEmptyAddr, targetMgr, 2u) == 0) {
        player = readPtr(state, 0x00u);
        if (readU8(player, 0x900u) == 0u && readF32(player, 0x1ac4u) > speedThresh) {
            const s32 count = callS32(kGetTargetLinkCountAddr, readGuestPtr(kTargetMgrAddr), 2u);
            const u32 angleMask = readGuestU32(kAngleMaskAddr);
            for (s32 idx = 0; idx < count; ++idx) {
                callVoid(kGetTargetLinkAtAddr, readGuestPtr(kTargetMgrAddr), 2u,
                         static_cast<u32>(idx), targetAccess.ptr());
                u8* const worldMtx = callPtr(kGetTargetWorldMtxAddr, targetAccess.ptr());
                player = readPtr(state, 0x00u);
                const f32 dx = readF32(worldMtx, 0x0cu) - readF32(player, 0x1238u);
                const f32 dz = readF32(worldMtx, 0x2cu) - readF32(player, 0x1240u);
                const u32 targetAngle = calcTargetAngle2D(dx, dz, zeroVal);
                player = readPtr(state, 0x00u);
                const u32 maskedDiff = (targetAngle - readU32(player, 0x16a0u)) & angleMask;
                const s64 absDiff =
                    callS64(kAbsI64Addr, static_cast<s64>(static_cast<u64>(maskedDiff)));
                if (absDiff < 0x40000000LL) {
                    found = true;
                    break;
                }
            }
        } else {
            callVoid(kGetTargetLinkAtAddr, readGuestPtr(kTargetMgrAddr), 2u, 0u,
                     targetAccess.ptr());
            found = true;
        }
    }

    if (!found && callS32(kCheckPlayerAltTargetAddr, readPtr(state, 0x00u)) != 0 &&
        readS32(readPtr(state, 0x00u), 0x16dcu) == 0x16) {
        callVoid(kGetTargetLinkAtAddr, readGuestPtr(kTargetMgrAddr), 0u, 0u, targetAccess.ptr());
        found = true;
    }

    if (found) {
        player = readPtr(state, 0x00u);
        writeU32(player, 0x844u, readU32(player, 0x844u) | 0x4000u);

        u8* const posSrc = callPtr(kGetTargetPositionAddr, targetAccess.ptr());
        player = readPtr(state, 0x00u);
        writeU32(player, 0x1ba0u, readU32(posSrc, 0x00u));
        writeU32(player, 0x1ba4u, readU32(posSrc, 0x04u));
        writeU32(player, 0x1ba8u, readU32(posSrc, 0x08u));

        u8* const diffSrc = callPtr(kGetTargetPositionAddr, targetAccess.ptr());
        player = readPtr(state, 0x00u);
        f32 dx = readF32(diffSrc, 0x00u) - readF32(player, 0x1238u);
        f32 dy = readF32(diffSrc, 0x04u) - readF32(player, 0x123cu);
        f32 dz = readF32(diffSrc, 0x08u) - readF32(player, 0x1240u);
        writeU32(player, 0x16c8u, calcTargetAngle2D(dx, dz, zeroVal));

        const f32 baseDist = callF32(kGetTargetBaseDistAddr, targetAccess.ptr());
        const f32 half = readGuestF32(kConstHalfAddr);
        const f32 three = readGuestF32(kConstThreeAddr);
        const f32 sqLen = std::fmaf(dy, dy, dx * dx) + dz * dz;
        if (sqLen > zeroVal) {
            const f32 inv = invSqrt(sqLen, half, three);
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
        const f32 xzSq = dx * dx + dz * dz;
        const f32 invXz = (xzSq > zeroVal) ? invSqrt(xzSq, half, three) : zeroVal;
        const f32 horiz = invXz * xzSq;
        const f64 pitch =
            callF64(kApproxAtan2ScalarAddr, static_cast<f64>(dy), static_cast<f64>(horiz));
        const f64 cosPitch = callF64(kApproxCosScalarAddr, pitch);
        const f32 step = static_cast<f32>(static_cast<f64>(baseDist) / cosPitch);

        player = readPtr(state, 0x00u);
        writeF32(player, 0x1ba0u, readF32(player, 0x1ba0u) + dx * step);
        writeF32(player, 0x1ba4u, readF32(player, 0x1ba4u) + dy * step);
        writeF32(player, 0x1ba8u, readF32(player, 0x1ba8u) + dz * step);
    } else {
        player = readPtr(state, 0x00u);
        writeU32(player, 0x844u, readU32(player, 0x844u) & ~0x4000u);

        botw::GuestLocal<std::array<u8, 4>> facingBuf;
        player = readPtr(state, 0x00u);
        callVoid(kQueryPlayerFacingAngleAddr, player, facingBuf.ptr()->data());
        writeU32(player, 0x16c8u, readU32(facingBuf.ptr()->data(), 0x00u));
    }

    player = readPtr(state, 0x00u);
    if (((readU32(player, 0x844u) >> 14u) & 1u) != 0u) {
        writeU32(player, 0x844u, readU32(player, 0x844u) | 0x8000u);
        player = readPtr(state, 0x00u);
        writeU32(player, 0x1bacu, readU32(player, 0x1ba0u));
        writeU32(player, 0x1bb0u, readU32(player, 0x1ba4u));
        writeU32(player, 0x1bb4u, readU32(player, 0x1ba8u));
    } else if (canTriggerActionInput(player) && readU8(player, 0x900u) != 0u) {
        callVoid(kGetTargetLinkAtAddr, readGuestPtr(kTargetMgrAddr), 1u, 0u, targetAccess.ptr());
        player = readPtr(state, 0x00u);
        writeU32(player, 0x844u, readU32(player, 0x844u) | 0x8000u);
        u8* const posSrc = callPtr(kGetTargetPositionAddr, targetAccess.ptr());
        player = readPtr(state, 0x00u);
        writeU32(player, 0x1bacu, readU32(posSrc, 0x00u));
        writeU32(player, 0x1bb0u, readU32(posSrc, 0x04u));
        writeU32(player, 0x1bb4u, readU32(posSrc, 0x08u));
    } else {
        writeU32(player, 0x844u, readU32(player, 0x844u) & ~0x8000u);
    }

    callVoid(kUpdateApproachParamsAddr, state);
    callVoid(kUpdateApproachModeAddr, state);
    callVoid(kDestroyActorAccessAddr, targetAccess.ptr(), 2u);
#else
    (void)state;
#endif
}

u32 updatePlayerSubStateTransition_02d149a0(u8* state) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d20b30;

    u8* const target = callPtr(kGetTargetObjectAddr, readPtr(state, 0x00u));
    if (target == nullptr || readU8(state, 0x108u) != 0u) {
        return 0u;
    }

    callVoid(kUpdatePlayerSubStateAddr, readPtr(state, 0x00u));
    callVoid(kAdvanceTimerAddr, addGuestOffset(readPtr(state, 0x00u), 0x1784u));

    const f32 speedThresh = readGuestF32(kConstSpeedThreshAddr);
    const u32 zeroBits = readGuestU32(kConstZeroAddr);
    const f32 zeroVal = std::bit_cast<f32>(zeroBits);
    const f32 groundThresh = readGuestF32(kConstGroundThreshAddr);
    const u32 angleMask = readGuestU32(kAngleMaskAddr);

    u8* player = readPtr(state, 0x00u);
    const bool checkBlock =
        !(readF32(player, 0x1ac4u) > speedThresh) || isFacingDiffBlocked(player, angleMask);
    if (checkBlock) {
        player = readPtr(state, 0x00u);
        if (((readU32(player, 0x840u) >> 25u) & 1u) == 0u &&
            !hasStateKey(state, kStateStr0678Addr) &&
            (!hasStateKey(state, kStateStr068cAddr) ||
             readF32(readPtr(state, 0x00u), 0x1ae4u) == zeroVal)) {
            return 0u;
        }
    }

    player = readPtr(state, 0x00u);
    if (((readU32(player, 0x8dcu) >> 1u) & 1u) == 0u) {
        const u8 subState = readU8(player, 0x16e8u);
        if (subState == 7u) {
            if (callS32(kCheckPlayerSub7BlockedAddr, player) == 0 &&
                readF32(readPtr(state, 0x00u), 0x1784u) > readGuestF32(kConstSubState7ThreshAddr)) {
                callVoid(kTransitionStateAddr, state, guestPtr(kStateStr069cAddr), 0u);
                return 1u;
            }
            return 0u;
        }

        if (!(readF32(player, 0x1ac4u) > speedThresh) || isFacingDiffBlocked(player, angleMask)) {
            return 0u;
        }

        player = readPtr(state, 0x00u);
        u8 curSubState = readU8(player, 0x16e8u);
        if (curSubState == 2u) {
            if (readF32(player, 0x17fcu) > groundThresh) {
                return 0u;
            }
            if (callS32(kTryEnterTurnStateAddr, state) != 0) {
                return 1u;
            }
            curSubState = readU8(readPtr(state, 0x00u), 0x16e8u);
        }

        if (curSubState == 3u) {
            callVoid(kTransitionStateAddr, state, guestPtr(kStateStr066cAddr), 0u);
            return 1u;
        }
        if (curSubState == 4u || curSubState == 6u) {
            callVoid(kTransitionStateAddr, state, guestPtr(kStateStr0658Addr), 0u);
            return 1u;
        }
        if (curSubState == 13u) {
            botw::GuestLocal<std::array<u8, 12>> buf;
            u8* const facingAngle = buf.ptr()->data() + 0x00u;
            u8* const diffAngle = buf.ptr()->data() + 0x04u;
            u8* const limitAngle = buf.ptr()->data() + 0x08u;
            callVoid(kQueryPlayerFacingAngleAddr, readPtr(state, 0x00u), facingAngle);
            const u32 flippedFacing = (readU32(facingAngle, 0x00u) + 0x80000000u) & angleMask;
            player = readPtr(state, 0x00u);
            writeU32(diffAngle, 0x00u, (flippedFacing - readU32(player, 0x16b0u)) & angleMask);
            writeU32(limitAngle, 0x00u, angleMask & 0x20000000u);
            if (callS32(kCheckAngleWithinWindowAddr, player, diffAngle, limitAngle) == 0) {
                callVoid(kTransitionStateAddr, state, guestPtr(kStateStr0678Addr), 0u);
                return 1u;
            }
        }
        return 0u;
    }

    u8* const subObj = vcallAt<u8*>(player, kActorVtableOffset, 0x83cu);
    u8* const body = readPtr(subObj, 0x74u);
    player = readPtr(state, 0x00u);
    const u8 subState = readU8(player, 0x16e8u);
    if (subState == 9u) {
        callVoid(kTransitionStateAddr, state, guestPtr(kStateStr069cAddr), 0u);
        return 1u;
    }

    const bool bodyAllowsTurn = body != nullptr &&
                                ((((readU32(player, 0x840u) >> 19u) & 1u) != 0u &&
                                  ((readU32(body, 0x1b8u) >> 3u) & 1u) != 0u) ||
                                 subState == 2u) &&
                                !(readF32(player, 0x17fcu) > groundThresh);
    if (bodyAllowsTurn) {
        if (hasStateKey(state, kStateStr0678Addr)) {
            return tryFlipAndEnterTurn(state, angleMask) ? 1u : 0u;
        }

        if (readF32(readPtr(state, 0x00u), 0x1ae4u) > readF32(readPtr(state, 0x68u), 0x00u) &&
            callS32(kCheckPlayerStateD4d0Addr, readPtr(state, 0x00u)) != 0 &&
            callS32(kCheckPlayerStateD468Addr, readPtr(state, 0x00u)) == 0) {
            botw::GuestLocal<std::array<u8, 12>> relVec;
            initVec3FromBits(relVec.ptr()->data(), zeroBits);
            callVoid(kQueryTargetRelativeVecAddr, target, relVec.ptr()->data());
            if (readF32(relVec.ptr()->data(), 0x04u) > zeroVal) {
                return 0u;
            }
            writeU8(readPtr(state, 0x00u), 0x16e8u, 13u);
            u8* const curSubObj = vcallAt<u8*>(readPtr(state, 0x00u), kActorVtableOffset, 0x83cu);
            writeU32(readPtr(curSubObj, 0x68u), 0x134u, 1u);
            return callS32(kTryEnterTurnStateAddr, state) != 0 ? 1u : 0u;
        }

        if (callS32(kCheckPlayerStateD4d0Addr, readPtr(state, 0x00u)) == 0 &&
            ((readU32(readPtr(state, 0x00u), 0x840u) >> 25u) & 1u) == 0u) {
            return 0u;
        }

        botw::GuestLocal<std::array<u8, 24>> vecBuf;
        u8* const relVec = vecBuf.ptr()->data() + 0x00u;
        u8* const bodyVel = vecBuf.ptr()->data() + 0x0cu;
        initVec3FromBits(relVec, zeroBits);
        callVoid(kQueryTargetRelativeVecAddr, target, relVec);
        initVec3FromBits(bodyVel, zeroBits);
        callVoid(kQueryBodyVelocityAddr, body, bodyVel);
        if (readF32(relVec, 0x04u) > zeroVal &&
            !(readF32(bodyVel, 0x04u) < readGuestF32(kConstTargetVyThreshAddr))) {
            return 0u;
        }
        return tryFlipAndEnterTurn(state, angleMask) ? 1u : 0u;
    }

    if (subState == 13u) {
        if (readF32(player, 0x1ae4u) > readF32(readPtr(state, 0x68u), 0x00u) &&
            readF32(player, 0x1ac4u) > speedThresh && !isFacingDiffBlocked(player, angleMask) &&
            callS32(kCheckPlayerStateD468Addr, readPtr(state, 0x00u)) == 0) {
            callVoid(kTransitionStateAddr, state, guestPtr(kStateStr0678Addr), 0u);
            return 1u;
        }
        return 0u;
    }
    if (subState == 14u) {
        if (readF32(player, 0x1ac4u) > speedThresh && !isFacingDiffBlocked(player, angleMask)) {
            player = readPtr(state, 0x00u);
            if (readF32(player, 0x260u) < zeroVal &&
                callS32(kCheckPlayerStateD468Addr, player) == 0 &&
                readF32(readPtr(state, 0x00u), 0x1ae4u) > readF32(readPtr(state, 0x74u), 0x00u)) {
                callVoid(kTransitionStateAddr, state, guestPtr(kStateStr0660Addr), 0u);
                return 1u;
            }
        }
        return 0u;
    }
    if (subState == 4u && readF32(player, 0x1ac4u) > speedThresh &&
        !isFacingDiffBlocked(player, angleMask)) {
        callVoid(kClearPlayerSubStateAddr, readPtr(state, 0x00u), 0u, 0u);
        callVoid(kTransitionStateAddr, state, guestPtr(kStateStr0658Addr), 0u);
        return 1u;
    }
    return 0u;
#else
    (void)state;
    return 0u;
#endif
}

u32 handlePlayerActionCommand_02d0c5a4(u8* state) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d20b30;

    if (callS32(kCheckInputTriggeredAddr, readPtr(readPtr(state, 0x00u), 0x1298u), 0u) == 0) {
        return 0u;
    }

    u8* player = readPtr(state, 0x00u);
    const s32 actionId = readS32(player, 0x16dcu);
    if (actionId == -1 || actionId == 0x44 || actionId == 0x4f || actionId == 0x50 ||
        actionId == 0x51 || actionId == 0x54 || actionId == 0x55) {
        return 0u;
    }
    if (isModeStringEqual(player, 0x948u, 6u)) {
        return 0u;
    }

    callVoid(kNotifyActionIdAddr, readU32(readPtr(state, 0x00u), 0x16dcu));

    const u32 initVecBits = readGuestU32(kConstActionInitVecAddr);
    const u32 timerBits = readGuestU32(kConstActionTimerAddr);
    player = readPtr(state, 0x00u);
    writeU32(player, 0x1714u, timerBits);
    writeU32(player, 0x1710u, initVecBits);
    writeU32(player, 0x170cu, initVecBits);

    player = readPtr(state, 0x00u);
    const s32 curAction = readS32(player, 0x16dcu);
    if (curAction == 0x19 || curAction == 0x16 || curAction == 0x18) {
        callVoid(kUpdateTargetAndItemStateAddr, player);
        return 1u;
    }

    if (curAction == 0x17) {
        callVoid(kUpdateTargetAndItemStateAddr, player);
        if (((readU32(readPtr(state, 0x00u), 0x83cu) >> 4u) & 1u) != 0u ||
            callS32(kCheckPlayerDisabledAddr, readPtr(state, 0x00u)) != 0 ||
            vcallAt<s32>(readPtr(state, 0x00u), kActorVtableOffset, 0x614u) != 0 ||
            vcallAt<s32>(readPtr(state, 0x00u), kActorVtableOffset, 0x5e4u) != 0 ||
            vcallAt<s32>(readPtr(state, 0x00u), kActorVtableOffset, 0x5d4u) != 0 ||
            vcallAt<s32>(readPtr(state, 0x00u), kActorVtableOffset, 0x58cu) != 0 ||
            ((readU32(readPtr(state, 0x00u), 0x8dcu) >> 5u) & 1u) != 0u ||
            callS32(kCheckPlayerItemLockAddr, readPtr(state, 0x00u)) != 0 ||
            matchesAsSlotName(readPtr(state, 0x00u), 1u, 1u, kAsStrAction032cAddr)) {
            return 1u;
        }

        botw::GuestLocal<ProcLinkView> link;
        callVoid(kInitProcLinkAddr, link.ptr());
        callVoid(kGetActiveTargetLinkAddr, readGuestPtr(kTargetMgrAddr), link.ptr());

        botw::GuestLocal<ActorAccessView> access{};
        u8* const lock = resolveActiveTargetAccess(access.ptr(), link.ptr());
        if (lock != nullptr) {
            callVoid(kReleaseProcLockAddr, lock);
        }

        const s32 subState938 = callS32(kReadSubActorState938Addr, access.ptr());
        if (subState938 == 0) {
            sendAsEvent(readPtr(state, 0x00u), kAsStrAction0338Addr);
        } else if (subState938 == 1) {
            sendAsEvent(readPtr(state, 0x00u), kAsStrAction034cAddr);
        }

        callVoid(kPlayActionWithTimerAddr, readPtr(state, 0x00u), guestPtr(kActionStr0360Addr), 0u,
                 static_cast<f64>(std::bit_cast<f32>(timerBits)));
        callVoid(kDestroyActorAccessAddr, access.ptr(), 2u);
        callVoid(kDestroyProcLinkAddr, link.ptr());
        return 1u;
    }

    if (curAction == 0x20 || curAction == 0x21) {
        writeU8(player, 0x2174u, 0u);
        callVoid(kClearTargetEntryAddr, readGuestPtr(kTargetMgrAddr),
                 addGuestOffset(readPtr(state, 0x00u), 0x2174u));
        return 1u;
    }

    if (curAction == 0x22) {
        callVoid(kHandleSpecialAction22Addr, state, guestPtr(kActionStr0330Addr));
        return 1u;
    }

    if (curAction == 0x1a || curAction == 0x1b) {
        botw::GuestLocal<ProcLinkView> link;
        callVoid(kInitProcLinkAddr, link.ptr());
        callVoid(kGetActiveTargetLinkAddr, readGuestPtr(kTargetMgrAddr), link.ptr());

        botw::GuestLocal<ActorAccessView> access{};
        u8* const lock = resolveActiveTargetAccess(access.ptr(), link.ptr());
        if (lock != nullptr) {
            callVoid(kReleaseProcLockAddr, lock);
        }

        const u32 actorName = callU32(kGetAccessActorNameAddr, access.ptr());
        const u32 itemInfo = callU32(kLookupItemInfoAddr, actorName, 0u);
        callVoid(kConsumeItemEntryAddr, itemInfo);
        callVoid(kDestroyActorAccessAddr, access.ptr(), 2u);
        callVoid(kDestroyProcLinkAddr, link.ptr());
    }
    return 0u;
#else
    (void)state;
    return 0u;
#endif
}

BOTW_EXPORT(0x02d11d2c, &updatePlayerStanceOrMode_02d11d2c);
BOTW_EXPORT(0x02d0e20c, &initPlayerTargetApproach_02d0e20c);
BOTW_EXPORT(0x02d149a0, &updatePlayerSubStateTransition_02d149a0);
BOTW_EXPORT(0x02d0c5a4, &handlePlayerActionCommand_02d0c5a4);

} // namespace uking
