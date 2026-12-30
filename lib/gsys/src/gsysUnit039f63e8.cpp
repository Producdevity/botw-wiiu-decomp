// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gsys {

namespace detail_gsysUnit039f63e8 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kFloatThresholdAAddr = 0x10353e1cu;
constexpr u32 kFloatZeroAddr = 0x10353e20u;
constexpr u32 kFloatMaxRatioAddr = 0x10353e30u;

constexpr u32 kGlobalCullFlagAAddr = 0x1047e3e1u;
constexpr u32 kGlobalCullFlagBAddr = 0x1047e3e2u;

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u16 readGuestU16(u32 addr) { return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestU16(u32 addr, u16 value) { *botw::guest_to_host<botw::be<u16>>(addr) = value; }

void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

void writeGuestF32(u32 addr, f32 value) { writeGuestU32(addr, std::bit_cast<u32>(value)); }

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

f32 negF32(f32 value) { return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u); }

f32 ppcFsel(f32 cond, f32 geZero, f32 ltZero) { return (cond >= 0.0f) ? geZero : ltZero; }

s32 vcallModelUnitInt(u32 selfAddr, u32 vtableOffset) {
    const u32 vtable = readGuestU32(selfAddr + 0x74u);
    const u32 fn = readGuestU32(vtable + vtableOffset);
    return botw::abi::call<s32>(fn, toHostPtr(selfAddr));
}

template <bool TrackNearClip, bool RunOcclusion>
bool cullModelUnitImpl(u8* self, u8* cullResult, u8* envObj, u32 cullFlags, u32 contextArg) {
    const u32 selfAddr = toGuestAddr(self);
    const u32 resultAddr = toGuestAddr(cullResult);
    const u32 envAddr = toGuestAddr(envObj);

    const u32 viewInfoAddr = readGuestU32(resultAddr + 0x1cu);
    const u32 viewIdx = static_cast<u32>(readGuestU16(viewInfoAddr));
    const u32 initialVisMask = readGuestU32(resultAddr + 0x0cu);
    const u32 modelDataAddr = readGuestU32(selfAddr + 0x1cu);
    const u32 layerIdx = static_cast<u32>(readGuestU8(selfAddr + 0x01u));
    const u32 cameraAddr = readGuestU32(viewInfoAddr + layerIdx * 4u + 0x18u);
    const u32 lodInfoAddr = readGuestU32(selfAddr + 0x38u);
    const u32 shapeArrayAddr = readGuestU32(modelDataAddr + 0x08u);

    writeGuestU32(resultAddr + 0x0cu, 0u);

    u32 viewBucketAddr = readGuestU32(modelDataAddr + 0x1cu);
    if (viewIdx < readGuestU32(modelDataAddr + 0x18u)) {
        viewBucketAddr += viewIdx * 0x40u;
    }
    const u32 drawListAddr = viewBucketAddr + 0x30u;

    u32 useFlag = 0u;
    if (botw::abi::call<u32>(0x039f2b14u, toHostPtr(modelDataAddr)) == 0u &&
        readGuestU8(kGlobalCullFlagAAddr) != 0u) {
        useFlag = 1u;
    }
    botw::abi::call<void>(0x03a23370u, toHostPtr(drawListAddr), useFlag,
                          static_cast<u32>(readGuestU8(kGlobalCullFlagBAddr)), contextArg);

    const u32 lodMode =
        ((cullFlags & 4u) != 0u) ? static_cast<u32>(readGuestU8(selfAddr + 0x02u)) : 1u;

    botw::GuestLocal<std::array<u8, 0x30>> localBuf{};
    const u32 localBase = toGuestAddr(localBuf.ptr()->data());
    const u32 visMaskLocalAddr = localBase + 0x00u;
    const u32 cbArgAddr = localBase + 0x10u;

    const bool hasCallback = (readGuestU32(selfAddr + 0x60u) != 1u);
    writeGuestU32(cbArgAddr + 0x00u, 1u);
    writeGuestU32(cbArgAddr + 0x04u, selfAddr);
    writeGuestU32(cbArgAddr + 0x08u, 0u);
    writeGuestU32(cbArgAddr + 0x0cu, 0u);
    writeGuestU32(cbArgAddr + 0x10u, 0xffffffffu);

    const u32 viewLodCfgAddr = readGuestU32(selfAddr + 0x40u) + viewIdx * 0x44u + 0x04u;
    const s32 shapeCount = botw::abi::call<s32>(0x039f2854u, toHostPtr(modelDataAddr));

    f32 bboxMinX = 0.0f;
    f32 bboxMinY = 0.0f;
    f32 bboxMinZ = 0.0f;
    f32 bboxMaxX = 0.0f;
    f32 bboxMaxY = 0.0f;
    f32 bboxMaxZ = 0.0f;

    if (shapeCount > 0) {
        const u32 maxRatioBits = readGuestU32(kFloatMaxRatioAddr);
        const f32 zeroF = readGuestF32(kFloatZeroAddr);
        const u32 viewShift = viewIdx & 0x3fu;
        const u16 viewBit = static_cast<u16>((viewShift < 32u) ? (1u << viewShift) : 0u);
        const u32 visStrideOffset = viewIdx * 0x14u;

        for (s32 idx = 0; idx < shapeCount; ++idx) {
            const u32 shapeAddr = readGuestU32(shapeArrayAddr + static_cast<u32>(idx) * 4u);
            const f32 radius = readGuestF32(shapeAddr + 0x2cu);
            const u32 sphereAddr = shapeAddr + 0x20u;

            u8 shapeFlags = readGuestU8(shapeAddr + 0x02u);
            if (hasCallback && ((shapeFlags & 0x04u) != 0u)) {
                writeGuestU32(cbArgAddr + 0x08u, shapeAddr);
                const u32 cbFn = readGuestU32(readGuestU32(selfAddr + 0x5cu) + 0x0cu);
                botw::abi::call<void>(cbFn, toHostPtr(selfAddr + 0x5cu), toHostPtr(cbArgAddr));
                shapeFlags = readGuestU8(shapeAddr + 0x02u);
            }

            if (((shapeFlags & 0x02u) != 0u) || ((readGuestU8(modelDataAddr + 0x50u) & 1u) != 0u)) {
                botw::abi::call<void>(0x03991cfcu, toHostPtr(shapeAddr), toHostPtr(lodInfoAddr),
                                      toHostPtr(modelDataAddr + 0x20u),
                                      readGuestF32(lodInfoAddr + 0x0cu));
            }

            if constexpr (TrackNearClip) {
                writeGuestU16(shapeAddr + 0x16u, 0u);
            }

            const f32 cx = readGuestF32(sphereAddr + 0x00u);
            if (idx < 1) {
                bboxMinX = cx - radius;
                bboxMinY = readGuestF32(sphereAddr + 0x04u) - radius;
                bboxMinZ = readGuestF32(sphereAddr + 0x08u) - radius;
                bboxMaxX = readGuestF32(sphereAddr + 0x00u) + radius;
                bboxMaxY = readGuestF32(sphereAddr + 0x04u) + radius;
                bboxMaxZ = readGuestF32(sphereAddr + 0x08u) + radius;
            } else {
                f32 curX = cx;
                if (const f32 loX = curX - radius; loX < bboxMinX) {
                    bboxMinX = loX;
                    curX = readGuestF32(sphereAddr + 0x00u);
                }
                f32 curY = readGuestF32(sphereAddr + 0x04u);
                if (const f32 loY = curY - radius; loY < bboxMinY) {
                    bboxMinY = loY;
                    curY = readGuestF32(sphereAddr + 0x04u);
                }
                f32 curZ = readGuestF32(sphereAddr + 0x08u);
                if (const f32 loZ = curZ - radius; loZ < bboxMinZ) {
                    bboxMinZ = loZ;
                    curZ = readGuestF32(sphereAddr + 0x08u);
                }
                if (const f32 hiX = curX + radius; bboxMaxX < hiX) {
                    bboxMaxX = hiX;
                }
                if (const f32 hiY = curY + radius; bboxMaxY < hiY) {
                    bboxMaxY = hiY;
                }
                if (const f32 hiZ = curZ + radius; bboxMaxZ < hiZ) {
                    bboxMaxZ = hiZ;
                }
            }

            const u32 envTargetAddr = readGuestU32(shapeAddr + 0xa0u);
            if (envTargetAddr != 0u && ((readGuestU8(shapeAddr + 0x02u) & 1u) != 0u) &&
                readGuestU16(shapeAddr + 0x0au) != 0u) {
                const u32 matInfoAddr = readGuestU32(shapeAddr + 0x10u);
                const u32 slotIdx = static_cast<u32>(readGuestU16(shapeAddr + 0x00u)) *
                                        static_cast<u32>(readGuestU8(shapeAddr + 0x04u)) +
                                    static_cast<u32>(readGuestU8(shapeAddr + 0x03u));
                const u32 matPtr =
                    readGuestU32(matInfoAddr + 0x04u) + readGuestU32(matInfoAddr + 0x0cu) * slotIdx;
                const u16 selfBits = readGuestU16(selfAddr + 0x16u);
                botw::abi::call<void>(0x039928b8u, toHostPtr(envTargetAddr), toHostPtr(envAddr),
                                      toHostPtr(sphereAddr), (selfBits >> 2) & 1u,
                                      (selfBits >> 3) & 1u, 0u, toHostPtr(matPtr));
            }

            const u32 visEntryAddr = readGuestU32(shapeAddr + 0x0cu) + visStrideOffset;
            writeGuestU32(visEntryAddr + 0x00u, 0u);

            if (((readGuestU8(shapeAddr + 0x02u) & 1u) != 0u) &&
                ((readGuestU16(shapeAddr + 0x0au) & viewBit) != 0u)) {
                const f32 sy = readGuestF32(sphereAddr + 0x04u);
                const f32 sx = readGuestF32(sphereAddr + 0x00u);
                const f32 sz = readGuestF32(sphereAddr + 0x08u);
                const f32 zDot = std::fmaf(readGuestF32(cameraAddr + 0x28u), sz,
                                           std::fmaf(readGuestF32(cameraAddr + 0x20u), sx,
                                                     readGuestF32(cameraAddr + 0x24u) * sy)) +
                                 readGuestF32(cameraAddr + 0x2cu);
                writeGuestF32(visEntryAddr + 0x10u, zDot);

                const f32 curRadius = readGuestF32(sphereAddr + 0x0cu);
                if (zDot < zeroF) {
                    const f32 ratio = negF32((curRadius * readGuestF32(cameraAddr + 0xf8u)) / zDot);
                    writeGuestF32(visEntryAddr + 0x0cu, ratio);
                } else {
                    writeGuestU32(visEntryAddr + 0x0cu, maxRatioBits);
                }

                u32 curVisMask = initialVisMask;
                if constexpr (RunOcclusion) {
                    writeGuestU32(visMaskLocalAddr, curVisMask);
                }

                const f32 storedZ = readGuestF32(visEntryAddr + 0x10u);
                const f32 nearBound =
                    readGuestF32(cameraAddr + 0xe0u) - readGuestF32(sphereAddr + 0x0cu);
                bool insideFrustum = false;
                if (!(negF32(storedZ) < nearBound)) {
                    const f32 pY = readGuestF32(sphereAddr + 0x04u);
                    const f32 pX = readGuestF32(sphereAddr + 0x00u);
                    const f32 pZ = readGuestF32(sphereAddr + 0x08u);
                    const f32 pR = readGuestF32(sphereAddr + 0x0cu);

                    const f32 viewX = std::fmaf(readGuestF32(cameraAddr + 0x08u), pZ,
                                                std::fmaf(readGuestF32(cameraAddr + 0x00u), pX,
                                                          readGuestF32(cameraAddr + 0x04u) * pY)) +
                                      readGuestF32(cameraAddr + 0x0cu);
                    const f32 viewY = std::fmaf(readGuestF32(cameraAddr + 0x18u), pZ,
                                                std::fmaf(readGuestF32(cameraAddr + 0x10u), pX,
                                                          readGuestF32(cameraAddr + 0x14u) * pY)) +
                                      readGuestF32(cameraAddr + 0x1cu);

                    insideFrustum = true;
                    for (u32 planeIdx = 0u; planeIdx < 4u; ++planeIdx) {
                        const u32 pOff = 0x104u + planeIdx * 0x0cu;
                        const f32 planeX = readGuestF32(cameraAddr + pOff + 0x00u);
                        const f32 planeY = readGuestF32(cameraAddr + pOff + 0x04u);
                        const f32 planeZ = readGuestF32(cameraAddr + pOff + 0x08u);
                        const f32 planeD = readGuestF32(cameraAddr + 0x134u + planeIdx * 4u);
                        const f32 xySum = (viewX * planeX) + (viewY * planeY);
                        const f32 dist = std::fmaf(storedZ, planeZ, xySum) - planeD;
                        if (!(dist < pR)) {
                            insideFrustum = false;
                            break;
                        }
                    }
                }

                if (!insideFrustum) {
                    const u32 shift = static_cast<u32>(readGuestU8(selfAddr + 0x01u)) & 0x3fu;
                    const u32 bit = (shift < 32u) ? (1u << shift) : 0u;
                    curVisMask &= ~bit;
                    if constexpr (RunOcclusion) {
                        writeGuestU32(visMaskLocalAddr, curVisMask);
                    }
                } else {
                    if constexpr (TrackNearClip) {
                        if (storedZ < readGuestF32(viewInfoAddr + 0x04u)) {
                            const u16 clipBits = readGuestU16(viewInfoAddr + 0x02u);
                            writeGuestU16(
                                shapeAddr + 0x16u,
                                static_cast<u16>(readGuestU16(shapeAddr + 0x16u) | clipBits));
                            writeGuestU32(resultAddr + 0x10u, 0x80000000u);
                        }
                    }

                    const f32 zPlusR = readGuestF32(visEntryAddr + 0x10u) + radius;
                    const f32 prevMaxZ = readGuestF32(resultAddr + 0x00u);
                    writeGuestF32(resultAddr + 0x00u, ppcFsel(zPlusR - prevMaxZ, zPlusR, prevMaxZ));

                    const f32 ratioVal = readGuestF32(visEntryAddr + 0x0cu);
                    const f32 prevMaxRatio = readGuestF32(resultAddr + 0x04u);
                    writeGuestF32(resultAddr + 0x04u,
                                  ppcFsel(ratioVal - prevMaxRatio, ratioVal, prevMaxRatio));
                }

                if constexpr (RunOcclusion) {
                    if ((readGuestU32(resultAddr + 0x08u) & 0x20u) != 0u) {
                        botw::abi::call<void>(0x039e71e4u, viewIdx, toHostPtr(visMaskLocalAddr),
                                              toHostPtr(envAddr + 0x1240u), toHostPtr(sphereAddr),
                                              toHostPtr(selfAddr), contextArg,
                                              static_cast<u32>(readGuestU8(selfAddr + 0x06u)),
                                              readGuestF32(visEntryAddr + 0x0cu));
                    }
                    curVisMask = readGuestU32(visMaskLocalAddr);
                }

                if (curVisMask != 0u) {
                    botw::abi::call<void>(0x039f5e40u, toHostPtr(visEntryAddr), lodMode,
                                          toHostPtr(viewLodCfgAddr), toHostPtr(cameraAddr),
                                          toHostPtr(sphereAddr),
                                          readGuestF32(viewInfoAddr + 0x08u));
                    const u32 finalMask =
                        RunOcclusion ? readGuestU32(visMaskLocalAddr) : curVisMask;
                    writeGuestU32(visEntryAddr + 0x00u, finalMask);
                    const u32 maskForOr =
                        RunOcclusion ? readGuestU32(visMaskLocalAddr) : curVisMask;
                    writeGuestU32(resultAddr + 0x0cu, readGuestU32(resultAddr + 0x0cu) | maskForOr);
                    botw::abi::call<void>(0x03a23454u, toHostPtr(drawListAddr),
                                          toHostPtr(shapeAddr), maskForOr,
                                          static_cast<u32>(readGuestU8(visEntryAddr + 0x08u)));
                    if ((readGuestU8(shapeAddr + 0x02u) & 0x08u) != 0u) {
                        writeGuestU8(resultAddr + 0x20u, 1u);
                    }
                }
            }
        }
    }

    writeGuestF32(modelDataAddr + 0x54u, bboxMinX);
    writeGuestF32(modelDataAddr + 0x58u, bboxMinY);
    writeGuestF32(modelDataAddr + 0x5cu, bboxMinZ);
    writeGuestF32(modelDataAddr + 0x60u, bboxMaxX);
    writeGuestF32(modelDataAddr + 0x64u, bboxMaxY);
    writeGuestF32(modelDataAddr + 0x68u, bboxMaxZ);

    botw::abi::call<void>(0x03a2351cu, toHostPtr(drawListAddr), contextArg);

    const u32 resultFlags = readGuestU32(resultAddr + 0x08u);
    if ((resultFlags & 0x20u) != 0u) {
        writeGuestU32(resultAddr + 0x08u,
                      resultFlags | ((readGuestU32(resultAddr + 0x0cu) >> 3) & 0x0fu));
    }

    const bool anyVisible = (readGuestU32(resultAddr + 0x0cu) != 0u);
    if (anyVisible) {
        botw::abi::call<void>(0x039f3684u, toHostPtr(modelDataAddr), viewIdx);
    }
    return anyVisible;
}

#endif // BOTW_GUEST_LAYOUT

} // namespace detail_gsysUnit039f63e8

void updateMaterialRenderFlags_039e6218(u8* self, s32 matIndex) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_gsysUnit039f63e8;

    const u32 selfAddr = toGuestAddr(self);
    const u32 matOffset = static_cast<u32>(matIndex) * 0x0cu;
    const u32 matEntryAddr = readGuestU32(selfAddr + 0x44u) + matOffset;

    botw::GuestLocal<botw::be<u32>> passMaskLocal{};
    const u32 passMaskAddr = toGuestAddr(passMaskLocal.ptr());

    u32 passMask = 0x20000000u;
    writeGuestU32(passMaskAddr, passMask);
    s32 renderCategory = -1;

    if ((readGuestU32(matEntryAddr) & 0x0cu) != 0u) {
        passMask = 0x30000000u;
        writeGuestU32(passMaskAddr, passMask);
        if ((readGuestU32(matEntryAddr) & 0x08u) != 0u) {
            passMask = 0x10000000u;
            writeGuestU32(passMaskAddr, passMask);
        }
    }

    for (u32 bitIdx = 0u; bitIdx < 4u; ++bitIdx) {
        if ((readGuestU16(matEntryAddr + 0x06u) & (1u << (bitIdx + 5u))) != 0u) {
            passMask |= (0x00800000u << bitIdx);
            writeGuestU32(passMaskAddr, passMask);
        }
    }

    u32 matFlags = readGuestU32(matEntryAddr);
    const u32 blendMode = static_cast<u32>(readGuestU8(matEntryAddr + 0x0au)) & 7u;

    if ((matFlags & 0x40u) != 0u) {
        renderCategory = (blendMode < 2u) ? 3 : 4;
    } else if (blendMode < 2u) {
        renderCategory = 0;
        if ((passMask & 0x20000000u) != 0u) {
            passMask = ((matFlags & 0x4000u) != 0u) ? (passMask | 0x40u) : (passMask & ~0x40u);
            writeGuestU32(passMaskAddr, passMask);
            passMask = ((readGuestU32(matEntryAddr) & 0x2000u) != 0u) ? (passMask | 0x80u)
                                                                      : (passMask & ~0x80u);
            writeGuestU32(passMaskAddr, passMask);
            passMask = ((readGuestU32(matEntryAddr) & 0x10000u) != 0u) ? (passMask | 0x100000u)
                                                                       : (passMask & ~0x100000u);
            writeGuestU32(passMaskAddr, passMask);
            passMask = ((readGuestU32(matEntryAddr) & 0x8000u) != 0u) ? (passMask | 0x400000u)
                                                                      : (passMask & ~0x400000u);
            writeGuestU32(passMaskAddr, passMask);
            passMask = ((readGuestU32(matEntryAddr) & 0x10u) != 0u) ? (passMask | 0x08000000u)
                                                                    : (passMask & ~0x08000000u);
            writeGuestU32(passMaskAddr, passMask);

            matFlags = readGuestU32(matEntryAddr);
            if ((matFlags & 0x80u) != 0u) {
                writeGuestU32(passMaskAddr, (passMask & ~0x20000000u) | 0x100u);
            } else if ((matFlags & 0x100u) != 0u) {
                writeGuestU32(passMaskAddr, (passMask & ~0x20000000u) | 0x08u);
            } else if ((matFlags & 0x20u) != 0u) {
                writeGuestU32(passMaskAddr, passMask | 0x02u);
            } else if ((matFlags & 0x20000u) != 0u) {
                writeGuestU32(passMaskAddr, passMask | 0x200u);
            }
        }
    } else if (blendMode <= 5u) {
        renderCategory = 1;
        if ((passMask & 0x20000000u) != 0u) {
            passMask =
                ((matFlags & 0x10000u) != 0u) ? (passMask | 0x100000u) : (passMask & ~0x100000u);
            writeGuestU32(passMaskAddr, passMask);
            passMask = ((readGuestU32(matEntryAddr) & 0x10u) != 0u) ? (passMask | 0x08000000u)
                                                                    : (passMask & ~0x08000000u);
            writeGuestU32(passMaskAddr, passMask);
            botw::abi::call<void>(0x039e61dcu, toHostPtr(passMaskAddr), toHostPtr(matEntryAddr));

            matFlags = readGuestU32(matEntryAddr);
            const bool isSpecial = ((matFlags & 0x20000u) != 0u) && ((matFlags & 0x80000u) != 0u);
            if (blendMode == 3u) {
                const u32 cleared = readGuestU32(passMaskAddr) & ~0x20000000u;
                writeGuestU32(passMaskAddr, cleared | (isSpecial ? 0x200u : 0x100u));
            } else if (blendMode == 4u) {
                if (!isSpecial) {
                    writeGuestU32(passMaskAddr,
                                  (readGuestU32(passMaskAddr) & ~0x20000000u) | 0x400u);
                }
            } else if (isSpecial) {
                u32 mask = readGuestU32(passMaskAddr) | 0x20u;
                writeGuestU32(passMaskAddr, mask);
                if ((readGuestU32(matEntryAddr) & 0x100000u) != 0u) {
                    mask |= 0x40u;
                    writeGuestU32(passMaskAddr, mask);
                }
                if ((readGuestU32(matEntryAddr) & 0x100u) != 0u) {
                    writeGuestU32(passMaskAddr, mask | 0x80u);
                }
            } else {
                if ((matFlags & 0x100u) != 0u) {
                    writeGuestU32(passMaskAddr, (readGuestU32(passMaskAddr) & ~0x20000000u) | 1u);
                }
                if ((readGuestU32(matEntryAddr) & 0x200u) != 0u) {
                    writeGuestU32(passMaskAddr, (readGuestU32(passMaskAddr) & ~0x20000000u) | 2u);
                }
                if ((readGuestU32(matEntryAddr) & 0x400u) != 0u) {
                    writeGuestU32(passMaskAddr, (readGuestU32(passMaskAddr) & ~0x20000000u) | 4u);
                }
                if ((readGuestU32(matEntryAddr) & 0x800u) != 0u) {
                    writeGuestU32(passMaskAddr, (readGuestU32(passMaskAddr) & ~0x20000000u) | 8u);
                }
                if ((readGuestU32(matEntryAddr) & 0x1000u) != 0u) {
                    writeGuestU32(passMaskAddr,
                                  (readGuestU32(passMaskAddr) & ~0x20000000u) | 0x10u);
                }
            }
        }
    }

    const s32 viewCount = vcallModelUnitInt(selfAddr, 0x204u);
    if (viewCount <= 0) {
        return;
    }

    const f32 thresholdA = readGuestF32(kFloatThresholdAAddr);
    const f32 thresholdZero = readGuestF32(kFloatZeroAddr);

    for (s32 vIdx = 0; vIdx < viewCount; ++vIdx) {
        const s32 strideA = vcallModelUnitInt(selfAddr, 0x204u);
        const u32 slotFlagsAddr = readGuestU32(selfAddr + 0x3cu) +
                                  static_cast<u32>(matIndex * strideA + vIdx) * 0x0cu + 2u;
        const s32 strideB = vcallModelUnitInt(selfAddr, 0x204u);
        const u32 slotBaseAddr =
            readGuestU32(selfAddr + 0x3cu) + static_cast<u32>(matIndex * strideB + vIdx) * 0x0cu;
        const u32 alphaFn = readGuestU32(readGuestU32(selfAddr + 0x74u) + 0x194u);
        const f32 alphaVal = botw::abi::call<f32>(alphaFn, toHostPtr(selfAddr), matIndex, vIdx);

        writeGuestU8(slotBaseAddr + 0x04u, 0u);
        writeGuestU32(slotBaseAddr + 0x08u, readGuestU32(passMaskAddr));

        u32 curMatFlags = 0u;
        if (renderCategory == -1) {
            writeGuestU16(slotBaseAddr + 0x00u, 0u);
            curMatFlags = readGuestU32(matEntryAddr);
        } else {
            bool doCategoryCheck = true;
            if (renderCategory == 0 || renderCategory == 1) {
                if (alphaVal < thresholdA) {
                    writeGuestU16(slotBaseAddr + 0x00u, 0u);
                    const u16 matExtra =
                        readGuestU16(readGuestU32(selfAddr + 0x44u) + matOffset + 0x06u);
                    if (((matExtra & 0x08u) != 0u) && (thresholdZero < alphaVal)) {
                        writeGuestU16(slotBaseAddr + 0x00u, 4u);
                    }
                    if ((matExtra & 0x08u) == 0u) {
                        writeGuestU16(slotBaseAddr + 0x00u, 4u);
                    }
                } else {
                    writeGuestU16(slotBaseAddr + 0x00u, 1u);
                    u32 slotMask = readGuestU32(slotBaseAddr + 0x08u);
                    if ((slotMask & 0x20000000u) != 0u) {
                        if (renderCategory == 0) {
                            slotMask = ((readGuestU16(slotFlagsAddr) & 0x08u) != 0u)
                                           ? (slotMask | 4u)
                                           : (slotMask & ~4u);
                            writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                            if ((readGuestU16(slotFlagsAddr) & 0x10u) != 0u) {
                                if ((slotMask & 0x108u) == 0u) {
                                    slotMask |= ((readGuestU32(matEntryAddr) & 0x200000u) != 0u)
                                                    ? 0x20u
                                                    : 0x10u;
                                    writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                                }
                                if ((readGuestU16(slotFlagsAddr) & 0x04u) != 0u) {
                                    slotMask |= 1u;
                                    writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                                }
                                if ((slotMask & 0x203u) != 0u) {
                                    slotMask &= ~0x20000000u;
                                    writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                                }
                            } else {
                                slotMask &= ~0x20000000u;
                                writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                            }
                        } else {
                            if ((slotMask & 0x20u) != 0u) {
                                slotMask &= ~0x20000000u;
                                writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                            }
                            if ((readGuestU16(slotFlagsAddr) & 0x10u) == 0u) {
                                slotMask &= ~0x20000000u;
                                writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                            }
                        }
                    }

                    bool applySlotBits = ((slotMask & 0x20000000u) != 0u);
                    if (!applySlotBits) {
                        if (renderCategory == 0) {
                            applySlotBits = ((slotMask & 0x30u) != 0u);
                        } else if (renderCategory == 1) {
                            applySlotBits = ((slotMask & 0x60u) != 0u);
                        }
                    }

                    if (applySlotBits) {
                        for (u32 bitIdx = 0u; bitIdx < 4u; ++bitIdx) {
                            if ((readGuestU16(slotFlagsAddr) & (1u << (bitIdx + 5u))) != 0u) {
                                slotMask |= (0x8000u << bitIdx);
                                writeGuestU32(slotBaseAddr + 0x08u, slotMask);
                            }
                        }
                    } else if (renderCategory == 1) {
                        doCategoryCheck = false;
                        curMatFlags = readGuestU32(matEntryAddr);
                        if ((curMatFlags & 0x1000u) != 0u &&
                            (readGuestU16(slotFlagsAddr) & 3u) != 0u) {
                            writeGuestU8(
                                slotBaseAddr + 0x04u,
                                static_cast<u8>((readGuestU8(selfAddr + 0x06u) & 0x0fu) | 0x20u));
                            curMatFlags = readGuestU32(matEntryAddr);
                        }
                    }
                }
            } else {
                writeGuestU16(slotBaseAddr + 0x00u, 2u);
            }

            if (doCategoryCheck) {
                if (renderCategory == 3 || renderCategory == 0) {
                    writeGuestU16(slotBaseAddr + 0x00u,
                                  static_cast<u16>(readGuestU16(slotBaseAddr + 0x00u) | 8u));
                    if (renderCategory == 0) {
                        if ((readGuestU32(matEntryAddr) & 3u) != 0u) {
                            writeGuestU8(
                                slotBaseAddr + 0x04u,
                                static_cast<u8>(readGuestU8(slotBaseAddr + 0x04u) | 0x10u));
                        }
                        if ((readGuestU16(slotFlagsAddr) & 3u) != 0u) {
                            writeGuestU8(
                                slotBaseAddr + 0x04u,
                                static_cast<u8>((readGuestU8(selfAddr + 0x06u) & 0x0fu) | 0x20u));
                        }
                    }
                } else if (renderCategory == 1) {
                    curMatFlags = readGuestU32(matEntryAddr);
                    if ((curMatFlags & 0x1000u) != 0u && (readGuestU16(slotFlagsAddr) & 3u) != 0u) {
                        writeGuestU8(
                            slotBaseAddr + 0x04u,
                            static_cast<u8>((readGuestU8(selfAddr + 0x06u) & 0x0fu) | 0x20u));
                    }
                }
                curMatFlags = readGuestU32(matEntryAddr);
            }
        }

        if (((curMatFlags & 0x0au) != 0u) || ((readGuestU16(slotFlagsAddr) & 0x02u) != 0u)) {
            writeGuestU16(slotBaseAddr + 0x00u,
                          static_cast<u16>(readGuestU16(slotBaseAddr + 0x00u) & 0xfffau));
        }
    }
#else
    (void)self;
    (void)matIndex;
#endif
}

bool cullModelUnitNoOcclusion_039eb994(u8* self, u8* cullResult, u8* envObj, u32 cullFlags,
                                       u32 contextArg) {
#if BOTW_GUEST_LAYOUT
    return detail_gsysUnit039f63e8::cullModelUnitImpl<true, false>(self, cullResult, envObj,
                                                                   cullFlags, contextArg);
#else
    (void)self;
    (void)cullResult;
    (void)envObj;
    (void)cullFlags;
    (void)contextArg;
    return false;
#endif
}

bool cullModelUnitNoNearClip_039eca9c(u8* self, u8* cullResult, u8* envObj, u32 cullFlags,
                                      u32 contextArg) {
#if BOTW_GUEST_LAYOUT
    return detail_gsysUnit039f63e8::cullModelUnitImpl<false, true>(self, cullResult, envObj,
                                                                   cullFlags, contextArg);
#else
    (void)self;
    (void)cullResult;
    (void)envObj;
    (void)cullFlags;
    (void)contextArg;
    return false;
#endif
}

bool cullModelUnitFull_039edbf8(u8* self, u8* cullResult, u8* envObj, u32 cullFlags,
                                u32 contextArg) {
#if BOTW_GUEST_LAYOUT
    return detail_gsysUnit039f63e8::cullModelUnitImpl<true, true>(self, cullResult, envObj,
                                                                  cullFlags, contextArg);
#else
    (void)self;
    (void)cullResult;
    (void)envObj;
    (void)cullFlags;
    (void)contextArg;
    return false;
#endif
}

} // namespace gsys

BOTW_EXPORT(0x039e6218, &gsys::updateMaterialRenderFlags_039e6218);
BOTW_EXPORT(0x039eb994, &gsys::cullModelUnitNoOcclusion_039eb994);
BOTW_EXPORT(0x039eca9c, &gsys::cullModelUnitNoNearClip_039eca9c);
BOTW_EXPORT(0x039edbf8, &gsys::cullModelUnitFull_039edbf8);
