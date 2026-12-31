#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit038ac2a8 {

constexpr u32 kFnGhsVecCtor = 0x0420cbd8u;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline void writeU16(u8* ptr, u16 value) {
    const botw::be<u16> encoded = value;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline void writeU32(u8* ptr, u32 value) {
    const botw::be<u32> encoded = value;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u8* readPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return std::bit_cast<f32>(readGlobalU32(addr)); }

inline f32 ppcFsel(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return (cond >= 0.0f) ? ifGeZero : ifLtOrNan;
}

inline f32 ppcFneg(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

inline f32 ppcFmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 ppcFnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline f32 dotVec3PairedSingle(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    const f32 px = static_cast<f32>(static_cast<f64>(ax) * static_cast<f64>(bx));
    const f32 py = static_cast<f32>(static_cast<f64>(ay) * static_cast<f64>(by));
    const f32 sumXY = static_cast<f32>(static_cast<f64>(px) + static_cast<f64>(py));
    return ppcFmadds(az, bz, sumXY);
}

inline void writeClipPlane(u8* parentBase, u32 planeIdx, f32 nx, f32 ny, f32 nz, f32 dist) {
    u8* flagPlane = readPtr(addGuestOffset(parentBase, 0x1450u));
    if (planeIdx != 0u && readU32(addGuestOffset(parentBase, 0x144cu)) > planeIdx) {
        flagPlane = addGuestOffset(flagPlane, planeIdx * 0x14u);
    }
    writeU8(addGuestOffset(flagPlane, 0x10u), 1u);

    u8* plane = readPtr(addGuestOffset(parentBase, 0x1450u));
    if (planeIdx != 0u && readU32(addGuestOffset(parentBase, 0x144cu)) > planeIdx) {
        plane = addGuestOffset(plane, planeIdx * 0x14u);
    }
    writeF32(addGuestOffset(plane, 0x00u), nx);
    writeF32(addGuestOffset(plane, 0x04u), ny);
    writeF32(addGuestOffset(plane, 0x08u), nz);
    writeF32(addGuestOffset(plane, 0x0cu), dist);
}

} // namespace detail_ksysUnit038ac2a8
#endif

void updateCascadeShadowProjection(u8* self, u32 unusedParam, u8* viewMtx, u8* ctx, f32 baseDist) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit038ac2a8;
    (void)unusedParam;

    u8* const histBase = addGuestOffset(self, 0x80u);
    const s32 shiftCount = static_cast<s32>(readU8(addGuestOffset(self, 0x501u))) - 1;
    if (shiftCount > 0) {
        for (s32 idx = shiftCount; idx > 0; --idx) {
            u8* const dst = addGuestOffset(histBase, static_cast<u32>(idx) * 0x48u);
            u8* const src = addGuestOffset(histBase, static_cast<u32>(idx - 1) * 0x48u);
            for (u32 w = 0u; w < 6u; ++w) {
                writeU32(addGuestOffset(dst, w * 4u), readU32(addGuestOffset(src, w * 4u)));
            }
            callVoid(0x03c6fe5cu, addGuestOffset(src, 0x18u), addGuestOffset(dst, 0x18u));
        }
    }

    u8* const ctxSubInit = readPtr(addGuestOffset(ctx, 0x0cu));
    for (u32 w = 0u; w < 6u; ++w) {
        writeU32(addGuestOffset(histBase, w * 4u),
                 readU32(addGuestOffset(ctxSubInit, 0xcd4u + w * 4u)));
    }
    callVoid(0x03c6fe5cu, addGuestOffset(readPtr(addGuestOffset(ctx, 0x0cu)), 0xcf4u),
             addGuestOffset(histBase, 0x18u));

    const u8 nextHistCount = static_cast<u8>(readU8(addGuestOffset(self, 0x500u)) + 1u);
    const u8 maxHistCount = readU8(addGuestOffset(self, 0x501u));
    writeU8(addGuestOffset(self, 0x500u), nextHistCount);
    if (maxHistCount <= nextHistCount) {
        writeU8(addGuestOffset(self, 0x500u), readU8(addGuestOffset(self, 0x501u)));
    }

    writeU32(addGuestOffset(self, 0x52cu),
             readU32(addGuestOffset(readPtr(addGuestOffset(ctx, 0x0cu)), 0xf34u)));

    u8* const ctxSub = readPtr(addGuestOffset(ctx, 0x0cu));
    const f32 camNear = readF32(addGuestOffset(ctxSub, 0xdd4u));
    const f32 camFov = readF32(addGuestOffset(ctxSub, 0xddcu));
    u32 dirtyFlag = (readU8(addGuestOffset(ctxSub, 0xf3cu)) >> 2u) & 1u;

    if (readPtr(addGuestOffset(self, 0x04u)) == nullptr)
        return;

    const f32 oneF = readGlobalF32(0x10330078u);
    const f32 fovScale =
        static_cast<f32>(static_cast<f64>(readGlobalF32(0x103300c4u)) / static_cast<f64>(camFov));
    const f32 scaledBase = static_cast<f32>(
        static_cast<f64>(readF32(addGuestOffset(self, 0x51cu))) * static_cast<f64>(fovScale));
    const f32 fovFactor = ppcFsel(
        static_cast<f32>(static_cast<f64>(scaledBase) - static_cast<f64>(oneF)), scaledBase, oneF);
    writeF32(addGuestOffset(self, 0x70u), baseDist);

    const u16 flags10 = readU16(addGuestOffset(self, 0x0au));
    if (((flags10 >> 7u) & 1u) != 0u) {
        u8* const ctxSubClip = readPtr(addGuestOffset(ctx, 0x0cu));
        const f32 limitScaled = static_cast<f32>(static_cast<f64>(fovFactor) *
                                                 static_cast<f64>(readGlobalF32(0x1033007cu)));
        const f32 negDepth = ppcFneg(readF32(addGuestOffset(ctxSubClip, 0xf38u)));
        const f32 chosen =
            ppcFsel(static_cast<f32>(static_cast<f64>(limitScaled) - static_cast<f64>(negDepth)),
                    negDepth, limitScaled);
        writeF32(addGuestOffset(self, 0x70u), chosen);
    }

    const u8 qualityIdx = readU8(addGuestOffset(self, 0x09u));
    const u8 mode = readU8(addGuestOffset(self, 0x08u));
    u8* const parent = readPtr(addGuestOffset(self, 0x04u));
    u8* const parentBase = addGuestOffset(parent, 0x1240u);
    u8* const shadowObj = readPtr(addGuestOffset(parentBase, 0x3b8u));

    const u32 shadowRes = (mode == 2u) ? 0x800u
                                       : static_cast<u32>(readU16(addGuestOffset(
                                             self, 0x3cu + static_cast<u32>(qualityIdx) * 2u)));
    writeU32(addGuestOffset(self, 0x60u), shadowRes);
    writeU32(addGuestOffset(self, 0x64u), shadowRes);

    const f32 zeroF = readGlobalF32(0x10330080u);
    const u32 blendFlag = readU32(addGuestOffset(self, 0x74u));
    const f32 curBlend = readF32(addGuestOffset(self, 0x78u));
    const f32 deltaTime = readF32(addGuestOffset(readPtr(addGuestOffset(self, 0x04u)), 0x4700u));
    if (blendFlag != 0u) {
        const f32 nextBlend = ppcFmadds(deltaTime, readGlobalF32(0x1047c93cu), curBlend);
        writeF32(addGuestOffset(self, 0x78u), nextBlend);
        if (oneF < nextBlend) {
            writeF32(addGuestOffset(self, 0x78u), oneF);
        }
    } else {
        const f32 nextBlend = ppcFnmsubs(deltaTime, readGlobalF32(0x1047c940u), curBlend);
        writeF32(addGuestOffset(self, 0x78u), nextBlend);
        if (nextBlend < zeroF) {
            writeF32(addGuestOffset(self, 0x78u), zeroF);
        }
    }

    const u16 flagsAfterBlend = readU16(addGuestOffset(self, 0x0au));
    f32 farBase = readF32(addGuestOffset(self, 0x48u));
    writeU32(addGuestOffset(self, 0x74u), 0u);
    const f32 refDist = readF32(addGuestOffset(self, 0x524u));
    f32 blendWeight = readF32(addGuestOffset(self, 0x78u));
    const f32 curDist70 = readF32(addGuestOffset(self, 0x70u));

    if (((flagsAfterBlend >> 9u) & 1u) != 0u && ((flagsAfterBlend >> 10u) & 1u) == 0u) {
        farBase = readF32(addGuestOffset(self, 0x53cu));
        writeU16(addGuestOffset(self, 0x0au), flagsAfterBlend & 0xfdffu);
        blendWeight = zeroF;
    }

    const f32 distRatio =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(static_cast<f64>(curDist70) -
                                                           static_cast<f64>(refDist))) /
                         static_cast<f64>(refDist));
    const f32 clampedRatio = ppcFsel(distRatio, distRatio, zeroF);
    const f32 extraFar = static_cast<f32>(static_cast<f64>(blendWeight) *
                                          static_cast<f64>(readF32(addGuestOffset(self, 0x4cu))));
    const f32 distScale = ppcFmadds(readF32(addGuestOffset(self, 0x528u)), clampedRatio, oneF);
    const f32 computedFar = ppcFmadds(farBase, distScale, extraFar);
    writeF32(addGuestOffset(self, 0x58u), computedFar);

    if (readU8(addGuestOffset(self, 0x08u)) == 2u) {
        dirtyFlag = 1u;
    }

    callVoid(0x03b159f0u, addGuestOffset(shadowObj, 0x274u), addGuestOffset(self, 0x60u));
    if (((readU16(addGuestOffset(self, 0x0au)) >> 1u) & 1u) != 0u) {
        callVoid(0x03b159f0u, addGuestOffset(shadowObj, 0x274u), addGuestOffset(self, 0x68u));
    }

    s32 cascadeCount = readS32(addGuestOffset(self, 0x7cu));
    const s32 maxCascades = readS32(addGuestOffset(shadowObj, 0x26cu));
    if (maxCascades < cascadeCount) {
        cascadeCount = maxCascades;
    }
    if (cascadeCount < 1) {
        cascadeCount = 1;
    }
    writeS32(addGuestOffset(shadowObj, 0x1c8u), cascadeCount);
    writeU32(addGuestOffset(shadowObj, 0x370u), readU32(addGuestOffset(self, 0x7cu)));
    writeU8(addGuestOffset(shadowObj, 0x320u), readU8(addGuestOffset(self, 0x09u)) < 3u ? 1u : 0u);

    if (dirtyFlag != 0u) {
        callVoid(0x038a544cu, self);
    }

    const bool histFull =
        readU8(addGuestOffset(self, 0x500u)) == readU8(addGuestOffset(self, 0x501u));
    const u16 clipFlags = readU16(addGuestOffset(self, 0x0au));
    const bool useNear = (((clipFlags >> 4u) & 1u) != 0u) && histFull;
    const bool useFar = (((clipFlags >> 5u) & 1u) != 0u) && histFull;
    const bool useClipX = (((clipFlags >> 2u) & 1u) != 0u) && histFull;
    const bool useClipY = (((clipFlags >> 3u) & 1u) != 0u) && histFull;

    std::array<u32, 6> aabbBits{};
    for (u32 i = 0u; i < 6u; ++i) {
        aabbBits[i] = readU32(addGuestOffset(histBase, i * 4u));
    }

    botw::GuestLocal<std::array<u8, 48>> invViewBuf{};
    u8* const invViewMtx = invViewBuf.ptr()->data();
    callVoid(0x03c6ff74u, viewMtx, invViewMtx);

    if (histFull) {
        const u32 histCount = readU8(addGuestOffset(self, 0x500u));
        if (histCount != 0u) {
            botw::GuestLocal<std::array<u8, 48>> tmpMtxABuf{};
            botw::GuestLocal<std::array<u8, 48>> tmpMtxBBuf{};
            botw::GuestLocal<std::array<u8, 96>> cornersBuf{};
            botw::GuestLocal<std::array<u8, 12>> xformPtBuf{};
            u8* const tmpMtxA = tmpMtxABuf.ptr()->data();
            u8* const tmpMtxB = tmpMtxBBuf.ptr()->data();
            u8* const corners = cornersBuf.ptr()->data();
            u8* const xformPt = xformPtBuf.ptr()->data();

            for (u32 h = 0u; h < histCount; ++h) {
                u8* const entry = addGuestOffset(histBase, h * 0x48u);
                callVoid(0x03c6ff74u, addGuestOffset(entry, 0x18u), tmpMtxA);
                callVoid(0x03c6fe90u, viewMtx, tmpMtxA, tmpMtxB);
                callVoid(kFnGhsVecCtor, corners, 8u, 0x0cu, 0x038a64c4u);

                const u32 x0 = readU32(addGuestOffset(entry, 0x00u));
                const u32 y0 = readU32(addGuestOffset(entry, 0x04u));
                const u32 z0 = readU32(addGuestOffset(entry, 0x08u));
                const u32 x1 = readU32(addGuestOffset(entry, 0x0cu));
                const u32 y1 = readU32(addGuestOffset(entry, 0x10u));
                const u32 z1 = readU32(addGuestOffset(entry, 0x14u));

                const std::array<std::array<u32, 3>, 8> cornerCoords = {{
                    {x0, y0, z0},
                    {x0, y0, z1},
                    {x0, y1, z0},
                    {x0, y1, z1},
                    {x1, y0, z0},
                    {x1, y0, z1},
                    {x1, y1, z0},
                    {x1, y1, z1},
                }};
                for (u32 c = 0u; c < 8u; ++c) {
                    writeU32(addGuestOffset(corners, c * 12u + 0u), cornerCoords[c][0]);
                    writeU32(addGuestOffset(corners, c * 12u + 4u), cornerCoords[c][1]);
                    writeU32(addGuestOffset(corners, c * 12u + 8u), cornerCoords[c][2]);
                }

                for (u32 c = 0u; c < 8u; ++c) {
                    callVoid(0x03c6fdb4u, tmpMtxB, addGuestOffset(corners, c * 12u), xformPt);
                    const u32 pxBits = readU32(addGuestOffset(xformPt, 0u));
                    const u32 pyBits = readU32(addGuestOffset(xformPt, 4u));
                    const u32 pzBits = readU32(addGuestOffset(xformPt, 8u));
                    const f32 px = std::bit_cast<f32>(pxBits);
                    const f32 py = std::bit_cast<f32>(pyBits);
                    const f32 pz = std::bit_cast<f32>(pzBits);

                    if (std::bit_cast<f32>(aabbBits[0]) > px)
                        aabbBits[0] = pxBits;
                    if (std::bit_cast<f32>(aabbBits[1]) > py)
                        aabbBits[1] = pyBits;
                    if (std::bit_cast<f32>(aabbBits[2]) > pz)
                        aabbBits[2] = pzBits;
                    if (std::bit_cast<f32>(aabbBits[3]) < px)
                        aabbBits[3] = pxBits;
                    if (std::bit_cast<f32>(aabbBits[4]) < py)
                        aabbBits[4] = pyBits;
                    if (std::bit_cast<f32>(aabbBits[5]) < pz)
                        aabbBits[5] = pzBits;
                }
            }
        }
    }

    for (u32 i = 0u; i < 4u; ++i) {
        const u32 planeCount = readU32(addGuestOffset(parentBase, 0x144cu));
        u8* plane = readPtr(addGuestOffset(parentBase, 0x1450u));
        if (i < planeCount) {
            plane = addGuestOffset(plane, i * 0x14u);
        }
        writeU8(addGuestOffset(plane, 0x10u), 0u);
    }

    if (useClipX || useClipY) {
        const f32 ax = readF32(addGuestOffset(invViewMtx, 0x00u));
        const f32 ay = readF32(addGuestOffset(invViewMtx, 0x10u));
        const f32 az = readF32(addGuestOffset(invViewMtx, 0x20u));
        const f32 bx = readF32(addGuestOffset(invViewMtx, 0x04u));
        const f32 by = readF32(addGuestOffset(invViewMtx, 0x14u));
        const f32 bz = readF32(addGuestOffset(invViewMtx, 0x24u));

        const f32 marginX = readF32(addGuestOffset(self, 0x504u));
        const f32 marginY = readF32(addGuestOffset(self, 0x508u));

        botw::GuestLocal<std::array<u8, 48>> clipPtsBuf{};
        u8* const clipPts = clipPtsBuf.ptr()->data();
        u8* const pt0 = addGuestOffset(clipPts, 0x00u);
        u8* const pt1 = addGuestOffset(clipPts, 0x0cu);
        u8* const pt2 = addGuestOffset(clipPts, 0x18u);
        u8* const pt3 = addGuestOffset(clipPts, 0x24u);

        writeF32(addGuestOffset(pt0, 0u),
                 static_cast<f32>(static_cast<f64>(std::bit_cast<f32>(aabbBits[0])) -
                                  static_cast<f64>(marginX)));
        writeF32(addGuestOffset(pt0, 4u), zeroF);
        writeF32(addGuestOffset(pt0, 8u), zeroF);

        writeF32(addGuestOffset(pt1, 0u),
                 static_cast<f32>(static_cast<f64>(std::bit_cast<f32>(aabbBits[3])) +
                                  static_cast<f64>(marginX)));
        writeF32(addGuestOffset(pt1, 4u), zeroF);
        writeF32(addGuestOffset(pt1, 8u), zeroF);

        writeF32(addGuestOffset(pt2, 0u), zeroF);
        writeF32(addGuestOffset(pt2, 4u),
                 static_cast<f32>(static_cast<f64>(std::bit_cast<f32>(aabbBits[1])) -
                                  static_cast<f64>(marginY)));
        writeF32(addGuestOffset(pt2, 8u), zeroF);

        writeF32(addGuestOffset(pt3, 0u), zeroF);
        writeF32(addGuestOffset(pt3, 4u),
                 static_cast<f32>(static_cast<f64>(std::bit_cast<f32>(aabbBits[4])) +
                                  static_cast<f64>(marginY)));
        writeF32(addGuestOffset(pt3, 8u), zeroF);

        callVoid(0x03c6fdb4u, invViewMtx, pt0, pt0);
        callVoid(0x03c6fdb4u, invViewMtx, pt1, pt1);
        callVoid(0x03c6fdb4u, invViewMtx, pt2, pt2);
        callVoid(0x03c6fdb4u, invViewMtx, pt3, pt3);

        if (useClipX) {
            const f32 d0 = dotVec3PairedSingle(ax, ay, az, readF32(addGuestOffset(pt0, 0u)),
                                               readF32(addGuestOffset(pt0, 4u)),
                                               readF32(addGuestOffset(pt0, 8u)));
            writeClipPlane(parentBase, 0u, ax, ay, az, d0);

            const f32 d1Pos = dotVec3PairedSingle(ax, ay, az, readF32(addGuestOffset(pt1, 0u)),
                                                  readF32(addGuestOffset(pt1, 4u)),
                                                  readF32(addGuestOffset(pt1, 8u)));
            writeClipPlane(parentBase, 1u, ppcFneg(ax), ppcFneg(ay), ppcFneg(az), ppcFneg(d1Pos));
        }

        if (useClipY) {
            const f32 d2 = dotVec3PairedSingle(bx, by, bz, readF32(addGuestOffset(pt2, 0u)),
                                               readF32(addGuestOffset(pt2, 4u)),
                                               readF32(addGuestOffset(pt2, 8u)));
            const f32 d3Pos = dotVec3PairedSingle(bx, by, bz, readF32(addGuestOffset(pt3, 0u)),
                                                  readF32(addGuestOffset(pt3, 4u)),
                                                  readF32(addGuestOffset(pt3, 8u)));
            writeClipPlane(parentBase, 2u, bx, by, bz, d2);
            writeClipPlane(parentBase, 3u, ppcFneg(bx), ppcFneg(by), ppcFneg(bz), ppcFneg(d3Pos));
        }
    }

    const u16 distFlags = readU16(addGuestOffset(self, 0x0au));
    const f32 splitOffset = readF32(addGuestOffset(self, 0x28u));
    const f32 split1 = static_cast<f32>(static_cast<f64>(splitOffset) +
                                        static_cast<f64>(readF32(addGuestOffset(self, 0x70u))));
    f32 splitFar = readF32(addGuestOffset(self, 0x58u));
    const f32 rawNear = readF32(addGuestOffset(self, 0x18u));
    f32 split0 = ppcFsel(static_cast<f32>(static_cast<f64>(rawNear) - static_cast<f64>(camNear)),
                         rawNear, camNear);

    if (((distFlags >> 8u) & 1u) != 0u && ((distFlags >> 10u) & 1u) == 0u) {
        split0 = readF32(addGuestOffset(self, 0x538u));
        writeU16(addGuestOffset(self, 0x0au), distFlags & 0xfeffu);
    }

    if (useNear) {
        const f32 negHistMaxZ = ppcFneg(readF32(addGuestOffset(histBase, 0x14u)));
        const f32 candNear =
            static_cast<f32>(static_cast<f64>(negHistMaxZ) -
                             static_cast<f64>(readF32(addGuestOffset(self, 0x50cu))));
        const f32 maxNear =
            static_cast<f32>(static_cast<f64>(split1) - static_cast<f64>(splitOffset));
        split0 = ppcFsel(static_cast<f32>(static_cast<f64>(split0) - static_cast<f64>(candNear)),
                         split0, candNear);
        if (maxNear < split0) {
            split0 = maxNear;
        }
    }

    if (useFar) {
        const f32 farCand =
            ppcFnmsubs(readF32(addGuestOffset(self, 0x52cu)), readF32(addGuestOffset(self, 0x530u)),
                       readF32(addGuestOffset(self, 0x50cu)));
        const f32 minFar = static_cast<f32>(static_cast<f64>(readF32(addGuestOffset(self, 0x58u))) -
                                            static_cast<f64>(readF32(addGuestOffset(self, 0x54u))));
        splitFar = ppcFsel(static_cast<f32>(static_cast<f64>(farCand) - static_cast<f64>(splitFar)),
                           splitFar, farCand);
        splitFar = ppcFsel(static_cast<f32>(static_cast<f64>(minFar) - static_cast<f64>(splitFar)),
                           minFar, splitFar);
        const f32 prev50 = readF32(addGuestOffset(self, 0x50u));
        const f32 smoothFar =
            ppcFmadds(static_cast<f32>(static_cast<f64>(splitFar) - static_cast<f64>(prev50)),
                      readF32(addGuestOffset(self, 0x534u)), prev50);
        const f32 midRatio = readF32(addGuestOffset(self, 0x38u));
        writeF32(addGuestOffset(self, 0x50u), smoothFar);

        writeF32(readPtr(addGuestOffset(shadowObj, 0x238u)), split0);
        const f32 split2 =
            ppcFmadds(static_cast<f32>(static_cast<f64>(splitFar) - static_cast<f64>(split1)),
                      midRatio, split1);
        writeF32(addGuestOffset(readPtr(addGuestOffset(shadowObj, 0x238u)), 0x04u), split1);
        writeF32(addGuestOffset(readPtr(addGuestOffset(shadowObj, 0x238u)), 0x08u), split2);
        const u32 lastIdx = readU32(addGuestOffset(shadowObj, 0x1c8u));
        writeU32(addGuestOffset(readPtr(addGuestOffset(shadowObj, 0x238u)), lastIdx * 4u),
                 readU32(addGuestOffset(self, 0x50u)));
    } else {
        writeF32(addGuestOffset(self, 0x50u), splitFar);
        const f32 midRatio = readF32(addGuestOffset(self, 0x38u));
        writeF32(readPtr(addGuestOffset(shadowObj, 0x238u)), split0);
        const f32 split2 =
            ppcFmadds(static_cast<f32>(static_cast<f64>(splitFar) - static_cast<f64>(split1)),
                      midRatio, split1);
        writeF32(addGuestOffset(readPtr(addGuestOffset(shadowObj, 0x238u)), 0x04u), split1);
        writeF32(addGuestOffset(readPtr(addGuestOffset(shadowObj, 0x238u)), 0x08u), split2);
        const u32 lastIdx = readU32(addGuestOffset(shadowObj, 0x1c8u));
        writeU32(addGuestOffset(readPtr(addGuestOffset(shadowObj, 0x238u)), lastIdx * 4u),
                 readU32(addGuestOffset(self, 0x50u)));
    }

    if ((readU16(addGuestOffset(self, 0x0au)) & 1u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x410>> fmtBuf{};
        u8* const fmtPtr = fmtBuf.ptr()->data();

        u8* const distArr = readPtr(addGuestOffset(shadowObj, 0x238u));
        const u32 lastIdx = readU32(addGuestOffset(shadowObj, 0x1c8u));
        const f32 d0 = readF32(addGuestOffset(distArr, 0x00u));
        const f32 d1 = readF32(addGuestOffset(distArr, 0x04u));
        const f32 d2 = readF32(addGuestOffset(distArr, 0x08u));
        const f32 dLast = readF32(addGuestOffset(distArr, lastIdx * 4u));
        const f32 fovDeg = static_cast<f32>(static_cast<f64>(camFov) *
                                            static_cast<f64>(readGlobalF32(0x103300c8u)));

        callVoid(0x038a66c0u, fmtPtr, guestPtr(0x10330138u),
                 guestPtr(useNear ? 0x103300ccu : 0x103300d0u),
                 guestPtr(useClipX ? 0x103300ccu : 0x103300d0u),
                 guestPtr(useClipY ? 0x103300ccu : 0x103300d0u), d0, d1, d2, dLast, fovDeg,
                 fovFactor);
        callVoid(0x038a66c0u, fmtPtr, guestPtr(0x1033010cu), std::bit_cast<f32>(aabbBits[0]),
                 std::bit_cast<f32>(aabbBits[3]), std::bit_cast<f32>(aabbBits[1]),
                 std::bit_cast<f32>(aabbBits[4]));
        callVoid(0x038a66c0u, fmtPtr, guestPtr(0x103300d4u), readF32(addGuestOffset(self, 0x70u)),
                 readF32(addGuestOffset(self, 0x78u)), readF32(addGuestOffset(self, 0x538u)),
                 readF32(addGuestOffset(self, 0x53cu)));
    }
#else
    (void)self;
    (void)unusedParam;
    (void)viewMtx;
    (void)ctx;
    (void)baseDist;
#endif
}

BOTW_EXPORT(0x038a5798, &updateCascadeShadowProjection);

} // namespace ksys
