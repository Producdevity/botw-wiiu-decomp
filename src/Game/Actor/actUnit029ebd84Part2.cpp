#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_029ebd84_part2 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kEmptyStringAddr = 0x10263a00u;

constexpr u32 kFixedStr48VtableAddr = 0x10184958u;
constexpr u32 kFixedStr64VtableAddr = 0x10184818u;

constexpr u32 kPhysicsDescVtableAddr = 0x101847bcu;
constexpr u32 kPhysicsShapeDescVtableAddr = 0x101849c8u;

constexpr u32 kStrAmiiboMgrAddr = 0x10184a18u;
constexpr u32 kStrUnderscoreIntFmtAddr = 0x10184bd8u;
constexpr u32 kStrEmptyHistoryAddr = 0x10184bddu;
constexpr u32 kStrAmiiboHistoryTotalAddr = 0x10184be0u;
constexpr u32 kStrAmiiboHistoryAddr = 0x10184bf8u;

constexpr u32 kConstSmallRadiusAddr = 0x10184a08u;
constexpr u32 kConstCapsuleHeightAddr = 0x10184a14u;
constexpr u32 kConstRayDownMultAddr = 0x10184aecu;

constexpr u32 kGlobalRayOffsetPadAddr = 0x104634b8u;
constexpr u32 kGlobalCapsuleRadiusAddr = 0x104634bcu;
constexpr u32 kGlobalRayDefaultDistAddr = 0x104634c0u;
constexpr u32 kGlobalRayForwardDistAddr = 0x104634c4u;
constexpr u32 kGlobalRayOriginHeightAddr = 0x104634c8u;
constexpr u32 kGlobalAimModeAAddr = 0x104634ccu;
constexpr u32 kGlobalAimModeBAddr = 0x104634cdu;

constexpr u32 kGlobalAmiiboUiPtrAddr = 0x10463798u;
constexpr u32 kGlobalGameDataMgrPtrAddr = 0x1046d5b0u;
constexpr u32 kGlobalWorldMgrPtrAddr = 0x1046f5e8u;

constexpr u32 kEnum13DataGuardAddr = 0x1048685cu;
constexpr u32 kEnum13GuardAddr = 0x10486860u;
constexpr u32 kEnum23DataGuardAddr = 0x10486864u;
constexpr u32 kEnum23GuardAddr = 0x10486868u;
constexpr u32 kEnum13HeaderAddr = 0x104896e0u;
constexpr u32 kEnum13DataAddr = 0x104896f8u;
constexpr u32 kEnum23HeaderAddr = 0x1048972cu;
constexpr u32 kEnum23DataAddr = 0x10489734u;

constexpr u32 kGlobalVec2ZeroAddr = 0x10549db0u;
constexpr u32 kGlobalVec3ZeroAddr = 0x10549dd0u;
constexpr u32 kGlobalVec3EyAddr = 0x10549de8u;
constexpr u32 kGlobalVec3OneAddr = 0x10549e00u;
constexpr u32 kGlobalEmptySafeStrAddr = 0x10549fecu;

constexpr u32 kMaxStrLen = 0x80000u;

constexpr std::array<u32, 13> kEnum13Values = {
    0x00ffffffu, 0x00010000u, 0x00010001u, 0x00010100u, 0x00010101u, 0x00010201u, 0x00010300u,
    0x00010500u, 0x00010800u, 0x00010700u, 0x00010600u, 0x00014000u, 0x00014100u,
};

constexpr std::array<u32, 23> kEnum23Values = {
    99999u, 4u,   22u,  14u,  23u,  27u,  591u, 851u, 852u, 854u, 856u, 859u,
    858u,   857u, 853u, 860u, 843u, 844u, 845u, 846u, 847u, 848u, 850u,
};

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 loadU8(const u8* base, u32 offset) { return *addOffset(base, offset); }

inline void storeU8(u8* base, u32 offset, u8 value) { *addOffset(base, offset) = value; }

inline u32 loadU32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) + offset)->get();
}

inline s32 loadS32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<s32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeU32(u8* base, u32 offset, u32 value) {
    botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline f32 loadF32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<f32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeF32(u8* base, u32 offset, f32 value) {
    botw::guest_to_host<botw::be<f32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline u8* loadPtr(const u8* base, u32 offset) {
    const u32 addr = loadU32(base, offset);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline u8 loadGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 loadGlobalU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void storeGlobalU32(u32 addr, u32 value) {
    botw::guest_to_host<botw::be<u32>>(addr)->set(value);
}

inline f32 loadGlobalF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline u8* loadGlobalPtr(u32 addr) {
    const u32 ptr = loadGlobalU32(addr);
    return ptr != 0u ? botw::guest_to_host<u8>(ptr) : nullptr;
}

inline f32 flipSignBit(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

inline f32 strictMulF32(f32 lhs, f32 rhs) {
    volatile f32 prod = lhs * rhs;
    return prod;
}

inline f32 invSqrt(f32 value) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * 0.5);
    const f32 nr = flipSignBit(std::fma(estSq, value, -3.0f));
    return nr * halfEst;
}

inline void assureTermination(u8* safeStr) {
    const u32 vtableAddr = loadU32(safeStr, 4u);
    const u32 vfn = loadGlobalU32(vtableAddr + 28u);
    botw::abi::call<void>(vfn, safeStr);
}

inline s32 scanLength(const u8* cstr, u8 nullCh) {
    s32 len = 0;
    const u8* cur = cstr;
    while (*cur != nullCh) {
        ++len;
        ++cur;
        if (static_cast<u32>(len) > kMaxStrLen)
            return 0;
    }
    return len;
}

inline void copyVec3Bits(u8* dst, const u8* src) {
    storeU32(dst, 0u, loadU32(src, 0u));
    storeU32(dst, 4u, loadU32(src, 4u));
    storeU32(dst, 8u, loadU32(src, 8u));
}

inline void writeNegatedGlobalVec3(u8* dst, u32 globalAddr) {
    storeF32(dst, 0u, flipSignBit(loadGlobalF32(globalAddr)));
    storeF32(dst, 4u, flipSignBit(loadGlobalF32(globalAddr + 4u)));
    storeF32(dst, 8u, flipSignBit(loadGlobalF32(globalAddr + 8u)));
}

inline void ensureEnum13Table() {
    if (loadGlobalU32(kEnum13GuardAddr) != 0u)
        return;

    storeGlobalU32(kEnum13GuardAddr, 1u);
    storeGlobalU32(kEnum13HeaderAddr, 0u);
    storeGlobalU32(kEnum13HeaderAddr + 4u, 0u);

    u8* mutex = botw::abi::call<u8*>(0x030ac77cu);
    botw::abi::call<void>(0x030bb668u, mutex);
    if (loadGlobalU32(kEnum13HeaderAddr + 4u) == 0u) {
        if (loadGlobalU32(kEnum13DataGuardAddr) == 0u) {
            storeGlobalU32(kEnum13DataGuardAddr, 1u);
            for (u32 i = 0u; i < kEnum13Values.size(); ++i)
                storeGlobalU32(kEnum13DataAddr + i * 4u, kEnum13Values[i]);
        }
        storeGlobalU32(kEnum13HeaderAddr, static_cast<u32>(kEnum13Values.size()));
        storeGlobalU32(kEnum13HeaderAddr + 4u, kEnum13DataAddr);
    }
    botw::abi::call<void>(0x030bb69cu, mutex);
}

inline void ensureEnum23Table() {
    if (loadGlobalU32(kEnum23GuardAddr) != 0u)
        return;

    storeGlobalU32(kEnum23GuardAddr, 1u);
    storeGlobalU32(kEnum23HeaderAddr, 0u);
    storeGlobalU32(kEnum23HeaderAddr + 4u, 0u);

    u8* mutex = botw::abi::call<u8*>(0x030ac77cu);
    botw::abi::call<void>(0x030bb668u, mutex);
    if (loadGlobalU32(kEnum23HeaderAddr + 4u) == 0u) {
        if (loadGlobalU32(kEnum23DataGuardAddr) == 0u) {
            storeGlobalU32(kEnum23DataGuardAddr, 1u);
            for (u32 i = 0u; i < kEnum23Values.size(); ++i)
                storeGlobalU32(kEnum23DataAddr + i * 4u, kEnum23Values[i]);
        }
        storeGlobalU32(kEnum23HeaderAddr, static_cast<u32>(kEnum23Values.size()));
        storeGlobalU32(kEnum23HeaderAddr + 4u, kEnum23DataAddr);
    }
    botw::abi::call<void>(0x030bb69cu, mutex);
}

inline void initFixedSafeString64(u8* buf, u8 nullCh) {
    storeU32(buf, 0u, botw::host_to_guest(addOffset(buf, 12u)));
    storeU32(buf, 4u, kBufferedSafeStringVtableAddr);
    storeU32(buf, 8u, 64u);
    botw::abi::call<void>(0x030b0fbcu, buf);
    storeU8(loadPtr(buf, 0u), 0u, nullCh);
    storeU32(buf, 4u, kFixedStr64VtableAddr);
}

} // namespace detail_029ebd84_part2
#endif

bool initAmiiboPhysics(u8* self, u8* physicsMgr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_029ebd84_part2;

    storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xbfu));

    botw::GuestLocal<std::array<u8, 184>> descBuf;
    descBuf.ptr()->fill(0u);
    u8* desc = descBuf.ptr()->data();

    storeU32(desc, 0x00u, kPhysicsDescVtableAddr);
    storeU32(desc, 0x04u, 3u);
    storeU32(desc, 0x08u, 2u);
    storeF32(desc, 0x0cu, 1.0f);

    storeU32(desc, 0x10u, loadGlobalU32(kGlobalVec3OneAddr));
    storeU32(desc, 0x14u, loadGlobalU32(kGlobalVec3OneAddr + 4u));
    storeU32(desc, 0x18u, loadGlobalU32(kGlobalVec3OneAddr + 8u));

    storeU32(desc, 0x1cu, loadGlobalU32(kGlobalVec3ZeroAddr));
    storeU32(desc, 0x20u, loadGlobalU32(kGlobalVec3ZeroAddr + 4u));
    storeU32(desc, 0x24u, loadGlobalU32(kGlobalVec3ZeroAddr + 8u));

    const f32 smallRadius = loadGlobalF32(kConstSmallRadiusAddr);
    storeF32(desc, 0x28u, 0.0f);
    storeF32(desc, 0x2cu, smallRadius);
    storeF32(desc, 0x30u, 1.0f);
    storeF32(desc, 0x34u, 1.0f);
    storeF32(desc, 0x38u, 200.0f);
    storeF32(desc, 0x3cu, 200.0f);
    storeF32(desc, 0x40u, -1.0f);
    storeF32(desc, 0x44u, 1.0f);
    storeF32(desc, 0x48u, 1.0f);
    storeF32(desc, 0x4cu, 1.0f);
    storeF32(desc, 0x50u, 1.0f);
    storeF32(desc, 0x54u, 1.0f);
    storeF32(desc, 0x58u, 1.0f);

    storeU8(desc, 0x5cu, 1u);
    storeU8(desc, 0x5du, 1u);
    storeU8(desc, 0x5eu, 0u);
    storeU32(desc, 0x60u, 0u);
    storeU32(desc, 0x64u, 2u);
    storeU32(desc, 0x68u, 15u);
    storeU32(desc, 0x6cu, 0u);
    storeU32(desc, 0x70u, 0u);
    storeU32(desc, 0x74u, 0x80000000u);
    storeU8(desc, 0x78u, 0u);
    storeU8(desc, 0x79u, 0u);
    storeU8(desc, 0x7au, 0u);
    storeU8(desc, 0x7bu, 0u);
    storeU8(desc, 0x7cu, 0u);

    storeU32(desc, 0x80u, kPhysicsShapeDescVtableAddr);
    storeF32(desc, 0x84u, 0.0f);
    storeF32(desc, 0x88u, 0.0f);
    storeF32(desc, 0x8cu, 0.0f);
    storeF32(desc, 0x90u, loadGlobalF32(kGlobalCapsuleRadiusAddr));
    storeF32(desc, 0x94u, 0.0f);
    storeF32(desc, 0x98u, loadGlobalF32(kConstCapsuleHeightAddr));
    storeF32(desc, 0x9cu, 0.0f);
    storeF32(desc, 0xa0u, smallRadius);
    storeU32(desc, 0xa4u, 0u);

    u8* emptySafeStr = botw::guest_to_host<u8>(kGlobalEmptySafeStrAddr);
    assureTermination(emptySafeStr);
    storeU32(desc, 0xa8u, loadU32(emptySafeStr, 0u));
    storeU32(desc, 0xacu, 0u);
    storeU32(desc, 0xb0u, 0u);
    storeU8(desc, 0xb4u, 0u);

    u8* body = botw::abi::call<u8*>(0x03491a44u, desc, physicsMgr);
    storeU32(self, 204u, botw::host_to_guest(body));
    if (body == nullptr)
        return false;

    botw::GuestLocal<std::array<u8, 8>> nameStr;
    storeU32(nameStr.ptr()->data(), 0u, kStrAmiiboMgrAddr);
    storeU32(nameStr.ptr()->data(), 4u, kSafeStringVtableAddr);

    u8* layerObj =
        botw::abi::call<u8*>(0x034c97f0u, physicsMgr, 256u, nameStr.ptr()->data(), 0u, 0u);
    storeU32(self, 208u, botw::host_to_guest(layerObj));

    constexpr std::array<u32, 5> kLayerIds = {0u, 2u, 8u, 9u, 12u};
    for (u32 idx = 0u; idx < kLayerIds.size(); ++idx) {
        if (idx != 0u)
            layerObj = loadPtr(self, 208u);

        botw::GuestLocal<botw::be<u32>> maskArg;
        botw::GuestLocal<botw::be<u32>> wordArg;
        maskArg.ptr()->set(kLayerIds[idx]);
        const u32 mask = botw::abi::call<u32>(0x0332ec0cu, maskArg.ptr());
        wordArg.ptr()->set(kLayerIds[idx]);
        const u32 wordIdx = botw::abi::call<u32>(0x0332ebe4u, wordArg.ptr());
        const u32 wordOff = (wordIdx < 2u) ? (wordIdx * 4u) : 0u;

        storeU32(layerObj, 12u + wordOff, loadU32(layerObj, 12u + wordOff) | mask);
        storeU32(layerObj, 20u + wordOff, loadU32(layerObj, 20u + wordOff) & ~mask);
    }

    return true;
#else
    (void)self;
    (void)physicsMgr;
    return false;
#endif
}

void updateAmiiboPlacement(u8* self, u8* inputHandle) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_029ebd84_part2;

    storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xf7u));
    if (inputHandle == nullptr)
        return;

    if (botw::abi::call<u32>(0x02d33c48u, inputHandle) != 0u) {
        if (botw::abi::call<u32>(0x034253d4u, loadGlobalPtr(kGlobalWorldMgrPtrAddr)) == 0u)
            return;
    }

    if (botw::abi::call<u32>(0x02d33c20u, inputHandle) == 0u &&
        botw::abi::call<u32>(0x02d33c34u, inputHandle) == 0u) {
        storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xfeu));
        botw::abi::call<void>(0x029e60c4u, self);
        return;
    }

    u8 flags = loadU8(self, 200u);
    if ((flags & 1u) == 0u) {
        if (botw::abi::call<u32>(0x02d33c20u, inputHandle) == 0u) {
            flags = loadU8(self, 200u);
        } else {
            if (botw::abi::call<u32>(0x029e5ebcu, self) == 0u) {
                botw::abi::call<void>(0x030731ecu, 26u);
                botw::abi::call<void>(0x02a2cc34u, loadGlobalPtr(kGlobalAmiiboUiPtrAddr));
                return;
            }
            flags = static_cast<u8>(loadU8(self, 200u) | 1u);
            storeU8(self, 200u, flags);
        }
    }

    if ((flags & 1u) == 0u) {
        botw::abi::call<void>(0x029e60c4u, self);
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> screenCenterBuf;
    botw::GuestLocal<std::array<u8, 8>> screenPosBuf;
    botw::GuestLocal<std::array<u8, 12>> camDirBuf;
    botw::GuestLocal<std::array<u8, 12>> camPosBuf;
    u8* screenCenter = screenCenterBuf.ptr()->data();
    u8* screenPos = screenPosBuf.ptr()->data();
    u8* camDir = camDirBuf.ptr()->data();
    u8* camPos = camPosBuf.ptr()->data();

    storeF32(screenCenter, 0u, 0.0f);
    storeF32(screenCenter, 4u, 0.0f);
    storeU32(screenPos, 0u, loadGlobalU32(kGlobalVec2ZeroAddr));
    storeU32(screenPos, 4u, loadGlobalU32(kGlobalVec2ZeroAddr + 4u));

    botw::abi::call<void>(0x02e58a48u, screenPos, screenCenter);
    botw::abi::call<void>(0x02e65f88u, screenPos, camDir);
    botw::abi::call<void>(0x03191eb0u, camPos);

    if (botw::abi::call<u32>(0x02d33c34u, inputHandle) != 0u ||
        botw::abi::call<u32>(0x02d33c20u, inputHandle) == 0u) {
        storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xfeu));
        botw::abi::call<void>(0x029e60c4u, self);
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> hitPosBuf;
    botw::GuestLocal<std::array<u8, 12>> hitNormalBuf;
    botw::GuestLocal<std::array<u8, 12>> dispPosBuf;
    botw::GuestLocal<std::array<u8, 12>> dispNormalBuf;
    hitPosBuf.ptr()->fill(0u);
    hitNormalBuf.ptr()->fill(0u);
    dispPosBuf.ptr()->fill(0u);
    dispNormalBuf.ptr()->fill(0u);
    u8* hitPos = hitPosBuf.ptr()->data();
    u8* hitNormal = hitNormalBuf.ptr()->data();
    u8* dispPos = dispPosBuf.ptr()->data();
    u8* dispNormal = dispNormalBuf.ptr()->data();

    u32 hitValid = 0u;
    if (loadGlobalU8(kGlobalAimModeAAddr) != 0u) {
        const f32 originHeight = loadGlobalF32(kGlobalRayOriginHeightAddr);
        const u8* playerPos = botw::abi::call<const u8*>(0x02b62a40u);

        botw::GuestLocal<std::array<u8, 12>> rayOriginBuf;
        botw::GuestLocal<std::array<u8, 12>> flatDirBuf;
        u8* rayOrigin = rayOriginBuf.ptr()->data();
        u8* flatDir = flatDirBuf.ptr()->data();

        storeF32(rayOrigin, 0u, loadF32(playerPos, 0u) + 0.0f);
        storeF32(rayOrigin, 4u, loadF32(playerPos, 4u) + originHeight);
        storeU32(rayOrigin, 8u, loadU32(playerPos, 8u));

        const f32 dx = loadF32(camDir, 0u);
        const f32 dz = loadF32(camDir, 8u);
        storeF32(flatDir, 0u, dx);
        storeF32(flatDir, 4u, 0.0f);
        storeF32(flatDir, 8u, dz);

        const f32 lenSq = std::fma(dx, dx, dz * dz);
        if (lenSq > 0.0f) {
            const f32 inv = invSqrt(lenSq);
            storeF32(flatDir, 8u, loadF32(flatDir, 8u) * inv);
            storeF32(flatDir, 0u, loadF32(flatDir, 0u) * inv);
            storeF32(flatDir, 4u, loadF32(flatDir, 4u) * inv);
        }

        const f32 forwardDist = loadGlobalF32(kGlobalRayForwardDistAddr);
        const u32 hitFirst = botw::abi::call<u32>(0x029e624cu, self, hitPos, hitNormal, rayOrigin,
                                                  flatDir, forwardDist);

        botw::GuestLocal<std::array<u8, 12>> downDirBuf;
        u8* downDir = downDirBuf.ptr()->data();

        if (hitFirst != 0u) {
            copyVec3Bits(dispPos, hitPos);
            copyVec3Bits(dispNormal, hitNormal);

            const f32 offsetScale =
                loadGlobalF32(kGlobalCapsuleRadiusAddr) + loadGlobalF32(kGlobalRayOffsetPadAddr);
            storeF32(rayOrigin, 0u,
                     loadF32(hitPos, 0u) + strictMulF32(loadF32(hitNormal, 0u), offsetScale));
            storeF32(rayOrigin, 4u,
                     loadF32(hitPos, 4u) + strictMulF32(loadF32(hitNormal, 4u), offsetScale));
            storeF32(rayOrigin, 8u,
                     loadF32(hitPos, 8u) + strictMulF32(loadF32(hitNormal, 8u), offsetScale));

            writeNegatedGlobalVec3(downDir, kGlobalVec3EyAddr);
            const f32 downDist =
                loadGlobalF32(kGlobalRayOriginHeightAddr) * loadGlobalF32(kConstRayDownMultAddr);
            hitValid = botw::abi::call<u32>(0x029e624cu, self, hitPos, hitNormal, rayOrigin,
                                            downDir, downDist);
            storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xf7u));
        } else {
            const f32 stepLen = loadGlobalF32(kGlobalRayForwardDistAddr);
            storeF32(rayOrigin, 0u,
                     loadF32(rayOrigin, 0u) + strictMulF32(loadF32(flatDir, 0u), stepLen));
            storeF32(rayOrigin, 4u,
                     loadF32(rayOrigin, 4u) + strictMulF32(loadF32(flatDir, 4u), stepLen));
            storeF32(rayOrigin, 8u,
                     loadF32(rayOrigin, 8u) + strictMulF32(loadF32(flatDir, 8u), stepLen));

            writeNegatedGlobalVec3(downDir, kGlobalVec3EyAddr);
            const f32 downDist =
                loadGlobalF32(kGlobalRayOriginHeightAddr) * loadGlobalF32(kConstRayDownMultAddr);
            hitValid = botw::abi::call<u32>(0x029e624cu, self, hitPos, hitNormal, rayOrigin,
                                            downDir, downDist);
            storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xf7u));
            copyVec3Bits(dispPos, hitPos);
            copyVec3Bits(dispNormal, hitNormal);
        }
    } else if (loadGlobalU8(kGlobalAimModeBAddr) != 0u) {
        const f32 originHeight = loadGlobalF32(kGlobalRayOriginHeightAddr);
        const u8* playerPos = botw::abi::call<const u8*>(0x02b62a40u);

        botw::GuestLocal<std::array<u8, 12>> rayOriginBuf;
        u8* rayOrigin = rayOriginBuf.ptr()->data();
        storeF32(rayOrigin, 0u, loadF32(playerPos, 0u) + 0.0f);
        storeF32(rayOrigin, 4u, loadF32(playerPos, 4u) + originHeight);
        storeU32(rayOrigin, 8u, loadU32(playerPos, 8u));

        const u8* playerMtx = botw::abi::call<const u8*>(0x02b62a60u);
        botw::GuestLocal<std::array<u8, 12>> forwardDirBuf;
        u8* forwardDir = forwardDirBuf.ptr()->data();
        storeU32(forwardDir, 0u, loadU32(playerMtx, 8u));
        storeU32(forwardDir, 4u, loadU32(playerMtx, 24u));
        storeU32(forwardDir, 8u, loadU32(playerMtx, 40u));

        hitValid = botw::abi::call<u32>(0x029e624cu, self, hitPos, hitNormal, rayOrigin, forwardDir,
                                        loadGlobalF32(kGlobalRayForwardDistAddr));
        if (hitValid == 0u) {
            botw::GuestLocal<std::array<u8, 12>> downDirBuf;
            u8* downDir = downDirBuf.ptr()->data();
            writeNegatedGlobalVec3(downDir, kGlobalVec3EyAddr);
            const f32 yOff = loadGlobalF32(kGlobalRayOriginHeightAddr);
            hitValid = botw::abi::call<u32>(0x029e624cu, self, hitPos, hitNormal, hitPos, downDir,
                                            yOff + yOff);
        }
        storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xf7u));
    } else {
        hitValid = botw::abi::call<u32>(0x029e624cu, self, hitPos, hitNormal, camPos, camDir,
                                        loadGlobalF32(kGlobalRayDefaultDistAddr));
        storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) & 0xf7u));
    }

    if (hitValid == 0u) {
        botw::abi::call<void>(0x029e677cu, self, 3u, dispPos,
                              botw::guest_to_host<const u8>(kGlobalVec3EyAddr));
        return;
    }

    if (botw::abi::call<u32>(0x034253d4u, loadGlobalPtr(kGlobalWorldMgrPtrAddr)) != 0u &&
        botw::abi::call<u32>(0x029e63ecu, self, hitPos) != 0u) {
        botw::abi::call<void>(0x029e677cu, self, 1u, dispPos, dispNormal);
        storeU32(self, 84u, loadU32(hitPos, 8u));
        storeU32(self, 76u, loadU32(hitPos, 0u));
        storeU32(self, 80u, loadU32(hitPos, 4u));
        storeU8(self, 200u, static_cast<u8>(loadU8(self, 200u) | 0x0au));
        return;
    }

    botw::abi::call<void>(0x029e677cu, self, 2u, dispPos, dispNormal);
#else
    (void)self;
    (void)inputHandle;
#endif
}

void formatAmiiboHistoryEntry(u8* outBufStr, u8* entry) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_029ebd84_part2;

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    storeU8(loadPtr(outBufStr, 0u), 0u, nullCh);

    const u32 outBufAddr = loadU32(outBufStr, 0u);
    assureTermination(outBufStr);
    const s32 curLen = scanLength(loadPtr(outBufStr, 0u), nullCh);
    const s32 insertPos = (curLen < 0) ? 0 : curLen;

    assureTermination(entry);
    s32 srcLen = scanLength(loadPtr(entry, 0u), nullCh);
    const s32 avail = loadS32(outBufStr, 8u) - insertPos;
    if (srcLen >= avail)
        srcLen = avail - 1;

    if (srcLen > 0) {
        assureTermination(entry);
        botw::abi::call<void>(kOSBlockMoveAddr,
                              botw::guest_to_host<u8>(outBufAddr + static_cast<u32>(insertPos)),
                              loadPtr(entry, 0u), static_cast<u32>(srcLen), 0u);
        if (insertPos + srcLen > curLen) {
            storeU8(botw::guest_to_host<u8>(outBufAddr), static_cast<u32>(insertPos + srcLen),
                    nullCh);
        }
    }

    ensureEnum13Table();
    const u32 idx0 = loadU32(entry, 60u);
    const u32 count0 = loadGlobalU32(kEnum13HeaderAddr);
    u32 tableAddr0 = loadGlobalU32(kEnum13HeaderAddr + 4u);
    if (idx0 < count0)
        tableAddr0 += idx0 * 4u;
    botw::abi::call<void>(0x030b0f34u, outBufStr,
                          botw::guest_to_host<const u8>(kStrUnderscoreIntFmtAddr),
                          loadGlobalU32(tableAddr0));

    ensureEnum23Table();
    const u32 idx1 = loadU32(entry, 64u);
    const u32 count1 = loadGlobalU32(kEnum23HeaderAddr);
    u32 tableAddr1 = loadGlobalU32(kEnum23HeaderAddr + 4u);
    if (idx1 < count1)
        tableAddr1 += idx1 * 4u;
    botw::abi::call<void>(0x030b0f34u, outBufStr,
                          botw::guest_to_host<const u8>(kStrUnderscoreIntFmtAddr),
                          loadGlobalU32(tableAddr1));

    botw::abi::call<void>(0x030b0f34u, outBufStr,
                          botw::guest_to_host<const u8>(kStrUnderscoreIntFmtAddr),
                          loadU32(entry, 68u));
#else
    (void)outBufStr;
    (void)entry;
#endif
}

void recordAmiiboTouchHistory(u8* self, u8* amiiboInfo, u8* flagNameStr, u32 resetAll) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_029ebd84_part2;

    u8* gdtMgr = loadGlobalPtr(kGlobalGameDataMgrPtrAddr);
    if (gdtMgr == nullptr)
        return;

    botw::GuestLocal<botw::be<s32>> historyLenLocal;
    historyLenLocal.ptr()->set(-1);
    botw::abi::call<void>(0x03210630u, loadPtr(loadPtr(gdtMgr, 1804u), 0u), historyLenLocal.ptr(),
                          flagNameStr);

    botw::GuestLocal<std::array<u8, 72>> entryBuf;
    u8* entry = entryBuf.ptr()->data();
    storeU32(entry, 0u, botw::host_to_guest(addOffset(entry, 12u)));
    storeU32(entry, 4u, kBufferedSafeStringVtableAddr);
    storeU32(entry, 8u, 48u);
    botw::abi::call<void>(0x030b0fbcu, entry);

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    storeU8(loadPtr(entry, 0u), 0u, nullCh);
    storeU32(entry, 4u, kFixedStr48VtableAddr);
    storeU32(entry, 60u, 0u);
    storeU32(entry, 64u, 0u);

    u8* srcIdStr = addOffset(amiiboInfo, 228u);
    const u32 dstBufAddr = loadU32(entry, 0u);
    assureTermination(srcIdStr);
    const u32 srcBufAddr = loadU32(srcIdStr, 0u);
    if (dstBufAddr != srcBufAddr) {
        assureTermination(srcIdStr);
        s32 len = scanLength(loadPtr(srcIdStr, 0u), nullCh);
        const s32 cap = loadS32(entry, 8u);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(kOSBlockMoveAddr, botw::guest_to_host<u8>(dstBufAddr),
                              botw::guest_to_host<u8>(srcBufAddr), static_cast<u32>(len), 0u);
        storeU8(botw::guest_to_host<u8>(dstBufAddr), static_cast<u32>(len), nullCh);
    }

    storeU32(entry, 60u, loadU32(amiiboInfo, 0u));
    storeU32(entry, 64u, loadU32(amiiboInfo, 4u));

    if (resetAll != 0u) {
        storeU32(entry, 68u, 0u);
        for (s32 idx = 0; idx < historyLenLocal.ptr()->get(); ++idx) {
            if (idx == 0) {
                storeU32(entry, 68u, 1u);
                botw::GuestLocal<std::array<u8, 76>> fmtStrBuf;
                u8* fmtStr = fmtStrBuf.ptr()->data();
                initFixedSafeString64(fmtStr, nullCh);
                formatAmiiboHistoryEntry(fmtStr, entry);
                assureTermination(fmtStr);
                botw::abi::call<void>(0x03204744u, gdtMgr, loadPtr(fmtStr, 0u), flagNameStr, 0u);
            } else {
                botw::abi::call<void>(0x03204744u, gdtMgr,
                                      botw::guest_to_host<const u8>(kStrEmptyHistoryAddr),
                                      flagNameStr, static_cast<u32>(idx));
            }
        }
        return;
    }

    s32 matchIdx = -1;
    bool foundMatch = false;
    if (historyLenLocal.ptr()->get() > 0) {
        storeU32(entry, 68u, 0u);
        for (s32 idx = 0; idx < historyLenLocal.ptr()->get(); ++idx) {
            botw::GuestLocal<botw::be<u32>> existingPtrLocal;
            existingPtrLocal.ptr()->set(0u);
            const u32 ok = botw::abi::call<u32>(
                0x0320ffc0u, loadPtr(loadPtr(gdtMgr, 1808u), 0u), existingPtrLocal.ptr(),
                flagNameStr, static_cast<u32>(idx), static_cast<u32>(loadU8(gdtMgr, 1812u)), 1u);
            if (ok == 0u)
                continue;

            const u32 existingAddr = existingPtrLocal.ptr()->get();
            botw::GuestLocal<std::array<u8, 8>> existingStrBuf;
            u8* existingStr = existingStrBuf.ptr()->data();
            storeU32(existingStr, 0u, existingAddr);
            storeU32(existingStr, 4u, kSafeStringVtableAddr);

            if (loadU8(botw::guest_to_host<const u8>(existingAddr), 0u) == nullCh)
                break;

            const u32 safeAssureFn = loadGlobalU32(kSafeStringVtableAddr + 28u);
            botw::abi::call<void>(safeAssureFn, existingStr);
            const s32 hayLen = scanLength(loadPtr(existingStr, 0u), nullCh);

            assureTermination(srcIdStr);
            const s32 needleLen = scanLength(loadPtr(srcIdStr, 0u), nullCh);
            const s32 maxStart = hayLen - needleLen;
            if (maxStart < 0)
                continue;

            s32 foundPos = -1;
            for (s32 pos = 0; pos <= maxStart; ++pos) {
                botw::GuestLocal<std::array<u8, 8>> subStrBuf;
                u8* subStr = subStrBuf.ptr()->data();
                storeU32(subStr, 0u, loadU32(existingStr, 0u) + static_cast<u32>(pos));
                storeU32(subStr, 4u, kSafeStringVtableAddr);
                botw::abi::call<void>(safeAssureFn, subStr);
                assureTermination(subStr);
                const u32 subAddr = loadU32(subStr, 0u);
                assureTermination(srcIdStr);
                const u32 needleAddr = loadU32(srcIdStr, 0u);

                if (subAddr == needleAddr || needleLen <= 0) {
                    foundPos = pos;
                    break;
                }

                const u8* subChars = botw::guest_to_host<const u8>(subAddr);
                const u8* needleChars = botw::guest_to_host<const u8>(needleAddr);
                bool matched = true;
                for (s32 k = 0; k < needleLen; ++k) {
                    if (subChars[k] != needleChars[k]) {
                        matched = false;
                        break;
                    }
                    if (subChars[k] == nullCh)
                        break;
                }
                if (matched) {
                    foundPos = pos;
                    break;
                }
            }

            if (foundPos != -1) {
                if (botw::abi::call<u32>(0x029e7530u, entry, existingStr) == 0u) {
                    botw::GuestLocal<std::array<u8, 8>> clearNameBuf;
                    storeU32(clearNameBuf.ptr()->data(), 0u, kStrAmiiboHistoryAddr);
                    storeU32(clearNameBuf.ptr()->data(), 4u, kSafeStringVtableAddr);
                    botw::abi::call<void>(0x029e9d44u, self, clearNameBuf.ptr()->data());
                    storeU32(clearNameBuf.ptr()->data(), 0u, kStrAmiiboHistoryTotalAddr);
                    storeU32(clearNameBuf.ptr()->data(), 4u, kSafeStringVtableAddr);
                    botw::abi::call<void>(0x029e9d44u, self, clearNameBuf.ptr()->data());
                    break;
                }
                const u32 prevCount = loadU32(entry, 68u);
                matchIdx = idx;
                if (matchIdx < 0)
                    break;
                storeU32(entry, 68u, prevCount + 1u);
                foundMatch = true;
                break;
            }
        }
    }

    if (!foundMatch)
        storeU32(entry, 68u, 1u);

    const s32 totalCount = historyLenLocal.ptr()->get();
    for (s32 idx = totalCount - 1; idx >= 0; --idx) {
        botw::GuestLocal<botw::be<u32>> shiftPtrLocal;
        shiftPtrLocal.ptr()->set(0u);
        const u32 ok = botw::abi::call<u32>(0x0320ffc0u, loadPtr(loadPtr(gdtMgr, 1808u), 0u),
                                            shiftPtrLocal.ptr(), flagNameStr, static_cast<u32>(idx),
                                            static_cast<u32>(loadU8(gdtMgr, 1812u)), 1u);
        if (ok == 0u)
            continue;

        const u32 shiftAddr = shiftPtrLocal.ptr()->get();
        botw::GuestLocal<std::array<u8, 8>> shiftStrBuf;
        u8* shiftStr = shiftStrBuf.ptr()->data();
        storeU32(shiftStr, 0u, shiftAddr);
        storeU32(shiftStr, 4u, kSafeStringVtableAddr);

        if (loadU8(botw::guest_to_host<const u8>(shiftAddr), 0u) != nullCh &&
            (matchIdx < 0 || idx < matchIdx)) {
            botw::abi::call<void>(loadGlobalU32(kSafeStringVtableAddr + 28u), shiftStr);
            botw::abi::call<void>(0x03204744u, gdtMgr, loadPtr(shiftStr, 0u), flagNameStr,
                                  static_cast<u32>(idx + 1));
        }
    }

    botw::GuestLocal<std::array<u8, 76>> fmtStrBuf;
    u8* fmtStr = fmtStrBuf.ptr()->data();
    initFixedSafeString64(fmtStr, nullCh);
    formatAmiiboHistoryEntry(fmtStr, entry);
    assureTermination(fmtStr);
    botw::abi::call<void>(0x03204744u, gdtMgr, loadPtr(fmtStr, 0u), flagNameStr, 0u);
#else
    (void)self;
    (void)amiiboInfo;
    (void)flagNameStr;
    (void)resetAll;
#endif
}

u8* getAmiiboSeriesEnumTable() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_029ebd84_part2;

    ensureEnum23Table();
    return botw::guest_to_host<u8>(kEnum23HeaderAddr);
#else
    return nullptr;
#endif
}

} // namespace uking

BOTW_EXPORT(0x029e5998, &uking::initAmiiboPhysics);
BOTW_EXPORT(0x029e68ac, &uking::updateAmiiboPlacement);
BOTW_EXPORT(0x029e950c, &uking::formatAmiiboHistoryEntry);
BOTW_EXPORT(0x029e9de8, &uking::recordAmiiboTouchHistory);
BOTW_EXPORT(0x029ed6e8, &uking::getAmiiboSeriesEnumTable);
