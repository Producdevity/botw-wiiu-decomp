// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

constexpr u32 kZeroF32Addr = 0x100085c0u;
constexpr u32 kOneF32Addr = 0x100085c4u;
constexpr u32 kNegMaxF32Addr = 0x100085c8u;
constexpr u32 kHalfF32Addr = 0x100085f0u;
constexpr u32 kThreeF32Addr = 0x100085f4u;
constexpr u32 kOnePointFiveF32Addr = 0x100085f8u;
constexpr u32 kDegToRadF32Addr = 0x100087d8u;

constexpr u32 kSmoothDampAddr = 0x10462c50u;
constexpr u32 kTargetYOffsetAddr = 0x10462c54u;
constexpr u32 kDefaultTimerAddr = 0x10462c58u;
constexpr u32 kAcquireMinTimerAddr = 0x10462c8cu;
constexpr u32 kSightRefreshTimerAddr = 0x10462c90u;

constexpr u32 kPlayerMgrAddr = 0x10463f38u;
constexpr u32 kGlobalRandomAddr = 0x1046c948u;
constexpr u32 kWorldMgrAddr = 0x1047c258u;
constexpr u32 kActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kActorRttiTypeAddr = 0x10485cdcu;
constexpr u32 kSubActorRttiTypeAddr = 0x10486c04u;
constexpr u32 kSubActorRttiGuardAddr = 0x10486c08u;

constexpr u32 kDefaultVec3Addr = 0x10549dd0u;
constexpr u32 kUpAxisVec3Addr = 0x10549de8u;
constexpr u32 kDebugColorBlockedAddr = 0x1054a4fcu;
constexpr u32 kDebugColorClearAddr = 0x1054a51cu;
constexpr u32 kDebugColorRejectAddr = 0x1054a54cu;
constexpr u32 kCoreDeltaSlotTableAddr = 0x1054aba0u;

constexpr u32 kSafeStringVtable = 0x10263910u;

constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnBaseActorCtor = 0x02017870u;
constexpr u32 kFnInitLinkArray = 0x0200c00cu;
constexpr u32 kFnInitSubEntry = 0x039886b4u;
constexpr u32 kFnInitSubComponent = 0x02a21418u;
constexpr u32 kFnLinkCtor = 0x0378dca0u;
constexpr u32 kFnLinkReset = 0x0378da14u;
constexpr u32 kFnLinkHasTarget = 0x0378da88u;
constexpr u32 kFnLinkEquals = 0x0378daccu;
constexpr u32 kFnLinkBindActor = 0x0378dce8u;
constexpr u32 kFnLinkAcquireLock = 0x0378d87cu;
constexpr u32 kFnLinkLookupActor = 0x0378d8dcu;
constexpr u32 kFnLinkResolveRaw = 0x0378de50u;
constexpr u32 kFnReleaseLock = 0x030bb69cu;
constexpr u32 kFnWatcherAssign = 0x031f9dc0u;
constexpr u32 kFnWatcherDtor = 0x031f9d70u;
constexpr u32 kFnGetActorMtx = 0x030e3a9cu;
constexpr u32 kFnGetActorPos = 0x030e3b74u;
constexpr u32 kFnForwardActorAction = 0x030e0e24u;
constexpr u32 kFnQueryActorStatus = 0x03396390u;
constexpr u32 kFnAcquirePlayerWatcher = 0x02d41c94u;
constexpr u32 kFnCheckPlayerFlag = 0x02d3ed30u;
constexpr u32 kFnGetPlayerMgrCount = 0x02d49a54u;
constexpr u32 kFnGetPlayerLink = 0x02b62ba8u;
constexpr u32 kFnGetActorTarget = 0x02b62bc8u;
constexpr u32 kFnGetSelfBody = 0x02b6768cu;
constexpr u32 kFnGetWatcherBody = 0x02b749bcu;
constexpr u32 kFnUpdateTargetRecord = 0x024984f8u;
constexpr u32 kFnCheckPosInvalid = 0x0294f564u;
constexpr u32 kFnBuildBasisMtx = 0x037d045cu;
constexpr u32 kFnStepTimer = 0x0379241cu;
constexpr u32 kFnCalcDistance = 0x03c6fd44u;
constexpr u32 kFnRandomU32 = 0x030c499cu;
constexpr u32 kFnGetCoreId = 0x020077c4u;
constexpr u32 kFnPowF = 0x0202356cu;
constexpr u32 kFnSinF = 0x02034470u;
constexpr u32 kFnSelectProjectileSlot = 0x02041390u;
constexpr u32 kFnGetSightParam = 0x0204151cu;
constexpr u32 kFnGetProjectileName = 0x020415a4u;
constexpr u32 kFnCheckActorSubState = 0x02041c44u;
constexpr u32 kFnDebugDrawSightLine = 0x02046870u;
constexpr u32 kFnTryAcquireSightTarget = 0x0204853cu;
constexpr u32 kFnCheckTargetVisibility = 0x02049004u;
constexpr u32 kFnApplySightTarget = 0x020490a8u;
constexpr u32 kFnForwardSubActorSlot = 0x02003d48u;
constexpr u32 kFnSetSubActorRange = 0x02003e48u;
constexpr u32 kFnReadSubActorLink = 0x02005fe4u;
constexpr u32 kFnNotifyProjectileFired = 0x0205719cu;
constexpr u32 kFnTargetListAt = 0x03178318u;
constexpr u32 kFnTargetListQuery = 0x03180344u;
constexpr u32 kFnTargetPredDtor = 0x03180688u;
constexpr u32 kFnRayCastInit = 0x034cc1f8u;
constexpr u32 kFnRayCastAddLayer = 0x034c9b4cu;
constexpr u32 kFnRayCastSetSegment = 0x034c9df4u;
constexpr u32 kFnRayCastIgnoreBody = 0x034c9f0cu;
constexpr u32 kFnRayCastExecute = 0x034cc2ccu;
constexpr u32 kFnRayCastGetHitPos = 0x034c9f68u;
constexpr u32 kFnRayCastDtor = 0x034cc278u;

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 fmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 fnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 invSqrt(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return fnmsubs(estSq, value, three) * halfEst;
}

inline void copyVec3Bits(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

inline void initWatcher(u8* watcher) {
    writeU8(watcher + 0x00u, 0u);
    writeU32(watcher + 0x04u, 0u);
    writeU8(watcher + 0x08u, 0u);
}

inline void resolveActorWatcher(u8* watcher, const u8* link) {
    if (readS32(link + 0x04u) == -1) {
        callVoid(kFnWatcherAssign, watcher, nullptr);
        return;
    }
    u8* const lock = callPtr(kFnLinkAcquireLock, readU32(link + 0x00u));
    u8* actor = callPtr(kFnLinkLookupActor, readU32(link + 0x00u), readU32(link + 0x04u),
                        static_cast<u32>(readU8(link + 0x08u)));
    if (actor != nullptr) {
        if (readGuestU32(kActorRttiGuardAddr) == 0u) {
            writeGuestU32(kActorRttiTypeAddr, 0x1000814cu);
            writeGuestU32(kActorRttiGuardAddr, 1u);
        }
        const u8* const vtbl = readPtr(actor + 0xe8u);
        const u32 checkFn = readU32(vtbl + 0x0cu);
        if (callU32(checkFn, actor, guestPtr(kActorRttiTypeAddr)) == 0u) {
            actor = nullptr;
        }
        callVoid(kFnWatcherAssign, watcher, actor);
    }
    if (lock != nullptr) {
        callVoid(kFnReleaseLock, lock);
    }
}

inline void initSightTargetTracker(u8* tracker) {
    callVoid(kFnLinkCtor, tracker + 0x00u);
    callVoid(kFnLinkCtor, tracker + 0x0cu);
    writeU32(tracker + 0x1cu, 0u);
    writeU32(tracker + 0x18u, 0x7fffffffu);
    writeU32(tracker + 0x20u, readGuestU32(kDefaultVec3Addr + 0x00u));
    writeU32(tracker + 0x24u, readGuestU32(kDefaultVec3Addr + 0x04u));
    writeU32(tracker + 0x28u, readGuestU32(kDefaultVec3Addr + 0x08u));
    writeU8(tracker + 0x2cu, 0u);
    writeU32(tracker + 0x30u, 0u);
}

inline void clearSightState(u8* self) {
    callVoid(kFnLinkReset, self + 0x844u);
    writeU32(self + 0x8b0u, 0u);
    writeU8(readPtr(self + 0xf38u) + 0x48u, 0u);
    writeU8(readPtr(self + 0xf38u) + 0x49u, 0u);
    writeU8(readPtr(self + 0xf38u) + 0x4au, 0u);
}

inline void smoothAndJitterSightPos(u8* self, f32 targetX, f32 targetY, f32 targetZ, f32 one,
                                    f32 zero) {
    u8* const smoothPos = readPtr(self + 0xf38u) + 0x18u;
    const f32 dampBase = static_cast<f32>(one - readGuestF32(kSmoothDampAddr));
    const u8* const worldMgr = readGuestPtr(kWorldMgrAddr);
    const u32 coreId = callU32(kFnGetCoreId);
    const u32 slot = readGuestU32(kCoreDeltaSlotTableAddr + coreId * 4u);
    const u32 slotOff = 0xc0u + (slot < 3u ? slot * 4u : 0u);
    const u8* const dtPtr = readPtr(worldMgr + slotOff);
    const f32 powVal = callF32(kFnPowF, dampBase, readF32(dtPtr));

    const f32 curX = readF32(smoothPos + 0x00u);
    const f32 curY = readF32(smoothPos + 0x04u);
    const f32 curZ = readF32(smoothPos + 0x08u);
    const f32 alpha = static_cast<f32>(one - powVal);
    const f32 dx = static_cast<f32>(targetX - curX);
    const f32 dy = static_cast<f32>(targetY - curY);
    const f32 dz = static_cast<f32>(targetZ - curZ);
    const f32 newX = static_cast<f32>(curX + static_cast<f32>(dx * alpha));
    const f32 newY = static_cast<f32>(curY + static_cast<f32>(dy * alpha));
    const f32 newZ = static_cast<f32>(curZ + static_cast<f32>(dz * alpha));
    writeF32(smoothPos + 0x00u, newX);
    writeF32(smoothPos + 0x04u, newY);
    writeF32(smoothPos + 0x08u, newZ);

    auto sampleJitter = [&]() -> f32 {
        const u32 raw = callU32(kFnRandomU32, readGuestPtr(kGlobalRandomAddr));
        const f32 unit = std::bit_cast<f32>((raw >> 9u) | 0x3f800000u) - one;
        return static_cast<f32>(unit * zero);
    };
    const f32 jx = sampleJitter();
    const f32 jy = sampleJitter();
    const f32 jz = sampleJitter();

    u8* const sight = readPtr(self + 0xf38u);
    writeF32(sight + 0x0cu, static_cast<f32>(readF32(sight + 0x18u) + jx));
    writeF32(sight + 0x10u, static_cast<f32>(readF32(sight + 0x1cu) + jy));
    writeF32(sight + 0x14u, static_cast<f32>(readF32(sight + 0x20u) + jz));
}

inline bool hasReadyTargetList(u8* list) {
    if (list == nullptr || readU32(list + 0x08u) == 0u || readS32(list + 0x00u) <= 0) {
        return false;
    }
    const u8* const first = callPtr(kFnTargetListAt, list, 0u);
    return readU32(first + 0x94u) >= 2u;
}

} // namespace

namespace uking {

u8* constructSightActor_02040768(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(kFnOperatorNew, 0x117cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(kFnBaseActorCtor, self, param);
    writeU32(self + 0x0e8u, 0x10008a5cu);
    writeU32(self + 0x000u, 0x10008a04u);
    writeU32(self + 0x0f0u, 0x10008a14u);
    writeU32(self + 0x0ecu, 0x10008a2cu);

    writeU32(self + 0xe8cu, 0u);
    writeU16(self + 0xe90u, 0u);

    const u32 zeroBits = readGuestU32(kZeroF32Addr);
    const u32 oneBits = readGuestU32(kOneF32Addr);
    writeU32(self + 0xe98u, 0u);
    writeU32(self + 0xea0u, zeroBits);
    writeU32(self + 0xea8u, zeroBits);
    writeU32(self + 0xe94u, zeroBits);
    writeU32(self + 0xea4u, zeroBits);
    writeU32(self + 0xeacu, zeroBits);
    writeU32(self + 0xe9cu, 0u);
    writeU32(self + 0xeb0u, zeroBits);
    writeU8(self + 0xe92u, 0xffu);
    writeU32(self + 0xeb4u, oneBits);

    callVoid(kFnLinkCtor, self + 0xeb8u);
    callVoid(kFnLinkCtor, self + 0xec4u);
    writeU32(self + 0xed4u, 0u);
    writeU32(self + 0xed0u, 0u);
    writeU32(self + 0xedcu, 0u);
    writeU32(self + 0xed8u, 0u);

    callVoid(kFnInitLinkArray, self + 0xee0u, 5u, 0x0cu, 0x0204dd84u);

    writeU32(self + 0xf34u, zeroBits);
    writeU32(self + 0xf3cu, 0u);
    writeU32(self + 0xf1cu, zeroBits);
    writeU32(self + 0xf24u, 0u);
    writeU32(self + 0xf20u, zeroBits);
    writeU32(self + 0xf28u, 0u);
    writeU32(self + 0xf30u, zeroBits);
    writeU32(self + 0xf2cu, 0u);
    writeU32(self + 0xf38u, 0u);
    writeU32(self + 0xf44u, 0u);
    writeU32(self + 0xf40u, 0u);
    writeU32(self + 0xf48u, 0u);
    writeU32(self + 0xf4cu, readGuestU32(kDefaultTimerAddr));
    writeU32(self + 0xf54u, 0u);
    writeU32(self + 0xf58u, 0u);
    writeU32(self + 0xf50u, 0u);
    writeU32(self + 0xf5cu, 0u);
    writeU32(self + 0xf60u, 0u);

    for (u32 i = 0u; i < 7u; ++i) {
        callVoid(kFnInitSubEntry, self + 0xf64u + i * 0x20u);
    }

    writeU32(self + 0x1050u, 0u);
    writeU32(self + 0x104cu, 0u);
    writeU32(self + 0x1064u, zeroBits);
    writeU32(self + 0x1048u, 0u);
    writeU32(self + 0x1044u, 0u);
    writeU32(self + 0x1060u, zeroBits);
    writeU32(self + 0x105cu, zeroBits);
    writeU32(self + 0x1054u, 0u);
    writeU32(self + 0x1058u, 0u);

    u8* const listenerA = self + 0x1068u;
    writeU8(listenerA + 0x08u, 0u);
    writeU32(listenerA + 0x04u, 0x08000040u);
    writePtr(listenerA + 0x00u, self + 0x3d4u);
    writeU32(listenerA + 0x0cu, 0x10008204u);
    callVoid(kFnLinkCtor, listenerA + 0x10u);
    writeU32(listenerA + 0x1cu, 0u);

    u8* const listenerB = self + 0x1088u;
    writeU8(listenerB + 0x08u, 0u);
    writeU32(listenerB + 0x04u, 0x08000006u);
    writePtr(listenerB + 0x00u, self + 0x3d4u);
    writeU32(listenerB + 0x0cu, 0x100081ecu);
    initSightTargetTracker(listenerB + 0x10u);

    u8* const listenerC = self + 0x10ccu;
    callVoid(kFnLinkCtor, listenerC + 0x00u);
    writeU32(listenerC + 0x14u, 0u);
    writeU32(listenerC + 0x18u, 0u);
    writeU32(listenerC + 0x10u, 0xffffffffu);
    writeU32(listenerC + 0x0cu, 0xffffffffu);
    writeU8(listenerC + 0x1cu, 0u);
    writeU32(listenerC + 0x20u, 0x101acf10u);
    initSightTargetTracker(listenerC + 0x24u);

    writeU32(self + 0x1124u, zeroBits);
    writeU32(self + 0x1128u, zeroBits);

    u8* const callbackObj = self + 0x112cu;
    writeU32(callbackObj + 0x0cu, 0u);
    writeU32(callbackObj + 0x04u, 0u);
    writeU32(callbackObj + 0x08u, 0u);
    writeU32(callbackObj + 0x00u, 0u);
    writePtr(callbackObj + 0x14u, self);
    writeU32(callbackObj + 0x10u, 0x1000824cu);

    const u32 negMaxBits = readGuestU32(kNegMaxF32Addr);
    writeU32(self + 0x1148u, negMaxBits);
    writeU32(self + 0x1144u, negMaxBits);
    writeU32(self + 0x114cu, negMaxBits);
    callVoid(kFnInitSubComponent, self + 0x1150u, self);
    return self;
}

u32 launchProjectileAtTarget_020415c8(u8* self) {
    writeU32(self + 0xe8cu, readU32(self + 0xe8cu) | 0x8u);
    const s32 slotIdx = callS32(kFnSelectProjectileSlot, self);
    if (slotIdx < 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> watcher;
    initWatcher(watcher.ptr()->data());
    resolveActorWatcher(watcher.ptr()->data(), self + 0xeb8u);

    const u8* const originMtx = callPtr(kFnGetActorMtx, watcher.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> basePos;
    writeU32(basePos.ptr()->data() + 0x00u, readU32(originMtx + 0x0cu));
    writeU32(basePos.ptr()->data() + 0x04u, readU32(originMtx + 0x1cu));
    writeU32(basePos.ptr()->data() + 0x08u, readU32(originMtx + 0x2cu));

    const u8* const sight = readPtr(self + 0xf38u);
    botw::GuestLocal<std::array<u8, 12>> dir;
    f32 dx = static_cast<f32>(readF32(sight + 0x0cu) - readF32(basePos.ptr()->data() + 0x00u));
    f32 dy = static_cast<f32>(readF32(sight + 0x10u) - readF32(basePos.ptr()->data() + 0x04u));
    f32 dz = static_cast<f32>(readF32(sight + 0x14u) - readF32(basePos.ptr()->data() + 0x08u));
    writeF32(dir.ptr()->data() + 0x00u, dx);
    writeF32(dir.ptr()->data() + 0x04u, dy);
    writeF32(dir.ptr()->data() + 0x08u, dz);

    f32 len = fmadds(dz, dz, fmadds(dx, dx, static_cast<f32>(dy * dy)));
    const f32 zero = readGuestF32(kZeroF32Addr);
    if (len > zero) {
        const f32 three = readGuestF32(kThreeF32Addr);
        const f32 half = readGuestF32(kHalfF32Addr);
        const f32 inv = invSqrt(len, half, three);
        dx = static_cast<f32>(dx * inv);
        dy = static_cast<f32>(dy * inv);
        dz = static_cast<f32>(dz * inv);
        len = static_cast<f32>(len * inv);
        writeF32(dir.ptr()->data() + 0x00u, dx);
        writeF32(dir.ptr()->data() + 0x04u, dy);
        writeF32(dir.ptr()->data() + 0x08u, dz);
    }

    if (!(zero < len)) {
        const u8* const fallbackMtx = callPtr(kFnGetActorMtx, watcher.ptr()->data());
        writeU32(dir.ptr()->data() + 0x00u, readU32(fallbackMtx + 0x00u));
        writeU32(dir.ptr()->data() + 0x04u, readU32(fallbackMtx + 0x10u));
        writeU32(dir.ptr()->data() + 0x08u, readU32(fallbackMtx + 0x20u));
    }

    botw::GuestLocal<std::array<u8, 48>> mtxOut;
    callVoid(kFnBuildBasisMtx, mtxOut.ptr()->data(), dir.ptr()->data(), guestPtr(kUpAxisVec3Addr),
             basePos.ptr()->data(), 0u);

    const u8* linkPtr = self + 0xee0u;
    if (static_cast<u32>(slotIdx) < 5u) {
        linkPtr += static_cast<u32>(slotIdx) * 0x0cu;
    }
    resolveActorWatcher(watcher.ptr()->data(), linkPtr);

    const u32 result = callU32(kFnForwardActorAction, watcher.ptr()->data(), mtxOut.ptr()->data(),
                               0u, 0u, 0u, 0u, 0u, 0xffffffffu);

    u8* const nameStr = callPtr(kFnGetProjectileName, self);
    const u8* const strVtbl = readPtr(nameStr + 0x04u);
    callVoid(readU32(strVtbl + 0x1cu), nameStr);

    botw::GuestLocal<std::array<u8, 8>> safeStr;
    writeU32(safeStr.ptr()->data() + 0x00u, readU32(nameStr + 0x00u));
    writeU32(safeStr.ptr()->data() + 0x04u, kSafeStringVtable);
    callVoid(kFnForwardSubActorSlot, watcher.ptr()->data(), self, safeStr.ptr()->data());

    const f32 range = static_cast<f32>(len * readGuestF32(kOnePointFiveF32Addr));
    callVoid(kFnSetSubActorRange, watcher.ptr()->data(), range);

    if (result != 0u) {
        u8* const notifier = readPtr(self + 0xf3cu);
        if (notifier != nullptr) {
            callVoid(kFnNotifyProjectileFired, notifier);
        }
    }

    writeU32(self + 0xe8cu, readU32(self + 0xe8cu) & 0xfff7ffffu);
    callVoid(kFnWatcherDtor, watcher.ptr()->data(), 2u);
    return result;
}

u32 tryAcquireSightTarget_0204853c(u8* self, u8* target) {
    if (target == nullptr) {
        return 0u;
    }

    const u8* const targetVtbl = readPtr(target + 0x1cu);
    const u32 targetKind = callU32(readU32(targetVtbl + 0x44u), target);
    if (!(readGuestF32(kAcquireMinTimerAddr) < readF32(self + 0x1124u))) {
        return 0u;
    }
    if ((targetKind >= 1u && targetKind <= 5u) || targetKind == 0xffffffffu) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> watcherA;
    initWatcher(watcherA.ptr()->data());
    u8* linkPtr = callPtr(readU32(readPtr(target + 0x1cu) + 0x124u), target);
    resolveActorWatcher(watcherA.ptr()->data(), linkPtr);

    if (readU32(watcherA.ptr()->data() + 0x04u) != 0u) {
        linkPtr = callPtr(kFnReadSubActorLink, watcherA.ptr()->data());
    } else {
        linkPtr = callPtr(readU32(readPtr(target + 0x1cu) + 0x124u), target);
    }
    if (callU32(kFnQueryActorStatus, linkPtr) != 0u) {
        writeU32(self + 0xe8cu, readU32(self + 0xe8cu) | 0x400u);
    }

    if (callU32(kFnLinkEquals, linkPtr, self + 0x844u) != 0u) {
        callVoid(kFnWatcherDtor, watcherA.ptr()->data(), 2u);
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> watcherB;
    initWatcher(watcherB.ptr()->data());
    resolveActorWatcher(watcherB.ptr()->data(), linkPtr);

    const u8* const mtxSrc = callPtr(kFnGetActorMtx, watcherB.ptr()->data());
    botw::GuestLocal<std::array<u8, 48>> mtxCopy;
    for (u32 off = 0u; off < 48u; off += 4u) {
        writeU32(mtxCopy.ptr()->data() + off, readU32(mtxSrc + off));
    }

    botw::GuestLocal<std::array<u8, 12>> pos;
    writeU32(pos.ptr()->data() + 0x00u, readU32(mtxCopy.ptr()->data() + 0x0cu));
    writeU32(pos.ptr()->data() + 0x04u, readU32(mtxCopy.ptr()->data() + 0x1cu));
    writeU32(pos.ptr()->data() + 0x08u, readU32(mtxCopy.ptr()->data() + 0x2cu));

    const u32 zeroBits = readGuestU32(kZeroF32Addr);
    writeU32(self + 0x1128u, zeroBits);
    writeU32(self + 0x1124u, zeroBits);

    if (readU8(self + 0x9f1u) != 0u) {
        writeF32(pos.ptr()->data() + 0x00u,
                 static_cast<f32>(readF32(pos.ptr()->data() + 0x00u) - readF32(self + 0x9d4u)));
        writeF32(pos.ptr()->data() + 0x04u,
                 static_cast<f32>(readF32(pos.ptr()->data() + 0x04u) - readF32(self + 0x9d8u)));
        writeF32(pos.ptr()->data() + 0x08u,
                 static_cast<f32>(readF32(pos.ptr()->data() + 0x08u) - readF32(self + 0x9dcu)));
    }

    writeU8(readPtr(self + 0xf38u) + 0x49u, 1u);
    writeU8(readPtr(self + 0xf38u) + 0x48u, 1u);
    copyVec3Bits(readPtr(self + 0xf38u) + 0x30u, pos.ptr()->data());
    copyVec3Bits(readPtr(self + 0xf38u) + 0x3cu, pos.ptr()->data());
    copyVec3Bits(readPtr(self + 0xf38u) + 0x18u, pos.ptr()->data());
    copyVec3Bits(readPtr(self + 0xf38u) + 0x0cu, pos.ptr()->data());

    callVoid(kFnUpdateTargetRecord, self + 0x840u, linkPtr, mtxCopy.ptr()->data(), 0u);

    botw::GuestLocal<std::array<u8, 20>> tempLink;
    callVoid(kFnLinkCtor, tempLink.ptr()->data());
    writeU32(tempLink.ptr()->data() + 0x0cu, zeroBits);
    writeU8(tempLink.ptr()->data() + 0x10u, 0u);
    callVoid(kFnLinkBindActor, tempLink.ptr()->data(), self, 0u);

    botw::GuestLocal<std::array<u8, 12>> selfPos;
    writeU32(selfPos.ptr()->data() + 0x00u, readU32(self + 0x204u));
    writeU32(selfPos.ptr()->data() + 0x04u, readU32(self + 0x214u));
    writeU32(selfPos.ptr()->data() + 0x08u, readU32(self + 0x224u));
    const f32 dist = callF32(kFnCalcDistance, selfPos.ptr()->data(), pos.ptr()->data());

    writeU32(selfPos.ptr()->data() + 0x00u, readU32(self + 0x204u));
    writeU32(selfPos.ptr()->data() + 0x04u, readU32(self + 0x214u));
    writeU32(selfPos.ptr()->data() + 0x08u, readU32(self + 0x224u));
    writeF32(tempLink.ptr()->data() + 0x0cu, dist);
    writeU32(self + 0x1128u, zeroBits);
    writeU32(self + 0x1124u, zeroBits);
    callVoid(kFnDebugDrawSightLine, 2u, selfPos.ptr()->data(), pos.ptr()->data(),
             guestPtr(kDebugColorRejectAddr));
    callVoid(kFnLinkReset, tempLink.ptr()->data());
    callVoid(kFnWatcherDtor, watcherB.ptr()->data(), 2u);
    callVoid(kFnWatcherDtor, watcherA.ptr()->data(), 2u);
    return 1u;
}

u32 checkLineOfSight_020489f8(u8* self, u8* targetLink, u8* outPos, u8* outDist, u8* outDir) {
    if (callU32(kFnQueryActorStatus, targetLink) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> playerWatcher;
        initWatcher(playerWatcher.ptr()->data());
        callVoid(kFnAcquirePlayerWatcher, playerWatcher.ptr()->data());
        if (callU32(kFnCheckPlayerFlag, playerWatcher.ptr()->data()) != 0u) {
            writeU32(self + 0xe8cu, readU32(self + 0xe8cu) & 0xfff7ffffu);
            callVoid(kFnWatcherDtor, playerWatcher.ptr()->data(), 2u);
            return 0u;
        }
        callVoid(kFnWatcherDtor, playerWatcher.ptr()->data(), 2u);
    }

    botw::GuestLocal<std::array<u8, 12>> watcher;
    initWatcher(watcher.ptr()->data());
    resolveActorWatcher(watcher.ptr()->data(), targetLink);

    const u8* const posPtr = callPtr(kFnGetActorPos, watcher.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> targetPos;
    copyVec3Bits(targetPos.ptr()->data(), posPtr);
    if (outPos != nullptr) {
        writeU32(outPos + 0x00u, readU32(targetPos.ptr()->data() + 0x00u));
        writeU32(outPos + 0x08u, readU32(targetPos.ptr()->data() + 0x08u));
        writeU32(outPos + 0x04u, readU32(targetPos.ptr()->data() + 0x04u));
    }

    if (callU32(kFnCheckPosInvalid, targetPos.ptr()->data()) != 0u) {
        callVoid(kFnWatcherDtor, watcher.ptr()->data(), 2u);
        return 0u;
    }

    const f32 yOffset = readGuestF32(kTargetYOffsetAddr);
    const u8* const sight = readPtr(self + 0xf38u);
    botw::GuestLocal<std::array<u8, 12>> eyePos;
    copyVec3Bits(eyePos.ptr()->data(), sight);

    const f32 targetY = static_cast<f32>(readF32(targetPos.ptr()->data() + 0x04u) + yOffset);
    writeF32(targetPos.ptr()->data() + 0x04u, targetY);

    f32 dirX = static_cast<f32>(readF32(targetPos.ptr()->data() + 0x00u) -
                                readF32(eyePos.ptr()->data() + 0x00u));
    f32 dirY = static_cast<f32>(targetY - readF32(eyePos.ptr()->data() + 0x04u));
    f32 dirZ = static_cast<f32>(readF32(targetPos.ptr()->data() + 0x08u) -
                                readF32(eyePos.ptr()->data() + 0x08u));
    f32 dist = fmadds(dirZ, dirZ, fmadds(dirX, dirX, static_cast<f32>(dirY * dirY)));

    const f32 zero = readGuestF32(kZeroF32Addr);
    const f32 three = readGuestF32(kThreeF32Addr);
    const f32 half = readGuestF32(kHalfF32Addr);
    if (dist > zero) {
        const f32 inv = invSqrt(dist, half, three);
        dirX = static_cast<f32>(dirX * inv);
        dirY = static_cast<f32>(dirY * inv);
        dirZ = static_cast<f32>(dirZ * inv);
        dist = static_cast<f32>(dist * inv);
    }

    if (outDir != nullptr) {
        writeF32(outDir + 0x04u, dirY);
        writeF32(outDir + 0x00u, dirX);
        writeF32(outDir + 0x08u, dirZ);
    }
    if (outDist != nullptr) {
        writeF32(outDist + 0x00u, dist);
    }

    const f32 m00 = readF32(self + 0x1f8u);
    const f32 m01 = readF32(self + 0x1fcu);
    const f32 m02 = readF32(self + 0x200u);
    const f32 m10 = readF32(self + 0x208u);
    const f32 m11 = readF32(self + 0x20cu);
    const f32 m12 = readF32(self + 0x210u);
    const f32 m20 = readF32(self + 0x218u);
    const f32 m21 = readF32(self + 0x21cu);
    const f32 m22 = readF32(self + 0x220u);

    const f32 localX = fmadds(m20, dirZ, fmadds(m10, dirY, static_cast<f32>(m00 * dirX)));
    f32 localY = fmadds(m21, dirZ, fmadds(m11, dirY, static_cast<f32>(m01 * dirX)));
    const f32 localZ = fmadds(dirZ, m22, fmadds(dirX, m02, static_cast<f32>(dirY * m12)));
    const f32 localLenSq =
        fmadds(localZ, localZ, fmadds(localX, localX, static_cast<f32>(localY * localY)));
    if (localLenSq > zero) {
        const f32 inv = invSqrt(localLenSq, half, three);
        localY = static_cast<f32>(localY * inv);
    }

    const u8* const paramA = callPtr(kFnGetSightParam, self);
    const f32 degToRad = readGuestF32(kDegToRadF32Addr);
    const f32 minSin = callF32(kFnSinF, static_cast<f32>(readF32(paramA + 0x7cu) * degToRad));
    bool outOfVerticalFov = (localY < minSin);
    if (!outOfVerticalFov) {
        const u8* const paramB = callPtr(kFnGetSightParam, self);
        const f32 maxSin = callF32(kFnSinF, static_cast<f32>(readF32(paramB + 0x6cu) * degToRad));
        outOfVerticalFov = (localY > maxSin);
    }
    if (outOfVerticalFov) {
        const u32 dtorArg = callU32(kFnDebugDrawSightLine, 2u, eyePos.ptr()->data(),
                                    targetPos.ptr()->data(), guestPtr(kDebugColorRejectAddr));
        callVoid(kFnWatcherDtor, watcher.ptr()->data(), dtorArg);
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 152>> rayCast;
    botw::GuestLocal<std::array<be<u32>, 8>> layers;
    static constexpr std::array<u32, 8> kRayLayers{15u, 9u, 4u, 13u, 12u, 8u, 2u, 0u};
    (*layers.ptr())[0] = kRayLayers[0];
    callVoid(kFnRayCastInit, rayCast.ptr()->data(), 0u, &(*layers.ptr())[0]);
    for (u32 i = 1u; i < 8u; ++i) {
        (*layers.ptr())[i] = kRayLayers[i];
        callVoid(kFnRayCastAddLayer, rayCast.ptr()->data(), &(*layers.ptr())[i]);
    }
    callVoid(kFnRayCastSetSegment, rayCast.ptr()->data(), eyePos.ptr()->data(),
             targetPos.ptr()->data());

    u8* const selfBody = callPtr(kFnGetSelfBody, self, 0u);
    if (selfBody != nullptr) {
        writePtr(rayCast.ptr()->data() + 0x18u, selfBody);
    }
    u8* const targetBody = callPtr(kFnGetWatcherBody, watcher.ptr()->data(), 0u);
    if (targetBody != nullptr) {
        callVoid(kFnRayCastIgnoreBody, rayCast.ptr()->data(), targetBody);
    }

    if (callU32(kFnRayCastExecute, rayCast.ptr()->data(), 0u) != 0u) {
        callVoid(kFnDebugDrawSightLine, 2u, eyePos.ptr()->data(), targetPos.ptr()->data(),
                 guestPtr(kDebugColorBlockedAddr));
        if (outPos != nullptr) {
            callVoid(kFnRayCastGetHitPos, rayCast.ptr()->data(), outPos);
        }
        callVoid(kFnRayCastDtor, rayCast.ptr()->data(), 2u);
        callVoid(kFnWatcherDtor, watcher.ptr()->data(), 2u);
        return 0u;
    }

    callVoid(kFnDebugDrawSightLine, 2u, eyePos.ptr()->data(), targetPos.ptr()->data(),
             guestPtr(kDebugColorClearAddr));
    callVoid(kFnRayCastDtor, rayCast.ptr()->data(), 2u);
    callVoid(kFnWatcherDtor, watcher.ptr()->data(), 2u);
    return 1u;
}

void updateSightTarget_020492b0(u8* self) {
    u8* const sightInit = readPtr(self + 0xf38u);
    if (sightInit == nullptr) {
        return;
    }

    u8* const aiInfo = readPtr(self + 0x38cu);
    copyVec3Bits(sightInit, aiInfo + 0x208u);

    u8* const playerMgr = readGuestPtr(kPlayerMgrAddr);
    if (playerMgr != nullptr && callS32(kFnGetPlayerMgrCount, playerMgr) <= 0) {
        callVoid(kFnLinkReset, self + 0x844u);
        writeU32(self + 0x8b0u, 0u);
        writeU8(readPtr(self + 0xf38u) + 0x49u, 0u);
        writeU8(readPtr(self + 0xf38u) + 0x48u, 0u);
        writeU8(readPtr(self + 0xf38u) + 0x4au, 0u);
        return;
    }

    if (callU32(kFnLinkHasTarget, self + 0xeb8u) == 0u) {
        writeU32(self + 0xf60u, 0u);
    }

    u32 state = 0u;
    if (callU32(kFnCheckActorSubState, self) != 0u || (state = readU32(self + 0xe9cu)) == 13u) {
        writeU32(self + 0xe8cu, readU32(self + 0xe8cu) & 0xfff7ffffu);
        state = readU32(self + 0xe9cu);
    }

    if (state == 8u || (state >= 10u && state <= 12u)) {
        callVoid(kFnLinkReset, self + 0x844u);
        writeU32(self + 0x8b0u, 0u);
        writeU8(readPtr(self + 0xf38u) + 0x49u, 0u);
        writeU8(readPtr(self + 0xf38u) + 0x48u, 0u);
        writeU8(readPtr(self + 0xf38u) + 0x4au, 0u);
        writeU32(self + 0xe8cu, readU32(self + 0xe8cu) & 0xfff7ffffu);
        return;
    }

    u8* const selfTarget = callPtr(kFnGetActorTarget, self);
    const f32 one = readGuestF32(kOneF32Addr);
    callVoid(kFnStepTimer, self + 0x1124u, one);
    const f32 zero = readGuestF32(kZeroF32Addr);

    if (readU32(self + 0xe9cu) == 13u) {
        if (readPtr(self + 0xf38u) == nullptr) {
            return;
        }
        botw::GuestLocal<std::array<u8, 12>> playerWatcher;
        initWatcher(playerWatcher.ptr()->data());
        callVoid(kFnAcquirePlayerWatcher, playerWatcher.ptr()->data());
        u8* const playerMtx = callPtr(kFnGetActorMtx, playerWatcher.ptr()->data());
        u8* const playerLink = callPtr(kFnGetPlayerLink);
        callVoid(kFnUpdateTargetRecord, self + 0x840u, playerLink, playerMtx, 0u);

        botw::GuestLocal<std::array<u8, 12>> origPos;
        copyVec3Bits(origPos.ptr()->data(), self + 0x88cu);
        const f32 adjX = readF32(origPos.ptr()->data() + 0x00u);
        const f32 adjY = static_cast<f32>(readF32(origPos.ptr()->data() + 0x04u) +
                                          readGuestF32(kTargetYOffsetAddr));
        const f32 adjZ = readF32(origPos.ptr()->data() + 0x08u);
        smoothAndJitterSightPos(self, adjX, adjY, adjZ, one, zero);

        copyVec3Bits(readPtr(self + 0xf38u) + 0x30u, origPos.ptr()->data());
        copyVec3Bits(readPtr(self + 0xf38u) + 0x3cu, origPos.ptr()->data());
        writeU8(readPtr(self + 0xf38u) + 0x48u, 1u);
        writeU8(readPtr(self + 0xf38u) + 0x49u, 1u);

        botw::GuestLocal<std::array<u8, 20>> tempLink;
        callVoid(kFnLinkCtor, tempLink.ptr()->data());
        writeF32(tempLink.ptr()->data() + 0x0cu, zero);
        writeU8(tempLink.ptr()->data() + 0x10u, 0u);
        callVoid(kFnLinkBindActor, tempLink.ptr()->data(), self, 0u);

        botw::GuestLocal<std::array<u8, 12>> selfPos;
        writeU32(selfPos.ptr()->data() + 0x00u, readU32(self + 0x204u));
        writeU32(selfPos.ptr()->data() + 0x04u, readU32(self + 0x214u));
        writeU32(selfPos.ptr()->data() + 0x08u, readU32(self + 0x224u));
        const f32 dist = callF32(kFnCalcDistance, selfPos.ptr()->data(), origPos.ptr()->data());
        writeF32(tempLink.ptr()->data() + 0x0cu, dist);
        callVoid(kFnLinkReset, tempLink.ptr()->data());
        callVoid(kFnWatcherDtor, playerWatcher.ptr()->data(), 2u);
        return;
    }

    const u32 hasCurrentTarget = callU32(kFnLinkHasTarget, self + 0x844u);
    if (callU32(kFnTryAcquireSightTarget, self, selfTarget) != 0u) {
        return;
    }

    s32 rem = readS32(self + 0xed0u);
    if (rem > 0) {
        u32 idx = 0u;
        u32 byteOff = 0u;
        while (true) {
            const u32 curCount = readU32(self + 0xed0u);
            u8* entryPtr = readPtr(self + 0xed4u);
            if (idx < curCount) {
                entryPtr += byteOff;
            }
            u8* const actor = callPtr(kFnLinkResolveRaw, entryPtr, 0u, 0u);
            if (readGuestU32(kSubActorRttiGuardAddr) == 0u) {
                writeGuestU32(kSubActorRttiGuardAddr, 1u);
                writeGuestU32(kSubActorRttiTypeAddr, 0x1000821cu);
            }
            if (actor != nullptr) {
                const u8* const vtbl = readPtr(actor + 0xe8u);
                if (callU32(readU32(vtbl + 0x0cu), actor, guestPtr(kSubActorRttiTypeAddr)) != 0u) {
                    u8* const subTarget = callPtr(kFnGetActorTarget, actor);
                    if (callU32(kFnTryAcquireSightTarget, self, subTarget) != 0u) {
                        return;
                    }
                }
            }
            --rem;
            ++idx;
            byteOff += 0x0cu;
            if (rem == 0) {
                break;
            }
        }
    }

    bool keepExistingTarget = false;
    if (hasCurrentTarget != 0u) {
        botw::GuestLocal<std::array<u8, 12>> savedPos;
        copyVec3Bits(savedPos.ptr()->data(), self + 0x88cu);

        botw::GuestLocal<std::array<u8, 12>> visPos;
        botw::GuestLocal<std::array<u8, 16>> visDist;
        botw::GuestLocal<std::array<u8, 12>> visDir;
        if (callU32(kFnCheckTargetVisibility, self, self + 0x844u, visPos.ptr()->data(),
                    visDist.ptr()->data(), visDir.ptr()->data()) != 0u) {
            keepExistingTarget = true;
            const f32 adjX = readF32(visPos.ptr()->data() + 0x00u);
            const f32 adjY = static_cast<f32>(readF32(visPos.ptr()->data() + 0x04u) +
                                              readGuestF32(kTargetYOffsetAddr));
            const f32 adjZ = readF32(visPos.ptr()->data() + 0x08u);
            smoothAndJitterSightPos(self, adjX, adjY, adjZ, one, zero);

            copyVec3Bits(readPtr(self + 0xf38u) + 0x30u, savedPos.ptr()->data());
            copyVec3Bits(readPtr(self + 0xf38u) + 0x3cu, savedPos.ptr()->data());
            writeU8(readPtr(self + 0xf38u) + 0x48u, 1u);
            writeU8(readPtr(self + 0xf38u) + 0x49u, 1u);
            writeU8(readPtr(self + 0xf38u) + 0x4au, 0u);

            if (readF32(self + 0x1124u) < readGuestF32(kSightRefreshTimerAddr)) {
                return;
            }
        }
    }

    if (!keepExistingTarget) {
        clearSightState(self);
    }
    writeU8(readPtr(self + 0xf38u) + 0x48u, 0u);

    u8* found = nullptr;
    u8* const groupA = readPtr(self + 0xf60u);
    if (groupA != nullptr && hasReadyTargetList(readPtr(groupA + 0x1c4u))) {
        botw::GuestLocal<std::array<u8, 20>> pred;
        writeU32(pred.ptr()->data() + 0x00u, 0xffffffffu);
        writeU32(pred.ptr()->data() + 0x04u, 0u);
        writeU32(pred.ptr()->data() + 0x08u, 0u);
        writeU32(pred.ptr()->data() + 0x0cu, 0u);
        writeU32(pred.ptr()->data() + 0x10u, 0x10008a44u);
        u8* const list = readPtr(readPtr(self + 0xf60u) + 0x1c4u);
        if (list != nullptr) {
            found = callPtr(kFnTargetListQuery, list, pred.ptr()->data());
        }
        callVoid(kFnTargetPredDtor, pred.ptr()->data(), 0u);
    }

    if (found == nullptr && hasReadyTargetList(readPtr(aiInfo + 0x1c4u))) {
        u8* const list = readPtr(aiInfo + 0x1c4u);
        if (list != nullptr && readS32(list + 0x00u) > 0) {
            found = callPtr(kFnTargetListAt, list, 0u);
        }
    }

    bool accepted = false;
    if (found != nullptr) {
        callVoid(kFnUpdateTargetRecord, self + 0x840u, found + 0x04u, found + 0x4cu, 0u);
        if (callU32(kFnCheckTargetVisibility, self, self + 0x844u, nullptr, nullptr, nullptr) !=
            0u) {
            accepted = true;
            botw::GuestLocal<std::array<u8, 20>> tempLink;
            callVoid(kFnLinkCtor, tempLink.ptr()->data());
            writeF32(tempLink.ptr()->data() + 0x0cu, zero);
            writeU8(tempLink.ptr()->data() + 0x10u, 0u);
            callVoid(kFnLinkBindActor, tempLink.ptr()->data(), self, 0u);

            botw::GuestLocal<std::array<u8, 12>> selfPos;
            writeU32(selfPos.ptr()->data() + 0x00u, readU32(self + 0x204u));
            writeU32(selfPos.ptr()->data() + 0x04u, readU32(self + 0x214u));
            writeU32(selfPos.ptr()->data() + 0x08u, readU32(self + 0x224u));
            const f32 dist = callF32(kFnCalcDistance, selfPos.ptr()->data(), found + 0x7cu);
            writeF32(tempLink.ptr()->data() + 0x0cu, dist);

            writeU8(readPtr(self + 0xf38u) + 0x48u, 1u);
            writeU8(readPtr(self + 0xf38u) + 0x49u, 1u);
            writeU8(readPtr(self + 0xf38u) + 0x4au, 0u);
            callVoid(kFnApplySightTarget, self, found);
            writeF32(self + 0x1128u, zero);
            writeF32(self + 0x1124u, zero);
            callVoid(kFnLinkReset, tempLink.ptr()->data());
        }
    }

    if (!accepted) {
        writeU8(readPtr(self + 0xf38u) + 0x48u, 0u);
        writeU8(readPtr(self + 0xf38u) + 0x4au, 0u);
        found = nullptr;
        callVoid(kFnLinkReset, self + 0x844u);
        writeU32(self + 0x8b0u, 0u);
    }

    if (readU8(readPtr(self + 0xf38u) + 0x48u) == 0u) {
        u8* const groupB = readPtr(self + 0xf60u);
        if (groupB != nullptr && hasReadyTargetList(readPtr(groupB + 0x1c8u))) {
            botw::GuestLocal<std::array<u8, 28>> pred;
            writeU32(pred.ptr()->data() + 0x00u, 0xffffffffu);
            writeU32(pred.ptr()->data() + 0x04u, 0u);
            writeU32(pred.ptr()->data() + 0x08u, 0u);
            writeU32(pred.ptr()->data() + 0x0cu, 0u);
            writeU32(pred.ptr()->data() + 0x10u, 0x101b11d8u);
            writePtr(pred.ptr()->data() + 0x14u, self);
            writeU8(pred.ptr()->data() + 0x18u, 0u);
            u8* const list = readPtr(readPtr(self + 0xf60u) + 0x1c8u);
            if (list != nullptr) {
                found = callPtr(kFnTargetListQuery, list, pred.ptr()->data());
            } else {
                found = nullptr;
            }
            writeU8(readPtr(self + 0xf38u) + 0x49u, found != nullptr ? 1u : 0u);
            callVoid(kFnTargetPredDtor, pred.ptr()->data(), 0u);
        } else if (hasReadyTargetList(readPtr(aiInfo + 0x1c8u))) {
            botw::GuestLocal<std::array<u8, 20>> pred;
            writeU32(pred.ptr()->data() + 0x00u, 0xffffffffu);
            writeU32(pred.ptr()->data() + 0x04u, 0u);
            writeU32(pred.ptr()->data() + 0x08u, 0u);
            writeU32(pred.ptr()->data() + 0x0cu, 0u);
            writeU32(pred.ptr()->data() + 0x10u, 0x10008a44u);
            u8* const list = readPtr(aiInfo + 0x1c8u);
            if (list != nullptr) {
                found = callPtr(kFnTargetListQuery, list, pred.ptr()->data());
            } else {
                found = nullptr;
            }
            writeU8(readPtr(self + 0xf38u) + 0x49u, found != nullptr ? 1u : 0u);
            callVoid(kFnTargetPredDtor, pred.ptr()->data(), 0u);
        } else {
            writeU8(readPtr(self + 0xf38u) + 0x49u, 0u);
        }

        if (found != nullptr) {
            copyVec3Bits(readPtr(self + 0xf38u) + 0x3cu, found + 0x7cu);
        }
    }

    if (readU8(self + 0x10e8u) != 0u) {
        writeU8(self + 0x10e8u, 0u);
        callVoid(kFnLinkReset, self + 0x10ccu);
        const u8* const vtbl = readPtr(self + 0x10ecu);
        callVoid(readU32(vtbl + 0x1cu), self + 0x10ccu);
    }
}

} // namespace uking

BOTW_EXPORT(0x02040768, &uking::constructSightActor_02040768);
BOTW_EXPORT(0x020415c8, &uking::launchProjectileAtTarget_020415c8);
BOTW_EXPORT(0x0204853c, &uking::tryAcquireSightTarget_0204853c);
BOTW_EXPORT(0x020489f8, &uking::checkLineOfSight_020489f8);
BOTW_EXPORT(0x020492b0, &uking::updateSightTarget_020492b0);
