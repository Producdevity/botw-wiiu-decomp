// Dual-mode Wii U / native layout. Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

namespace uking::player {

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable858d0 = 0x10263910u;
[[maybe_unused]] constexpr u32 kNullCharAddr858d0 = 0x10263a00u;
[[maybe_unused]] constexpr u32 kSafeStringMaxBytes858d0 = 0x80001u;
[[maybe_unused]] constexpr u32 kAngleMaskAddr858d0 = 0x1031c9f4u;
[[maybe_unused]] constexpr u32 kZeroVecAddr858d0 = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kEmptySafeStrAddr858d0 = 0x10549fecu;
[[maybe_unused]] constexpr u32 kContactIterVtable858d0 = 0x102ccd20u;
[[maybe_unused]] constexpr u32 kBodyRttiGuardAddr858d0 = 0x10485e9cu;
[[maybe_unused]] constexpr u32 kBodyRttiSlotAddr858d0 = 0x10486518u;
[[maybe_unused]] constexpr u32 kBodyRttiVtableAddr858d0 = 0x101e72a8u;

struct PlayerUnit858d0SafeString {
    botw::be<u32> mData{};
    botw::be<u32> mVtable{};
};
BOTW_CHECK_SIZE(PlayerUnit858d0SafeString, 0x08);
BOTW_CHECK_OFFSET(PlayerUnit858d0SafeString, mVtable, 0x04);

struct PlayerUnit858d0Vec3 {
    botw::be<u32> x{};
    botw::be<u32> y{};
    botw::be<u32> z{};
};
BOTW_CHECK_SIZE(PlayerUnit858d0Vec3, 0x0c);
BOTW_CHECK_OFFSET(PlayerUnit858d0Vec3, y, 0x04);
BOTW_CHECK_OFFSET(PlayerUnit858d0Vec3, z, 0x08);

struct PlayerUnit858d0ActorLink {
    u8 mAcquired{};
    BOTW_PAD(0x01, 0x03);
    botw::be<u32> mActor{};
    u8 mFlag{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(PlayerUnit858d0ActorLink, 0x0c);
BOTW_CHECK_OFFSET(PlayerUnit858d0ActorLink, mActor, 0x04);
BOTW_CHECK_OFFSET(PlayerUnit858d0ActorLink, mFlag, 0x08);

struct PlayerUnit858d0ContactIter {
    std::array<u8, 0x14> mStorage{};
};
BOTW_CHECK_SIZE(PlayerUnit858d0ContactIter, 0x14);

struct PlayerUnit858d0ShapeQuery {
    std::array<u8, 0x48> mStorage{};
};
BOTW_CHECK_SIZE(PlayerUnit858d0ShapeQuery, 0x48);

struct PlayerUnit858d0RayCast {
    std::array<u8, 0xb4> mStorage{};
};
BOTW_CHECK_SIZE(PlayerUnit858d0RayCast, 0xb4);

inline u8 readUnitU8858d0(const u8* ptr) { return *ptr; }

inline u16 readUnitU16858d0(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readUnitRawU32858d0(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readUnitS32858d0(const u8* ptr) {
    botw::be<s32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<s32>(val);
}

inline f32 readUnitF32858d0(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readUnitPtr858d0(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
#if BOTW_GUEST_LAYOUT
    return val.get();
#else
    return val;
#endif
}

inline void writeUnitU8858d0(u8* ptr, u8 val) { *ptr = val; }

inline void writeUnitRawU32858d0(u8* ptr, u32 val) {
    const botw::be<u32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writeUnitF32858d0(u8* ptr, f32 val) {
    const botw::be<f32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writeUnitPtr858d0(u8* ptr, u8* val) {
    const botw::gptr<u8> gval(val);
    std::memcpy(ptr, &gval, sizeof(gval));
}

inline u8 readUnitGuestU8858d0(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readUnitGuestU32858d0(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readUnitGuestF32858d0(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline f64 readUnitGuestF64858d0(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

inline void writeUnitGuestU32858d0(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8* unitGuestPtr858d0(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readUnitGuestPtr858d0(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = readUnitGuestU32858d0(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u32 callUnitU32858d0(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline s32 callUnitS32858d0(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> inline s64 callUnitS64858d0(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> inline u64 callUnitU64858d0(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callUnitF32858d0(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline u8* callUnitPtr858d0(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callUnitVoid858d0(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename R, typename... Args>
inline R vcallUnitAt858d0(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtable = readUnitRawU32858d0(obj + vptrOffset);
    const u32 fnAddr = readUnitGuestU32858d0(vtable + slotOffset);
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

inline f32 invSqrt858d0(f32 value, f32 halfConst, f32 threeConst) {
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

inline f32 sqrtOrZero858d0(f32 lenSq, f32 zeroConst, f32 halfConst, f32 threeConst) {
    if (lenSq > zeroConst) {
        return invSqrt858d0(lenSq, halfConst, threeConst) * lenSq;
    }
    return zeroConst * lenSq;
}

inline u32 atan2Idx858d0(f32 y, f32 x, f32 zeroConst) {
    if (x == zeroConst && y == zeroConst) {
        return 0u;
    }
    if (!(x < zeroConst)) {
        if (!(y < zeroConst)) {
            if (!(x < y)) {
                return callUnitU32858d0(0x030ab9a0u, y / x);
            }
            return 0x40000000u - callUnitU32858d0(0x030ab9a0u, x / y);
        }
        if (!(x < -y)) {
            return 0u - callUnitU32858d0(0x030ab9a0u, -(y / x));
        }
        return callUnitU32858d0(0x030ab9a0u, -(x / y)) + 0xc0000000u;
    }
    if (!(y < zeroConst)) {
        if (!(-x < y)) {
            return 0x80000000u - callUnitU32858d0(0x030ab9a0u, -(y / x));
        }
        return callUnitU32858d0(0x030ab9a0u, -(x / y)) + 0x40000000u;
    }
    if (!(x > y)) {
        return callUnitU32858d0(0x030ab9a0u, y / x) + 0x80000000u;
    }
    return 0xc0000000u - callUnitU32858d0(0x030ab9a0u, x / y);
}

inline u32 quarterSubAtan2Idx858d0(f32 y, f32 x, f32 zeroConst) {
    const u32 ang = atan2Idx858d0(y, x, zeroConst);
    const u32 mask = readUnitGuestU32858d0(kAngleMaskAddr858d0);
    return ((mask & 0x40000000u) - ang) & mask;
}

inline bool safeStringsEqual858d0(const u8* lhs, const u8* rhs) {
#if BOTW_GUEST_LAYOUT
    vcallUnitAt858d0<void>(lhs, 0x04u, 0x1cu);
    vcallUnitAt858d0<void>(lhs, 0x04u, 0x1cu);
    const u32 lhsRaw = readUnitRawU32858d0(lhs);
    vcallUnitAt858d0<void>(rhs, 0x04u, 0x1cu);
    const u32 rhsRaw = readUnitRawU32858d0(rhs);
    if (lhsRaw == rhsRaw) {
        return true;
    }
    const u8 nul = readUnitGuestU8858d0(kNullCharAddr858d0);
    const u8* lhsBytes = readUnitPtr858d0(lhs);
    const u8* rhsBytes = readUnitPtr858d0(rhs);
    for (u32 i = 0u; i < kSafeStringMaxBytes858d0; ++i) {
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

inline bool matchesPlayerAsName858d0(const u8* player, u32 layer, u32 slot, u32 literalAddr) {
    botw::GuestLocal<PlayerUnit858d0SafeString> literal;
    literal->mData = literalAddr;
    literal->mVtable = kSafeStringVtable858d0;
    const u8* const curAs =
        callUnitPtr858d0(0x0370e458u, readUnitPtr858d0(player + 0x394u), layer, slot);
    return safeStringsEqual858d0(curAs, reinterpret_cast<const u8*>(literal.ptr()));
}

inline u8* readPlayerParamEntry858d0(const u8* player, u32 index) {
    const u8* const container = readUnitPtr858d0(readUnitPtr858d0(player + 0x39cu) + 0x78u);
    u8* slot = readUnitPtr858d0(container + 0x244u);
    if (index < readUnitRawU32858d0(container + 0x240u)) {
        slot += index * 4u;
    }
    return readUnitPtr858d0(slot);
}

inline void enableQueryLayer858d0(u8* filter, u32 layer) {
    botw::GuestLocal<botw::be<u32>> layerArgA(layer);
    const u32 bit = callUnitU32858d0(0x0332ec0cu, layerArgA.ptr());
    botw::GuestLocal<botw::be<u32>> layerArgB(layer);
    const u32 wordIdx = callUnitU32858d0(0x0332ebe4u, layerArgB.ptr());
    const u32 wordOff = (wordIdx < 2u) ? (wordIdx * 4u) : 0u;
    writeUnitRawU32858d0(filter + 0x0cu + wordOff,
                         readUnitRawU32858d0(filter + 0x0cu + wordOff) | bit);
    writeUnitRawU32858d0(filter + 0x14u + wordOff,
                         readUnitRawU32858d0(filter + 0x14u + wordOff) & ~bit);
}

inline void advanceContactIter858d0(u8* iterBuf) {
    u8* cur = readUnitPtr858d0(iterBuf + 0x00u);
    u8* const cap = readUnitPtr858d0(iterBuf + 0x08u);
    do {
        cur += 4u;
        writeUnitPtr858d0(iterBuf + 0x00u, cur);
        if (cur == cap) {
            break;
        }
    } while ((readUnitU8858d0(readUnitPtr858d0(cur) + 0x44u) & 1u) != 0u);
}

inline void checkHitBodyTags858d0(u8* player, const u8* body) {
    u8* const userObj = readUnitPtr858d0(body + 0x60u);
    if (readUnitGuestU32858d0(kBodyRttiGuardAddr858d0) == 0u) {
        writeUnitGuestU32858d0(kBodyRttiGuardAddr858d0, 1u);
        writeUnitGuestU32858d0(kBodyRttiSlotAddr858d0, kBodyRttiVtableAddr858d0);
    }
    if (userObj == nullptr ||
        vcallUnitAt858d0<s32>(userObj, 0x00u, 0x0cu, unitGuestPtr858d0(kBodyRttiSlotAddr858d0)) ==
            0) {
        return;
    }

    botw::GuestLocal<PlayerUnit858d0ActorLink> actorLink;
    u8* const linkBuf = reinterpret_cast<u8*>(actorLink.ptr());
    writeUnitU8858d0(linkBuf + 0x00u, 0u);
    writeUnitRawU32858d0(linkBuf + 0x04u, 0u);
    writeUnitU8858d0(linkBuf + 0x08u, 0u);
    callUnitVoid858d0(0x0312a6e4u, userObj, linkBuf);
    if (callUnitS32858d0(0x030e0790u, linkBuf, 0x6b397f22u) != 0) {
        callUnitVoid858d0(0x030bb668u, player + 0x858u);
        writeUnitRawU32858d0(player + 0x894u, readUnitRawU32858d0(player + 0x894u) | 0x200u);
        callUnitVoid858d0(0x030bb69cu, player + 0x858u);
    }
    if (callUnitS32858d0(0x030e0790u, linkBuf, 0x0f42c303u) != 0) {
        callUnitVoid858d0(0x030bb668u, player + 0x858u);
        writeUnitRawU32858d0(player + 0x894u, readUnitRawU32858d0(player + 0x894u) | 0x400u);
        callUnitVoid858d0(0x030bb69cu, player + 0x858u);
    }
    callUnitVoid858d0(0x031f9d70u, linkBuf, 2u);
}

inline bool isContactLayerMatch858d0(u8* body) {
    return callUnitS32858d0(0x03487148u, body) == 8 || callUnitS32858d0(0x03487148u, body) == 2 ||
           callUnitS32858d0(0x03487148u, body) == 9 || callUnitS32858d0(0x03487148u, body) == 12 ||
           callUnitS32858d0(0x03487148u, body) == 0;
}

} // namespace

void updatePlayerGroundAndSlopeState_02d858d0(u8* player) {
    u8* const ctrl = callUnitPtr858d0(0x037966a8u, player);
    if (ctrl == nullptr) {
        return;
    }

    if (vcallUnitAt858d0<s32>(player, 0xe8u, 0x5d4u) != 0 ||
        vcallUnitAt858d0<s32>(player, 0xe8u, 0x58cu) != 0) {
        if (((readUnitU16858d0(ctrl + 0xe6u) >> 2u) & 1u) != 0u &&
            readUnitU8858d0(ctrl + 0x159u) == 1u) {
            writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) | 8u);
        }
        writeUnitRawU32858d0(player + 0x16bcu, 0u);
        writeUnitRawU32858d0(player + 0x16c0u, 0u);
        return;
    }

    writeUnitRawU32858d0(player + 0x16d0u, 0u);
    const f32 oneConst = readUnitGuestF32858d0(0x101e72fcu);

    if (((readUnitU16858d0(ctrl + 0xe6u) >> 2u) & 1u) != 0u &&
        readUnitU8858d0(ctrl + 0x159u) == 1u) {
        writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) | 8u);
        botw::GuestLocal<PlayerUnit858d0Vec3> vecA;
        callUnitVoid858d0(0x0344a890u, ctrl, vecA.ptr());
        if (readUnitF32858d0(reinterpret_cast<const u8*>(vecA.ptr()) + 0x04u) <
            readUnitGuestF32858d0(0x101e7308u)) {
            botw::GuestLocal<PlayerUnit858d0Vec3> vecB;
            callUnitVoid858d0(0x0344a890u, ctrl, vecB.ptr());
            if (readUnitF32858d0(reinterpret_cast<const u8*>(vecB.ptr()) + 0x04u) >
                readUnitGuestF32858d0(0x101e7390u)) {
                writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) | 3u);
                callUnitVoid858d0(0x030bb668u, player + 0x898u);
                writeUnitRawU32858d0(player + 0x8d4u, readUnitRawU32858d0(player + 0x8d4u) | 8u);
                callUnitVoid858d0(0x030bb69cu, player + 0x898u);
                writeUnitRawU32858d0(player + 0x83cu, readUnitRawU32858d0(player + 0x83cu) & ~2u);
                writeUnitF32858d0(player + 0x19d0u, oneConst);
                return;
            }
        }
    }

    if ((readUnitRawU32858d0(callUnitPtr858d0(0x0344bf90u, ctrl)) & 0x3fu) == 0x23u) {
        writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) | 0x10u);
    }

    const s32 groundHit = callUnitS32858d0(0x02c1b6c0u, player, 0u);
    const f32 zeroConst = readUnitGuestF32858d0(0x101e72e4u);
    const f32 halfConst = readUnitGuestF32858d0(0x101e72e8u);
    const f32 threeConst = readUnitGuestF32858d0(0x101e72ecu);

    if (groundHit != 0) {
        writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) | 1u);
        u8* const hitInfo = callUnitPtr858d0(0x02c1b74cu, player, 0u);
        const u8* const hitNormal = hitInfo + 0x0cu;
        const f32 initX = readUnitF32858d0(hitNormal + 0x00u);
        const f32 initZ = readUnitF32858d0(hitNormal + 0x08u);
        writeUnitRawU32858d0(player + 0x16b8u, atan2Idx858d0(initX, initZ, zeroConst));

        const f32 normX = readUnitF32858d0(hitNormal + 0x00u);
        const f32 normZ = readUnitF32858d0(hitNormal + 0x08u);
        const f32 lenSq = std::fmaf(normX, normX, normZ * normZ);
        const f32 horizLen = sqrtOrZero858d0(lenSq, zeroConst, halfConst, threeConst);
        const f32 normY = readUnitF32858d0(hitNormal + 0x04u);
        const u32 slopeAngle = quarterSubAtan2Idx858d0(normY, horizLen, zeroConst);
        writeUnitRawU32858d0(player + 0x16bcu, slopeAngle);
        callUnitVoid858d0(0x0370f004u, readUnitPtr858d0(player + 0x394u), hitNormal, 0u);
    } else if (((readUnitRawU32858d0(player + 0x8d4u) >> 14u) & 1u) != 0u &&
               callUnitS32858d0(0x02d857ccu, player) != 0) {
        writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) | 1u);
    }

    if (((readUnitRawU32858d0(player + 0x8e0u) >> 23u) & 1u) != 0u &&
        matchesPlayerAsName858d0(player, 0u, 0u, 0x101e73a8u)) {
        writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) & ~1u);
    }

    if ((readUnitRawU32858d0(player + 0x8ecu) & 1u) != 0u) {
        const u32 matBits = readUnitRawU32858d0(callUnitPtr858d0(0x0344bf90u, ctrl));
        if (((matBits >> 28u) & 1u) != 0u ||
            ((readUnitRawU32858d0(player + 0x8ecu) >> 4u) & 1u) != 0u) {
            callUnitVoid858d0(0x030bb668u, player + 0x898u);
            writeUnitRawU32858d0(player + 0x8d4u, readUnitRawU32858d0(player + 0x8d4u) | 8u);
            callUnitVoid858d0(0x030bb69cu, player + 0x898u);
        }

        bool isWetSlippery = false;
        u8* const worldMgr = readUnitGuestPtr858d0(0x1047be88u);
        if (worldMgr != nullptr) {
            u8* weatherSub = nullptr;
            if (readUnitRawU32858d0(worldMgr + 0x45cu) > 3u) {
                weatherSub = readUnitPtr858d0(readUnitPtr858d0(worldMgr + 0x464u) + 0x0cu);
            }
            if (weatherSub != nullptr && callUnitS32858d0(0x0366b708u, weatherSub) != 0 &&
                ((readUnitU8858d0(readUnitPtr858d0(player + 0x444u) + 0x06u) >> 3u) & 1u) == 0u) {
                isWetSlippery = true;
            }
        }

        u8* const ctrlSub = callUnitPtr858d0(0x03456f8cu, readUnitPtr858d0(ctrl + 0x24u));
        const u32 rawSlope = callUnitU32858d0(0x037cd5acu, player + 0x16bcu);
        const f64 intBias = readUnitGuestF64858d0(0x101e7330u);
        const f32 degScale = readUnitGuestF32858d0(0x1058039cu);
        const f32 slopeVal =
            static_cast<f32>(std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) |
                                                static_cast<u64>(rawSlope ^ 0x80000000u)) -
                             intBias);
        f32 slopeDeg = slopeVal * degScale;
        const f32 minDeg = readUnitGuestF32858d0(0x101e7338u);
        if (slopeDeg < minDeg) {
            slopeDeg = readUnitGuestF32858d0(0x101e7338u);
        } else {
            const f32 maxDeg = readUnitGuestF32858d0(0x101e7394u);
            if (slopeDeg > maxDeg) {
                slopeDeg = readUnitGuestF32858d0(0x101e7394u);
            }
        }
        const u8* const paramA = readPlayerParamEntry858d0(player, 0x15u);
        const f32 frictionMinA = readUnitF32858d0(paramA + 0x57cu);
        const u8* const paramB = readPlayerParamEntry858d0(player, 0x15u);
        const f32 frictionMax = readUnitF32858d0(paramB + 0x58cu);
        const u8* const paramC = readPlayerParamEntry858d0(player, 0x15u);
        const f32 frictionMinC = readUnitF32858d0(paramC + 0x57cu);
        const f32 t =
            (slopeDeg - readUnitGuestF32858d0(0x101e7338u)) / readUnitGuestF32858d0(0x101e7398u);
        const f32 friction = std::fmaf(t, frictionMax - frictionMinC, frictionMinA);
        writeUnitF32858d0(ctrlSub + 0x10u, friction);

        if (readUnitF32858d0(player + 0x18e0u) > readUnitGuestF32858d0(0x101e72f0u)) {
            writeUnitF32858d0(ctrlSub + 0x10u, zeroConst);
        } else if (isWetSlippery && ((readUnitU16858d0(ctrl + 0xe6u) >> 2u) & 1u) == 0u) {
            const u8* const paramD = readPlayerParamEntry858d0(player, 0x15u);
            writeUnitF32858d0(ctrlSub + 0x10u, friction * readUnitF32858d0(paramD + 0x59cu));
        }

        const s32 groundLayer = callUnitS32858d0(0x0344bf9cu, ctrl);
        if (groundLayer != 8 && groundLayer != 9 && groundLayer != 10) {
            const u32 subMat =
                (readUnitRawU32858d0(callUnitPtr858d0(0x0344bf90u, ctrl)) >> 10u) & 0x1fu;
            if (subMat != 7u) {
                callUnitVoid858d0(0x030bb668u, player + 0x898u);
                writeUnitRawU32858d0(player + 0x8d4u, readUnitRawU32858d0(player + 0x8d4u) | 8u);
                callUnitVoid858d0(0x030bb69cu, player + 0x898u);
            }
        }

        botw::GuestLocal<PlayerUnit858d0RayCast> groundRay;
        u8* const groundRayBuf = reinterpret_cast<u8*>(groundRay.ptr());
        {
            botw::GuestLocal<botw::be<u32>> initArg(0u);
            callUnitVoid858d0(0x02e37e1cu, groundRayBuf, initArg.ptr());
        }
        callUnitVoid858d0(0x02e3817cu, groundRayBuf);
        {
            const u32 posXBits = readUnitRawU32858d0(player + 0x1238u);
            const f32 posY = readUnitF32858d0(player + 0x123cu);
            const u32 posZBits = readUnitRawU32858d0(player + 0x1240u);
            botw::GuestLocal<PlayerUnit858d0Vec3> rayStart;
            u8* const startBuf = reinterpret_cast<u8*>(rayStart.ptr());
            writeUnitRawU32858d0(startBuf + 0x00u, posXBits);
            writeUnitF32858d0(startBuf + 0x04u, posY + oneConst);
            writeUnitRawU32858d0(startBuf + 0x08u, posZBits);

            botw::GuestLocal<PlayerUnit858d0Vec3> rayEnd;
            u8* const endBuf = reinterpret_cast<u8*>(rayEnd.ptr());
            writeUnitRawU32858d0(endBuf + 0x00u, posXBits);
            writeUnitF32858d0(endBuf + 0x04u, posY - readUnitGuestF32858d0(0x101e7328u));
            writeUnitRawU32858d0(endBuf + 0x08u, posZBits);

            callUnitVoid858d0(0x02e37f04u, groundRayBuf, startBuf);
            callUnitVoid858d0(0x02e37f54u, groundRayBuf, endBuf);
        }
        callUnitVoid858d0(0x02e382a8u, groundRayBuf);
        u8* const ignoreBody = callUnitPtr858d0(0x02b6768cu, player, 0u);
        if (ignoreBody != nullptr) {
            writeUnitPtr858d0(groundRayBuf + 0x18u, ignoreBody);
        }
        callUnitVoid858d0(0x02e37efcu, groundRayBuf);

        f32 rayHitY = readUnitF32858d0(player + 0x123cu);
        if (readUnitU8858d0(groundRayBuf + 0x20u) != 0u) {
            botw::GuestLocal<PlayerUnit858d0Vec3> hitPos;
            callUnitVoid858d0(0x02e382a0u, groundRayBuf, hitPos.ptr());
            rayHitY = readUnitF32858d0(reinterpret_cast<const u8*>(hitPos.ptr()) + 0x04u);

            if (readUnitF32858d0(player + 0x123cu) - rayHitY < readUnitGuestF32858d0(0x101e7300u)) {
                const u32 rayMatBits = readUnitRawU32858d0(groundRayBuf + 0x58u);
                writeUnitRawU32858d0(player + 0x16d0u, (rayMatBits >> 10u) & 0x1fu);
                writeUnitRawU32858d0(player + 0x16d4u, rayMatBits & 0x3fu);
            } else {
                botw::GuestLocal<PlayerUnit858d0ShapeQuery> matQuery;
                u8* const mqBuf = reinterpret_cast<u8*>(matQuery.ptr());
                botw::GuestLocal<botw::be<u32>> qType(3u);
                botw::GuestLocal<botw::be<u32>> qSubType(15u);
                callUnitVoid858d0(0x034d1b60u, mqBuf, qType.ptr(), qSubType.ptr(), 0u, 0x80u, 0u,
                                  unitGuestPtr858d0(kZeroVecAddr858d0),
                                  unitGuestPtr858d0(kEmptySafeStrAddr858d0), 0u,
                                  readUnitGuestF32858d0(0x101e5f94u));
                u8* const mqFilter = readUnitPtr858d0(mqBuf + 0x04u);
                enableQueryLayer858d0(mqFilter, 8u);
                enableQueryLayer858d0(mqFilter, 9u);
                enableQueryLayer858d0(mqFilter, 10u);
                enableQueryLayer858d0(mqFilter, 2u);
                enableQueryLayer858d0(mqFilter, 12u);
                enableQueryLayer858d0(mqFilter, 0u);

                const f32 halfSpan = readUnitGuestF32858d0(0x101e72d8u);
                const u32 pxBits = readUnitRawU32858d0(player + 0x1238u);
                const f32 py = readUnitF32858d0(player + 0x123cu);
                const u32 pzBits = readUnitRawU32858d0(player + 0x1240u);
                botw::GuestLocal<PlayerUnit858d0Vec3> mqStart;
                u8* const mqStartBuf = reinterpret_cast<u8*>(mqStart.ptr());
                writeUnitRawU32858d0(mqStartBuf + 0x00u, pxBits);
                writeUnitF32858d0(mqStartBuf + 0x04u, py + halfSpan);
                writeUnitRawU32858d0(mqStartBuf + 0x08u, pzBits);

                botw::GuestLocal<PlayerUnit858d0Vec3> mqEnd;
                u8* const mqEndBuf = reinterpret_cast<u8*>(mqEnd.ptr());
                writeUnitRawU32858d0(mqEndBuf + 0x00u, pxBits);
                writeUnitF32858d0(mqEndBuf + 0x04u, py - halfSpan);
                writeUnitRawU32858d0(mqEndBuf + 0x08u, pzBits);

                callUnitVoid858d0(0x034d0170u, mqBuf, mqStartBuf, mqEndBuf);
                vcallUnitAt858d0<void>(mqBuf, 0x3cu, 0x1cu, 1u);

                if (readUnitU8858d0(mqBuf + 0x30u) != 0u) {
                    u8* const resultSet = readUnitPtr858d0(mqBuf + 0x04u);
                    if (resultSet != nullptr) {
                        botw::GuestLocal<PlayerUnit858d0ContactIter> beginIt;
                        botw::GuestLocal<PlayerUnit858d0ContactIter> endIt;
                        u8* const beginBuf = reinterpret_cast<u8*>(beginIt.ptr());
                        u8* const endBuf = reinterpret_cast<u8*>(endIt.ptr());
                        callUnitVoid858d0(0x034cefacu, beginBuf, resultSet + 0x34u,
                                          readUnitRawU32858d0(resultSet + 0x08u));
                        u8* cur = readUnitPtr858d0(beginBuf + 0x00u);
                        u8* const cap = readUnitPtr858d0(beginBuf + 0x08u);
                        writeUnitRawU32858d0(beginBuf + 0x10u, kContactIterVtable858d0);
                        callUnitVoid858d0(0x034cf0b4u, endBuf, resultSet + 0x34u,
                                          readUnitRawU32858d0(resultSet + 0x08u), 1u);
                        u8* const end = readUnitPtr858d0(endBuf + 0x00u);
                        writeUnitRawU32858d0(endBuf + 0x10u, kContactIterVtable858d0);
                        while (cur != end) {
                            const u8* const entry = readUnitPtr858d0(cur);
                            const u32 entryMat = readUnitRawU32858d0(entry + 0x30u);
                            writeUnitRawU32858d0(player + 0x16d0u, (entryMat >> 10u) & 0x1fu);
                            writeUnitRawU32858d0(player + 0x16d4u, entryMat & 0x3fu);
                            do {
                                cur += 4u;
                                if (cur == cap) {
                                    break;
                                }
                            } while ((readUnitU8858d0(readUnitPtr858d0(cur) + 0x44u) & 1u) != 0u);
                        }
                    }
                }
                callUnitVoid858d0(0x034d1dd0u, mqBuf, 2u);
            }

            botw::GuestLocal<PlayerUnit858d0Vec3> rayNormal;
            u8* const rayNormBuf = reinterpret_cast<u8*>(rayNormal.ptr());
            callUnitVoid858d0(0x02e382a4u, groundRayBuf, rayNormBuf);
            {
                const f32 nx = readUnitF32858d0(rayNormBuf + 0x00u);
                const f32 nz = readUnitF32858d0(rayNormBuf + 0x08u);
                const f32 lenSq = std::fmaf(nx, nx, nz * nz);
                const f32 horizLen = sqrtOrZero858d0(lenSq, zeroConst, halfConst, threeConst);
                const f32 ny = readUnitF32858d0(rayNormBuf + 0x04u);
                writeUnitRawU32858d0(player + 0x16c0u,
                                     quarterSubAtan2Idx858d0(ny, horizLen, zeroConst));
            }

            f32 fwdX = readUnitF32858d0(player + 0x1570u);
            const f32 fwdY = readUnitF32858d0(player + 0x1580u);
            f32 fwdZ = readUnitF32858d0(player + 0x1590u);
            const f32 fwdNormSq = std::fmaf(fwdZ, fwdZ, std::fmaf(fwdX, fwdX, fwdY * fwdY));
            if (fwdNormSq > zeroConst) {
                const f32 invFwd = invSqrt858d0(fwdNormSq, halfConst, threeConst);
                fwdX *= invFwd;
                fwdZ *= invFwd;
            }
            const f32 rayDot = std::fmaf(readUnitF32858d0(rayNormBuf + 0x00u), fwdX,
                                         readUnitF32858d0(rayNormBuf + 0x08u) * fwdZ);
            const f32 pitchRad =
                callUnitF32858d0(0x04210e90u, rayDot, readUnitF32858d0(rayNormBuf + 0x04u));
            writeUnitF32858d0(player + 0x19e4u, pitchRad * readUnitGuestF32858d0(0x101e739cu));

            if (((readUnitRawU32858d0(player + 0x8d4u) >> 3u) & 1u) == 0u &&
                readUnitS32858d0(player + 0x16d0u) != 1 && readUnitU8858d0(player + 0x437u) == 0u) {
                const s64 absSlopeA =
                    callUnitS64858d0(0x037cd5bcu, 0u, readUnitRawU32858d0(player + 0x16bcu));
                const f32 limitScaled =
                    readUnitGuestF32858d0(0x101e4398u) * readUnitGuestF32858d0(0x101e7320u);
                const u32 limitLo = static_cast<u32>(callUnitU64858d0(0x0421184cu, limitScaled));
                if (absSlopeA < static_cast<s64>(limitLo)) {
                    const s64 absSlopeB =
                        callUnitS64858d0(0x037cd5bcu, 0u, readUnitRawU32858d0(player + 0x16c0u));
                    if (absSlopeB < static_cast<s64>(limitLo)) {
                        callUnitVoid858d0(0x030bb668u, player + 0x898u);
                        writeUnitRawU32858d0(player + 0x8d4u,
                                             readUnitRawU32858d0(player + 0x8d4u) | 0x200u);
                        callUnitVoid858d0(0x030bb69cu, player + 0x898u);
                        if (readUnitGuestU8858d0(0x10463ec4u) != 0u) {
                            botw::GuestLocal<PlayerUnit858d0ShapeQuery> footQuery;
                            u8* const fqBuf = reinterpret_cast<u8*>(footQuery.ptr());
                            botw::GuestLocal<botw::be<u32>> fqType(3u);
                            botw::GuestLocal<botw::be<u32>> fqSubType(15u);
                            callUnitVoid858d0(0x034d1b60u, fqBuf, fqType.ptr(), fqSubType.ptr(), 0u,
                                              0x80u, 0u, unitGuestPtr858d0(kZeroVecAddr858d0),
                                              unitGuestPtr858d0(kEmptySafeStrAddr858d0), 0u,
                                              readUnitGuestF32858d0(0x101e5f94u));
                            u8* const fqFilter = readUnitPtr858d0(fqBuf + 0x04u);
                            enableQueryLayer858d0(fqFilter, 0u);
                            enableQueryLayer858d0(fqFilter, 2u);

                            const u32 pxBits = readUnitRawU32858d0(player + 0x1238u);
                            const u32 pyBits = readUnitRawU32858d0(player + 0x123cu);
                            const u32 pzBits = readUnitRawU32858d0(player + 0x1240u);
                            botw::GuestLocal<PlayerUnit858d0Vec3> fqStart;
                            botw::GuestLocal<PlayerUnit858d0Vec3> fqEnd;
                            u8* const fqStartBuf = reinterpret_cast<u8*>(fqStart.ptr());
                            u8* const fqEndBuf = reinterpret_cast<u8*>(fqEnd.ptr());
                            writeUnitRawU32858d0(fqStartBuf + 0x00u, pxBits);
                            writeUnitRawU32858d0(fqStartBuf + 0x04u, pyBits);
                            writeUnitRawU32858d0(fqStartBuf + 0x08u, pzBits);
                            writeUnitRawU32858d0(fqEndBuf + 0x00u, pxBits);
                            writeUnitRawU32858d0(fqEndBuf + 0x04u, pyBits);
                            writeUnitRawU32858d0(fqEndBuf + 0x08u, pzBits);
                            callUnitVoid858d0(0x034d0170u, fqBuf, fqStartBuf, fqEndBuf);
                            vcallUnitAt858d0<void>(fqBuf, 0x3cu, 0x1cu, 1u);
                            if (readUnitU8858d0(fqBuf + 0x30u) != 0u) {
                                callUnitVoid858d0(0x030bb668u, player + 0x898u);
                                writeUnitRawU32858d0(player + 0x8d4u,
                                                     readUnitRawU32858d0(player + 0x8d4u) &
                                                         ~0x200u);
                                callUnitVoid858d0(0x030bb69cu, player + 0x898u);
                            }
                            callUnitVoid858d0(0x034d1dd0u, fqBuf, 2u);
                        }
                        if (((readUnitRawU32858d0(player + 0x8d4u) >> 9u) & 1u) != 0u) {
                            const u8* const groundPosPtr =
                                callUnitPtr858d0(0x02e382b4u, groundRayBuf);
                            u8* const mgrC3d8 = readUnitGuestPtr858d0(0x1047c3d8u);
                            if (readUnitRawU32858d0(mgrC3d8 + 0xf0u) != 0u) {
                                writeUnitRawU32858d0(player + 0x1d40u,
                                                     readUnitRawU32858d0(groundPosPtr));
                            }
                        }
                    }
                }
            }

            const u8* const hitBody = readUnitPtr858d0(groundRayBuf + 0x94u);
            if (hitBody != nullptr) {
                checkHitBodyTags858d0(player, hitBody);
            }
        } else {
            u8* const contacts = callUnitPtr858d0(0x0344e750u, ctrl);
            if (contacts != nullptr) {
                botw::GuestLocal<PlayerUnit858d0ContactIter> beginIt;
                botw::GuestLocal<PlayerUnit858d0ContactIter> endIt;
                u8* const beginBuf = reinterpret_cast<u8*>(beginIt.ptr());
                u8* const endBuf = reinterpret_cast<u8*>(endIt.ptr());
                callUnitVoid858d0(0x034cefacu, beginBuf, contacts + 0x34u,
                                  readUnitRawU32858d0(contacts + 0x08u));
                callUnitVoid858d0(0x034cf0b4u, endBuf, contacts + 0x34u,
                                  readUnitRawU32858d0(contacts + 0x08u), 1u);
                while (readUnitPtr858d0(beginBuf + 0x00u) != readUnitPtr858d0(endBuf + 0x00u)) {
                    const u8* const entry = readUnitPtr858d0(readUnitPtr858d0(beginBuf + 0x00u));
                    const u8* const contactBody = readUnitPtr858d0(entry + 0x04u);
                    if (contactBody != nullptr) {
                        checkHitBodyTags858d0(player, contactBody);
                    }
                    advanceContactIter858d0(beginBuf);
                }
            }
        }

        if (((readUnitRawU32858d0(player + 0x8e0u) >> 17u) & 1u) == 0u &&
            vcallUnitAt858d0<s32>(player, 0xe8u, 0x5e4u) == 0 &&
            (readUnitU8858d0(groundRayBuf + 0x20u) == 0u ||
             readUnitF32858d0(player + 0x123cu) - rayHitY > readUnitGuestF32858d0(0x101e7300u)) &&
            !matchesPlayerAsName858d0(player, 0u, 0u, 0x101e73b4u)) {
            bool allowContactCheck = true;
            if (readUnitF32858d0(ctrl + 0x1ccu) > oneConst &&
                readUnitF32858d0(player + 0x1ac4u) > readUnitGuestF32858d0(0x101e7310u)) {
                botw::GuestLocal<botw::be<u32>> fwdAngle;
                callUnitVoid858d0(0x02d5a5d8u, player, fwdAngle.ptr());
                const u32 mask = readUnitGuestU32858d0(kAngleMaskAddr858d0);
                botw::GuestLocal<botw::be<u32>> deltaAngle(
                    (readUnitRawU32858d0(player + 0x16a0u) - static_cast<u32>(*fwdAngle.ptr())) &
                    mask);
                botw::GuestLocal<botw::be<u32>> maxAngle(mask & 0x20000000u);
                if (callUnitS32858d0(0x02d69d4cu, player, deltaAngle.ptr(), maxAngle.ptr()) == 0) {
                    allowContactCheck = false;
                }
            }

            if (allowContactCheck) {
                u8* const contacts = callUnitPtr858d0(0x0344e750u, ctrl);
                if (contacts != nullptr) {
                    botw::GuestLocal<PlayerUnit858d0Vec3> moveDir;
                    u8* const moveDirBuf = reinterpret_cast<u8*>(moveDir.ptr());
                    writeUnitRawU32858d0(moveDirBuf + 0x00u,
                                         readUnitGuestU32858d0(kZeroVecAddr858d0));
                    writeUnitRawU32858d0(moveDirBuf + 0x04u,
                                         readUnitGuestU32858d0(kZeroVecAddr858d0 + 0x04u));
                    writeUnitRawU32858d0(moveDirBuf + 0x08u,
                                         readUnitGuestU32858d0(kZeroVecAddr858d0 + 0x08u));
                    callUnitVoid858d0(0x037ce3bcu, moveDirBuf, player + 0x1694u, oneConst);

                    botw::GuestLocal<PlayerUnit858d0ContactIter> outerIt;
                    botw::GuestLocal<PlayerUnit858d0ContactIter> outerEnd;
                    u8* const outerItBuf = reinterpret_cast<u8*>(outerIt.ptr());
                    u8* const outerEndBuf = reinterpret_cast<u8*>(outerEnd.ptr());
                    callUnitVoid858d0(0x034cefacu, outerItBuf, contacts + 0x34u,
                                      readUnitRawU32858d0(contacts + 0x08u));
                    callUnitVoid858d0(0x034cf0b4u, outerEndBuf, contacts + 0x34u,
                                      readUnitRawU32858d0(contacts + 0x08u), 1u);

                    const f32 negOneConst = readUnitGuestF32858d0(0x101e732cu);
                    const f32 distMinConst = readUnitGuestF32858d0(0x101e4280u);
                    const f32 dotThreshConst = readUnitGuestF32858d0(0x101e73a0u);
                    const f32 stepRadiusConst = readUnitGuestF32858d0(0x101e72dcu);
                    const f32 speedThreshConst = readUnitGuestF32858d0(0x101e731cu);
                    const f32 velThreshConst = readUnitGuestF32858d0(0x101e7308u);

                    bool foundBlock = false;
                    while (readUnitPtr858d0(outerItBuf + 0x00u) !=
                           readUnitPtr858d0(outerEndBuf + 0x00u)) {
                        if (foundBlock) {
                            break;
                        }
                        const u8* const entry =
                            readUnitPtr858d0(readUnitPtr858d0(outerItBuf + 0x00u));
                        u8* const body = readUnitPtr858d0(entry + 0x04u);
                        if (body == nullptr || !isContactLayerMatch858d0(body)) {
                            advanceContactIter858d0(outerItBuf);
                            continue;
                        }

                        botw::GuestLocal<PlayerUnit858d0Vec3> contactPos;
                        u8* const cPosBuf = reinterpret_cast<u8*>(contactPos.ptr());
                        callUnitVoid858d0(0x034cf17cu, outerItBuf, cPosBuf, 0u);

                        const f32 dx =
                            readUnitF32858d0(cPosBuf + 0x00u) - readUnitF32858d0(player + 0x1238u);
                        const f32 dz =
                            readUnitF32858d0(cPosBuf + 0x08u) - readUnitF32858d0(player + 0x1240u);
                        const f32 distSq = std::fmaf(dx, dx, dz * dz);
                        if (!(sqrtOrZero858d0(distSq, zeroConst, halfConst, threeConst) >
                              distMinConst)) {
                            advanceContactIter858d0(outerItBuf);
                            continue;
                        }

                        callUnitVoid858d0(0x030bb668u, player + 0x858u);
                        writeUnitRawU32858d0(player + 0x894u,
                                             readUnitRawU32858d0(player + 0x894u) | 0x20000u);
                        callUnitVoid858d0(0x030bb69cu, player + 0x858u);

                        f32 nx = dx;
                        f32 ny = zeroConst;
                        f32 nz = dz;
                        const f32 normSq1 = std::fmaf(dx, dx, dz * dz);
                        if (normSq1 > zeroConst) {
                            const f32 inv1 = invSqrt858d0(normSq1, halfConst, threeConst);
                            nx = dx * inv1;
                            ny = zeroConst * inv1;
                            nz = dz * inv1;
                        }
                        const f32 dirDotXY = (nx * readUnitF32858d0(moveDirBuf + 0x00u)) +
                                             (ny * readUnitF32858d0(moveDirBuf + 0x04u));
                        const f32 dirDot =
                            std::fmaf(nz, readUnitF32858d0(moveDirBuf + 0x08u), dirDotXY);
                        if (!(dirDot < zeroConst) &&
                            !(readUnitF32858d0(player + 0x1ae4u) < speedThreshConst)) {
                            advanceContactIter858d0(outerItBuf);
                            continue;
                        }

                        callUnitVoid858d0(0x030bb668u, player + 0x858u);
                        writeUnitRawU32858d0(player + 0x894u,
                                             readUnitRawU32858d0(player + 0x894u) | 0x10000u);
                        callUnitVoid858d0(0x030bb69cu, player + 0x858u);

                        botw::GuestLocal<PlayerUnit858d0Vec3> velVec;
                        u8* const velBuf = reinterpret_cast<u8*>(velVec.ptr());
                        callUnitVoid858d0(0x0344a538u, ctrl, velBuf);
                        const f32 vx = readUnitF32858d0(velBuf + 0x00u);
                        const f32 vz = readUnitF32858d0(velBuf + 0x08u);
                        const f32 velLenSq = std::fmaf(vx, vx, vz * vz);
                        if (sqrtOrZero858d0(velLenSq, zeroConst, halfConst, threeConst) <
                            velThreshConst) {
                            writeUnitF32858d0(player + 0x1b94u, -nx);
                            writeUnitF32858d0(player + 0x1b98u, -ny);
                            writeUnitF32858d0(player + 0x1b9cu, -nz);
                        } else {
                            writeUnitRawU32858d0(player + 0x1b94u,
                                                 readUnitGuestU32858d0(kZeroVecAddr858d0));
                            writeUnitRawU32858d0(player + 0x1b98u,
                                                 readUnitGuestU32858d0(kZeroVecAddr858d0 + 0x04u));
                            writeUnitRawU32858d0(player + 0x1b9cu,
                                                 readUnitGuestU32858d0(kZeroVecAddr858d0 + 0x08u));
                        }

                        botw::GuestLocal<PlayerUnit858d0ContactIter> innerIt;
                        botw::GuestLocal<PlayerUnit858d0ContactIter> innerEnd;
                        u8* const innerItBuf = reinterpret_cast<u8*>(innerIt.ptr());
                        u8* const innerEndBuf = reinterpret_cast<u8*>(innerEnd.ptr());
                        callUnitVoid858d0(0x034cefacu, innerItBuf, contacts + 0x34u,
                                          readUnitRawU32858d0(contacts + 0x08u));
                        callUnitVoid858d0(0x034cf0b4u, innerEndBuf, contacts + 0x34u,
                                          readUnitRawU32858d0(contacts + 0x08u), 1u);

                        while (readUnitPtr858d0(innerItBuf + 0x00u) !=
                               readUnitPtr858d0(innerEndBuf + 0x00u)) {
                            const u8* const entry2 =
                                readUnitPtr858d0(readUnitPtr858d0(innerItBuf + 0x00u));
                            u8* const body2 = readUnitPtr858d0(entry2 + 0x04u);
                            if (body2 == nullptr || !isContactLayerMatch858d0(body2)) {
                                advanceContactIter858d0(innerItBuf);
                                continue;
                            }

                            botw::GuestLocal<PlayerUnit858d0Vec3> contactPos2;
                            u8* const cPos2Buf = reinterpret_cast<u8*>(contactPos2.ptr());
                            callUnitVoid858d0(0x034cf17cu, innerItBuf, cPos2Buf, 0u);

                            const f32 dx2 = readUnitF32858d0(cPos2Buf + 0x00u) -
                                            readUnitF32858d0(player + 0x1238u);
                            const f32 dz2 = readUnitF32858d0(cPos2Buf + 0x08u) -
                                            readUnitF32858d0(player + 0x1240u);
                            const f32 distSq2 = std::fmaf(dx2, dx2, dz2 * dz2);
                            if (!(sqrtOrZero858d0(distSq2, zeroConst, halfConst, threeConst) >
                                  distMinConst)) {
                                advanceContactIter858d0(innerItBuf);
                                continue;
                            }

                            const f32 dx2b = readUnitF32858d0(cPos2Buf + 0x00u) -
                                             readUnitF32858d0(player + 0x1238u);
                            const f32 dz2b = readUnitF32858d0(cPos2Buf + 0x08u) -
                                             readUnitF32858d0(player + 0x1240u);
                            f32 nx2 = dx2b;
                            f32 ny2 = zeroConst;
                            f32 nz2 = dz2b;
                            const f32 normSq2 = std::fmaf(dx2b, dx2b, dz2b * dz2b);
                            if (normSq2 > zeroConst) {
                                const f32 inv2 = invSqrt858d0(normSq2, halfConst, threeConst);
                                nx2 = dx2b * inv2;
                                ny2 = zeroConst * inv2;
                                nz2 = dz2b * inv2;
                            }

                            const f32 pairDot = std::fmaf(nz, nz2, (nx * nx2) + (ny * ny2));
                            if (!(pairDot < dotThreshConst)) {
                                advanceContactIter858d0(innerItBuf);
                                continue;
                            }

                            f32 sumX = nx + nx2;
                            f32 sumY = ny + ny2;
                            f32 sumZ = nz + nz2;
                            const f32 sumLenSq =
                                std::fmaf(sumZ, sumZ, std::fmaf(sumX, sumX, sumY * sumY));
                            if (sumLenSq > zeroConst) {
                                const f32 invS = invSqrt858d0(sumLenSq, halfConst, threeConst);
                                sumX *= invS;
                                sumY *= invS;
                                sumZ *= invS;
                            }
                            const f32 offX = (sumX * negOneConst) * stepRadiusConst;
                            const f32 offY = (sumY * negOneConst) * stepRadiusConst;
                            const f32 offZ = (-sumZ) * stepRadiusConst;
                            const f32 outX = readUnitF32858d0(player + 0x1238u) + offX;
                            const f32 outY = readUnitF32858d0(player + 0x123cu) + offY;
                            const f32 outZ = readUnitF32858d0(player + 0x1240u) + offZ;

                            botw::GuestLocal<PlayerUnit858d0Vec3> probeStart;
                            botw::GuestLocal<PlayerUnit858d0Vec3> probeEnd;
                            u8* const probeStartBuf = reinterpret_cast<u8*>(probeStart.ptr());
                            u8* const probeEndBuf = reinterpret_cast<u8*>(probeEnd.ptr());
                            writeUnitF32858d0(probeStartBuf + 0x00u, outX);
                            writeUnitF32858d0(probeStartBuf + 0x04u, outY);
                            writeUnitF32858d0(probeStartBuf + 0x08u, outZ);
                            writeUnitF32858d0(probeEndBuf + 0x00u, outX);
                            writeUnitF32858d0(probeEndBuf + 0x04u, outY);
                            writeUnitF32858d0(probeEndBuf + 0x08u, outZ);
                            botw::GuestLocal<botw::be<u32>> probeLayer(0u);

                            if (callUnitS32858d0(0x02d81938u, player, probeStartBuf, probeEndBuf,
                                                 probeLayer.ptr(), 0u, 0u, 0u,
                                                 stepRadiusConst) != 0) {
                                callUnitVoid858d0(0x030bb668u, player + 0x858u);
                                writeUnitRawU32858d0(player + 0x894u,
                                                     readUnitRawU32858d0(player + 0x894u) &
                                                         ~0x10000u);
                                callUnitVoid858d0(0x030bb69cu, player + 0x858u);
                                callUnitVoid858d0(0x030bb668u, player + 0x858u);
                                writeUnitRawU32858d0(player + 0x894u,
                                                     readUnitRawU32858d0(player + 0x894u) &
                                                         ~0x20000u);
                                callUnitVoid858d0(0x030bb69cu, player + 0x858u);
                                break;
                            }
                            foundBlock = true;
                            advanceContactIter858d0(innerItBuf);
                        }

                        advanceContactIter858d0(outerItBuf);
                    }
                }
            }
        }

        if (callUnitS32858d0(0x02d33c5cu, player) != 0 &&
            vcallUnitAt858d0<s32>(player, 0xe8u, 0x614u) == 0) {
            u8* const rideObj = vcallUnitAt858d0<u8*>(player, 0xe8u, 0x83cu);
            u8* const rideSub = readUnitPtr858d0(rideObj + 0x6cu);
            if (rideSub != nullptr) {
                const u8* const rideMatPtr = callUnitPtr858d0(0x03360994u, rideSub);
                if (rideMatPtr != nullptr) {
                    writeUnitRawU32858d0(player + 0x16d4u, readUnitRawU32858d0(rideMatPtr) & 0x3fu);
                }
            }
        }

        if (callUnitS32858d0(0x02da1f18u, player) != 0) {
            writeUnitRawU32858d0(player + 0x8ecu, readUnitRawU32858d0(player + 0x8ecu) | 4u);
        }

        callUnitVoid858d0(0x02e37ea8u, groundRayBuf, 2u);
    }

    s32 isGroundedAfter = 0;
    if ((readUnitRawU32858d0(player + 0x8ecu) & 1u) != 0u) {
        u8* const afterReset = callUnitPtr858d0(0x02d85874u, player);
        isGroundedAfter = callUnitS32858d0(0x02d82148u, afterReset);
    } else {
        writeUnitRawU32858d0(player + 0x16bcu, 0u);
        writeUnitRawU32858d0(player + 0x16c0u, 0u);
        isGroundedAfter = callUnitS32858d0(0x02d82148u, player);
    }

    if (isGroundedAfter != 0) {
        return;
    }
    if ((readUnitRawU32858d0(player + 0x8f0u) & 1u) == 0u) {
        return;
    }
    const u32 flags8e0 = readUnitRawU32858d0(player + 0x8e0u);
    if (((flags8e0 >> 17u) & 1u) != 0u || ((flags8e0 >> 23u) & 1u) != 0u) {
        return;
    }
    if (vcallUnitAt858d0<s32>(player, 0xe8u, 0x5d4u) != 0) {
        return;
    }
    if (((readUnitRawU32858d0(player + 0x8dcu) >> 3u) & 1u) != 0u) {
        return;
    }
    if (((readUnitRawU32858d0(player + 0x8d4u) >> 13u) & 1u) != 0u) {
        return;
    }

    f32 horizSpeed = readUnitF32858d0(player + 0x1ad4u) / readUnitGuestF32858d0(0x101e73a4u);
    if (((readUnitRawU32858d0(player + 0x8e8u) >> 3u) & 1u) != 0u) {
        const f32 vx = readUnitF32858d0(player + 0x25cu);
        const f32 vz = readUnitF32858d0(player + 0x264u);
        const f32 velSq = std::fmaf(vx, vx, vz * vz);
        horizSpeed = sqrtOrZero858d0(velSq, zeroConst, halfConst, threeConst);
    }

    if (horizSpeed > readUnitF32858d0(player + 0x1ae4u)) {
        writeUnitF32858d0(player + 0x1ae4u, horizSpeed);
        writeUnitF32858d0(player + 0x1ae8u, horizSpeed);
        if (horizSpeed > zeroConst) {
            const f32 vx = readUnitF32858d0(player + 0x25cu);
            const f32 vz = readUnitF32858d0(player + 0x264u);
            writeUnitRawU32858d0(player + 0x1694u, atan2Idx858d0(vx, vz, zeroConst));
        }
    }
}

BOTW_EXPORT(0x02d858d0, &updatePlayerGroundAndSlopeState_02d858d0);

} // namespace uking::player
