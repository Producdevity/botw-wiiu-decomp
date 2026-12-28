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
#include <limits>
#include <type_traits>
#include <utility>

namespace uking::player {

namespace {

[[maybe_unused]] constexpr u32 kPlayerUnitSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kPlayerUnitNullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kPlayerUnitOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kPlayerUnitWorldTimerMgrAddr = 0x1047c258u;
[[maybe_unused]] constexpr u32 kPlayerUnitCoreSlotTableAddr = 0x1054aba0u;
[[maybe_unused]] constexpr u32 kPlayerUnitTargetMgrAddr = 0x1046ce48u;
[[maybe_unused]] constexpr u32 kPlayerUnitActorRttiGuardAddr = 0x10485cd8u;
[[maybe_unused]] constexpr u32 kPlayerUnitActorRttiSlotAddr = 0x10485cdcu;
[[maybe_unused]] constexpr u32 kPlayerUnitActorRttiVtableAddr = 0x101e4e08u;
[[maybe_unused]] constexpr u32 kPlayerUnitUpVecAddr = 0x10549de8u;
[[maybe_unused]] constexpr u32 kPlayerUnitSafeStringMaxBytes = 0x80001u;

struct PlayerUnit02d770c4SafeString {
    botw::be<u32> mData{};
    botw::be<u32> mVtable{};
};
BOTW_CHECK_SIZE(PlayerUnit02d770c4SafeString, 0x08);
BOTW_CHECK_OFFSET(PlayerUnit02d770c4SafeString, mVtable, 0x04);

struct PlayerUnit02d770c4LinkRef {
    u8 mAcquired{};
    BOTW_PAD(0x01, 0x03);
    botw::be<u32> mActor{};
    u8 mFlag{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(PlayerUnit02d770c4LinkRef, 0x0c);
BOTW_CHECK_OFFSET(PlayerUnit02d770c4LinkRef, mActor, 0x04);
BOTW_CHECK_OFFSET(PlayerUnit02d770c4LinkRef, mFlag, 0x08);

struct PlayerUnit02d770c4Vec3Bits {
    botw::be<u32> x{};
    botw::be<u32> y{};
    botw::be<u32> z{};
};
BOTW_CHECK_SIZE(PlayerUnit02d770c4Vec3Bits, 0x0c);

struct PlayerUnit02d770c4Mat34Bits {
    std::array<botw::be<u32>, 12> mWords{};
};
BOTW_CHECK_SIZE(PlayerUnit02d770c4Mat34Bits, 0x30);

inline u8 readUnitU8(const u8* ptr) { return *ptr; }

inline u32 readUnitRawU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readUnitS32(const u8* ptr) {
    botw::be<s32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<s32>(val);
}

inline f32 readUnitF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readUnitPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
#if BOTW_GUEST_LAYOUT
    return val.get();
#else
    return val;
#endif
}

inline void writeUnitU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeUnitRawU32(u8* ptr, u32 val) {
    const botw::be<u32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writeUnitS32(u8* ptr, s32 val) {
    const botw::be<s32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writeUnitF32(u8* ptr, f32 val) {
    const botw::be<f32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline u8 readUnitGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readUnitGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readUnitGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline f64 readUnitGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

inline void writeUnitGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8* unitGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readUnitGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = readUnitGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u32 callUnitU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline s32 callUnitS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> inline f32 callUnitF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline u8* callUnitPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callUnitVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename R, typename... Args>
inline R vcallUnitAt(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtable = readUnitRawU32(obj + vptrOffset);
    const u32 fnAddr = readUnitGuestU32(vtable + slotOffset);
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

inline u8* acquireActorRttiSlot() {
    if (readUnitGuestU32(kPlayerUnitActorRttiGuardAddr) == 0u) {
        writeUnitGuestU32(kPlayerUnitActorRttiGuardAddr, 1u);
        writeUnitGuestU32(kPlayerUnitActorRttiSlotAddr, kPlayerUnitActorRttiVtableAddr);
    }
    return unitGuestPtr(kPlayerUnitActorRttiSlotAddr);
}

inline bool safeStringsEqualUnit(const u8* lhs, const u8* rhs) {
#if BOTW_GUEST_LAYOUT
    vcallUnitAt<void>(lhs, 0x04u, 0x1cu);
    vcallUnitAt<void>(lhs, 0x04u, 0x1cu);
    const u32 lhsRaw = readUnitRawU32(lhs);
    vcallUnitAt<void>(rhs, 0x04u, 0x1cu);
    const u32 rhsRaw = readUnitRawU32(rhs);
    if (lhsRaw == rhsRaw) {
        return true;
    }
    const u8 nul = readUnitGuestU8(kPlayerUnitNullCharAddr);
    const u8* lhsBytes = readUnitPtr(lhs);
    const u8* rhsBytes = readUnitPtr(rhs);
    for (u32 i = 0u; i < kPlayerUnitSafeStringMaxBytes; ++i) {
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

inline bool safeStringEqualsLiteralUnit(const u8* lhs, u32 literalAddr) {
    botw::GuestLocal<PlayerUnit02d770c4SafeString> literal;
    literal->mData = literalAddr;
    literal->mVtable = kPlayerUnitSafeStringVtable;
    return safeStringsEqualUnit(lhs, reinterpret_cast<const u8*>(literal.ptr()));
}

inline bool safeStringEqualsRawPtrUnit(const u8* lhs, const u8* rhs) {
    return safeStringsEqualUnit(lhs, rhs);
}

inline bool resolvePlayerActorHandle(const u8* linkSpec, u8* outHandle) {
    writeUnitRawU32(outHandle + 0x04u, 0u);
    writeUnitU8(outHandle + 0x00u, 0u);
    writeUnitU8(outHandle + 0x08u, 0u);
    if (readUnitS32(linkSpec + 0x04u) == -1) {
        return callUnitPtr(0x031f9dc0u, outHandle, nullptr) != nullptr;
    }
    u8* const mgr = readUnitPtr(linkSpec + 0x00u);
    u8* const lock = callUnitPtr(0x0378d87cu, mgr);
    u8* actor = callUnitPtr(0x0378d8dcu, mgr, readUnitRawU32(linkSpec + 0x04u),
                            static_cast<u32>(readUnitU8(linkSpec + 0x08u)));
    bool acquired = false;
    if (actor != nullptr) {
        u8* const rtti = acquireActorRttiSlot();
        if (vcallUnitAt<s32>(actor, 0xe8u, 0x0cu, rtti) == 0) {
            actor = nullptr;
        }
        acquired = callUnitPtr(0x031f9dc0u, outHandle, actor) != nullptr;
    }
    if (lock != nullptr) {
        callUnitVoid(0x030bb69cu, lock);
    }
    return acquired;
}

inline u8* readPlayerParamEntry(const u8* player, u32 index) {
    const u8* const container = readUnitPtr(readUnitPtr(player + 0x39cu) + 0x78u);
    u8* slot = readUnitPtr(container + 0x244u);
    if (index < readUnitRawU32(container + 0x240u)) {
        slot += index * 4u;
    }
    return readUnitPtr(slot);
}

inline f32 invSqrtPlayerUnit(f32 value, f32 halfConst, f32 threeConst) {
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

inline f32 readPlayerFrameDelta() {
    u8* const worldMgr = readUnitGuestPtr(kPlayerUnitWorldTimerMgrAddr);
    const u32 coreId = callUnitU32(kPlayerUnitOSGetCoreIdAddr);
    const u32 slotIdx = readUnitGuestU32(kPlayerUnitCoreSlotTableAddr + coreId * 4u);
    const u32 slotOffset = 0xc0u + (slotIdx < 3u ? slotIdx * 4u : 0u);
    u8* const dtEntry = readUnitPtr(worldMgr + slotOffset);
    return readUnitF32(dtEntry);
}

inline s32 floatToS32PlayerUnit(f32 value) {
    if (value >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    if (!(value > -2147483648.0f)) {
        return std::numeric_limits<s32>::min();
    }
    return static_cast<s32>(value);
}

inline u32 floatToU32WrapPlayerUnit(f32 value, f32 bias) {
    if (value < bias) {
        return static_cast<u32>(floatToS32PlayerUnit(value));
    }
    return static_cast<u32>(floatToS32PlayerUnit(value - bias)) + 0x80000000u;
}

inline void releasePlayerEffectHandle(u8* slot, u32 tagAddr, bool useSimpleDestroy) {
    u8* const node = readUnitPtr(slot);
    if (node == nullptr || readUnitRawU32(node + 0x0cu) != readUnitRawU32(slot + 0x04u)) {
        return;
    }
    u8* const ctx = readUnitPtr(node + 0x10u);
    u8* const tagPtr = unitGuestPtr(tagAddr);
    callUnitVoid(0x03b9f470u, ctx, tagPtr, readUnitRawU32(readUnitPtr(node + 0x14u)));
    u8* const nodeAfter = readUnitPtr(slot);
    callUnitVoid(0x03ba12a8u, ctx, nodeAfter, tagPtr,
                 readUnitRawU32(readUnitPtr(nodeAfter + 0x14u)));
    if (useSimpleDestroy) {
        callUnitVoid(0x03b95524u, readUnitPtr(slot));
    } else {
        callUnitVoid(0x03b95ad8u, readUnitPtr(slot), 0xffffffffu);
    }
}

inline void cancelPlayerActionAndNotify(u8* player, u32 stopBitsA, u32 stopBitsB) {
    writeUnitU8(player + 0xdc8u, 0u);
    writeUnitRawU32(player + 0x848u, readUnitRawU32(player + 0x848u) | 0x100u);
    callUnitVoid(0x030734d8u, 1u);
    writeUnitRawU32(player + 0x179cu, stopBitsA);
    writeUnitRawU32(player + 0x17a4u, stopBitsB);
    writeUnitRawU32(player + 0x17a0u, stopBitsA);

    botw::GuestLocal<PlayerUnit02d770c4LinkRef> targetHandle;
    resolvePlayerActorHandle(player + 0xdccu, reinterpret_cast<u8*>(targetHandle.ptr()));

    botw::GuestLocal<botw::be<u32>> msgId(0x080000c5u);
    u8* const targetInfo = callUnitPtr(0x030e0414u, targetHandle.ptr());
    callUnitVoid(0x03799f3cu, player, targetInfo, msgId.ptr(), 0u, 1u);
    writeUnitRawU32(player + 0x848u, readUnitRawU32(player + 0x848u) | 0x8000u);
    callUnitVoid(0x031f9d70u, targetHandle.ptr(), 2u);
}

inline void setPlayerWorldTimeScales(f32 scale0, f32 scale1, f32 scale2) {
    u8* const mgr = readUnitGuestPtr(kPlayerUnitWorldTimerMgrAddr);
    callUnitVoid(0x03792f28u, mgr, 0u, scale0);
    callUnitVoid(0x03792f28u, mgr, 1u, scale1);
    callUnitVoid(0x03792f28u, mgr, 2u, scale2);
    callUnitVoid(0x03072950u);
}

inline bool orientDirAndApplyMatrix(u8* matBuf, u8* originBuf, u8* dirBuf, f32 lenSqXZ,
                                    f32 zeroConst, f32 halfConst, f32 threeConst) {
    const f32 lenCheck = (lenSqXZ > zeroConst)
                             ? (invSqrtPlayerUnit(lenSqXZ, halfConst, threeConst) * lenSqXZ)
                             : (zeroConst * lenSqXZ);
    if (!(lenCheck > zeroConst)) {
        return false;
    }

    const f32 dirX = readUnitF32(dirBuf + 0x00u);
    const f32 dirY = readUnitF32(dirBuf + 0x04u);
    const f32 dirZ = readUnitF32(dirBuf + 0x08u);
    const f32 normSq = std::fmaf(dirZ, dirZ, std::fmaf(dirX, dirX, dirY * dirY));
    if (normSq > zeroConst) {
        const f32 invNorm = invSqrtPlayerUnit(normSq, halfConst, threeConst);
        writeUnitF32(dirBuf + 0x08u, dirZ * invNorm);
        writeUnitF32(dirBuf + 0x00u, dirX * invNorm);
        writeUnitF32(dirBuf + 0x04u, dirY * invNorm);
    }

    callUnitVoid(0x037d02b4u, matBuf, dirBuf, unitGuestPtr(kPlayerUnitUpVecAddr), originBuf, 0u);
    return true;
}

inline bool matchesPlayerAsName(const u8* player, u32 layer, u32 slot, u32 literalAddr) {
    const u8* const curAs = callUnitPtr(0x0370e458u, readUnitPtr(player + 0x394u), layer, slot);
    return safeStringEqualsLiteralUnit(curAs, literalAddr);
}

inline bool isPlayerTargetBlockFlagSet(const u8* player) {
    return callUnitS32(0x02d8a680u, player) != 0 || vcallUnitAt<s32>(player, 0xe8u, 0x614u) != 0 ||
           callUnitS32(0x02d7e714u, player) != 0 || vcallUnitAt<s32>(player, 0xe8u, 0x5e4u) != 0 ||
           vcallUnitAt<s32>(player, 0xe8u, 0x5d4u) != 0 ||
           vcallUnitAt<s32>(player, 0xe8u, 0x58cu) != 0 ||
           ((readUnitRawU32(player + 0x8dcu) >> 5u) & 1u) != 0u;
}

} // namespace

void updatePlayerTargetAndItemState_02d6cb54(u8* player) {
    const u32 flags850 = readUnitRawU32(player + 0x850u);
    if ((flags850 & 0x20u) != 0u) {
        return;
    }

    writeUnitRawU32(player + 0x854u, readUnitRawU32(player + 0x854u));
    writeUnitRawU32(player + 0x850u, flags850 | 0x20u);

    if (readUnitS32(player + 0x16dcu) == 0x17) {
        callUnitVoid(0x0359baa8u, player, unitGuestPtr(0x101e596cu), 0u);
    }

    botw::GuestLocal<PlayerUnit02d770c4LinkRef> linkSpec;
    callUnitVoid(0x0378dca0u, linkSpec.ptr());
    u8* const targetMgr = readUnitGuestPtr(kPlayerUnitTargetMgrAddr);
    callUnitVoid(0x03172c48u, targetMgr, linkSpec.ptr());

    botw::GuestLocal<PlayerUnit02d770c4LinkRef> targetHandle;
    resolvePlayerActorHandle(reinterpret_cast<const u8*>(linkSpec.ptr()),
                             reinterpret_cast<u8*>(targetHandle.ptr()));

    u8* const initialInfo = callUnitPtr(0x030e0578u, targetHandle.ptr());
    if (callUnitS32(0x02b786a8u, initialInfo) == 0) {
        callUnitVoid(0x031729e8u, readUnitGuestPtr(kPlayerUnitTargetMgrAddr), nullptr);
        writeUnitRawU32(player + 0x844u, readUnitRawU32(player + 0x844u) | 2u);
        callUnitVoid(0x031f9d70u, targetHandle.ptr(), 2u);
        callUnitVoid(0x0378da14u, linkSpec.ptr());
        return;
    }

    botw::GuestLocal<PlayerUnit02d770c4LinkRef> checkHandle;
    resolvePlayerActorHandle(reinterpret_cast<const u8*>(linkSpec.ptr()),
                             reinterpret_cast<u8*>(checkHandle.ptr()));

    bool hasValidTarget = false;
    if (callUnitS32(0x033976b4u, linkSpec.ptr()) != 0) {
        const u32 subState = callUnitU32(0x024b3850u, targetHandle.ptr());
        if (callUnitS32(0x02da2328u, player) == 0 && subState < 3u) {
            hasValidTarget = true;
            writeUnitU8(player + 0x2174u, 1u);
            callUnitVoid(0x031729e8u, readUnitGuestPtr(kPlayerUnitTargetMgrAddr), player + 0x2174u);
            u8* const info = callUnitPtr(0x030e0578u, targetHandle.ptr());
            if (callUnitS32(0x02e1d56cu, info, 0u) != 0) {
                u8* const itemPtr = callUnitPtr(0x02d36df4u, targetHandle.ptr());
                callUnitVoid(0x02d6ca90u, player, itemPtr, linkSpec.ptr(), 1u, 0u);
                const u8* const runeThree = callUnitPtr(0x02d331b4u, player, 3u);
                if (!safeStringEqualsRawPtrUnit(player + 0x91cu, runeThree)) {
                    const u8* const runeSix = callUnitPtr(0x02d331b4u, player, 6u);
                    if (!safeStringEqualsRawPtrUnit(player + 0x91cu, runeSix) &&
                        !matchesPlayerAsName(player, 1u, 1u, 0x101e50a8u) &&
                        !matchesPlayerAsName(player, 1u, 1u, 0x101e51a0u) &&
                        !matchesPlayerAsName(player, 1u, 1u, 0x101e51acu) &&
                        vcallUnitAt<s32>(player, 0xe8u, 0x5e4u) == 0 &&
                        vcallUnitAt<s32>(player, 0xe8u, 0x5d4u) == 0 &&
                        vcallUnitAt<s32>(player, 0xe8u, 0x614u) == 0 &&
                        ((readUnitRawU32(player + 0x8dcu) >> 5u) & 1u) == 0u) {
                        callUnitVoid(0x02d9b938u, player, 1u);
                    }
                }
            }
        } else if (callUnitS32(0x02d955e8u, player) == 0 && subState == 4u) {
            hasValidTarget = true;
            writeUnitU8(player + 0x2174u, 1u);
            callUnitVoid(0x031729e8u, readUnitGuestPtr(kPlayerUnitTargetMgrAddr), player + 0x2174u);
            u8* const info = callUnitPtr(0x030e0578u, targetHandle.ptr());
            if (callUnitS32(0x02e1d56cu, info, 0u) != 0) {
                u8* const itemPtr = callUnitPtr(0x02d36df4u, targetHandle.ptr());
                callUnitVoid(0x02d6ca90u, player, itemPtr, linkSpec.ptr(), 1u, 0u);
                const u8* const runeOne = callUnitPtr(0x02d331b4u, player, 1u);
                if (safeStringEqualsRawPtrUnit(player + 0x91cu, runeOne) &&
                    readUnitS32(player + 0x914u) == 0) {
                    callUnitVoid(0x02d98a3cu, player);
                }
            }
        } else if (callUnitS32(0x02d89c14u, player) == 0 && subState == 3u) {
            hasValidTarget = true;
            writeUnitU8(player + 0x2174u, 1u);
            callUnitVoid(0x031729e8u, readUnitGuestPtr(kPlayerUnitTargetMgrAddr), player + 0x2174u);
            u8* const info = callUnitPtr(0x030e0578u, targetHandle.ptr());
            if (callUnitS32(0x02e1d56cu, info, 0u) != 0) {
                u8* const itemPtr = callUnitPtr(0x02d36df4u, targetHandle.ptr());
                callUnitVoid(0x02d6ca90u, player, itemPtr, linkSpec.ptr(), 1u, 0u);
            }
        } else {
            writeUnitU8(player + 0x2174u, 0u);
            callUnitVoid(0x031729e8u, readUnitGuestPtr(kPlayerUnitTargetMgrAddr), player + 0x2174u);
        }
    } else {
        botw::GuestLocal<PlayerUnit02d770c4LinkRef> altHandle;
        resolvePlayerActorHandle(reinterpret_cast<const u8*>(linkSpec.ptr()),
                                 reinterpret_cast<u8*>(altHandle.ptr()));
        const u8* const altInfo = callUnitPtr(0x030e0578u, altHandle.ptr());
        if (safeStringEqualsLiteralUnit(altInfo, 0x101e5958u) &&
            callUnitS32(0x02d49994u, readUnitGuestPtr(0x10463f38u)) == 0x78) {
            callUnitVoid(0x030731ecu, 0x24u);
        } else {
            callUnitVoid(0x031729e8u, readUnitGuestPtr(kPlayerUnitTargetMgrAddr), nullptr);
        }
        callUnitVoid(0x031f9d70u, altHandle.ptr(), 2u);
    }

    bool handleFinalTarget = false;
    if (((readUnitRawU32(player + 0x83cu) >> 4u) & 1u) != 0u) {
        handleFinalTarget = hasValidTarget;
    } else if (isPlayerTargetBlockFlagSet(player)) {
        handleFinalTarget = hasValidTarget;
    } else {
        const u8* const runeOne = callUnitPtr(0x02d331b4u, player, 1u);
        if (safeStringEqualsRawPtrUnit(player + 0x91cu, runeOne)) {
            handleFinalTarget = hasValidTarget;
        } else {
            const u8* const runeThree = callUnitPtr(0x02d331b4u, player, 3u);
            if (safeStringEqualsRawPtrUnit(player + 0x91cu, runeThree)) {
                handleFinalTarget = hasValidTarget;
            } else if (hasValidTarget) {
                handleFinalTarget = true;
            } else {
                u8* const info = callUnitPtr(0x030e0578u, targetHandle.ptr());
                if (callUnitS32(0x02e1d56cu, info, 0u) != 0) {
                    const u8* const infoCheck = callUnitPtr(0x030e0578u, targetHandle.ptr());
                    if (!safeStringEqualsLiteralUnit(infoCheck, 0x101e5958u) &&
                        !matchesPlayerAsName(player, 1u, 1u, 0x101e597cu)) {
                        if (matchesPlayerAsName(player, 1u, 1u, 0x101e5954u)) {
                            botw::GuestLocal<PlayerUnit02d770c4SafeString> tag;
                            tag->mData = readUnitGuestU32(0x101e4cf0u);
                            tag->mVtable = readUnitGuestU32(0x101e4cf4u);
                            if (callUnitS32(0x0370f324u, readUnitPtr(player + 0x394u), 0u, 0u, 1u,
                                            1u, tag.ptr(), 1u) != 0) {
                                callUnitVoid(0x02d4b3d4u, player, 1u);
                            }
                        }
                        callUnitVoid(0x02d4b14cu, player, unitGuestPtr(0x101e5954u), 0u,
                                     readUnitGuestF32(0x101e5378u));
                    }
                }
            }
        }
    }

    if (handleFinalTarget) {
        u8* const info = callUnitPtr(0x030e0578u, targetHandle.ptr());
        if (callUnitS32(0x02e1d56cu, info, 0u) == 0) {
            writeUnitRawU32(player + 0x844u, readUnitRawU32(player + 0x844u) | 2u);
        }
    }

    callUnitVoid(0x031f9d70u, checkHandle.ptr(), 2u);
    callUnitVoid(0x031f9d70u, targetHandle.ptr(), 2u);
    callUnitVoid(0x0378da14u, linkSpec.ptr());
}

void updatePlayerEquipmentAction_02d743a8(u8* player) {
    writeUnitRawU32(player + 0x83cu, readUnitRawU32(player + 0x83cu) | 0x8000u);
    callUnitVoid(0x02d95728u, player);

    s32 countdown = readUnitS32(player + 0x16fcu);
    if (countdown == 1) {
        u8* const effectName = unitGuestPtr(0x101e5b4cu);
        callUnitVoid(0x031abb78u, player, effectName);
        callUnitVoid(0x0359baa8u, player, effectName, 0u);
        countdown = readUnitS32(player + 0x16fcu);
    } else if (countdown == 2) {
        u8* const effectName = unitGuestPtr(0x101e5b68u);
        callUnitVoid(0x031abb78u, player, effectName);
        callUnitVoid(0x0359baa8u, player, effectName, 0u);
        countdown = readUnitS32(player + 0x16fcu);
    } else if (countdown == 3) {
        u8* const effectName = unitGuestPtr(0x101e5b84u);
        callUnitVoid(0x031abb78u, player, effectName);
        callUnitVoid(0x0359baa8u, player, effectName, 0u);
        countdown = readUnitS32(player + 0x16fcu);
    }
    writeUnitS32(player + 0x16fcu, countdown - 1);

    u8* const equipItem = callUnitPtr(0x02b62bc8u, player);
    if (equipItem != nullptr) {
        if (vcallUnitAt<s32>(equipItem, 0x1cu, 0x44u) != 13) {
            callUnitVoid(0x031abb78u, player, unitGuestPtr(0x101e5bacu));
        }

        botw::GuestLocal<PlayerUnit02d770c4LinkRef> targetHandle;
        const bool linkInvalid = readUnitS32(player + 0x2380u) == -1;
        const bool targetAcquired =
            resolvePlayerActorHandle(player + 0x237cu, reinterpret_cast<u8*>(targetHandle.ptr()));
        if (linkInvalid) {
            callUnitVoid(0x031f9d70u, targetHandle.ptr(), 2u);
        } else if (!targetAcquired ||
                   readUnitRawU32(reinterpret_cast<const u8*>(targetHandle.ptr()) + 0x04u) == 0u ||
                   callUnitS32(0x030e0f04u, targetHandle.ptr()) == 0) {
            callUnitVoid(0x031f9d70u, targetHandle.ptr(), 2u);
        } else {
            botw::GuestLocal<PlayerUnit02d770c4Mat34Bits> matLocal;
            u8* const matBuf = reinterpret_cast<u8*>(matLocal.ptr());
            for (u32 i = 0u; i < 12u; ++i) {
                writeUnitRawU32(matBuf + i * 4u, readUnitRawU32(player + 0x1f8u + i * 4u));
            }

            botw::GuestLocal<PlayerUnit02d770c4Vec3Bits> originLocal;
            u8* const originBuf = reinterpret_cast<u8*>(originLocal.ptr());
            writeUnitRawU32(originBuf + 0x08u, readUnitRawU32(matBuf + 0x2cu));
            writeUnitRawU32(originBuf + 0x00u, readUnitRawU32(matBuf + 0x0cu));
            writeUnitRawU32(originBuf + 0x04u, readUnitRawU32(matBuf + 0x1cu));

            u8* const targetInfo = vcallUnitAt<u8*>(equipItem, 0x1cu, 0x124u);
            const s32 statusB = callUnitS32(0x033969b8u, targetInfo);
            const f32 halfConst = readUnitGuestF32(0x101e5430u);
            const f32 zeroConst = readUnitGuestF32(0x101e5360u);
            const f32 threeConst = readUnitGuestF32(0x101e5434u);

            botw::GuestLocal<PlayerUnit02d770c4Vec3Bits> dirLocal;
            u8* const dirBuf = reinterpret_cast<u8*>(dirLocal.ptr());

            if (statusB != 0) {
                botw::GuestLocal<PlayerUnit02d770c4Mat34Bits> outMtxLocal;
                u8* const outMtx = reinterpret_cast<u8*>(outMtxLocal.ptr());
                if (vcallUnitAt<s32>(equipItem, 0x1cu, 0x11cu, outMtx) != 0) {
                    const f32 dx = readUnitF32(outMtx + 0x0cu) - readUnitF32(originBuf + 0x00u);
                    const f32 dz = readUnitF32(outMtx + 0x2cu) - readUnitF32(originBuf + 0x08u);
                    writeUnitF32(dirBuf + 0x00u, dx);
                    writeUnitF32(dirBuf + 0x04u, zeroConst);
                    writeUnitF32(dirBuf + 0x08u, dz);
                    const f32 lenSqXZ = std::fmaf(dx, dx, dz * dz);
                    orientDirAndApplyMatrix(matBuf, originBuf, dirBuf, lenSqXZ, zeroConst,
                                            halfConst, threeConst);
                }
            } else {
                botw::GuestLocal<PlayerUnit02d770c4LinkRef> subHandle;
                u8* const subLink = vcallUnitAt<u8*>(equipItem, 0x1cu, 0x124u);
                const bool subInvalid = readUnitS32(subLink + 0x04u) == -1;
                const bool subAcquired =
                    resolvePlayerActorHandle(subLink, reinterpret_cast<u8*>(subHandle.ptr()));
                if (subInvalid) {
                    callUnitVoid(0x031f9d70u, subHandle.ptr(), 2u);
                } else {
                    if (subAcquired) {
                        const u8* const profile = callUnitPtr(0x030e04c8u, subHandle.ptr());
                        if (safeStringEqualsLiteralUnit(profile, 0x101e5bbcu)) {
                            const u8* const subMtx = callUnitPtr(0x030e3a9cu, subHandle.ptr());
                            const f32 dx =
                                readUnitF32(subMtx + 0x0cu) - readUnitF32(originBuf + 0x00u);
                            const f32 dz =
                                readUnitF32(subMtx + 0x2cu) - readUnitF32(originBuf + 0x08u);
                            writeUnitF32(dirBuf + 0x00u, dx);
                            writeUnitF32(dirBuf + 0x04u, zeroConst);
                            writeUnitF32(dirBuf + 0x08u, dz);
                        } else if (safeStringEqualsLiteralUnit(profile, 0x101e5b44u)) {
                            bool useCol0 = true;
                            const u8* const nameA = callUnitPtr(0x030e0578u, subHandle.ptr());
                            if (!safeStringEqualsLiteralUnit(nameA, 0x101e5ba0u)) {
                                const u8* const nameB = callUnitPtr(0x030e0578u, subHandle.ptr());
                                if (!safeStringEqualsLiteralUnit(nameB, 0x101e5bc8u)) {
                                    useCol0 = false;
                                }
                            }
                            const u8* const subMtx = callUnitPtr(0x030e3a9cu, subHandle.ptr());
                            f32 vx =
                                useCol0 ? readUnitF32(subMtx + 0x00u) : readUnitF32(subMtx + 0x08u);
                            const f32 vy =
                                useCol0 ? readUnitF32(subMtx + 0x10u) : readUnitF32(subMtx + 0x18u);
                            f32 vz =
                                useCol0 ? readUnitF32(subMtx + 0x20u) : readUnitF32(subMtx + 0x28u);
                            const f32 vecLenSq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
                            if (vecLenSq > zeroConst) {
                                const f32 invVec =
                                    invSqrtPlayerUnit(vecLenSq, halfConst, threeConst);
                                vx *= invVec;
                                vz *= invVec;
                            }
                            writeUnitF32(dirBuf + 0x00u, -vx);
                            writeUnitF32(dirBuf + 0x04u, zeroConst);
                            writeUnitF32(dirBuf + 0x08u, -vz);
                        } else {
                            const u8* const vecPtr = callUnitPtr(0x030e4334u, subHandle.ptr());
                            writeUnitF32(dirBuf + 0x00u, -readUnitF32(vecPtr + 0x00u));
                            writeUnitF32(dirBuf + 0x04u, zeroConst);
                            writeUnitF32(dirBuf + 0x08u, -readUnitF32(vecPtr + 0x08u));
                        }

                        const f32 dirX = readUnitF32(dirBuf + 0x00u);
                        const f32 dirZ = readUnitF32(dirBuf + 0x08u);
                        const f32 lenSqXZ = std::fmaf(dirX, dirX, dirZ * dirZ);
                        orientDirAndApplyMatrix(matBuf, originBuf, dirBuf, lenSqXZ, zeroConst,
                                                halfConst, threeConst);
                    }
                    callUnitVoid(0x031f9d70u, subHandle.ptr(), 2u);
                }
            }

            callUnitVoid(0x030e0e24u, targetHandle.ptr(), matBuf, 0u, 0u, 0u, 0u, 0u, 0xffffffffu);
            callUnitVoid(0x031f9d70u, targetHandle.ptr(), 2u);
        }
    }

    if (readUnitS32(player + 0x16fcu) > 0) {
        releasePlayerEffectHandle(player + 0x1d54u, 0x101e5048u, true);
        callUnitVoid(0x02d64740u, player);
        releasePlayerEffectHandle(player + 0x1d74u, 0x101e5060u, false);
        callUnitVoid(0x02d64810u, player);
    } else {
        releasePlayerEffectHandle(player + 0x1d54u, 0x101e5048u, true);
        const u8* const paramEntryA = readPlayerParamEntry(player, 0x15u);
        const f32 scaledValue = readUnitF32(paramEntryA + 0x6ecu) * readUnitGuestF32(0x101e55f8u);
        writeUnitRawU32(player + 0x1834u, readUnitGuestU32(0x101e5378u));
        writeUnitF32(player + 0x1830u, scaledValue);
        writeUnitF32(player + 0x182cu, scaledValue);
        const u8* const paramEntryB = readPlayerParamEntry(player, 0x15u);
        writeUnitRawU32(player + 0x16fcu, readUnitRawU32(paramEntryB + 0x99cu));
    }
}

void updatePlayerSpecialActionCancel_02d62938(u8* player) {
    writeUnitRawU32(player + 0x848u, readUnitRawU32(player + 0x848u) & ~0x8000u);

    if (((readUnitRawU32(player + 0x850u) & 0x100u) == 0u) ||
        callUnitS32(0x02d628f4u, player) == 0) {
        writeUnitU8(player + 0xdc8u, 0u);
        return;
    }

    if (readUnitU8(player + 0xdc8u) == 0u) {
        return;
    }

    const bool isGroupA = matchesPlayerAsName(player, 0u, 0u, 0x101e56c8u) ||
                          matchesPlayerAsName(player, 0u, 0u, 0x101e56f8u);
    const u32 stopBitsB = readUnitGuestU32(0x101e5378u);
    const u32 stopBitsA = readUnitGuestU32(0x101e56acu);

    if (isGroupA) {
        const u8 mode90c = readUnitU8(player + 0x90cu);
        if (mode90c != 0u && mode90c != 1u) {
            const u8* const actionName = player + 0xdd8u;
            if (safeStringEqualsLiteralUnit(actionName, 0x101e56b0u) ||
                safeStringEqualsLiteralUnit(actionName, 0x101e56b8u) ||
                safeStringEqualsLiteralUnit(actionName, 0x101e56d0u) ||
                safeStringEqualsLiteralUnit(actionName, 0x101e56d8u) ||
                safeStringEqualsLiteralUnit(actionName, 0x101e56e0u)) {
                cancelPlayerActionAndNotify(player, stopBitsA, stopBitsB);
            }
        }
    }

    if (matchesPlayerAsName(player, 0u, 0u, 0x101e5704u)) {
        const u8* const actionName = player + 0xdd8u;
        if (safeStringEqualsLiteralUnit(actionName, 0x101e56e8u) ||
            safeStringEqualsLiteralUnit(actionName, 0x101e56c0u) ||
            safeStringEqualsLiteralUnit(actionName, 0x101e56f0u) ||
            safeStringEqualsLiteralUnit(actionName, 0x101e56d0u)) {
            cancelPlayerActionAndNotify(player, stopBitsA, stopBitsB);
        }
    }

    writeUnitU8(player + 0xdc8u, 0u);
}

void updatePlayerMoveTurnAndAccel_02d6a3e4(u8* player) {
    static constexpr std::array<u32, 9> kIgnoredAsNames = {
        0x101e58b0u, 0x101e58f0u, 0x101e58b8u, 0x101e58d0u, 0x101e58e0u,
        0x101e58c0u, 0x101e58fcu, 0x101e58a8u, 0x101e58c8u,
    };
    for (u32 nameAddr : kIgnoredAsNames) {
        if (matchesPlayerAsName(player, 0u, 0u, nameAddr)) {
            return;
        }
    }

    const f32 zeroConst = readUnitGuestF32(0x101e5360u);
    f32 accel = zeroConst;
    const bool isSpecialState =
        callUnitS32(0x02de4280u, readUnitPtr(player + 0x1298u), 0xdu) != 0 &&
        vcallUnitAt<s32>(player, 0xe8u, 0x654u) == 0 &&
        ((readUnitRawU32(player + 0x840u) >> 13u) & 1u) == 0u &&
        vcallUnitAt<s32>(player, 0xe8u, 0x594u) == 0;

    const f32 minSpeed = readUnitGuestF32(0x101e552cu);
    f32 speed = readUnitF32(player + 0x1ac4u);
    if (speed > minSpeed) {
        const f32 oneConst = readUnitGuestF32(0x101e5364u);
        bool runLimitCheck = false;
        if (!isSpecialState && callUnitS32(0x02d9f494u, player) != 0) {
            if (callUnitS32(0x02d69ce8u, player) != 0) {
                if (((readUnitRawU32(player + 0x8e4u) >> 18u) & 1u) == 0u) {
                    return;
                }
                runLimitCheck = true;
            } else {
                const u32 rawStepA = readUnitGuestU32(0x101e4388u);
                const u32 rawStepB = readUnitGuestU32(0x101e438cu);
                const f64 intBias = readUnitGuestF64(0x101e53c8u);
                const f32 baseStepA =
                    static_cast<f32>(std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) |
                                                        static_cast<u64>(rawStepA ^ 0x80000000u)) -
                                     intBias);
                const f32 baseStepB =
                    static_cast<f32>(std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) |
                                                        static_cast<u64>(rawStepB ^ 0x80000000u)) -
                                     intBias);
                const f32 dampRate = readUnitGuestF32(0x101e4390u);

                const u32 coreFirst = callUnitU32(kPlayerUnitOSGetCoreIdAddr);
                (void)readUnitGuestU32(kPlayerUnitCoreSlotTableAddr + coreFirst * 4u);
                const u32 coreSecond = callUnitU32(kPlayerUnitOSGetCoreIdAddr);
                (void)readUnitGuestU32(kPlayerUnitCoreSlotTableAddr + coreSecond * 4u);

                const f32 clampedA = (baseStepA >= 0.0f) ? baseStepA : zeroConst;
                const f32 clampedB = (baseStepB >= 0.0f) ? baseStepB : zeroConst;
                const f32 powVal =
                    callUnitF32(0x0421067cu, oneConst - dampRate, readPlayerFrameDelta());
                const f32 blend = oneConst - powVal;
                const f32 u32Bias = readUnitGuestF32(0x101e5714u);
                const u32 stepA =
                    floatToU32WrapPlayerUnit(clampedA * readPlayerFrameDelta(), u32Bias);
                const u32 stepB =
                    floatToU32WrapPlayerUnit(clampedB * readPlayerFrameDelta(), u32Bias);

                callUnitVoid(0x037cd708u, player + 0x1694u, readUnitRawU32(player + 0x16a0u), blend,
                             stepA, stepB);
                runLimitCheck = true;
            }
        } else {
            callUnitVoid(0x02d6a0bcu, player);
            runLimitCheck = true;
        }

        if (runLimitCheck) {
            const f32 maxSpeed = callUnitF32(0x02da231cu, player);
            const f32 ratio =
                std::fabs(readUnitF32(player + 0x1ae4u) / readUnitF32(player + 0x1af0u));
            const f32 speedLimit = maxSpeed * (oneConst - ratio);
            speed = readUnitF32(player + 0x1ac4u);
            if (speed > speedLimit) {
                accel = readUnitGuestF32(0x101e4384u);
            }
        }
    }

    if (!isSpecialState && speed > minSpeed) {
        callUnitVoid(0x02d686d8u, player, player + 0x16a0u, readUnitGuestU32(0x101e4388u) << 1u,
                     readUnitGuestU32(0x101e438cu) << 1u, readUnitGuestF32(0x101e4390u));
    }
    callUnitVoid(0x02d69ed8u, player, accel, readUnitGuestF32(0x101e4394u));
}

void updatePlayerSlowMotionState_02d5f600(u8* player) {
    if (callUnitS32(0x037966a8u, player) == 0) {
        return;
    }

    const s32 isGrounded = callUnitS32(0x02d33cbcu, player);
    const f32 zeroConst = readUnitGuestF32(0x101e5534u);
    const f32 oneConst = readUnitGuestF32(0x101e5364u);

    if (isGrounded == 0) {
        const f32 timer = readUnitF32(player + 0x179cu);
        const u32 flags83c = readUnitRawU32(player + 0x83cu);
        const bool active = timer > zeroConst || ((flags83c >> 15u) & 1u) != 0u;
        if (!active || readUnitS32(player + 0xfcu) != 0) {
            return;
        }
        const u8* const sub4fc = readUnitPtr(player + 0x4fcu);
        if (sub4fc != nullptr && ((readUnitRawU32(sub4fc) >> 17u) & 1u) != 0u) {
            return;
        }

        const f32 scaleA = readUnitGuestF32(0x101e4234u);
        const f32 scaleZ = readUnitGuestF32(0x101e4244u);
        if (((flags83c >> 15u) & 1u) != 0u) {
            const u8* const paramEntry = readPlayerParamEntry(player, 0x15u);
            const u32 initTimerBits = readUnitRawU32(paramEntry + 0x2fcu);
            writeUnitRawU32(player + 0x17a4u, readUnitGuestU32(0x101e5378u));
            writeUnitRawU32(player + 0x17a0u, initTimerBits);
            writeUnitRawU32(player + 0x179cu, initTimerBits);
            setPlayerWorldTimeScales(scaleA, scaleA, scaleZ);
            writeUnitF32(player + 0x1b14u, oneConst / scaleA);
        } else if (((readUnitRawU32(player + 0x8e4u) >> 17u) & 1u) != 0u) {
            const f32 scaleB0 = readUnitGuestF32(0x101e4238u);
            const f32 scaleB1 = readUnitGuestF32(0x101e4240u);
            callUnitVoid(0x034c04f4u, readUnitPtr(player + 0x3a0u), 1u);
            setPlayerWorldTimeScales(scaleB0, scaleB1, scaleZ);
            writeUnitF32(player + 0x1b14u, oneConst / scaleB1);
        } else if (timer > zeroConst) {
            setPlayerWorldTimeScales(scaleA, scaleA, scaleZ);
            writeUnitF32(player + 0x1b14u, oneConst / scaleA);
        } else {
            const f32 scaleC1 = readUnitGuestF32(0x101e423cu);
            callUnitVoid(0x034c04f4u, readUnitPtr(player + 0x3a0u), 0u);
            setPlayerWorldTimeScales(scaleA, scaleC1, scaleZ);
            writeUnitF32(player + 0x1b14u, oneConst / scaleC1);
        }

        if (readUnitF32(player + 0x179cu) > zeroConst) {
            const u32 setBit =
                ((readUnitRawU32(player + 0x854u) & 0x800u) != 0u) ? 0x2000u : 0x4000u;
            writeUnitRawU32(player + 0x83cu, readUnitRawU32(player + 0x83cu) | setBit);
        }
        return;
    }

    const u32 flags8e4 = readUnitRawU32(player + 0x8e4u);
    u32 flags83c = readUnitRawU32(player + 0x83cu);
    f32 scaleVal = 0.0f;
    if (((flags8e4 >> 17u) & 1u) != 0u && ((flags83c >> 13u) & 1u) != 0u) {
        scaleVal = readUnitGuestF32(0x101e4240u);
    } else if (readUnitF32(player + 0x179cu) > zeroConst && ((flags83c >> 16u) & 1u) != 0u) {
        scaleVal = readUnitGuestF32(0x101e4234u);
    } else {
        scaleVal = readUnitGuestF32(0x101e423cu);
    }

    callUnitVoid(0x03792f28u, readUnitGuestPtr(kPlayerUnitWorldTimerMgrAddr), 1u, scaleVal);
    writeUnitF32(player + 0x1b14u, oneConst / scaleVal);
    flags83c = readUnitRawU32(player + 0x83cu);

    if (((flags83c >> 13u) & 1u) != 0u) {
        if (((readUnitRawU32(player + 0x848u) >> 7u) & 1u) == 0u) {
            const u8* const paramEntry = readPlayerParamEntry(player, 0x15u);
            callUnitVoid(0x02d90a54u, player, 1u, readUnitF32(paramEntry + 0xfcu));
            flags83c = readUnitRawU32(player + 0x83cu);
        }
        if (((flags83c >> 13u) & 1u) != 0u) {
            if (callUnitS32(0x02d8f970u, player) != 0 ||
                (vcallUnitAt<s32>(player, 0xe8u, 0xbacu) != 0 &&
                 callUnitS32(0x02e1ae9cu, 0u) != 0) ||
                vcallUnitAt<s32>(player, 0xe8u, 0xbdcu) == 0) {
                vcallUnitAt<void>(player, 0xe8u, 0x72cu);
                return;
            }

            const bool matchedAs = matchesPlayerAsName(player, 1u, 1u, 0x101e5194u) ||
                                   matchesPlayerAsName(player, 1u, 1u, 0x101e5078u) ||
                                   matchesPlayerAsName(player, 0u, 0u, 0x101e5088u) ||
                                   matchesPlayerAsName(player, 0u, 0u, 0x101e5098u);
            if (matchedAs && callUnitS32(0x02de42bcu, readUnitPtr(player + 0x1298u), 0xeu) != 0) {
                vcallUnitAt<void>(player, 0xe8u, 0x72cu);
                return;
            }

            const bool allowContinue = vcallUnitAt<s32>(player, 0xe8u, 0x70cu) != 0 ||
                                       (((readUnitRawU32(player + 0x8e4u) >> 17u) & 1u) != 0u &&
                                        vcallUnitAt<s32>(player, 0xe8u, 0x59cu) != 0);
            if (!allowContinue) {
                vcallUnitAt<void>(player, 0xe8u, 0x72cu);
                return;
            }

            if (callUnitS32(0x02d33884u, player) != 0 &&
                (callUnitS32(0x02d353e0u, player) != 0 || callUnitS32(0x02d43414u, player) != 0 ||
                 callUnitS32(0x02d35928u, player) != 0)) {
                vcallUnitAt<void>(player, 0xe8u, 0x72cu);
                return;
            }

            flags83c = readUnitRawU32(player + 0x83cu);
        }
    }

    if (((flags83c >> 13u) & 1u) == 0u && !(readUnitF32(player + 0x179cu) > zeroConst)) {
        vcallUnitAt<void>(player, 0xe8u, 0x72cu);
        return;
    }

    if ((readUnitRawU32(player + 0x854u) & 0x2000u) != 0u && ((flags83c >> 15u) & 1u) == 0u) {
        vcallUnitAt<void>(player, 0xe8u, 0x72cu);
        return;
    }
    bool blockedBySub = readUnitS32(player + 0xfcu) != 0;
    if (!blockedBySub) {
        const u8* const sub4fc = readUnitPtr(player + 0x4fcu);
        blockedBySub = sub4fc != nullptr && ((readUnitRawU32(sub4fc) >> 17u) & 1u) != 0u;
    }
    if (blockedBySub && ((readUnitRawU32(player + 0x848u) >> 7u) & 1u) == 0u) {
        vcallUnitAt<void>(player, 0xe8u, 0x72cu);
        return;
    }

    callUnitVoid(0x037924b4u, player + 0x179cu);
}

BOTW_EXPORT(0x02d6cb54, &updatePlayerTargetAndItemState_02d6cb54);
BOTW_EXPORT(0x02d743a8, &updatePlayerEquipmentAction_02d743a8);
BOTW_EXPORT(0x02d62938, &updatePlayerSpecialActionCancel_02d62938);
BOTW_EXPORT(0x02d6a3e4, &updatePlayerMoveTurnAndAccel_02d6a3e4);
BOTW_EXPORT(0x02d5f600, &updatePlayerSlowMotionState_02d5f600);

} // namespace uking::player
