#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit0335886c {

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) {
    return botw::guest_to_host<u8>(readU32(botw::guest_to_host<const u8>(addr)));
}

inline void copyVec3Bits(u8* dst, const u8* src) {
    writeU32(dst, readU32(src));
    writeU32(offsetPtr(dst, 4), readU32(offsetPtr(src, 4)));
    writeU32(offsetPtr(dst, 8), readU32(offsetPtr(src, 8)));
}

inline void copyGlobalVec3Bits(u8* dst, u32 globalAddr) {
    copyVec3Bits(dst, botw::guest_to_host<const u8>(globalAddr));
}

inline f32 invSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est) * readGlobalF32(0x102b4b38u);
    const f32 estSq = static_cast<f32>(est) * static_cast<f32>(est);
    const f32 refined = std::fmaf(-estSq, x, readGlobalF32(0x102b4b4cu));
    return refined * halfEst;
}

inline void copyQueryLayerMasks(u8* queryInner, const u8* selfMasks) {
    for (u32 idx = 0; idx < 2u; ++idx) {
        writeU32(offsetPtr(queryInner, static_cast<s32>(12u + idx * 4u)),
                 readU32(offsetPtr(selfMasks, static_cast<s32>(idx * 8u))));
        writeU32(offsetPtr(queryInner, static_cast<s32>(20u + idx * 4u)),
                 readU32(offsetPtr(selfMasks, static_cast<s32>(idx * 8u + 4u))));
    }
}

inline void advanceHitIterator(u8* itCur) {
    u32 curPtr = readU32(itCur);
    const u32 endLimit = readU32(offsetPtr(itCur, 8));
    do {
        curPtr += 4u;
        writeU32(itCur, curPtr);
        if (curPtr == endLimit)
            break;
    } while ((readU8(offsetPtr(readGlobalPtr(curPtr), 68)) & 1u) != 0u);
}

inline void addLayerMaskBit(u8* maskBase, u32 layerId) {
    botw::GuestLocal<botw::be<u32>> idWord;
    *idWord.ptr() = layerId;
    const u32 wordIdx = botw::abi::call<u32>(0x0332ebe4u, idWord.ptr());
    u8* wordPtr = (wordIdx < 2u) ? offsetPtr(maskBase, static_cast<s32>(wordIdx * 8u)) : maskBase;

    botw::GuestLocal<botw::be<u32>> idMask;
    *idMask.ptr() = layerId;
    const u32 bit = botw::abi::call<u32>(0x0332ec0cu, idMask.ptr());
    writeU32(wordPtr, readU32(wordPtr) | bit);
}

inline void initLayerMaskObject(u8* target) {
    if (target == nullptr) {
        target = botw::abi::call<u8*>(0x0308e578u, 20u);
        if (target == nullptr)
            return;
    }
    writeU32(offsetPtr(target, 16), 0x102b4b70u);
    botw::abi::call<void>(0x04211384u, target, 16u);
    botw::abi::call<void>(0x0420cbd8u, target, 2u, 8u, 0x03358980u);
}

inline bool isAcceptedMaterial(const u8* hitObj) {
    const u32 flags = readU32(offsetPtr(hitObj, 48));
    const u32 matType = (flags >> 15) & 0x1fu;
    if (matType == 1u || matType == 8u || matType == 6u || matType == 5u)
        return false;
    const u32 subType = (flags >> 10) & 0x1fu;
    return subType != 5u;
}

} // namespace detail_ksysUnit0335886c
#endif

u8* constructTerrainProbe(u8* self, u32 param) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0335886c;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(0x0308e578u, 340u);
        if (self == nullptr)
            return nullptr;
    }

    writeU32(self, 0x102b4c58u);
    botw::abi::call<void>(0x04211384u, offsetPtr(self, 4), 4u);
    writeU32(offsetPtr(self, 8), 0u);

    u8* primaryMask = offsetPtr(self, 12);
    initLayerMaskObject(primaryMask);

    u8* secondaryMask = offsetPtr(self, 32);
    initLayerMaskObject(secondaryMask);

    u8* flagsObj = offsetPtr(self, 52);
    if (flagsObj == nullptr)
        flagsObj = botw::abi::call<u8*>(0x0308e578u, 4u);
    if (flagsObj != nullptr)
        writeU32(flagsObj, 0u);

    writeU32(offsetPtr(self, 56), 0u);
    botw::abi::call<void>(0x04211384u, offsetPtr(self, 60), 8u);
    writeU32(offsetPtr(self, 68), 0u);
    writeU32(offsetPtr(self, 72), 0u);
    writeU32(offsetPtr(self, 76), param);
    writeF32(offsetPtr(self, 80), readGlobalF32(0x102b4b90u));

    constexpr u32 kZeroVecAddr = 0x10549dd0u;
    copyGlobalVec3Bits(offsetPtr(self, 84), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 96), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 108), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 120), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 132), kZeroVecAddr);
    writeU32(offsetPtr(self, 144), 0u);
    copyGlobalVec3Bits(offsetPtr(self, 148), kZeroVecAddr);
    writeF32(offsetPtr(self, 160), readGlobalF32(0x102b4b48u));

    copyGlobalVec3Bits(offsetPtr(self, 164), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 176), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 188), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 200), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 212), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 224), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 236), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 248), kZeroVecAddr);
    writeU32(offsetPtr(self, 260), 0u);
    writeF32(offsetPtr(self, 264), readGlobalF32(0x1046da50u));
    copyGlobalVec3Bits(offsetPtr(self, 268), kZeroVecAddr);
    copyGlobalVec3Bits(offsetPtr(self, 280), kZeroVecAddr);

    u8* subHandle = offsetPtr(self, 292);
    if (subHandle == nullptr)
        subHandle = botw::abi::call<u8*>(0x0308e578u, 12u);
    if (subHandle != nullptr)
        botw::abi::call<void>(0x0378dca0u, subHandle);

    writeU32(offsetPtr(self, 304), 0u);
    writeU32(offsetPtr(self, 308), 0u);
    writeF32(offsetPtr(self, 312), readGlobalF32(0x102b4b94u));
    writeU8(offsetPtr(self, 316), 0u);
    writeU8(offsetPtr(self, 317), 0u);
    writeU32(offsetPtr(self, 320), 0u);
    writeU8(offsetPtr(self, 324), 0u);
    copyGlobalVec3Bits(offsetPtr(self, 328), kZeroVecAddr);

    constexpr std::array<u32, 4> kPrimaryLayers = {8u, 9u, 2u, 12u};
    for (u32 layerId : kPrimaryLayers)
        addLayerMaskBit(primaryMask, layerId);

    constexpr std::array<u32, 8> kSecondaryLayers = {0u, 8u, 9u, 2u, 12u, 15u, 7u, 4u};
    for (u32 layerId : kSecondaryLayers)
        addLayerMaskBit(secondaryMask, layerId);

    writeU32(offsetPtr(self, 60), 0u);
    writeU32(offsetPtr(self, 64), 0u);
    return self;
#else
    (void)param;
    return self;
#endif
}

u32 testLedgeProbe(u8* self, u32 useAltQuery, const u8* originPos, const u8* rotAxis,
                   const u8* forwardDir, const u8* unusedDir, const u8* hitPos, const u8* probeDir,
                   u32 extraParam) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0335886c;
    (void)unusedDir;
    (void)extraParam;

    botw::GuestLocal<std::array<u8, 80>> query;
    const u32 queryHandle =
        (useAltQuery != 0u) ? readU32(offsetPtr(self, 72)) : readU32(offsetPtr(self, 68));
    botw::abi::call<void>(0x034d1570u, query.ptr()->data(), queryHandle, 128u, 0u, 0x10549fecu, 0u);

    u8* queryInner = readGuestPtr(offsetPtr(query.ptr()->data(), 4));
    copyQueryLayerMasks(queryInner, offsetPtr(self, 12));

    const f32 dirX = readF32(probeDir);
    const f32 dirY = readF32(offsetPtr(probeDir, 4));
    const f32 dirZ = readF32(offsetPtr(probeDir, 8));

    botw::GuestLocal<std::array<u8, 36>> rotMat;
    const f32 angle = readGlobalF32(0x1046da9cu) * readGlobalF32(0x102b4c00u);
    botw::abi::call<void>(0x0203d528u, rotMat.ptr()->data(), rotAxis, angle);

    const u8* mat = rotMat.ptr()->data();
    const f32 rotX = std::fmaf(readF32(offsetPtr(mat, 8)), dirZ,
                               std::fmaf(readF32(mat), dirX, readF32(offsetPtr(mat, 4)) * dirY));
    const f32 rotY =
        std::fmaf(readF32(offsetPtr(mat, 20)), dirZ,
                  std::fmaf(readF32(offsetPtr(mat, 12)), dirX, readF32(offsetPtr(mat, 16)) * dirY));
    const f32 rotZ =
        std::fmaf(readF32(offsetPtr(mat, 32)), dirZ,
                  std::fmaf(readF32(offsetPtr(mat, 24)), dirX, readF32(offsetPtr(mat, 28)) * dirY));

    constexpr u32 kUpVecAddr = 0x10549de8u;
    const f32 upOffset = readGlobalF32(0x1046da98u);
    const f32 startX = readF32(hitPos) + readGlobalF32(kUpVecAddr) * upOffset;
    const f32 startY = readF32(offsetPtr(hitPos, 4)) + readGlobalF32(kUpVecAddr + 4u) * upOffset;
    const f32 startZ = readF32(offsetPtr(hitPos, 8)) + readGlobalF32(kUpVecAddr + 8u) * upOffset;

    const f32 castLen = readGlobalF32(0x1046daa0u);
    botw::GuestLocal<std::array<u8, 12>> startPos;
    writeF32(startPos.ptr()->data(), startX);
    writeF32(offsetPtr(startPos.ptr()->data(), 4), startY);
    writeF32(offsetPtr(startPos.ptr()->data(), 8), startZ);

    botw::GuestLocal<std::array<u8, 12>> endPos;
    writeF32(endPos.ptr()->data(), startX + rotX * castLen);
    writeF32(offsetPtr(endPos.ptr()->data(), 4), startY + rotY * castLen);
    writeF32(offsetPtr(endPos.ptr()->data(), 8), startZ + rotZ * castLen);

    botw::abi::call<void>(0x034d0170u, query.ptr()->data(), startPos.ptr()->data(),
                          endPos.ptr()->data());
    u32 hit = botw::abi::call<u32>(
        readU32(offsetPtr(readGuestPtr(offsetPtr(query.ptr()->data(), 60)), 28)),
        query.ptr()->data(), 0u);
    if (hit == 0u) {
        const f32 negCastLen = -readGlobalF32(0x1046daa0u);
        botw::abi::call<void>(0x034d01f8u, query.ptr()->data(), startPos.ptr()->data(), kUpVecAddr,
                              negCastLen);
        hit = botw::abi::call<u32>(
            readU32(offsetPtr(readGuestPtr(offsetPtr(query.ptr()->data(), 60)), 28)),
            query.ptr()->data(), 0u);
        if (hit == 0u) {
            writeU32(offsetPtr(self, 52), readU32(offsetPtr(self, 52)) | 64u);
            botw::abi::call<void>(0x034d16a0u, query.ptr()->data(), 2u);
            return 0u;
        }
    }

    if (readU8(offsetPtr(query.ptr()->data(), 49)) != 0u) {
        botw::abi::call<void>(0x034d16a0u, query.ptr()->data(), 2u);
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 20>> itCur;
    botw::GuestLocal<std::array<u8, 20>> itEnd;
    botw::GuestLocal<std::array<u8, 12>> filterTmp;
    botw::abi::call<void>(0x034cefacu, itCur.ptr()->data(), offsetPtr(queryInner, 52),
                          readU32(offsetPtr(queryInner, 8)));
    writeU32(offsetPtr(itCur.ptr()->data(), 16), 0x102ccd20u);
    botw::abi::call<void>(0x034c991cu, itCur.ptr()->data(), filterTmp.ptr()->data(),
                          query.ptr()->data());
    botw::abi::call<void>(0x034cf0b4u, itEnd.ptr()->data(), offsetPtr(queryInner, 52),
                          readU32(offsetPtr(queryInner, 8)), 1u);
    writeU32(offsetPtr(itEnd.ptr()->data(), 16), 0x102ccd20u);

    const f32 radToDeg = readGlobalF32(0x102b4c04u);

    while (readU32(itCur.ptr()->data()) != readU32(itEnd.ptr()->data())) {
        u8* hitObj = readGuestPtr(readGuestPtr(itCur.ptr()->data()));
        if (isAcceptedMaterial(hitObj)) {
            botw::GuestLocal<std::array<u8, 12>> negNormal;
            const f32 nx = -readF32(offsetPtr(hitObj, 20));
            const f32 ny = -readF32(offsetPtr(hitObj, 24));
            const f32 nz = -readF32(offsetPtr(hitObj, 28));
            writeF32(negNormal.ptr()->data(), nx);
            writeF32(offsetPtr(negNormal.ptr()->data(), 4), ny);
            writeF32(offsetPtr(negNormal.ptr()->data(), 8), nz);

            botw::GuestLocal<std::array<u8, 12>> contactPos;
            botw::abi::call<void>(0x034c99ccu, itCur.ptr()->data(), contactPos.ptr()->data(), 1u);
            copyVec3Bits(offsetPtr(self, 268), contactPos.ptr()->data());

            const f32 upDot =
                std::fmaf(nz, readGlobalF32(kUpVecAddr + 8u),
                          nx * readGlobalF32(kUpVecAddr) + ny * readGlobalF32(kUpVecAddr + 4u));
            botw::GuestLocal<std::array<u8, 12>> crossOut;
            botw::abi::call<void>(0x03c6fc8cu, negNormal.ptr()->data(), kUpVecAddr,
                                  crossOut.ptr()->data());
            const f32 crossLen = botw::abi::call<f32>(0x03c6fcf0u, crossOut.ptr()->data());
            const f32 slopeDeg = botw::abi::call<f32>(0x04210e90u, crossLen, upDot) * radToDeg;

            if (slopeDeg < readF32(offsetPtr(self, 80))) {
                u8* hitObjReload = readGuestPtr(readGuestPtr(itCur.ptr()->data()));
                const u32 subType = (readU32(offsetPtr(hitObjReload, 48)) >> 10) & 0x1fu;
                const u32 checkRes =
                    botw::abi::call<u32>(0x0348609cu, readU32(offsetPtr(hitObjReload, 4)));

                u32 flags = readU32(offsetPtr(self, 52)) | 0x00400004u;
                if (useAltQuery != 0u)
                    flags |= 8u;
                if (checkRes != 1u)
                    flags |= 0x00040000u;

                if (subType == 7u) {
                    flags |= 0x1000u;
                    writeU32(offsetPtr(self, 52), flags);
                    u8* hitObjMat = readGuestPtr(readGuestPtr(itCur.ptr()->data()));
                    if (botw::abi::call<u32>(0x034da130u, offsetPtr(self, 268),
                                             readU32(offsetPtr(hitObjMat, 4)),
                                             readU32(offsetPtr(hitObjMat, 64))) != 0u) {
                        writeU32(offsetPtr(self, 52), readU32(offsetPtr(self, 52)) | 0x4000u);
                    }
                } else {
                    writeU32(offsetPtr(self, 52), flags);
                    if (subType == 8u) {
                        u8* hitObjMat = readGuestPtr(readGuestPtr(itCur.ptr()->data()));
                        if (botw::abi::call<u32>(0x034da130u, offsetPtr(self, 268),
                                                 readU32(offsetPtr(hitObjMat, 4)),
                                                 readU32(offsetPtr(hitObjMat, 64))) != 0u) {
                            writeU32(offsetPtr(self, 52), readU32(offsetPtr(self, 52)) | 0x6000u);
                        }
                    }
                }

                const f32 refDot = std::fmaf(readF32(offsetPtr(self, 92)), nz,
                                             readF32(offsetPtr(self, 84)) * nx +
                                                 readF32(offsetPtr(self, 88)) * ny);
                botw::GuestLocal<std::array<u8, 12>> refCross;
                botw::abi::call<void>(0x03c6fc8cu, offsetPtr(self, 84), negNormal.ptr()->data(),
                                      refCross.ptr()->data());
                const f32 refCrossLen = botw::abi::call<f32>(0x03c6fcf0u, refCross.ptr()->data());
                const f32 relDeg =
                    botw::abi::call<f32>(0x04210e90u, refCrossLen, refDot) * radToDeg;
                writeF32(offsetPtr(self, 160), relDeg);

                const f32 fwdScale = readGlobalF32(0x102b4c08u);
                const f32 refX = readF32(originPos) + readF32(forwardDir) * fwdScale;
                const f32 refZ =
                    readF32(offsetPtr(originPos, 8)) + readF32(offsetPtr(forwardDir, 8)) * fwdScale;
                const f32 dx = readF32(offsetPtr(self, 268)) - refX;
                const f32 dz = readF32(offsetPtr(self, 276)) - refZ;
                const f32 zeroConst = readGlobalF32(0x102b4b48u);
                const f32 lenSq = std::fmaf(dx, dx, dz * dz);

                writeF32(offsetPtr(self, 280), dx);
                writeF32(offsetPtr(self, 284), zeroConst);
                writeF32(offsetPtr(self, 288), dz);
                if (lenSq > zeroConst) {
                    const f32 inv = invSqrt(lenSq);
                    writeF32(offsetPtr(self, 280), dx * inv);
                    writeF32(offsetPtr(self, 284), zeroConst * inv);
                    writeF32(offsetPtr(self, 288), dz * inv);
                }

                botw::abi::call<void>(0x034d16a0u, query.ptr()->data(), 2u);
                return 1u;
            }
        }
        advanceHitIterator(itCur.ptr()->data());
    }

    botw::abi::call<void>(0x034d16a0u, query.ptr()->data(), 2u);
    return 0u;
#else
    (void)self;
    (void)useAltQuery;
    (void)originPos;
    (void)rotAxis;
    (void)forwardDir;
    (void)unusedDir;
    (void)hitPos;
    (void)probeDir;
    (void)extraParam;
    return 0u;
#endif
}

BOTW_EXPORT(0x03350ce8, &constructTerrainProbe);
BOTW_EXPORT(0x0335191c, &testLedgeProbe);

} // namespace ksys
