// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

namespace detail_ksysUnit031c0f4c {

#if BOTW_GUEST_LAYOUT

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kFixedSafeString64BaseVtableAddr = 0x1028f890u;
constexpr u32 kFixedSafeString64VtableAddr = 0x1028f8c0u;
constexpr u32 kActorRttiBaseAddr = 0x1028f8f8u;
constexpr u32 kEventActorVtableAddr = 0x1028fc80u;

constexpr u32 kFloatZeroAddr = 0x1028fb08u;
constexpr u32 kFloatPosEpsAddr = 0x1028fb20u;
constexpr u32 kFloatNegEpsAddr = 0x1028fb24u;
constexpr u32 kFloatRayStartYAddr = 0x1028fb30u;
constexpr u32 kFloatRayEndYAddr = 0x1028fb34u;
constexpr u32 kFloatHalfAddr = 0x1028fb38u;
constexpr u32 kFloatThreeAddr = 0x1028fb3cu;
constexpr u32 kFloatSlopeAngleAddr = 0x1028fb40u;

constexpr u32 kStrCurrentActorNameAddr = 0x1028fbe8u;
constexpr u32 kStrDungeonClearSealAddr = 0x1028fbfcu;

constexpr u32 kEventMgrInstanceAddr = 0x1046d3acu;
constexpr u32 kActorRttiInitFlagAddr = 0x10485cd8u;
constexpr u32 kActorRttiInfoAddr = 0x10485cdcu;

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

void writeGuestF32(u32 addr, f32 value) { writeGuestU32(addr, std::bit_cast<u32>(value)); }

f32 strictMulF32(f32 a, f32 b) {
    const volatile f32 prod = a * b;
    return prod;
}

f32 invSqrtNewton(f32 x) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(readGuestF32(kFloatHalfAddr)));
    const f32 corr = -std::fmaf(estSq, x, -readGuestF32(kFloatThreeAddr));
    return corr * halfEst;
}

void initFixedSafeString64(u32 strAddr) {
    u32 addr = strAddr;
    if (addr == 0u) {
        addr = botw::abi::call<u32>(0x0308e578u, 76u);
        if (addr == 0u) {
            return;
        }
    }
    writeGuestU32(addr + 0u, addr + 12u);
    writeGuestU32(addr + 4u, kSafeStringVtableAddr);
    writeGuestU32(addr + 8u, 64u);
    writeGuestU32(addr + 4u, kBufferedSafeStringVtableAddr);
    botw::abi::call<void>(0x030b0fbcu, toHostPtr(addr));
    writeGuestU32(addr + 4u, kFixedSafeString64BaseVtableAddr);
    writeGuestU8(readGuestU32(addr + 0u), readGuestU8(kEmptyCharAddr));
    writeGuestU32(addr + 4u, kFixedSafeString64VtableAddr);
}

void copySafeStringField(u32 dstFieldAddr, u32 srcSafeStrAddr) {
    const u32 dstBuf = readGuestU32(dstFieldAddr + 0u);
    const u32 vtblFirst = readGuestU32(srcSafeStrAddr + 4u);
    botw::abi::call<void>(readGuestU32(vtblFirst + 0x1cu), toHostPtr(srcSafeStrAddr));
    const u32 srcBuf = readGuestU32(srcSafeStrAddr + 0u);
    if (dstBuf == srcBuf) {
        return;
    }

    const u32 vtblSecond = readGuestU32(srcSafeStrAddr + 4u);
    botw::abi::call<void>(readGuestU32(vtblSecond + 0x1cu), toHostPtr(srcSafeStrAddr));
    u32 scanAddr = readGuestU32(srcSafeStrAddr + 0u);
    const u8 nulByte = readGuestU8(kEmptyCharAddr);
    s32 len = 0;
    if (readGuestU8(scanAddr) != nulByte) {
        do {
            ++len;
            ++scanAddr;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        } while (readGuestU8(scanAddr) != nulByte);
    }

    const s32 cap = readGuestS32(dstFieldAddr + 8u);
    if (len >= cap) {
        len = cap - 1;
    }
    botw::abi::call<void>(kOSBlockMoveAddr, toHostPtr(dstBuf), toHostPtr(srcBuf),
                          static_cast<u32>(len), 0u);
    writeGuestU8(dstBuf + static_cast<u32>(len), nulByte);
}

void initActorPtrArray(u32 arrAddr) {
    u32 addr = arrAddr;
    if (addr == 0u) {
        addr = botw::abi::call<u32>(0x0308e578u, 12u);
        if (addr == 0u) {
            return;
        }
    }
    writeGuestU32(addr + 4u, 0u);
    writeGuestU32(addr + 0u, 0u);
    writeGuestU32(addr + 8u, 0u);
}

void addRayLayers(u32 rayAddr, u32 layerSlotAddr, const u32* layers, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        writeGuestU32(layerSlotAddr, layers[i]);
        botw::abi::call<void>(0x034c9b4cu, toHostPtr(rayAddr), toHostPtr(layerSlotAddr));
    }
}

bool vecDiffExceedsEps(u32 posAAddr, u32 posBAddr, f32 negEps, f32 posEps) {
    for (u32 comp = 0u; comp < 3u; ++comp) {
        const f32 diff = readGuestF32(posAAddr + comp * 4u) - readGuestF32(posBAddr + comp * 4u);
        if (negEps > diff || diff > posEps) {
            return true;
        }
    }
    return false;
}

u32 castActorRtti(u32 actorAddr) {
    if (readGuestU32(kActorRttiInitFlagAddr) == 0u) {
        writeGuestU32(kActorRttiInfoAddr, kActorRttiBaseAddr);
        writeGuestU32(kActorRttiInitFlagAddr, 1u);
    }
    if (actorAddr == 0u) {
        return 0u;
    }
    const u32 vtbl = readGuestU32(actorAddr + 0xe8u);
    const u32 matched = botw::abi::call<u32>(readGuestU32(vtbl + 0x0cu), toHostPtr(actorAddr),
                                             toHostPtr(kActorRttiInfoAddr));
    return (matched != 0u) ? actorAddr : 0u;
}

#endif

} // namespace detail_ksysUnit031c0f4c

u8* constructEventActor031bbcf8(u8* self, u8* resActor, u8* owner, u8* heap) {
#if !BOTW_GUEST_LAYOUT
    (void)resActor;
    (void)owner;
    (void)heap;
    return self;
#else
    using namespace detail_ksysUnit031c0f4c;

    u32 selfAddr = toGuestAddr(self);
    const u32 resActorAddr = toGuestAddr(resActor);
    const u32 ownerAddr = toGuestAddr(owner);
    const u32 heapAddr = toGuestAddr(heap);

    if (selfAddr == 0u) {
        selfAddr = botw::abi::call<u32>(0x0308e578u, 384u);
        if (selfAddr == 0u) {
            return nullptr;
        }
    }

    writeGuestU32(selfAddr + 0x17cu, kEventActorVtableAddr);
    botw::abi::call<void>(0x0378dca0u, toHostPtr(selfAddr));
    botw::abi::call<void>(0x0378c550u, toHostPtr(selfAddr + 12u));

    initFixedSafeString64(selfAddr + 0x14u);
    initFixedSafeString64(selfAddr + 0x60u);

    writeGuestU32(selfAddr + 0xacu, 0u);
    initActorPtrArray(selfAddr + 0xb4u);
    initActorPtrArray(selfAddr + 0xc0u);

    writeGuestU32(selfAddr + 0xd0u, ownerAddr);
    writeGuestU32(selfAddr + 0xccu, readGuestU32(resActorAddr + 0u));

    if (selfAddr + 0xd4u == 0u) {
        botw::abi::call<u32>(0x0308e578u, 48u);
    }
    if (selfAddr + 0x104u == 0u) {
        botw::abi::call<u32>(0x0308e578u, 48u);
    }
    if (selfAddr + 0x134u == 0u) {
        botw::abi::call<u32>(0x0308e578u, 48u);
    }

    writeGuestU32(selfAddr + 0x174u, 0u);
    writeGuestU8(selfAddr + 0x16au, 0u);
    writeGuestU8(selfAddr + 0x16cu, 0u);
    writeGuestU32(selfAddr + 0x164u, 0u);
    writeGuestU8(selfAddr + 0x168u, 0u);
    writeGuestU8(selfAddr + 0x169u, 0u);
    writeGuestU32(selfAddr + 0x170u, 0u);
    writeGuestU8(selfAddr + 0x16bu, 0u);

    u32 flagsAddr = selfAddr + 0x178u;
    if (flagsAddr == 0u) {
        flagsAddr = botw::abi::call<u32>(0x0308e578u, 4u);
    }
    if (flagsAddr != 0u) {
        writeGuestU32(flagsAddr, 0u);
    }

    botw::GuestLocal<std::array<u8, 8>> tmpStr{};
    const u32 tmpStrAddr = toGuestAddr(tmpStr.ptr()->data());
    botw::abi::call<void>(0x031edbb8u, toHostPtr(resActorAddr), toHostPtr(tmpStrAddr));
    copySafeStringField(selfAddr + 0x14u, tmpStrAddr);

    botw::abi::call<void>(0x031edc10u, toHostPtr(resActorAddr), toHostPtr(tmpStrAddr));
    copySafeStringField(selfAddr + 0x60u, tmpStrAddr);

    writeGuestU32(selfAddr + 0xb0u, heapAddr);

    const s32 actionCount = readGuestS32(resActorAddr + 4u);
    if (actionCount > 0) {
        botw::abi::call<void>(0x0308eaccu, toHostPtr(selfAddr + 0xb4u),
                              static_cast<u32>(actionCount), toHostPtr(heapAddr), 4u);
        for (s32 idx = 0; idx < readGuestS32(resActorAddr + 4u); ++idx) {
            const u32 curCount = readGuestU32(resActorAddr + 4u);
            const u32 mgr = readGuestU32(kEventMgrInstanceAddr);
            u32 resItem = 0u;
            if (static_cast<u32>(idx) < curCount) {
                resItem =
                    readGuestU32(readGuestU32(resActorAddr + 12u) + static_cast<u32>(idx) * 4u);
            }
            const u32 factory = readGuestU32(mgr + 0x175b8u);
            const u32 createFn = readGuestU32(readGuestU32(factory) + 0x24u);
            const u32 created =
                botw::abi::call<u32>(createFn, toHostPtr(factory), toHostPtr(resItem),
                                     toHostPtr(selfAddr), toHostPtr(heapAddr));
            const s32 curSize = readGuestS32(selfAddr + 0xb4u);
            if (curSize < readGuestS32(selfAddr + 0xb8u)) {
                writeGuestU32(readGuestU32(selfAddr + 0xbcu) + static_cast<u32>(curSize) * 4u,
                              created);
                writeGuestU32(selfAddr + 0xb4u,
                              static_cast<u32>(readGuestS32(selfAddr + 0xb4u) + 1));
            }
        }
    }

    const s32 queryCount = readGuestS32(resActorAddr + 16u);
    if (queryCount > 0) {
        botw::abi::call<void>(0x0308eaccu, toHostPtr(selfAddr + 0xc0u),
                              static_cast<u32>(queryCount), toHostPtr(heapAddr), 4u);
        for (s32 idx = 0; idx < readGuestS32(resActorAddr + 16u); ++idx) {
            const u32 curCount = readGuestU32(resActorAddr + 16u);
            const u32 mgr = readGuestU32(kEventMgrInstanceAddr);
            u32 resItem = 0u;
            if (static_cast<u32>(idx) < curCount) {
                resItem =
                    readGuestU32(readGuestU32(resActorAddr + 24u) + static_cast<u32>(idx) * 4u);
            }
            const u32 factory = readGuestU32(mgr + 0x175b8u);
            const u32 createFn = readGuestU32(readGuestU32(factory) + 0x2cu);
            const u32 created =
                botw::abi::call<u32>(createFn, toHostPtr(factory), toHostPtr(resItem),
                                     toHostPtr(selfAddr), toHostPtr(heapAddr));
            const s32 curSize = readGuestS32(selfAddr + 0xc0u);
            if (curSize < readGuestS32(selfAddr + 0xc4u)) {
                writeGuestU32(readGuestU32(selfAddr + 0xc8u) + static_cast<u32>(curSize) * 4u,
                              created);
                writeGuestU32(selfAddr + 0xc0u,
                              static_cast<u32>(readGuestS32(selfAddr + 0xc0u) + 1));
            }
        }
    }

    return toHostPtr(selfAddr);
#endif
}

u32 findValidGroundPos031bcc58(u8* self, const u8* pos, u8* outPos) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)pos;
    (void)outPos;
    return 0u;
#else
    using namespace detail_ksysUnit031c0f4c;

    const u32 posAddr = toGuestAddr(pos);

    botw::GuestLocal<std::array<u8, 0x190>> stackBuf{};
    const u32 localBase = toGuestAddr(stackBuf.ptr()->data());
    const u32 val15Addr = localBase + 0x00u;
    const u32 layerSlotAddr = localBase + 0x04u;
    const u32 startVecAddr = localBase + 0x08u;
    const u32 endVecAddr = localBase + 0x14u;
    const u32 hitPosAAddr = localBase + 0x20u;
    const u32 hitPosBAddr = localBase + 0x2cu;
    const u32 candPosAddr = localBase + 0x38u;
    const u32 rayAAddr = localBase + 0x44u;
    const u32 rayBAddr = localBase + 0xdcu;

    static constexpr std::array<u32, 6> kFullLayers = {8u, 2u, 10u, 9u, 4u, 6u};

    writeGuestU32(val15Addr, 15u);
    botw::abi::call<void>(0x034cc1f8u, toHostPtr(rayAAddr), 0u, toHostPtr(val15Addr));

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 rayStartY = readGuestF32(kFloatRayStartYAddr);
    const f32 rayEndY = readGuestF32(kFloatRayEndYAddr);

    const f32 px = readGuestF32(posAddr + 0u);
    const f32 py = readGuestF32(posAddr + 4u);
    const f32 pz = readGuestF32(posAddr + 8u);
    writeGuestF32(startVecAddr + 0u, px + zeroF);
    writeGuestF32(startVecAddr + 4u, py + rayStartY);
    writeGuestF32(startVecAddr + 8u, pz);
    writeGuestF32(endVecAddr + 0u, px + zeroF);
    writeGuestF32(endVecAddr + 4u, py + rayEndY);
    writeGuestF32(endVecAddr + 8u, pz);
    botw::abi::call<void>(0x034c9df4u, toHostPtr(rayAAddr), toHostPtr(startVecAddr),
                          toHostPtr(endVecAddr));
    addRayLayers(rayAAddr, layerSlotAddr, kFullLayers.data(), 6u);
    const u32 hitA = botw::abi::call<u32>(0x034cc2ccu, toHostPtr(rayAAddr), 0u);

    writeGuestU32(val15Addr, 15u);
    botw::abi::call<void>(0x034cc1f8u, toHostPtr(rayBAddr), 0u, toHostPtr(val15Addr));

    const f32 px2 = readGuestF32(posAddr + 0u);
    const f32 py2 = readGuestF32(posAddr + 4u);
    const f32 pz2 = readGuestF32(posAddr + 8u);
    writeGuestF32(startVecAddr + 0u, px2 + zeroF);
    writeGuestF32(startVecAddr + 4u, py2 + rayStartY);
    writeGuestF32(startVecAddr + 8u, pz2);
    writeGuestF32(endVecAddr + 0u, px2 + zeroF);
    writeGuestF32(endVecAddr + 4u, py2 + rayEndY);
    writeGuestF32(endVecAddr + 8u, pz2);
    botw::abi::call<void>(0x034c9df4u, toHostPtr(rayBAddr), toHostPtr(startVecAddr),
                          toHostPtr(endVecAddr));
    addRayLayers(rayBAddr, layerSlotAddr, kFullLayers.data(), 4u);
    const u32 hitB = botw::abi::call<u32>(0x034cc2ccu, toHostPtr(rayBAddr), 0u);

    u32 result = 0u;
    if (hitA != 0u) {
        u32 matFlags = readGuestU32(rayAAddr + 0x58u);
        const u32 matType = matFlags & 0x3fu;
        if (matType != 18u && matType != 8u) {
            bool hitMatch = true;
            if (hitB != 0u) {
                writeGuestF32(hitPosAAddr + 0u, zeroF);
                writeGuestF32(hitPosAAddr + 4u, zeroF);
                writeGuestF32(hitPosAAddr + 8u, zeroF);
                writeGuestF32(hitPosBAddr + 0u, zeroF);
                writeGuestF32(hitPosBAddr + 4u, zeroF);
                writeGuestF32(hitPosBAddr + 8u, zeroF);
                botw::abi::call<void>(0x034c9f68u, toHostPtr(rayAAddr), toHostPtr(hitPosAAddr));
                botw::abi::call<void>(0x034c9f68u, toHostPtr(rayBAddr), toHostPtr(hitPosBAddr));
                hitMatch =
                    !vecDiffExceedsEps(hitPosAAddr, hitPosBAddr, readGuestF32(kFloatNegEpsAddr),
                                       readGuestF32(kFloatPosEpsAddr));
                if (hitMatch) {
                    matFlags = readGuestU32(rayAAddr + 0x58u);
                }
            }

            if (hitMatch && ((matFlags >> 28u) & 1u) == 0u) {
                const f32 nx = readGuestF32(rayAAddr + 0x24u);
                const f32 ny = readGuestF32(rayAAddr + 0x28u);
                const f32 nz = readGuestF32(rayAAddr + 0x2cu);
                const f32 horizSq = std::fmaf(nx, nx, strictMulF32(nz, nz));
                const f32 dot = std::fmaf(nz, nz, strictMulF32(nx, nx) + strictMulF32(ny, zeroF));
                const f32 invScale = (horizSq > zeroF) ? invSqrtNewton(horizSq) : zeroF;
                const f32 cosSlope = dot / strictMulF32(invScale, horizSq);
                const f64 maxCos = botw::abi::call<f64>(
                    0x04210d48u, static_cast<f64>(readGuestF32(kFloatSlopeAngleAddr)));
                if (!(static_cast<f64>(cosSlope) > maxCos)) {
                    botw::abi::call<void>(0x034c9f68u, toHostPtr(rayAAddr), toHostPtr(candPosAddr));
                    if (botw::abi::call<u32>(0x031bc398u, self, toHostPtr(candPosAddr)) == 0u) {
                        botw::abi::call<void>(0x034c9f68u, toHostPtr(rayAAddr), outPos);
                        result = 1u;
                    }
                }
            }
        }
    }

    botw::abi::call<void>(0x034cc278u, toHostPtr(rayBAddr), 2u);
    botw::abi::call<void>(0x034cc278u, toHostPtr(rayAAddr), 2u);
    return result;
#endif
}

void bindEventActor031bec98(u8* self, u8* resActor, u8* callerCtx) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)resActor;
    (void)callerCtx;
#else
    using namespace detail_ksysUnit031c0f4c;

    const u32 selfAddr = toGuestAddr(self);
    const u32 resActorAddr = toGuestAddr(resActor);
    const u32 callerCtxAddr = toGuestAddr(callerCtx);

    const u32 ownerAddr = readGuestU32(selfAddr + 0xd0u);
    const u32 eventObjAddr = readGuestU32(ownerAddr + 0x10u);
    const u32 eventCtxAddr = botw::abi::call<u32>(0x031d20b4u, toHostPtr(eventObjAddr));
    const u32 rawStarter = botw::abi::call<u32>(0x0378de50u, toHostPtr(eventCtxAddr + 4u), 0u, 0u);
    const u32 starterActor = castActorRtti(rawStarter);

    const s32 bindMode =
        botw::abi::call<s32>(0x031edc68u, toHostPtr(resActorAddr), toHostPtr(starterActor));

    u32 boundActor = 0u;
    if (callerCtxAddr != 0u) {
        boundActor =
            botw::abi::call<u32>(0x031e5ca4u, toHostPtr(callerCtxAddr), toHostPtr(resActorAddr));
    }

    const u32 eventMgr = readGuestU32(kEventMgrInstanceAddr);
    const u32 sysActorMgr = readGuestU32(eventMgr + 0x17644u);

    if (boundActor != 0u) {
        botw::abi::call<void>(0x031bc2d8u, toHostPtr(selfAddr), toHostPtr(boundActor));
        botw::abi::call<void>(0x031bda18u, toHostPtr(selfAddr), toHostPtr(boundActor), 1u);
        writeGuestU32(selfAddr + 0xacu, 16u);
        writeGuestU8(selfAddr + 0x16bu, 1u);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x24>> stackBuf{};
    const u32 localBase = toGuestAddr(stackBuf.ptr()->data());
    const u32 reqAddr = localBase + 0x00u;
    const u32 outStrPtrAddr = localBase + 0x0cu;
    const u32 keyStrAddr = localBase + 0x10u;
    const u32 tmpStrAddr = localBase + 0x18u;

    botw::abi::call<void>(0x031edbb8u, toHostPtr(resActorAddr), toHostPtr(tmpStrAddr));
    const u32 sysActor =
        botw::abi::call<u32>(0x031f6568u, toHostPtr(sysActorMgr), toHostPtr(tmpStrAddr));
    if (sysActor != 0u) {
        botw::abi::call<void>(0x031bc2d8u, toHostPtr(selfAddr), toHostPtr(sysActor));
        botw::abi::call<void>(0x031bda18u, toHostPtr(selfAddr), toHostPtr(sysActor), 1u);
        writeGuestU32(selfAddr + 0xacu, 17u);
        writeGuestU8(selfAddr + 0x16bu, 1u);
        return;
    }

    if (bindMode == 0) {
        writeGuestU32(reqAddr + 0u, 4u);
        writeGuestU32(reqAddr + 4u, 0u);
        writeGuestU32(reqAddr + 8u, 0u);
        botw::abi::call<void>(0x031beb90u, toHostPtr(selfAddr), toHostPtr(selfAddr + 0x14u),
                              toHostPtr(reqAddr));
        const s32 status = readGuestS32(reqAddr + 0u);
        if (status == 0 || status == 1) {
            if (botw::abi::call<u32>(0x0378c7b0u, toHostPtr(selfAddr + 12u)) == 0u) {
                const u32 curStatus = readGuestU32(reqAddr + 0u);
                writeGuestU8(selfAddr + 0x16bu, 1u);
                writeGuestU32(selfAddr + 0xacu, (curStatus != 0u) ? 1u : 0u);
                return;
            }
            botw::abi::call<void>(0x0378c840u, toHostPtr(selfAddr + 12u));
            botw::abi::call<void>(0x031bec8cu, toHostPtr(selfAddr));
            writeGuestU8(selfAddr + 0x16bu, 1u);
            return;
        }
        if (status == 2 || status == 3) {
            botw::abi::call<void>(0x031bc2d8u, toHostPtr(selfAddr),
                                  toHostPtr(readGuestU32(reqAddr + 8u)));
            botw::abi::call<void>(0x031bda18u, toHostPtr(selfAddr),
                                  toHostPtr(readGuestU32(reqAddr + 8u)), 0u);
            const u32 nextState = (readGuestS32(reqAddr + 0u) == 2) ? 18u : 19u;
            writeGuestU32(selfAddr + 0xacu, nextState);
        }
        writeGuestU8(selfAddr + 0x16bu, 1u);
        return;
    }

    if (bindMode == 7) {
        if (starterActor == 0u) {
            botw::abi::call<void>(0x031d6844u, toHostPtr(eventObjAddr));
            writeGuestU32(selfAddr + 0xacu, 24u);
            return;
        }
        botw::abi::call<void>(0x031bc2d8u, toHostPtr(selfAddr), toHostPtr(starterActor));
        botw::abi::call<void>(0x031bda18u, toHostPtr(selfAddr), toHostPtr(starterActor), 0u);
        writeGuestU32(selfAddr + 0xacu, 15u);
        writeGuestU32(selfAddr + 0x178u, readGuestU32(selfAddr + 0x178u) | 4u);
        return;
    }

    if (bindMode == 8) {
        const u32 ctxActor = readGuestU32(eventCtxAddr + 0x10u);
        if (ctxActor != 0u) {
            botw::abi::call<void>(0x031bc2d8u, toHostPtr(selfAddr), toHostPtr(ctxActor));
            botw::abi::call<void>(0x031bda18u, toHostPtr(selfAddr),
                                  toHostPtr(readGuestU32(eventCtxAddr + 0x10u)), 0u);
            writeGuestU32(selfAddr + 0xacu, 13u);
            writeGuestU32(selfAddr + 0x178u, readGuestU32(selfAddr + 0x178u) | 4u);
            return;
        }

        writeGuestU32(outStrPtrAddr, 0u);
        writeGuestU32(keyStrAddr + 0u, kStrCurrentActorNameAddr);
        writeGuestU32(keyStrAddr + 4u, kSafeStringVtableAddr);
        const u32 hasParam =
            botw::abi::call<u32>(0x031d1a68u, toHostPtr(readGuestU32(eventCtxAddr + 0x11cu)),
                                 toHostPtr(keyStrAddr), toHostPtr(outStrPtrAddr));
        if (hasParam != 0u) {
            writeGuestU32(reqAddr + 0u, 4u);
            writeGuestU32(reqAddr + 4u, 0u);
            writeGuestU32(reqAddr + 8u, 0u);
            botw::abi::call<void>(0x031beb90u, toHostPtr(selfAddr),
                                  toHostPtr(readGuestU32(outStrPtrAddr)), toHostPtr(reqAddr));
            if (readGuestS32(reqAddr + 0u) == 0) {
                if (botw::abi::call<u32>(0x0378c7b0u, toHostPtr(selfAddr + 12u)) == 0u) {
                    writeGuestU32(selfAddr + 0xacu, 2u);
                } else {
                    botw::abi::call<void>(0x0378c840u, toHostPtr(selfAddr + 12u));
                    botw::abi::call<void>(0x031bec8cu, toHostPtr(selfAddr));
                }
            }
        } else {
            writeGuestU32(keyStrAddr + 0u, kStrDungeonClearSealAddr);
            writeGuestU32(keyStrAddr + 4u, kSafeStringVtableAddr);
            writeGuestU32(reqAddr + 0u, 4u);
            writeGuestU32(reqAddr + 4u, 0u);
            writeGuestU32(reqAddr + 8u, 0u);
            botw::abi::call<void>(0x031beb90u, toHostPtr(selfAddr), toHostPtr(keyStrAddr),
                                  toHostPtr(reqAddr));
            if (readGuestS32(reqAddr + 0u) == 0) {
                if (botw::abi::call<u32>(0x0378c7b0u, toHostPtr(selfAddr + 12u)) == 0u) {
                    writeGuestU32(selfAddr + 0xacu, 2u);
                } else {
                    botw::abi::call<void>(0x0378c840u, toHostPtr(selfAddr + 12u));
                    botw::abi::call<void>(0x031bec8cu, toHostPtr(selfAddr));
                }
            }
        }
        writeGuestU8(selfAddr + 0x16bu, 1u);
        writeGuestU32(selfAddr + 0x178u, readGuestU32(selfAddr + 0x178u) | 4u);
        return;
    }

    if (bindMode == 4 || bindMode == 5) {
        writeGuestU32(selfAddr + 0xacu, 4u);
        writeGuestU8(selfAddr + 0x168u, 1u);
        return;
    }

    if (bindMode == 6) {
        const u32 curOwner = readGuestU32(selfAddr + 0xd0u);
        const u32 curEventObj = readGuestU32(curOwner + 0x10u);
        const u32 evSub = readGuestU32(curEventObj + 0xe4u);
        const u32 tagLink = readGuestU32(evSub + 0xf8u);
        const u32 foundActor = botw::abi::call<u32>(0x0378df20u, toHostPtr(tagLink + 8u), 0u);
        const u32 validActor = castActorRtti(foundActor);
        if (validActor != 0u) {
            botw::abi::call<void>(0x031bc2d8u, toHostPtr(selfAddr), toHostPtr(validActor));
            botw::abi::call<void>(0x031bda18u, toHostPtr(selfAddr), toHostPtr(validActor), 1u);
            writeGuestU8(selfAddr + 0x16bu, 1u);
            writeGuestU32(selfAddr + 0xacu, 20u);
        } else {
            writeGuestU32(selfAddr + 0xacu, 25u);
        }
        return;
    }

    if (bindMode == 2) {
        writeGuestU32(selfAddr + 0xacu, 5u);
        return;
    }

    if (bindMode == 3) {
        writeGuestU32(selfAddr + 0xacu, 6u);
        writeGuestU8(selfAddr + 0x16cu, 1u);
        return;
    }

    writeGuestU32(selfAddr + 0xacu, 4u);
#endif
}

} // namespace ksys

BOTW_EXPORT(0x031bbcf8, &ksys::constructEventActor031bbcf8);
BOTW_EXPORT(0x031bcc58, &ksys::findValidGroundPos031bcc58);
BOTW_EXPORT(0x031bec98, &ksys::bindEventActor031bec98);
