// Dual-mode Wii U / native layout. Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

namespace uking {

namespace {

constexpr u32 kPlayerUnit02d896d8SafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kPlayerUnit02d896d8NullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kPlayerUnit02d896d8SafeStringMaxBytes = 0x80001u;
constexpr u32 kPlayerUnit02d896d8AngleMaskAddr = 0x1031c9f4u;

constexpr u32 kPlayerUnit02d896d8UserDataRttiGuardAddr = 0x10485e9cu;
constexpr u32 kPlayerUnit02d896d8UserDataRttiSlotAddr = 0x10486518u;
constexpr u32 kPlayerUnit02d896d8UserDataRttiVtableAddr = 0x101e72a8u;

constexpr u32 kPlayerUnit02d896d8ChildActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kPlayerUnit02d896d8ChildActorRttiSlotAddr = 0x10485cdcu;
constexpr u32 kPlayerUnit02d896d8ChildActorRttiVtableAddr = 0x101e72b8u;

struct PlayerUnit02d896d8SafeString {
    botw::be<u32> mData{};
    botw::be<u32> mVtable{};
};
BOTW_CHECK_SIZE(PlayerUnit02d896d8SafeString, 0x08);
BOTW_CHECK_OFFSET(PlayerUnit02d896d8SafeString, mVtable, 0x04);

struct PlayerUnit02d896d8Vec3 {
    botw::be<u32> x{};
    botw::be<u32> y{};
    botw::be<u32> z{};
};
BOTW_CHECK_SIZE(PlayerUnit02d896d8Vec3, 0x0c);

struct PlayerUnit02d896d8Aabb {
    PlayerUnit02d896d8Vec3 min{};
    PlayerUnit02d896d8Vec3 max{};
};
BOTW_CHECK_SIZE(PlayerUnit02d896d8Aabb, 0x18);

struct PlayerUnit02d896d8ActorHandle {
    u8 mAcquired{};
    BOTW_PAD(0x01, 0x03);
    botw::be<u32> mActor{};
    u8 mFlag{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(PlayerUnit02d896d8ActorHandle, 0x0c);
BOTW_CHECK_OFFSET(PlayerUnit02d896d8ActorHandle, mActor, 0x04);
BOTW_CHECK_OFFSET(PlayerUnit02d896d8ActorHandle, mFlag, 0x08);

struct PlayerUnit02d896d8ContactIter {
    botw::be<u32> mCur{};
    botw::be<u32> mBegin{};
    botw::be<u32> mEnd{};
};
BOTW_CHECK_SIZE(PlayerUnit02d896d8ContactIter, 0x0c);

struct PlayerUnit02d896d8RayCast {
    std::array<u8, 0xb4> mData{};
};
BOTW_CHECK_SIZE(PlayerUnit02d896d8RayCast, 0xb4);

struct PlayerUnit02d896d8HitInfoTail {
    std::array<u8, 0x14> mData{};
};
BOTW_CHECK_SIZE(PlayerUnit02d896d8HitInfoTail, 0x14);

inline u8 readU8_02d896d8(const u8* ptr) { return *ptr; }

inline u32 readRawU32_02d896d8(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32_02d896d8(const u8* ptr) {
    botw::be<s32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<s32>(val);
}

inline f32 readF32_02d896d8(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readPtr_02d896d8(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
#if BOTW_GUEST_LAYOUT
    return val.get();
#else
    return val;
#endif
}

inline void writeU8_02d896d8(u8* ptr, u8 val) { *ptr = val; }

inline void writeRawU32_02d896d8(u8* ptr, u32 val) {
    const botw::be<u32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writeS32_02d896d8(u8* ptr, s32 val) {
    const botw::be<s32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writeF32_02d896d8(u8* ptr, f32 val) {
    const botw::be<f32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writePtr_02d896d8(u8* ptr, u8* val) {
#if BOTW_GUEST_LAYOUT
    writeRawU32_02d896d8(ptr, val != nullptr ? botw::host_to_guest(val) : 0u);
#else
    std::memcpy(ptr, &val, sizeof(val));
#endif
}

[[maybe_unused]] inline u8 readGuestU8_02d896d8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32_02d896d8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32_02d896d8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline f64 readGuestF64_02d896d8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

inline void writeGuestU32_02d896d8(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8* guestPtr_02d896d8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u32 callU32_02d896d8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline s32 callS32_02d896d8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> inline u64 callU64_02d896d8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> inline s64 callS64_02d896d8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ll;
#endif
}

template <typename... Args> inline f32 callF32_02d896d8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline u8* callPtr_02d896d8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid_02d896d8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename R, typename... Args>
inline R vcallAt_02d896d8(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtable = readRawU32_02d896d8(obj + vptrOffset);
    const u32 fnAddr = readGuestU32_02d896d8(vtable + slotOffset);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOffset;
    (void)slotOffset;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

inline f32 negF32_02d896d8(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

inline f32 invSqrt_02d896d8(f32 value, f32 halfConst, f32 threeConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 valD = static_cast<f64>(value);
    const f64 est = 1.0 / std::sqrt(valD);
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 correction =
        static_cast<f32>(-std::fma(static_cast<f64>(estSq), valD, -static_cast<f64>(threeConst)));
    return static_cast<f32>(static_cast<f64>(correction) * static_cast<f64>(halfEst));
}

inline u8* readParamEntry_02d896d8(const u8* player, u32 index) {
    const u8* const container = readPtr_02d896d8(readPtr_02d896d8(player + 0x39cu) + 0x78u);
    u8* slot = readPtr_02d896d8(container + 0x244u);
    if (index < readRawU32_02d896d8(container + 0x240u)) {
        slot += index * 4u;
    }
    return readPtr_02d896d8(slot);
}

inline void writeVec3F32_02d896d8(u8* dst, f32 x, f32 y, f32 z) {
    writeF32_02d896d8(dst + 0x00u, x);
    writeF32_02d896d8(dst + 0x04u, y);
    writeF32_02d896d8(dst + 0x08u, z);
}

inline bool safeStringsEqual_02d896d8(const u8* lhs, const u8* rhs) {
#if BOTW_GUEST_LAYOUT
    vcallAt_02d896d8<void>(lhs, 0x04u, 0x1cu);
    vcallAt_02d896d8<void>(lhs, 0x04u, 0x1cu);
    const u32 lhsRaw = readRawU32_02d896d8(lhs);
    vcallAt_02d896d8<void>(rhs, 0x04u, 0x1cu);
    const u32 rhsRaw = readRawU32_02d896d8(rhs);
    if (lhsRaw == rhsRaw) {
        return true;
    }
    const u8 nul = readGuestU8_02d896d8(kPlayerUnit02d896d8NullCharAddr);
    const u8* const lhsBytes = readPtr_02d896d8(lhs);
    const u8* const rhsBytes = readPtr_02d896d8(rhs);
    for (u32 i = 0u; i < kPlayerUnit02d896d8SafeStringMaxBytes; ++i) {
        const u8 ch = lhsBytes[i];
        if (ch != rhsBytes[i]) {
            return false;
        }
        if (ch == nul) {
            return true;
        }
    }
    return false;
#else
    (void)lhs;
    (void)rhs;
    return false;
#endif
}

inline bool safeStringEqualsLiteral_02d896d8(const u8* lhs, u32 literalAddr) {
    botw::GuestLocal<PlayerUnit02d896d8SafeString> literal;
    literal->mData = literalAddr;
    literal->mVtable = kPlayerUnit02d896d8SafeStringVtable;
    return safeStringsEqual_02d896d8(lhs, reinterpret_cast<const u8*>(literal.ptr()));
}

inline u32 atan2Fixed_02d896d8(f32 x, f32 z, f32 zeroVal) {
    if (z == zeroVal && x == zeroVal) {
        return 0u;
    }
    if (!(z < zeroVal)) {
        if (!(x < zeroVal)) {
            if (!(z < x)) {
                return callU32_02d896d8(0x030ab9a0u, x / z);
            }
            return 0x40000000u - callU32_02d896d8(0x030ab9a0u, z / x);
        }
        if (!(z < negF32_02d896d8(x))) {
            return 0u - callU32_02d896d8(0x030ab9a0u, negF32_02d896d8(x / z));
        }
        return callU32_02d896d8(0x030ab9a0u, negF32_02d896d8(z / x)) + 0xc0000000u;
    }
    if (!(x < zeroVal)) {
        if (!(negF32_02d896d8(z) < x)) {
            return 0x80000000u - callU32_02d896d8(0x030ab9a0u, negF32_02d896d8(x / z));
        }
        return callU32_02d896d8(0x030ab9a0u, negF32_02d896d8(z / x)) + 0x40000000u;
    }
    if (!(z > x)) {
        return callU32_02d896d8(0x030ab9a0u, x / z) + 0x80000000u;
    }
    return 0xc0000000u - callU32_02d896d8(0x030ab9a0u, z / x);
}

inline void advanceContactIter_02d896d8(u8* iterPtr) {
    u32 curPtr = readRawU32_02d896d8(iterPtr + 0x00u);
    const u32 endLimit = readRawU32_02d896d8(iterPtr + 0x08u);
    do {
        curPtr += 4u;
        writeRawU32_02d896d8(iterPtr + 0x00u, curPtr);
        if (curPtr == endLimit) {
            break;
        }
    } while ((readU8_02d896d8(readPtr_02d896d8(guestPtr_02d896d8(curPtr)) + 0x44u) & 1u) != 0u);
}

inline bool hasOtherContactBody_02d896d8(u8* contactInfo, const u8* targetBody) {
    botw::GuestLocal<PlayerUnit02d896d8ContactIter> subCur;
    botw::GuestLocal<PlayerUnit02d896d8ContactIter> subEnd;
    auto* const subCurPtr = reinterpret_cast<u8*>(subCur.ptr());
    auto* const subEndPtr = reinterpret_cast<u8*>(subEnd.ptr());
    callVoid_02d896d8(0x034cefacu, subCurPtr, contactInfo + 0x34u,
                      readRawU32_02d896d8(contactInfo + 0x08u));
    callVoid_02d896d8(0x034cf0b4u, subEndPtr, contactInfo + 0x34u,
                      readRawU32_02d896d8(contactInfo + 0x08u), 1u);
    while (readRawU32_02d896d8(subCurPtr + 0x00u) != readRawU32_02d896d8(subEndPtr + 0x00u)) {
        const u8* const pt = readPtr_02d896d8(guestPtr_02d896d8(readRawU32_02d896d8(subCurPtr)));
        if (readPtr_02d896d8(pt + 0x04u) != targetBody) {
            return true;
        }
        advanceContactIter_02d896d8(subCurPtr);
    }
    return false;
}

inline bool checkPlayerSubStateGuard_02d896d8(const u8* player) {
    if (callS32_02d896d8(0x02de4280u, readPtr_02d896d8(player + 0x1298u), 13u) == 0) {
        return true;
    }
    if (vcallAt_02d896d8<s32>(player, 0xe8u, 0x654u) != 0) {
        return true;
    }
    if (((readRawU32_02d896d8(player + 0x840u) >> 13u) & 1u) != 0u) {
        return true;
    }
    return vcallAt_02d896d8<s32>(player, 0xe8u, 0x594u) != 0;
}

inline bool checkPlayerNotBlockedFlag840_02d896d8(const u8* player) {
    return (((readRawU32_02d896d8(player + 0x840u) >> 8u) & 1u) == 0u) ||
           (readU8_02d896d8(player + 0x901u) != 0u);
}

inline bool checkPlayerYawDeltaWithinQuarter_02d896d8(u8* player) {
    botw::GuestLocal<botw::be<u32>> curYaw;
    callVoid_02d896d8(0x02d5a5d8u, player, curYaw.ptr());
    const u32 mask = readGuestU32_02d896d8(kPlayerUnit02d896d8AngleMaskAddr);
    botw::GuestLocal<botw::be<u32>> diffArg;
    botw::GuestLocal<botw::be<u32>> quarterArg;
    *diffArg.ptr() =
        (readRawU32_02d896d8(player + 0x16a0u) - static_cast<u32>(*curYaw.ptr())) & mask;
    *quarterArg.ptr() = mask & 0x20000000u;
    return callS32_02d896d8(0x02d69d4cu, player, diffArg.ptr(), quarterArg.ptr()) == 0;
}

} // namespace

void updatePlayerClimbAndContactState_02d82368(u8* player) {
    u8* const physObj = callPtr_02d896d8(0x037966a8u, player);
    if (physObj == nullptr || readU8_02d896d8(player + 0x16e8u) != 0u) {
        return;
    }

    writeU8_02d896d8(player + 0x16e8u, 1u);
    callVoid_02d896d8(0x02d818a0u, player);

    const f32 reachDist = readGuestF32_02d896d8(0x101e5f94u) + readGuestF32_02d896d8(0x101e72f4u);
    const f32 halfConst = readGuestF32_02d896d8(0x101e72e8u);
    const f32 epsConst = readGuestF32_02d896d8(0x101e72e4u);
    const f32 threeConst = readGuestF32_02d896d8(0x101e72ecu);

    f32 fwdX = readF32_02d896d8(player + 0x1570u);
    f32 fwdY = readF32_02d896d8(player + 0x1580u);
    f32 fwdZ = readF32_02d896d8(player + 0x1590u);
    const f32 fwdLenSq = std::fma(fwdZ, fwdZ, std::fma(fwdX, fwdX, fwdY * fwdY));
    if (fwdLenSq > epsConst) {
        const f32 inv = invSqrt_02d896d8(fwdLenSq, halfConst, threeConst);
        fwdX *= inv;
        fwdY *= inv;
        fwdZ *= inv;
    }

    f32 rightX = readF32_02d896d8(player + 0x1568u);
    f32 rightY = readF32_02d896d8(player + 0x1578u);
    f32 rightZ = readF32_02d896d8(player + 0x1588u);
    const f32 rightLenSq = std::fma(rightZ, rightZ, std::fma(rightX, rightX, rightY * rightY));
    if (rightLenSq > epsConst) {
        const f32 inv = invSqrt_02d896d8(rightLenSq, halfConst, threeConst);
        rightX *= inv;
        rightY *= inv;
        rightZ *= inv;
    }

    const f32 probeYOffset = readGuestF32_02d896d8(0x101e72f8u);
    const f32 baseStartX = readF32_02d896d8(player + 0x1238u);
    const f32 baseStartY = readF32_02d896d8(player + 0x123cu) + probeYOffset;
    const f32 baseStartZ = readF32_02d896d8(player + 0x1240u);
    const f32 baseEndX = baseStartX + fwdX * reachDist;
    const f32 baseEndY = baseStartY + fwdY * reachDist;
    const f32 baseEndZ = baseStartZ + fwdZ * reachDist;

    u8 ledgeProbed = 0u;
    bool didWallHit = false;

    botw::GuestLocal<PlayerUnit02d896d8RayCast> rayAStorage;
    botw::GuestLocal<PlayerUnit02d896d8RayCast> rayBStorage;
    auto* const rayA = rayAStorage->mData.data();
    auto* const rayB = rayBStorage->mData.data();
    {
        botw::GuestLocal<botw::be<u32>> maskA;
        *maskA.ptr() = 11u;
        callVoid_02d896d8(0x02e37e1cu, rayA, maskA.ptr());

        botw::GuestLocal<botw::be<u32>> maskB;
        *maskB.ptr() = 11u;
        callVoid_02d896d8(0x02e37e1cu, rayB, maskB.ptr());
    }

    const s32 stateCheck0 = callS32_02d896d8(0x02d33190u, player);
    const f32 const29436 = readGuestF32_02d896d8(0x101e72fcu);

    if (stateCheck0 == 0 && vcallAt_02d896d8<s32>(player, 0xe8u, 0x704u) == 0 &&
        callS32_02d896d8(0x02d8a680u, player) == 0 &&
        checkPlayerNotBlockedFlag840_02d896d8(player) &&
        !(readF32_02d896d8(player + 0x17fcu) > readGuestF32_02d896d8(0x101e72f0u))) {
        botw::GuestLocal<PlayerUnit02d896d8Vec3> startA;
        botw::GuestLocal<PlayerUnit02d896d8Vec3> endA;
        botw::GuestLocal<PlayerUnit02d896d8Vec3> startB;
        botw::GuestLocal<PlayerUnit02d896d8Vec3> endB;

        const f32 sideOff1 = readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x83cu);
        writeVec3F32_02d896d8(reinterpret_cast<u8*>(startA.ptr()), baseStartX + rightX * sideOff1,
                              baseStartY + rightY * sideOff1, baseStartZ + rightZ * sideOff1);
        const f32 sideOff2 = readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x83cu);
        writeVec3F32_02d896d8(reinterpret_cast<u8*>(endA.ptr()), baseEndX + rightX * sideOff2,
                              baseEndY + rightY * sideOff2, baseEndZ + rightZ * sideOff2);
        const f32 sideOff3 = readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x83cu);
        writeVec3F32_02d896d8(reinterpret_cast<u8*>(startB.ptr()), baseStartX - rightX * sideOff3,
                              baseStartY - rightY * sideOff3, baseStartZ - rightZ * sideOff3);
        const f32 sideOff4 = readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x83cu);
        writeVec3F32_02d896d8(reinterpret_cast<u8*>(endB.ptr()), baseEndX - rightX * sideOff4,
                              baseEndY - rightY * sideOff4, baseEndZ - rightZ * sideOff4);

        callVoid_02d896d8(0x034c9a98u, rayA);
        callVoid_02d896d8(0x02e37fa4u, rayA);
        callVoid_02d896d8(0x02e37f04u, rayA, startA.ptr());
        callVoid_02d896d8(0x02e37f54u, rayA, endA.ptr());
        callVoid_02d896d8(0x02e37efcu, rayA);

        callVoid_02d896d8(0x034c9a98u, rayB);
        callVoid_02d896d8(0x02e37fa4u, rayB);
        callVoid_02d896d8(0x02e37f04u, rayB, startB.ptr());
        callVoid_02d896d8(0x02e37f54u, rayB, endB.ptr());
        callVoid_02d896d8(0x02e37efcu, rayB);

        const u8 hitA = readU8_02d896d8(rayA + 0x20u);
        const u8 hitB = readU8_02d896d8(rayB + 0x20u);
        bool useRayA = false;
        botw::GuestLocal<PlayerUnit02d896d8Vec3> normVec;
        auto* const normPtr = reinterpret_cast<u8*>(normVec.ptr());

        if ((hitA | hitB) != 0u) {
            didWallHit = true;
            if (hitA != 0u) {
                callVoid_02d896d8(0x02e382a0u, rayA, player + 0x1b88u);
                if (hitB != 0u) {
                    botw::GuestLocal<PlayerUnit02d896d8Vec3> tmpVec;
                    auto* const tmpPtr = reinterpret_cast<u8*>(tmpVec.ptr());
                    callVoid_02d896d8(0x02e382a0u, rayB, tmpPtr);
                    const f32 avgPosX =
                        (readF32_02d896d8(player + 0x1b88u) + readF32_02d896d8(tmpPtr + 0x00u)) *
                        halfConst;
                    const f32 avgPosY =
                        (readF32_02d896d8(player + 0x1b8cu) + readF32_02d896d8(tmpPtr + 0x04u)) *
                        halfConst;
                    const f32 avgPosZ =
                        (readF32_02d896d8(player + 0x1b90u) + readF32_02d896d8(tmpPtr + 0x08u)) *
                        halfConst;
                    writeVec3F32_02d896d8(player + 0x1b88u, avgPosX, avgPosY, avgPosZ);

                    callVoid_02d896d8(0x02e382a4u, rayA, normPtr);
                    callVoid_02d896d8(0x02e382a4u, rayB, tmpPtr);
                    const f32 avgNormX =
                        (readF32_02d896d8(normPtr + 0x00u) + readF32_02d896d8(tmpPtr + 0x00u)) *
                        halfConst;
                    const f32 avgNormY =
                        (readF32_02d896d8(normPtr + 0x04u) + readF32_02d896d8(tmpPtr + 0x04u)) *
                        halfConst;
                    const f32 avgNormZ =
                        (readF32_02d896d8(normPtr + 0x08u) + readF32_02d896d8(tmpPtr + 0x08u)) *
                        halfConst;
                    writeVec3F32_02d896d8(normPtr, avgNormX, avgNormY, avgNormZ);
                } else {
                    callVoid_02d896d8(0x02e382a4u, rayA, normPtr);
                }
            } else {
                callVoid_02d896d8(0x02e382a0u, rayB, player + 0x1b88u);
                callVoid_02d896d8(0x02e382a4u, rayB, normPtr);
            }

            writeRawU32_02d896d8(player + 0x16b0u,
                                 atan2Fixed_02d896d8(readF32_02d896d8(normPtr + 0x00u),
                                                     readF32_02d896d8(normPtr + 0x08u), epsConst));

            if (readU8_02d896d8(player + 0x901u) == 0u) {
                if (hitA != 0u) {
                    const u32 matA = (readRawU32_02d896d8(rayA + 0x58u) >> 15u) & 0x1fu;
                    if (matA == 3u && ((readRawU32_02d896d8(player + 0x8dcu) >> 1u) & 1u) == 0u) {
                        writeU8_02d896d8(player + 0x16e8u, 5u);
                        useRayA = true;
                        if (hitB != 0u) {
                            callVoid_02d896d8(0x02e382a4u, rayA, normPtr);
                            writeRawU32_02d896d8(
                                player + 0x16b0u,
                                atan2Fixed_02d896d8(readF32_02d896d8(normPtr + 0x00u),
                                                    readF32_02d896d8(normPtr + 0x08u), epsConst));
                        }
                    } else if (matA == 4u) {
                        writeU8_02d896d8(player + 0x16e8u, 4u);
                        useRayA = true;
                        if (hitB != 0u) {
                            callVoid_02d896d8(0x02e382a4u, rayA, normPtr);
                            writeRawU32_02d896d8(
                                player + 0x16b0u,
                                atan2Fixed_02d896d8(readF32_02d896d8(normPtr + 0x00u),
                                                    readF32_02d896d8(normPtr + 0x08u), epsConst));
                        }
                    }
                }
                if (hitB != 0u) {
                    const u32 matB = (readRawU32_02d896d8(rayB + 0x58u) >> 15u) & 0x1fu;
                    if (matB == 3u && ((readRawU32_02d896d8(player + 0x8dcu) >> 1u) & 1u) == 0u) {
                        writeU8_02d896d8(player + 0x16e8u, 5u);
                        useRayA = false;
                        if (hitA != 0u) {
                            callVoid_02d896d8(0x02e382a4u, rayB, normPtr);
                            writeRawU32_02d896d8(
                                player + 0x16b0u,
                                atan2Fixed_02d896d8(readF32_02d896d8(normPtr + 0x00u),
                                                    readF32_02d896d8(normPtr + 0x08u), epsConst));
                        }
                    } else if (matB == 4u) {
                        writeU8_02d896d8(player + 0x16e8u, 4u);
                        useRayA = false;
                        if (hitA != 0u) {
                            callVoid_02d896d8(0x02e382a4u, rayB, normPtr);
                            writeRawU32_02d896d8(
                                player + 0x16b0u,
                                atan2Fixed_02d896d8(readF32_02d896d8(normPtr + 0x00u),
                                                    readF32_02d896d8(normPtr + 0x08u), epsConst));
                        }
                    }
                }
            }
        }

        const u8 stateAfterRay = readU8_02d896d8(player + 0x16e8u);
        if (stateAfterRay == 4u || stateAfterRay == 5u) {
            u8* const selectedRay = useRayA ? rayA : rayB;
            botw::GuestLocal<PlayerUnit02d896d8Vec3> hitInfoA;
            botw::GuestLocal<PlayerUnit02d896d8Vec3> hitInfoB;
            botw::GuestLocal<PlayerUnit02d896d8HitInfoTail> hitInfoC;
            callVoid_02d896d8(0x034ca260u, selectedRay, hitInfoA.ptr(), hitInfoB.ptr(),
                              hitInfoC.ptr());
            callVoid_02d896d8(0x02d8d7a8u, player, hitInfoA.ptr(), hitInfoB.ptr(), hitInfoC.ptr());

            const f32 dx = readF32_02d896d8(player + 0x1cfcu) - readF32_02d896d8(player + 0x1238u);
            const f32 dz = readF32_02d896d8(player + 0x1d04u) - readF32_02d896d8(player + 0x1240u);
            const f32 distSq = std::fma(dx, dx, dz * dz);
            const f32 dist = (distSq > epsConst)
                                 ? (invSqrt_02d896d8(distSq, halfConst, threeConst) * distSq)
                                 : (epsConst * distSq);
            const f32 maxClimbDist =
                readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x84cu);
            if (dist > maxClimbDist) {
                writeU8_02d896d8(player + 0x16e8u, 1u);
            } else {
                writeRawU32_02d896d8(player + 0x1b88u, readRawU32_02d896d8(player + 0x1cfcu));
                writeRawU32_02d896d8(player + 0x1b90u, readRawU32_02d896d8(player + 0x1d04u));
                const u8 climbState = readU8_02d896d8(player + 0x16e8u);
                if (climbState == 5u) {
                    if (callS32_02d896d8(0x02d81dfcu, player) == 0) {
                        writeU8_02d896d8(player + 0x16e8u, 1u);
                    } else {
                        if (readS32_02d896d8(player + 0x16dcu) == -1) {
                            writeS32_02d896d8(player + 0x16dcu, 66);
                        }
                        const f32 dx2 =
                            readF32_02d896d8(player + 0x1238u) - readF32_02d896d8(player + 0x1b88u);
                        const f32 dz2 =
                            readF32_02d896d8(player + 0x1240u) - readF32_02d896d8(player + 0x1b90u);
                        const f32 d2Sq = std::fma(dx2, dx2, dz2 * dz2);
                        const f32 d2 = (d2Sq > epsConst)
                                           ? (invSqrt_02d896d8(d2Sq, halfConst, threeConst) * d2Sq)
                                           : (epsConst * d2Sq);
                        const f32 closeThresh = reachDist - halfConst;
                        writeU8_02d896d8(player + 0x16e8u, (d2 < closeThresh) ? 6u : 5u);
                    }
                } else if (climbState == 4u) {
                    if (callS32_02d896d8(0x02d81eecu, player) == 0) {
                        writeU8_02d896d8(player + 0x16e8u, 1u);
                    } else if (callU32_02d896d8(0x0344a530u, physObj) == 0u &&
                               callU32_02d896d8(0x0344a50cu, physObj) == 0u) {
                        writeU8_02d896d8(player + 0x16e8u, 1u);
                    }
                }
            }
        }

        if (didWallHit && readU8_02d896d8(player + 0x16e8u) == 1u &&
            (callU32_02d896d8(0x0344a530u, physObj) != 0u ||
             callU32_02d896d8(0x0344a50cu, physObj) != 0u)) {
            const f32 stepRadius = readGuestF32_02d896d8(0x101e5f94u);
            const f32 ledgeMargin = readGuestF32_02d896d8(0x101e7300u);
            const f32 probeDist = stepRadius + ledgeMargin;
            const f32 topOffset = readGuestF32_02d896d8(0x101e5f90u);
            const f32 botOffset = readGuestF32_02d896d8(0x101e7304u);

            const f32 px = readF32_02d896d8(player + 0x1238u);
            const f32 py = readF32_02d896d8(player + 0x123cu);
            const f32 pz = readF32_02d896d8(player + 0x1240u);
            const f32 probeX = px + fwdX * probeDist;
            const f32 probeStartY = (py + fwdY * probeDist) + topOffset;
            const f32 probeEndY = py + botOffset;
            const f32 probeZ = pz + fwdZ * probeDist;

            botw::GuestLocal<PlayerUnit02d896d8Vec3> probeStart;
            botw::GuestLocal<PlayerUnit02d896d8Vec3> probeEnd;
            botw::GuestLocal<PlayerUnit02d896d8Vec3> probeHitPos;
            botw::GuestLocal<botw::be<u32>> probeMask;
            writeVec3F32_02d896d8(reinterpret_cast<u8*>(probeStart.ptr()), probeX, probeStartY,
                                  probeZ);
            writeVec3F32_02d896d8(reinterpret_cast<u8*>(probeEnd.ptr()), probeX, probeEndY, probeZ);
            *probeMask.ptr() = 8u;

            if (callS32_02d896d8(0x02d81fb8u, player, probeStart.ptr(), probeEnd.ptr(),
                                 probeMask.ptr(), probeHitPos.ptr(), normPtr) != 0) {
                const f32 hitY =
                    readF32_02d896d8(reinterpret_cast<const u8*>(probeHitPos.ptr()) + 0x04u);
                writeF32_02d896d8(player + 0x1b8cu, hitY);

                const f32 ledgeMargin2 = readGuestF32_02d896d8(0x101e7300u);
                const f32 px2 = readF32_02d896d8(player + 0x1238u);
                const f32 pz2 = readF32_02d896d8(player + 0x1240u);
                const f32 start2Y = hitY + ledgeMargin2;

                const f32 stepX = (fwdX * stepRadius) * threeConst;
                const f32 stepY = (fwdY * stepRadius) * threeConst;
                const f32 stepZ = (fwdZ * stepRadius) * threeConst;
                const f32 end2X = px2 + stepX;
                const f32 end2Y = std::fma(stepRadius, threeConst, start2Y + stepY);
                const f32 end2Z = pz2 + stepZ;

                writeVec3F32_02d896d8(reinterpret_cast<u8*>(probeStart.ptr()), px2, start2Y, pz2);
                writeVec3F32_02d896d8(reinterpret_cast<u8*>(probeEnd.ptr()), end2X, end2Y, end2Z);

                const f32 heightBase =
                    readF32_02d896d8(player + 0x123cu) + readGuestF32_02d896d8(0x101e7308u);
                const f32 heightDiff = readF32_02d896d8(player + 0x1b8cu) - heightBase;
                callVoid_02d896d8(0x03713060u, readPtr_02d896d8(player + 0x394u), 16u, 0u,
                                  heightDiff);

                botw::GuestLocal<botw::be<u32>> clearMask;
                *clearMask.ptr() = 8u;
                if (callS32_02d896d8(0x02d81fb8u, player, probeStart.ptr(), probeEnd.ptr(),
                                     clearMask.ptr(), nullptr, nullptr) == 0) {
                    if (((readRawU32_02d896d8(player + 0x8dcu) >> 1u) & 1u) == 0u) {
                        if (!(heightDiff > const29436)) {
                            writeU8_02d896d8(player + 0x16e8u, 7u);
                        }
                    } else {
                        if (!(heightDiff > readGuestF32_02d896d8(0x101e730cu))) {
                            writeU8_02d896d8(player + 0x16e8u, 9u);
                        }
                    }
                }
                ledgeProbed = 1u;
            }
        }
    }

    bool foundWallSlide = false;
    bool handledPushObj = false;

    bool enterContactBlock = false;
    if (readF32_02d896d8(player + 0x1ac4u) > readGuestF32_02d896d8(0x101e7310u) &&
        checkPlayerYawDeltaWithinQuarter_02d896d8(player)) {
        enterContactBlock = true;
    } else {
        const u8* const curAs =
            callPtr_02d896d8(0x0370e458u, readPtr_02d896d8(player + 0x394u), 0u, 0u);
        if (safeStringEqualsLiteral_02d896d8(curAs, 0x101e734cu)) {
            enterContactBlock = true;
        }
    }

    if (enterContactBlock) {
        writeF32_02d896d8(player + 0x1b30u, const29436);

        bool canWallSlide = false;
        bool weaponGuardOk = true;
        if (callS32_02d896d8(0x0370f0d8u, readPtr_02d896d8(player + 0x394u), 66u, 36u) != 0) {
            const u32 weaponIdx = callU32_02d896d8(0x02da588cu, player);
            if (callS32_02d896d8(0x0294fcecu, player, weaponIdx) != 0) {
                weaponGuardOk = false;
            }
        }
        if (weaponGuardOk && callS32_02d896d8(0x02e177f4u, 0u) == 0 &&
            readU8_02d896d8(player + 0x901u) == 0u &&
            ((readRawU32_02d896d8(player + 0x8dcu) >> 1u) & 1u) == 0u) {
            const u8 curState = readU8_02d896d8(player + 0x16e8u);
            if ((curState == 1u || curState == 13u) && checkPlayerSubStateGuard_02d896d8(player) &&
                vcallAt_02d896d8<s32>(player, 0xe8u, 0x63cu) == 0 &&
                callS32_02d896d8(0x02d33190u, player) == 0 &&
                vcallAt_02d896d8<s32>(player, 0xe8u, 0x704u) == 0 &&
                callS32_02d896d8(0x02d95cc8u, player) == 0 &&
                callS32_02d896d8(0x02d8a680u, player) == 0 &&
                checkPlayerNotBlockedFlag840_02d896d8(player) &&
                ((readRawU32_02d896d8(player + 0x8e0u) >> 22u) & 1u) == 0u &&
                !(readF32_02d896d8(player + 0x17fcu) > readGuestF32_02d896d8(0x101e72f0u))) {
                canWallSlide = true;
            }
        }

        bool canPushObj = false;
        if (callS32_02d896d8(0x02d8f970u, player) == 0 &&
            vcallAt_02d896d8<s32>(player, 0xe8u, 0x63cu) == 0 &&
            checkPlayerSubStateGuard_02d896d8(player) &&
            vcallAt_02d896d8<s32>(player, 0xe8u, 0x704u) == 0 &&
            callS32_02d896d8(0x02d7e8d4u, player) != 0) {
            canPushObj = true;
        }

        u8* const contactInfo = callPtr_02d896d8(0x0344e750u, physObj);
        if (contactInfo != nullptr && readRawU32_02d896d8(contactInfo + 0x08u) != 0u) {
            botw::GuestLocal<PlayerUnit02d896d8ContactIter> checkIt;
            auto* const checkItPtr = reinterpret_cast<u8*>(checkIt.ptr());
            callVoid_02d896d8(0x034cefacu, checkItPtr, contactInfo + 0x34u,
                              readRawU32_02d896d8(contactInfo + 0x08u));
            if (readRawU32_02d896d8(checkItPtr + 0x00u) !=
                readRawU32_02d896d8(checkItPtr + 0x08u)) {
                botw::GuestLocal<PlayerUnit02d896d8ContactIter> itCur;
                botw::GuestLocal<PlayerUnit02d896d8ContactIter> itEnd;
                auto* const itCurPtr = reinterpret_cast<u8*>(itCur.ptr());
                auto* const itEndPtr = reinterpret_cast<u8*>(itEnd.ptr());
                callVoid_02d896d8(0x034cefacu, itCurPtr, contactInfo + 0x34u,
                                  readRawU32_02d896d8(contactInfo + 0x08u));
                callVoid_02d896d8(0x034cf0b4u, itEndPtr, contactInfo + 0x34u,
                                  readRawU32_02d896d8(contactInfo + 0x08u), 1u);

                if (readRawU32_02d896d8(itCurPtr + 0x00u) !=
                    readRawU32_02d896d8(itEndPtr + 0x00u)) {
                    const f32 c29424 = readGuestF32_02d896d8(0x101e72f0u);
                    const f32 c29476 = readGuestF32_02d896d8(0x101e7324u);
                    const f32 c29428 = readGuestF32_02d896d8(0x101e72f4u);
                    const u32 angleMask = readGuestU32_02d896d8(kPlayerUnit02d896d8AngleMaskAddr);
                    const f32 c29472 = readGuestF32_02d896d8(0x101e7320u);
                    const f32 c29432 = readGuestF32_02d896d8(0x101e72f8u);
                    const f32 c29484 = readGuestF32_02d896d8(0x101e732cu);
                    const f32 aabbMaxInit = readGuestF32_02d896d8(0x101e7314u);
                    const f32 c29480 = readGuestF32_02d896d8(0x101e7328u);
                    const f32 c29468 = readGuestF32_02d896d8(0x101e731cu);
                    const f32 aabbMinInit = readGuestF32_02d896d8(0x101e7318u);

                    while (readRawU32_02d896d8(itCurPtr + 0x00u) !=
                           readRawU32_02d896d8(itEndPtr + 0x00u)) {
                        botw::GuestLocal<PlayerUnit02d896d8Vec3> contactPos;
                        auto* const contactPosPtr = reinterpret_cast<u8*>(contactPos.ptr());
                        callVoid_02d896d8(0x034cf17cu, itCurPtr, contactPosPtr, 0u);

                        const f32 relX = readF32_02d896d8(contactPosPtr + 0x00u) -
                                         readF32_02d896d8(player + 0x1238u);
                        const f32 relZ = readF32_02d896d8(contactPosPtr + 0x08u) -
                                         readF32_02d896d8(player + 0x1240u);

                        const u8* const contactPoint =
                            readPtr_02d896d8(guestPtr_02d896d8(readRawU32_02d896d8(itCurPtr)));
                        u8* const hitBody = readPtr_02d896d8(contactPoint + 0x04u);

                        if (canPushObj && hitBody != nullptr &&
                            (callS32_02d896d8(0x03487148u, hitBody) == 0 ||
                             callS32_02d896d8(0x03487148u, hitBody) == 2 ||
                             callS32_02d896d8(0x03487148u, hitBody) == 12)) {
                            u8* const userData = readPtr_02d896d8(hitBody + 0x60u);
                            if (readGuestU32_02d896d8(kPlayerUnit02d896d8UserDataRttiGuardAddr) ==
                                0u) {
                                writeGuestU32_02d896d8(kPlayerUnit02d896d8UserDataRttiGuardAddr,
                                                       1u);
                                writeGuestU32_02d896d8(kPlayerUnit02d896d8UserDataRttiSlotAddr,
                                                       kPlayerUnit02d896d8UserDataRttiVtableAddr);
                            }
                            if (userData != nullptr &&
                                vcallAt_02d896d8<s32>(
                                    userData, 0x00u, 0x0cu,
                                    guestPtr_02d896d8(kPlayerUnit02d896d8UserDataRttiSlotAddr)) !=
                                    0) {
                                const u32 angToContact = atan2Fixed_02d896d8(relX, relZ, epsConst);
                                botw::GuestLocal<PlayerUnit02d896d8Vec3> bodyCenter;
                                callVoid_02d896d8(0x03489980u, bodyCenter.ptr(), hitBody);
                                const f32 bodyCenterY = readF32_02d896d8(
                                    reinterpret_cast<const u8*>(bodyCenter.ptr()) + 0x04u);

                                botw::GuestLocal<botw::be<u32>> playerYaw;
                                callVoid_02d896d8(0x02d5a5d8u, player, playerYaw.ptr());
                                botw::GuestLocal<botw::be<u32>> diffArg;
                                botw::GuestLocal<botw::be<u32>> qMaskArg;
                                *diffArg.ptr() =
                                    (angToContact - static_cast<u32>(*playerYaw.ptr())) & angleMask;
                                *qMaskArg.ptr() = angleMask & 0x20000000u;

                                if (callS32_02d896d8(0x02d69d4cu, player, diffArg.ptr(),
                                                     qMaskArg.ptr()) == 0) {
                                    const f32 dy = bodyCenterY - readF32_02d896d8(player + 0x123cu);
                                    if (dy > epsConst && dy < c29480) {
                                        botw::GuestLocal<PlayerUnit02d896d8ActorHandle> actorHandle;
                                        auto* const handlePtr =
                                            reinterpret_cast<u8*>(actorHandle.ptr());
                                        writeU8_02d896d8(handlePtr + 0x00u, 0u);
                                        writeRawU32_02d896d8(handlePtr + 0x04u, 0u);
                                        writeU8_02d896d8(handlePtr + 0x08u, 0u);
                                        callVoid_02d896d8(0x0312a6e4u, userData, handlePtr);

                                        if (callS32_02d896d8(0x030e0790u, handlePtr, 0x6a7a4c11u) !=
                                            0) {
                                            handledPushObj = true;
                                            if (hasOtherContactBody_02d896d8(contactInfo,
                                                                             hitBody)) {
                                                callVoid_02d896d8(0x030bb668u, player + 0x858u);
                                                writeRawU32_02d896d8(
                                                    player + 0x894u,
                                                    readRawU32_02d896d8(player + 0x894u) | 0x8000u);
                                                callVoid_02d896d8(0x030bb69cu, player + 0x858u);

                                                writeU8_02d896d8(player + 0x16e8u, 1u);
                                                writeRawU32_02d896d8(player + 0x16b0u,
                                                                     (angToContact + 0x80000000u) &
                                                                         angleMask);

                                                f32 fx = readF32_02d896d8(player + 0x1570u);
                                                f32 fy = readF32_02d896d8(player + 0x1580u);
                                                f32 fz = readF32_02d896d8(player + 0x1590u);
                                                const f32 fSq =
                                                    std::fma(fz, fz, std::fma(fx, fx, fy * fy));
                                                if (fSq > epsConst) {
                                                    const f32 inv = invSqrt_02d896d8(fSq, halfConst,
                                                                                     threeConst);
                                                    fx *= inv;
                                                    fy *= inv;
                                                    fz *= inv;
                                                }
                                                const f32 pushScale =
                                                    (callS32_02d896d8(0x03487148u, hitBody) == 12)
                                                        ? readF32_02d896d8(
                                                              readParamEntry_02d896d8(player, 21u) +
                                                              0x38cu)
                                                        : readF32_02d896d8(
                                                              readParamEntry_02d896d8(player, 21u) +
                                                              0x39cu);
                                                const f32 pushDirX = fx * pushScale;
                                                const f32 pushDirY = fy * pushScale;
                                                const f32 pushDirZ = fz * pushScale;

                                                botw::GuestLocal<PlayerUnit02d896d8Aabb> aabb;
                                                auto* const aabbPtr =
                                                    reinterpret_cast<u8*>(aabb.ptr());
                                                writeVec3F32_02d896d8(aabbPtr + 0x00u, aabbMinInit,
                                                                      aabbMinInit, aabbMinInit);
                                                writeVec3F32_02d896d8(aabbPtr + 0x0cu, aabbMaxInit,
                                                                      aabbMaxInit, aabbMaxInit);
                                                callVoid_02d896d8(0x0348c7d0u, hitBody, aabbPtr);

                                                botw::GuestLocal<PlayerUnit02d896d8Vec3> applyPt;
                                                writeVec3F32_02d896d8(
                                                    reinterpret_cast<u8*>(applyPt.ptr()),
                                                    readF32_02d896d8(player + 0x1238u),
                                                    readF32_02d896d8(aabbPtr + 0x10u),
                                                    readF32_02d896d8(player + 0x1240u));

                                                const f32 vx = readF32_02d896d8(player + 0x25cu);
                                                const f32 vz = readF32_02d896d8(player + 0x264u);
                                                const f32 vSq = std::fma(vx, vx, vz * vz);
                                                const f32 maxSpd = readF32_02d896d8(
                                                    readParamEntry_02d896d8(player, 21u) + 0x3acu);
                                                const f32 invV =
                                                    (vSq > epsConst)
                                                        ? invSqrt_02d896d8(vSq, halfConst,
                                                                           threeConst)
                                                        : epsConst;
                                                const f32 remainSpd = -std::fma(invV, vSq, -maxSpd);
                                                const f32 denom =
                                                    callF32_02d896d8(0x02d899b4u, player);
                                                const f32 ratio = remainSpd / denom;
                                                const f32 factor =
                                                    (epsConst < ratio) ? ratio : epsConst;

                                                botw::GuestLocal<PlayerUnit02d896d8Vec3> scaledDir;
                                                botw::GuestLocal<PlayerUnit02d896d8Vec3> impulseVec;
                                                writeVec3F32_02d896d8(
                                                    reinterpret_cast<u8*>(scaledDir.ptr()),
                                                    pushDirX * factor, pushDirY * factor,
                                                    pushDirZ * factor);
                                                callVoid_02d896d8(
                                                    0x02d89920u, impulseVec.ptr(), scaledDir.ptr(),
                                                    readF32_02d896d8(player + 0x1b18u));
                                                callVoid_02d896d8(0x0348c8fcu, hitBody,
                                                                  impulseVec.ptr(), applyPt.ptr());
                                                writePtr_02d896d8(physObj + 0x1f0u, hitBody);
                                            }
                                        } else if (callS32_02d896d8(0x030e0790u, handlePtr,
                                                                    0xd369c30fu) != 0) {
                                            handledPushObj = true;
                                            if (hasOtherContactBody_02d896d8(contactInfo,
                                                                             hitBody)) {
                                                const u8* const actorName =
                                                    callPtr_02d896d8(0x030e0578u, handlePtr);
                                                if (safeStringEqualsLiteral_02d896d8(actorName,
                                                                                     0x101e7358u)) {
                                                    if (callU32_02d896d8(0x02d6b8f4u) !=
                                                        0x01800004u) {
                                                        callVoid_02d896d8(0x030bb668u,
                                                                          player + 0x858u);
                                                        writeRawU32_02d896d8(
                                                            player + 0x894u,
                                                            readRawU32_02d896d8(player + 0x894u) |
                                                                0x4000u);
                                                        callVoid_02d896d8(0x030bb69cu,
                                                                          player + 0x858u);

                                                        botw::GuestLocal<botw::be<u32>> inAng;
                                                        botw::GuestLocal<botw::be<u32>> outAng;
                                                        botw::GuestLocal<botw::be<u32>> addAng;
                                                        *inAng.ptr() = angToContact;
                                                        *addAng.ptr() = 0x80000000u;
                                                        callVoid_02d896d8(0x02d8995cu, inAng.ptr(),
                                                                          outAng.ptr(),
                                                                          addAng.ptr());
                                                        writeRawU32_02d896d8(
                                                            player + 0x16b0u,
                                                            static_cast<u32>(*outAng.ptr()));

                                                        const f32 massScale = readF32_02d896d8(
                                                            readParamEntry_02d896d8(player, 21u) +
                                                            0x37cu);
                                                        const f32 mass =
                                                            callF32_02d896d8(0x0348cd20u, hitBody);
                                                        writeF32_02d896d8(player + 0x1b30u,
                                                                          std::fma(mass - c29428,
                                                                                   massScale,
                                                                                   const29436));
                                                    }
                                                } else {
                                                    callVoid_02d896d8(0x030bb668u, player + 0x858u);
                                                    writeRawU32_02d896d8(
                                                        player + 0x894u,
                                                        readRawU32_02d896d8(player + 0x894u) |
                                                            0x4000u);
                                                    callVoid_02d896d8(0x030bb69cu, player + 0x858u);

                                                    botw::GuestLocal<botw::be<u32>> inAng;
                                                    botw::GuestLocal<botw::be<u32>> outAng;
                                                    botw::GuestLocal<botw::be<u32>> addAng;
                                                    *inAng.ptr() = angToContact;
                                                    *addAng.ptr() = 0x80000000u;
                                                    callVoid_02d896d8(0x02d8995cu, inAng.ptr(),
                                                                      outAng.ptr(), addAng.ptr());
                                                    writeRawU32_02d896d8(
                                                        player + 0x16b0u,
                                                        static_cast<u32>(*outAng.ptr()));
                                                }
                                            }
                                        }
                                        callVoid_02d896d8(0x031f9d70u, handlePtr, 2u);
                                    }
                                }
                            }
                        }

                        if (canWallSlide && !handledPushObj && hitBody != nullptr &&
                            (callS32_02d896d8(0x03487148u, hitBody) == 2 ||
                             callS32_02d896d8(0x03487148u, hitBody) == 8 ||
                             callS32_02d896d8(0x03487148u, hitBody) == 12)) {
                            const u32 cMat =
                                (readRawU32_02d896d8(contactPoint + 0x30u) >> 15u) & 0x1fu;
                            if (cMat != 1u && cMat != 8u && cMat != 5u && cMat != 4u &&
                                cMat != 3u && cMat != 6u) {
                                const u32 oppAng = atan2Fixed_02d896d8(
                                    negF32_02d896d8(relX), negF32_02d896d8(relZ), epsConst);
                                botw::GuestLocal<botw::be<u32>> yawTmp;
                                callVoid_02d896d8(0x02d5a5d8u, player, yawTmp.ptr());
                                const u32 oppYaw =
                                    (static_cast<u32>(*yawTmp.ptr()) + 0x80000000u) & angleMask;
                                const s64 angDiff = callS64_02d896d8(
                                    0x037cd5bcu, static_cast<s64>(static_cast<u64>(oppAng) -
                                                                  static_cast<u64>(oppYaw)));

                                botw::GuestLocal<PlayerUnit02d896d8Vec3> velVec;
                                auto* const velPtr = reinterpret_cast<u8*>(velVec.ptr());
                                writeRawU32_02d896d8(velPtr + 0x00u,
                                                     readRawU32_02d896d8(player + 0x25cu));
                                writeRawU32_02d896d8(velPtr + 0x04u,
                                                     readRawU32_02d896d8(player + 0x260u));
                                writeRawU32_02d896d8(velPtr + 0x08u,
                                                     readRawU32_02d896d8(player + 0x264u));

                                if (readF32_02d896d8(velPtr + 0x04u) < epsConst ||
                                    readF32_02d896d8(player + 0x1808u) !=
                                        readF32_02d896d8(readParamEntry_02d896d8(player, 21u) +
                                                         0x76cu)) {
                                    writeF32_02d896d8(velPtr + 0x04u, epsConst);
                                }

                                bool slideBlocked = false;
                                if (callS32_02d896d8(0x02d82148u, player) == 0 &&
                                    readF32_02d896d8(player + 0x1808u) ==
                                        readF32_02d896d8(readParamEntry_02d896d8(player, 21u) +
                                                         0x76cu)) {
                                    slideBlocked = true;
                                }

                                if (!slideBlocked) {
                                    const f32 py = readF32_02d896d8(player + 0x123cu);
                                    const f32 cy = readF32_02d896d8(contactPosPtr + 0x04u);
                                    if (cy > py + c29432 && cy < py + c29476) {
                                        const f32 maxDeg = readF32_02d896d8(
                                            readParamEntry_02d896d8(player, 21u) + 0x77cu);
                                        const u32 maxAngLo = static_cast<u32>(
                                            callU64_02d896d8(0x0421184cu, maxDeg * c29472));
                                        if (angDiff < static_cast<s64>(maxAngLo) &&
                                            callF32_02d896d8(0x03c6fcf0u, velPtr) < c29468) {
                                            if (!foundWallSlide) {
                                                writeRawU32_02d896d8(player + 0x16b0u, oppAng);
                                                foundWallSlide = true;
                                                const u8* const curAsSlide = callPtr_02d896d8(
                                                    0x0370e458u, readPtr_02d896d8(player + 0x394u),
                                                    0u, 0u);
                                                if (!safeStringEqualsLiteral_02d896d8(
                                                        curAsSlide, 0x101e7368u)) {
                                                    callVoid_02d896d8(
                                                        0x02d4ad40u, player,
                                                        guestPtr_02d896d8(0x101e7368u), 1u, c29484);
                                                }
                                                if (readF32_02d896d8(player + 0x1808u) > c29424) {
                                                    callVoid_02d896d8(0x037924b4u,
                                                                      player + 0x1808u);
                                                } else {
                                                    writeU8_02d896d8(player + 0x16e8u, 13u);
                                                }
                                            } else {
                                                botw::GuestLocal<botw::be<u32>> yawTmp2;
                                                callVoid_02d896d8(0x02d5a5d8u, player,
                                                                  yawTmp2.ptr());
                                                const u32 oppYaw2 =
                                                    (static_cast<u32>(*yawTmp2.ptr()) +
                                                     0x80000000u) &
                                                    angleMask;
                                                const u32 bestAng =
                                                    readRawU32_02d896d8(player + 0x16b0u);
                                                const s64 bestDiff = callS64_02d896d8(
                                                    0x037cd5bcu,
                                                    static_cast<s64>(static_cast<u64>(bestAng) -
                                                                     static_cast<u64>(oppYaw2)));
                                                if (bestDiff > angDiff) {
                                                    writeRawU32_02d896d8(player + 0x16b0u, oppAng);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        advanceContactIter_02d896d8(itCurPtr);
                    }
                }
            }
        }
    }

    if (!foundWallSlide) {
        const u32 resetBits = readRawU32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x76cu);
        const f32 c29484 = readGuestF32_02d896d8(0x101e732cu);
        writeRawU32_02d896d8(player + 0x1808u, resetBits);
        writeRawU32_02d896d8(player + 0x180cu, resetBits);
        writeF32_02d896d8(player + 0x1810u, c29484);
    }

    u8* const ctrlObj = readPtr_02d896d8(readPtr_02d896d8(player + 0x1328u) + 0x74u);
    if (ctrlObj != nullptr) {
        const u8 stateBeforeCtrl = readU8_02d896d8(player + 0x16e8u);
        if (stateBeforeCtrl == 1u || stateBeforeCtrl == 2u) {
            writeU8_02d896d8(player + 0x16e8u, 1u);
            if (((readRawU32_02d896d8(player + 0x8dcu) >> 1u) & 1u) == 0u) {
                if (callS32_02d896d8(0x02d72d38u, player) != 0 &&
                    ((readRawU32_02d896d8(ctrlObj + 0x1b8u) >> 4u) & 1u) != 0u &&
                    readS32_02d896d8(player + 0x16dcu) == -1 &&
                    vcallAt_02d896d8<s32>(player, 0xe8u, 0x63cu) == 0 &&
                    callS32_02d896d8(0x02e181f0u, 0u) != 0) {
                    writeS32_02d896d8(player + 0x16dcu, 68);
                }

                if (vcallAt_02d896d8<s32>(player, 0xe8u, 0x594u) != 0 && !handledPushObj &&
                    ((readRawU32_02d896d8(ctrlObj + 0x1b8u) >> 4u) & 1u) != 0u &&
                    (callU32_02d896d8(0x0344a530u, physObj) != 0u ||
                     callU32_02d896d8(0x0344a50cu, physObj) != 0u)) {
                    writeU8_02d896d8(player + 0x16e8u, 13u);
                    callVoid_02d896d8(0x02d82154u, player);
                } else {
                    const f32 baseVelY =
                        readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x54cu);
                    const s32 rawAng = callS32_02d896d8(0x037cd5acu, player + 0x16bcu);
                    const f64 angD = std::bit_cast<f64>(
                                         (0x43300000ull << 32) |
                                         static_cast<u64>(static_cast<u32>(rawAng) ^ 0x80000000u)) -
                                     readGuestF64_02d896d8(0x101e7330u);
                    const f32 angF = static_cast<f32>(angD);
                    f32 t = std::fma(angF, readGuestF32_02d896d8(0x1058039cu),
                                     -readGuestF32_02d896d8(0x101e7338u)) /
                            readGuestF32_02d896d8(0x101e733cu);
                    if (t < epsConst) {
                        t = epsConst;
                    } else if (t > const29436) {
                        t = const29436;
                    }
                    const f32 maxVelY =
                        readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x55cu);
                    const f32 baseVelY2 =
                        readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x54cu);
                    const f32 minVelY = std::fma(t, maxVelY - baseVelY2, baseVelY);

                    if ((readRawU32_02d896d8(ctrlObj + 0x1b8u) & 0x1cu) != 0u) {
                        const s64 angAbs = callS64_02d896d8(
                            0x037cd5bcu, static_cast<s64>(static_cast<u64>(
                                             readRawU32_02d896d8(player + 0x16bcu))));
                        const f32 param1340 =
                            readF32_02d896d8(readParamEntry_02d896d8(player, 21u) + 0x53cu);
                        const u32 threshLo = static_cast<u32>(callU64_02d896d8(
                            0x0421184cu, param1340 * readGuestF32_02d896d8(0x101e7320u)));
                        if (angAbs > static_cast<s64>(threshLo) &&
                            readF32_02d896d8(player + 0x260u) < minVelY &&
                            readF32_02d896d8(player + 0x1ac4u) >
                                readGuestF32_02d896d8(0x101e7340u)) {
                            writeU8_02d896d8(player + 0x16e8u,
                                             callS32_02d896d8(0x02d72d38u, player) != 0 ? 2u : 3u);
                        }
                    }
                }
            } else if (((readRawU32_02d896d8(player + 0x840u) >> 4u) & 1u) == 0u &&
                       (callU32_02d896d8(0x0344a530u, physObj) != 0u ||
                        callU32_02d896d8(0x0344a50cu, physObj) != 0u)) {
                const s32 lockOn = callS32_02d896d8(0x02d72d38u, player);
                const u32 ctrlFlags = readRawU32_02d896d8(ctrlObj + 0x1b8u);
                bool doRayC = false;
                if (lockOn != 0 && ((ctrlFlags >> 4u) & 1u) != 0u) {
                    writeU8_02d896d8(player + 0x16e8u, 2u);
                    callVoid_02d896d8(0x02d82154u, player);
                } else if (((ctrlFlags >> 5u) & 1u) != 0u) {
                    doRayC = true;
                }

                if (doRayC && readU8_02d896d8(player + 0x901u) == 0u &&
                    callS32_02d896d8(0x02d8a680u, player) == 0 &&
                    checkPlayerNotBlockedFlag840_02d896d8(player)) {
                    botw::GuestLocal<PlayerUnit02d896d8RayCast> rayCStorage;
                    auto* const rayC = rayCStorage->mData.data();
                    botw::GuestLocal<botw::be<u32>> maskC;
                    *maskC.ptr() = 15u;
                    callVoid_02d896d8(0x02e37e1cu, rayC, maskC.ptr());

                    const f32 cStartX = readF32_02d896d8(player + 0x1238u);
                    const f32 cStartY = readF32_02d896d8(player + 0x123cu) + halfConst;
                    const f32 cStartZ = readF32_02d896d8(player + 0x1240u);
                    botw::GuestLocal<PlayerUnit02d896d8Vec3> cStart;
                    botw::GuestLocal<PlayerUnit02d896d8Vec3> cEnd;
                    writeVec3F32_02d896d8(reinterpret_cast<u8*>(cStart.ptr()), cStartX, cStartY,
                                          cStartZ);
                    writeVec3F32_02d896d8(reinterpret_cast<u8*>(cEnd.ptr()),
                                          cStartX + fwdX * reachDist, cStartY + fwdY * reachDist,
                                          cStartZ + fwdZ * reachDist);

                    callVoid_02d896d8(0x034c9a98u, rayC);
                    callVoid_02d896d8(0x02e37fa4u, rayC);
                    callVoid_02d896d8(0x02e37f04u, rayC, cStart.ptr());
                    callVoid_02d896d8(0x02e37f54u, rayC, cEnd.ptr());
                    callVoid_02d896d8(0x02e37efcu, rayC);

                    if (readU8_02d896d8(rayC + 0x20u) != 0u &&
                        (readRawU32_02d896d8(rayC + 0x58u) & 0x3fu) != 33u) {
                        writeU8_02d896d8(player + 0x16e8u, 14u);
                        callVoid_02d896d8(0x02d82154u, player);
                    }
                    callVoid_02d896d8(0x02e37ea8u, rayC, 2u);
                }
            }
        }

        if (callS32_02d896d8(0x02d82148u, player) != 0 &&
            readF32_02d896d8(player + 0x1ac4u) > readGuestF32_02d896d8(0x101e7310u) &&
            checkPlayerYawDeltaWithinQuarter_02d896d8(player) &&
            ((readRawU32_02d896d8(player + 0x8e0u) >> 22u) & 1u) == 0u) {
            const s64 angAbs = callS64_02d896d8(
                0x037cd5bcu,
                static_cast<s64>(static_cast<u64>(readRawU32_02d896d8(player + 0x16bcu))));
            const u32 threshLo = static_cast<u32>(
                callU64_02d896d8(0x0421184cu, readGuestF32_02d896d8(0x101e4398u) *
                                                  readGuestF32_02d896d8(0x101e7320u)));
            if (angAbs < static_cast<s64>(threshLo) &&
                (callU32_02d896d8(0x0344a50cu, physObj) != 0u ||
                 callU32_02d896d8(0x0344a530u, physObj) != 0u) &&
                (((readRawU32_02d896d8(ctrlObj + 0x1b8u) >> 4u) & 1u) != 0u ||
                 ((readRawU32_02d896d8(ctrlObj + 0x1b8u) >> 5u) & 1u) != 0u || ledgeProbed != 0u) &&
                readU8_02d896d8(player + 0x16e8u) != 13u) {
                writeRawU32_02d896d8(player + 0x83cu,
                                     readRawU32_02d896d8(player + 0x83cu) & 0xfffffffdu);
                writeRawU32_02d896d8(player + 0x8ecu, readRawU32_02d896d8(player + 0x8ecu) | 0x20u);
                writeF32_02d896d8(player + 0x19d0u, const29436);

                botw::GuestLocal<botw::be<u32>> yawTmp3;
                callVoid_02d896d8(0x02d5a5d8u, player, yawTmp3.ptr());
                const u32 mask = readGuestU32_02d896d8(kPlayerUnit02d896d8AngleMaskAddr);
                const u32 oppYaw3 = (static_cast<u32>(*yawTmp3.ptr()) + 0x80000000u) & mask;
                const u32 curAng = readRawU32_02d896d8(player + 0x16b0u);
                const s64 diff3 =
                    callS64_02d896d8(0x037cd5bcu, static_cast<s64>(static_cast<u64>(curAng) -
                                                                   static_cast<u64>(oppYaw3)));
                if (diff3 < static_cast<s64>(0x04000000u)) {
                    writeF32_02d896d8(player + 0x1ae4u, epsConst);
                    writeF32_02d896d8(player + 0x1ae8u, epsConst);
                } else {
                    const f32 cap =
                        readF32_02d896d8(player + 0x1af0u) * readGuestF32_02d896d8(0x101e7344u);
                    if (readF32_02d896d8(player + 0x1ae4u) > cap) {
                        writeF32_02d896d8(player + 0x1ae4u, cap);
                        writeF32_02d896d8(player + 0x1ae8u, cap);
                    }
                }
            }
        }

        if (readU8_02d896d8(player + 0x901u) != 0u &&
            vcallAt_02d896d8<s32>(player, 0xe8u, 0x65cu) == 0) {
            u8* const child = callPtr_02d896d8(0x0378af4cu, player);
            if (readGuestU32_02d896d8(kPlayerUnit02d896d8ChildActorRttiGuardAddr) == 0u) {
                writeGuestU32_02d896d8(kPlayerUnit02d896d8ChildActorRttiGuardAddr, 1u);
                writeGuestU32_02d896d8(kPlayerUnit02d896d8ChildActorRttiSlotAddr,
                                       kPlayerUnit02d896d8ChildActorRttiVtableAddr);
            }
            if (child != nullptr &&
                vcallAt_02d896d8<s32>(
                    child, 0xe8u, 0x0cu,
                    guestPtr_02d896d8(kPlayerUnit02d896d8ChildActorRttiSlotAddr)) != 0) {
                u8* const childBody = callPtr_02d896d8(0x03798e3cu, child);
                if (childBody != nullptr) {
                    u8* const childContact = readPtr_02d896d8(childBody + 0x64u);
                    if (childContact != nullptr &&
                        readRawU32_02d896d8(childContact + 0x08u) != 0u) {
                        botw::GuestLocal<PlayerUnit02d896d8ContactIter> checkIt2;
                        auto* const checkIt2Ptr = reinterpret_cast<u8*>(checkIt2.ptr());
                        callVoid_02d896d8(0x034cefacu, checkIt2Ptr, childContact + 0x34u,
                                          readRawU32_02d896d8(childContact + 0x08u));
                        if (readRawU32_02d896d8(checkIt2Ptr + 0x00u) !=
                            readRawU32_02d896d8(checkIt2Ptr + 0x08u)) {
                            f32 bestDot = epsConst;
                            botw::GuestLocal<PlayerUnit02d896d8ContactIter> itCur2;
                            botw::GuestLocal<PlayerUnit02d896d8ContactIter> itEnd2;
                            auto* const itCur2Ptr = reinterpret_cast<u8*>(itCur2.ptr());
                            auto* const itEnd2Ptr = reinterpret_cast<u8*>(itEnd2.ptr());
                            callVoid_02d896d8(0x034cefacu, itCur2Ptr, childContact + 0x34u,
                                              readRawU32_02d896d8(childContact + 0x08u));
                            callVoid_02d896d8(0x034cf0b4u, itEnd2Ptr, childContact + 0x34u,
                                              readRawU32_02d896d8(childContact + 0x08u), 1u);

                            if (readRawU32_02d896d8(itCur2Ptr + 0x00u) !=
                                readRawU32_02d896d8(itEnd2Ptr + 0x00u)) {
                                const f32 dotThresh = readGuestF32_02d896d8(0x101e7348u);
                                while (readRawU32_02d896d8(itCur2Ptr + 0x00u) !=
                                       readRawU32_02d896d8(itEnd2Ptr + 0x00u)) {
                                    botw::GuestLocal<PlayerUnit02d896d8Vec3> cPos;
                                    botw::GuestLocal<PlayerUnit02d896d8Vec3> cCenter;
                                    auto* const cPosPtr = reinterpret_cast<u8*>(cPos.ptr());
                                    auto* const cCenterPtr = reinterpret_cast<u8*>(cCenter.ptr());
                                    callVoid_02d896d8(0x034cf17cu, itCur2Ptr, cPosPtr, 0u);
                                    callVoid_02d896d8(0x03489980u, cCenterPtr, childBody);

                                    f32 dx = readF32_02d896d8(cPosPtr + 0x00u) -
                                             readF32_02d896d8(cCenterPtr + 0x00u);
                                    f32 dy = epsConst;
                                    f32 dz = readF32_02d896d8(cPosPtr + 0x08u) -
                                             readF32_02d896d8(cCenterPtr + 0x08u);
                                    const f32 dSq = std::fma(dx, dx, dz * dz);
                                    if (dSq > epsConst) {
                                        const f32 inv =
                                            invSqrt_02d896d8(dSq, halfConst, threeConst);
                                        dx *= inv;
                                        dy *= inv;
                                        dz *= inv;
                                    }

                                    f32 fx = readF32_02d896d8(player + 0x1570u);
                                    f32 fy = readF32_02d896d8(player + 0x1580u);
                                    f32 fz = readF32_02d896d8(player + 0x1590u);
                                    const f32 fSq = std::fma(fz, fz, std::fma(fx, fx, fy * fy));
                                    if (fSq > epsConst) {
                                        const f32 inv =
                                            invSqrt_02d896d8(fSq, halfConst, threeConst);
                                        fx *= inv;
                                        fy *= inv;
                                        fz *= inv;
                                    }

                                    const f32 dot = std::fma(dz, fz, (dx * fx) + (dy * fy));
                                    if (dot > dotThresh && bestDot < dot) {
                                        writeRawU32_02d896d8(player + 0x8ecu,
                                                             readRawU32_02d896d8(player + 0x8ecu) |
                                                                 0x60u);
                                        bestDot = dot;
                                        const f32 hSq = std::fma(dx, dx, dz * dz);
                                        const f32 hLen =
                                            (hSq > epsConst)
                                                ? (invSqrt_02d896d8(hSq, halfConst, threeConst) *
                                                   hSq)
                                                : (epsConst * hSq);
                                        writeF32_02d896d8(player + 0x1a14u, hLen);
                                    }

                                    advanceContactIter_02d896d8(itCur2Ptr);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    callVoid_02d896d8(0x02e37ea8u, rayB, 2u);
    callVoid_02d896d8(0x02e37ea8u, rayA, 2u);
}

BOTW_EXPORT(0x02d82368, &updatePlayerClimbAndContactState_02d82368);

} // namespace uking
