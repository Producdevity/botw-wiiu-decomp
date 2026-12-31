#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

namespace detail_actUnit02f4a750 {

constexpr u32 kEmptyCharAddr = 0x10263a00u;

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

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

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

inline u8 readU8(const u8* p) { return *p; }

inline u32 readU32(const u8* p) { return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p)); }

inline s32 readS32(const u8* p) { return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p)); }

inline f32 readF32(const u8* p) { return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p)); }

inline u8* readPtr(const u8* p) { return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(p)); }

inline void writeU8(u8* p, u8 val) { *p = val; }

inline void writeU32(u8* p, u32 val) { *reinterpret_cast<be<u32>*>(p) = val; }

inline void writeS32(u8* p, s32 val) { *reinterpret_cast<be<s32>*>(p) = val; }

inline void writeF32(u8* p, f32 val) { *reinterpret_cast<be<f32>*>(p) = val; }

inline void writePtr(u8* p, u8* val) { *reinterpret_cast<gptr<u8>*>(p) = val; }

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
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

inline void initTargetStateSlot(u8* slot, u32 minBits, u32 maxBits) {
    writeU32(slot + 0x08u, minBits);
    writeU32(slot + 0x0cu, minBits);
    writeU32(slot + 0x10u, maxBits);
    writeU32(slot + 0x14u, maxBits);

    u8* strObj = slot + 0x1cu;
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, 0x10263950u);
    writeS32(strObj + 0x08u, 64);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, 0x1022ccf8u);
    const u8 emptyChar = readGuestU8(kEmptyCharAddr);
    writeU8(readPtr(strObj + 0x00u), emptyChar);
    writeU32(strObj + 0x04u, 0x1022cd28u);

    writeU8(slot + 0x00u, 0u);
    writeU8(slot + 0x01u, 0u);
    writeU8(slot + 0x02u, 0u);
    writeU8(slot + 0x03u, 0u);
    writeU8(slot + 0x04u, 0u);
    writeU32(slot + 0x08u, minBits);
    writeU32(slot + 0x0cu, minBits);
    writeU32(slot + 0x10u, maxBits);
    writeU32(slot + 0x14u, maxBits);
    writeU32(slot + 0x18u, 0xffffffffu);
    writeU8(readPtr(slot + 0x1cu), emptyChar);
}

inline void initFixedVec2List5(u8* list) {
    writePtr(list + 0x00u, list);
    writePtr(list + 0x04u, list);
    writeU32(list + 0x08u, 0u);
    u8* nodes = list + 0x18u;
    writePtr(list + 0x0cu, nodes);
    for (u32 i = 0u; i < 4u; ++i) {
        writePtr(nodes + i * 16u, nodes + (i + 1u) * 16u);
    }
    writeU32(nodes + 64u, 0u);
    writePtr(list + 0x10u, nodes);
    writeU32(list + 0x14u, 5u);
}

inline bool isAnimNearTarget(const u8* anim, f32 targetVal, f32 epsHi) {
    if (anim == nullptr) {
        return false;
    }
    const f32 diff = readF32(anim + 0x0cu) - targetVal;
    const f32 epsLo = readGuestF32(0x1022d0e0u);
    return !(epsLo > diff) && !(diff > epsHi);
}

} // namespace detail_actUnit02f4a750

} // namespace

namespace uking::act {

u8* constructCameraOverlayCtrl_02f45618(u8* self) {
    using namespace detail_actUnit02f4a750;

    if (self == nullptr) {
        self = callPtr(0x0308e578u, 10000u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03008710u, self);

    const u32 zeroF32Bits = readGuestU32(0x1022d070u);
    writeU32(self + 0x000cu, 0x1022d33cu);
    writeU32(self + 0x0010u, 0x1022d874u);
    writeU32(self + 0x00a4u, 0x1022d89cu);
    writeU32(self + 0x00a8u, 0x1022d884u);

    writeU32(self + 0x1b68u, 0u);
    writeU32(self + 0x1b6cu, 0u);
    writeU32(self + 0x1b70u, 0u);
    writeU32(self + 0x1b74u, 0u);
    writeU32(self + 0x1b78u, 0u);
    writeU32(self + 0x1b7cu, 0u);
    writeU32(self + 0x1b80u, zeroF32Bits);
    writeU32(self + 0x1b84u, zeroF32Bits);
    writeU32(self + 0x1b88u, 0u);
    writeU32(self + 0x1b8cu, 0u);

    writeU32(self + 0x1b90u, 0xffffffffu);
    writeU32(self + 0x1b94u, 0xffffffffu);
    writeU32(self + 0x1b98u, 0u);
    writeU32(self + 0x1b9cu, 0u);

    writeU32(self + 0x1ba0u, 0xffffffffu);
    writeU32(self + 0x1ba4u, 0xffffffffu);
    writeU32(self + 0x1ba8u, 0u);
    writeU32(self + 0x1bacu, 0u);

    writeU32(self + 0x1bb0u, 0u);
    writeU32(self + 0x1bb4u, 0u);
    writeU32(self + 0x1bb8u, 0u);
    writeU32(self + 0x1bbcu, 0u);
    writeU32(self + 0x1bc0u, 0u);
    writeU32(self + 0x1bc4u, 0u);
    writeU32(self + 0x1bc8u, 0u);

    writeU32(self + 0x1bccu, 0u);
    writeU32(self + 0x1bd0u, 0u);
    writeU32(self + 0x1bd4u, 0u);
    writeU32(self + 0x1bd8u, 0u);
    writeU32(self + 0x1bdcu, 0u);
    writeU32(self + 0x1be0u, readGuestU32(0x10549db0u));
    writeU32(self + 0x1be4u, readGuestU32(0x10549db4u));
    writeU32(self + 0x1be8u, 0u);
    writeU32(self + 0x1becu, 0u);
    writeU32(self + 0x1bf0u, 0u);

    callVoid(0x03a7e38cu, self + 0x1bf4u);
    callVoid(0x03a7732cu, self + 0x1c94u);
    callVoid(0x03a75964u, self + 0x1decu);
    callVoid(0x03a82f34u, self + 0x1e2cu);

    writeU32(self + 0x1fa8u, 0u);
    writeU32(self + 0x1facu, 0u);
    writeU32(self + 0x1fb0u, 0u);

    callVoid(0x03a7e38cu, self + 0x1fb4u);
    callVoid(0x03a7732cu, self + 0x2054u);
    callVoid(0x03a75964u, self + 0x21acu);
    callVoid(0x03a82f34u, self + 0x21ecu);

    writeU32(self + 0x2368u, 0u);
    writeU32(self + 0x236cu, 0u);
    writeU32(self + 0x2370u, 0u);

    writeU8(self + 0x2374u, 0u);
    writeU8(self + 0x2375u, 0u);
    writeU8(self + 0x2376u, 0u);
    writeU32(self + 0x2378u, 0u);
    writeU32(self + 0x237cu, 0u);
    writeU32(self + 0x2380u, 0u);
    writeU32(self + 0x2384u, 0u);

    writeU32(self + 0x2388u, 0x1022ce58u);
    writePtr(self + 0x238cu, self);
    writeU32(self + 0x2390u, 0x0000ffffu);
    writeU32(self + 0x2394u, 0x02f4a640u);

    writeU32(self + 0x2398u, 0x1022ce58u);
    writePtr(self + 0x239cu, self);
    writeU32(self + 0x23a0u, 0x0000ffffu);
    writeU32(self + 0x23a4u, 0x02f4a700u);

    writeU8(self + 0x23a8u, 0u);

    const u32 minBoundBits = readGuestU32(0x1022d074u);
    const u32 maxBoundBits = readGuestU32(0x1022d078u);
    initTargetStateSlot(self + 0x23acu, minBoundBits, maxBoundBits);
    initTargetStateSlot(self + 0x2414u, minBoundBits, maxBoundBits);
    initTargetStateSlot(self + 0x247cu, minBoundBits, maxBoundBits);

    writeU8(self + 0x24e4u, 0u);
    initFixedVec2List5(self + 0x24e8u);
    initFixedVec2List5(self + 0x2550u);

    writeU32(self + 0x25b8u, readGuestU32(0x10549db0u));
    writeU32(self + 0x25bcu, readGuestU32(0x10549db4u));
    writeU32(self + 0x25c0u, minBoundBits);
    writeU32(self + 0x25c4u, minBoundBits);
    writeU32(self + 0x25c8u, maxBoundBits);
    writeU32(self + 0x25ccu, maxBoundBits);
    writeU32(self + 0x25d0u, zeroF32Bits);

    callVoid(0x02e6cb1cu, self + 0x25d4u);

    writeU8(self + 0x1f98u, 0u);
    writeU8(self + 0x1f99u, 1u);
    writeU8(self + 0x1f9au, 2u);
    writeU8(self + 0x1f9bu, 5u);
    writeU8(self + 0x1fa0u, static_cast<u8>(readU8(self + 0x1fa0u) | 2u));
    writeU32(self + 0x2700u, 0u);
    writeU32(self + 0x2704u, 0u);
    writeU32(self + 0x2708u, 0u);
    writeU8(self + 0x270cu, 0u);
    writeU32(self + 0x1f9cu, readU32(self + 0x1f9cu) | 1u);

    writeU8(self + 0x2358u, 0u);
    writeU8(self + 0x2359u, 1u);
    writeU8(self + 0x235au, 2u);
    writeU8(self + 0x235bu, 5u);
    writeU8(self + 0x2360u, static_cast<u8>(readU8(self + 0x2360u) | 2u));
    writeU32(self + 0x235cu, readU32(self + 0x235cu) | 1u);

    return self;
}

void updateTargetReticleLayout_02f46518(u8* self) {
    using namespace detail_actUnit02f4a750;

    const s32 curId = readS32(self + 0x23c4u);
    bool notifyTrigger = false;
    if (curId == -1) {
        u8* rootPane = readPtr(self + 0x1bb0u);
        const u8 st = readU8(rootPane + 0x55u);
        if (st == 2u || st == 1u) {
            callVoid(0x03a31b10u, rootPane, 0u, 0u);
        }
        return;
    }

    const f32 half = readGuestF32(0x1022d088u);
    const f32 margin = readGuestF32(0x1022d0ccu);
    const f32 areaMinX = readF32(self + 0x25c0u);
    const f32 areaMinY = readF32(self + 0x25c4u);
    const f32 areaMaxX = readF32(self + 0x25c8u);
    const f32 areaMaxY = readF32(self + 0x25ccu);

    const f32 areaCx = (areaMinX + areaMaxX) * half;
    const f32 areaCy = (areaMinY + areaMaxY) * half;
    const f32 areaHx = ((areaMaxX - areaMinX) - margin) * half;
    const f32 areaHy = ((areaMaxY - areaMinY) - margin) * half;

    const f32 innerMinX = areaCx - areaHx;
    const f32 innerMaxX = areaCx + areaHx;
    const f32 innerMinY = areaCy - areaHy;
    const f32 innerMaxY = areaCy + areaHy;

    const bool outLeft = readF32(self + 0x23b4u) < innerMinX;
    const bool outRight = readF32(self + 0x23bcu) > innerMaxX;
    const bool outBottom = readF32(self + 0x23b8u) < innerMinY;
    const bool outTop = readF32(self + 0x23c0u) > innerMaxY;

    bool clipped = outLeft || outRight || outBottom || outTop;
    if ((outLeft && outRight) || (outBottom && outTop)) {
        clipped = false;
    }

    const bool targetChanged = (curId != readS32(self + 0x242cu));
    if (targetChanged) {
        callVoid(0x02f46434u, self);
    }

    const f32 tMinX = readF32(self + 0x23b4u);
    const f32 tMinY = readF32(self + 0x23b8u);
    const f32 tMaxX = readF32(self + 0x23bcu);
    const f32 tMaxY = readF32(self + 0x23c0u);

    const f32 scaleX = readGuestF32(0x1022d0d0u);
    const f32 scaleY = readGuestF32(0x1022d0d4u);
    const f32 zero = readGuestF32(0x1022d070u);
    const f32 altFrame = readGuestF32(0x1022d0d8u);

    f32 sizeX = (tMaxX - tMinX) * scaleX;
    f32 sizeY = (tMaxY - tMinY) * scaleY;
    const f32 midX = (tMinX + tMaxX) * half;
    const f32 midY = (tMinY + tMaxY) * half;
    f32 posX = (midX - half) * scaleX;
    f32 posY = (half - midY) * scaleY;

    const u8 flag23b0 = readU8(self + 0x23b0u);
    f32 desiredFrame = readF32(self + 0x25d0u);
    if (flag23b0 == 0u && (!clipped || targetChanged)) {
        desiredFrame = altFrame;
    }

    const bool shouldUpdateAnim = targetChanged || !clipped || (flag23b0 != 0u);
    const f32 epsHi = readGuestF32(0x1022d0dcu);
    u8* anim = readPtr(self + 0x1bb4u);
    if (anim != nullptr && shouldUpdateAnim) {
        const f32 diff = readF32(anim + 0x0cu) - desiredFrame;
        const f32 epsLo = readGuestF32(0x1022d0e0u);
        if ((epsLo > diff) || (diff > epsHi)) {
            if (flag23b0 != 0u) {
                notifyTrigger = true;
            }
            const u32 fnAddr = readGuestU32(readU32(anim + 0x14u) + 0xbcu);
            callVoid(fnAddr, anim, desiredFrame);
        }
    }

    if (desiredFrame == readGuestF32(0x1022d09cu)) {
        if (targetChanged || notifyTrigger) {
            callVoid(0x03a405e8u, self, readPtr(self + 0x1bb0u));
            callVoid(0x03a3fd18u, self);
            if (targetChanged && readU8(self + 0x23b0u) != 0u) {
                notifyTrigger = true;
            }
        }
    } else if (targetChanged && readU8(self + 0x23b0u) != 0u) {
        notifyTrigger = true;
    }

    sizeX += readGuestF32(0x10531db0u);
    sizeY += readGuestF32(0x10531db4u);
    f32 maxW = zero;
    f32 maxH = zero;

    u8* boundPane = readPtr(self + 0x1bccu);
    if (boundPane != nullptr) {
        if (sizeX > readF32(boundPane + 0x3cu)) {
            sizeX = readF32(boundPane + 0x3cu);
        }
        if (sizeY > readF32(boundPane + 0x40u)) {
            sizeY = readF32(boundPane + 0x40u);
        }
    }

    const f32 bwHalf = readF32(boundPane + 0x3cu) * half;
    const f32 bx = readF32(boundPane + 0x1cu);
    const f32 bhHalf = readF32(boundPane + 0x40u) * half;
    const f32 by = readF32(boundPane + 0x20u);
    const f32 bMinX = bx - bwHalf;
    const f32 bMaxX = bx + bwHalf;
    const f32 bMinY = by - bhHalf;
    const f32 bMaxY = by + bhHalf;

#if BOTW_GUEST_LAYOUT
    u32 arrCur = readU32(self + 0x1bc0u);
    const u32 arrEnd = arrCur + (readU32(self + 0x1bb8u) << 2);
    for (; arrCur != arrEnd; arrCur += 4u) {
        u8* item = readPtr(guestPtr(arrCur));
#else
    const u32 arrCount = readU32(self + 0x1bb8u);
    u8* arrBuf = readPtr(self + 0x1bc0u);
    for (u32 i = 0u; i < arrCount; ++i) {
        u8* item = readPtr(arrBuf + i * 4u);
#endif
        u8* pane = readPtr(item + 0x00u);
        if (pane == nullptr) {
            continue;
        }
        f32 w = sizeX;
        const f32 minW = readF32(item + 0x04u);
        if (w < minW) {
            w = minW;
        }
        f32 h = sizeY;
        const f32 minH = readF32(item + 0x08u);
        if (h < minH) {
            h = minH;
        }
        writeF32(pane + 0x3cu, w);
        writeF32(pane + 0x40u, h);
        writeU8(pane + 0x44u, static_cast<u8>(readU8(pane + 0x44u) | 0x10u));

        const f32 pwHalf = w * half;
        const f32 phHalf = h * half;
        const f32 pMinX = posX - pwHalf;
        const f32 pMaxX = posX + pwHalf;
        const f32 pMinY = posY - phHalf;
        const f32 pMaxY = posY + phHalf;

        f32 dx = zero;
        if (pMinX < bMinX) {
            dx = bMinX - pMinX;
        } else if (pMaxX > bMaxX) {
            dx = bMaxX - pMaxX;
        }
        f32 dy = zero;
        if (pMinY < bMinY) {
            dy = bMinY - pMinY;
        } else if (pMaxY > bMaxY) {
            dy = bMaxY - pMaxY;
        }
        posX += dx;
        posY += dy;

        if (maxW < w) {
            maxW = w;
        }
        if (maxH < h) {
            maxH = h;
        }
    }

    if (u8* pane1bd0 = readPtr(self + 0x1bd0u); pane1bd0 != nullptr) {
        writeF32(pane1bd0 + 0x1cu, posX);
        writeF32(pane1bd0 + 0x20u, posY);
        writeF32(pane1bd0 + 0x24u, zero);
        writeU8(pane1bd0 + 0x44u, static_cast<u8>(readU8(pane1bd0 + 0x44u) | 0x10u));
    }

    if (u8* pane1bdc = readPtr(self + 0x1bdcu);
        pane1bdc != nullptr && readPtr(self + 0x1bd0u) != nullptr) {
        writeU32(pane1bdc + 0x1cu, readU32(self + 0x1be0u));
        writeU32(pane1bdc + 0x20u, readU32(self + 0x1be4u));
        writeF32(pane1bdc + 0x24u, zero);
        writeU8(pane1bdc + 0x44u, static_cast<u8>(readU8(pane1bdc + 0x44u) | 0x10u));

        u8* curPane = readPtr(self + 0x1bdcu);
        u8* stopPane = readPtr(self + 0x1bd0u);
        f32 accX = readGuestF32(0x10549db0u);
        f32 accY = readGuestF32(0x10549db4u);
        for (u32 depth = 0u;; ++depth) {
            accX += readF32(curPane + 0x1cu);
            accY += readF32(curPane + 0x20u);
            if (curPane == stopPane || depth > 10u) {
                break;
            }
            curPane = readPtr(curPane + 0x0cu);
        }

        f32 clampX = accX;
        if (accX < bMinX) {
            clampX = bMinX;
        } else if (accX > bMaxX) {
            clampX = bMaxX;
        }
        f32 clampY = accY;
        if (accY < bMinY) {
            clampY = bMinY;
        } else if (accY > bMaxY) {
            clampY = bMaxY;
        }
        const f32 deltaX = clampX - accX;
        const f32 deltaY = clampY - accY;
        const f32 newX = readF32(pane1bdc + 0x1cu) + deltaX;
        const f32 newY = readF32(pane1bdc + 0x20u) + deltaY;
        writeF32(pane1bdc + 0x1cu, newX);
        writeF32(pane1bdc + 0x20u, newY);
        writeF32(pane1bdc + 0x24u, zero);
        writeU8(pane1bdc + 0x44u, static_cast<u8>(readU8(pane1bdc + 0x44u) | 0x10u));
    }

    botw::GuestLocal<std::array<u8, 16>> rectBuf;
    f32 labelOffY = readGuestF32(0x1022d0e4u);
    callVoid(0x03c4c0a0u, readPtr(self + 0x1bd8u), rectBuf.ptr()->data());
    const f32 textW =
        readF32(rectBuf.ptr()->data() + 0x08u) - readF32(rectBuf.ptr()->data() + 0x00u);
    const f32 remain = maxW - (textW + readGuestF32(0x1022d0e8u));
    if (remain > zero) {
        f32 ratio = remain / readGuestF32(0x1022d0ecu);
        const f32 one = readGuestF32(0x1022d0a0u);
        if (ratio > one) {
            ratio = one;
        }
        labelOffY = readGuestF32(0x1022d0e4u) * (one - ratio);
    }

    const f32 finalY = static_cast<f32>(
        std::fma(static_cast<f64>(maxH), static_cast<f64>(half), static_cast<f64>(labelOffY)));
    u8* pane1bd4 = readPtr(self + 0x1bd4u);
    writeF32(pane1bd4 + 0x1cu, zero);
    writeF32(pane1bd4 + 0x20u, finalY);
    writeF32(pane1bd4 + 0x24u, zero);
    writeU8(pane1bd4 + 0x44u, static_cast<u8>(readU8(pane1bd4 + 0x44u) | 0x10u));

    const u8 b23b0 = readU8(self + 0x23b0u);
    const u8 b23ac = readU8(self + 0x23acu);
    const bool condA = (b23b0 == 0u) && clipped;
    const bool condB =
        ((b23ac != 0u) || (readU8(self + 0x23aeu) != 0u)) && (readS32(self + 0x23c4u) != -1);
    const bool condC =
        (b23ac == 0u) && (readU8(self + 0x23adu) != 0u) && (readU8(self + 0x23aeu) == 0u);
    const bool hide = (!condB) || condA || condC;

    u8* rootPane = readPtr(self + 0x1bb0u);
    const u8 rootState = readU8(rootPane + 0x55u);
    bool doNotify = notifyTrigger;
    if (hide) {
        if (rootState == 2u) {
            const u32 closeArg =
                (isAnimNearTarget(readPtr(self + 0x1bb4u), altFrame, epsHi) || condC) ? 1u : 0u;
            callVoid(0x03a31b10u, rootPane, 0u, closeArg);
        }
    } else if (rootState == 0u || readU8(rootPane + 0x55u) == 3u) {
        callVoid(0x03a31898u, rootPane, 0u, 0u, 1u);
        if (isAnimNearTarget(readPtr(self + 0x1bb4u), altFrame, epsHi)) {
            doNotify = true;
        }
    }

    if (doNotify && ((readU8(self + 0x23acu) != 0u) || (readU8(self + 0x23aeu) != 0u)) &&
        (readS32(self + 0x23c4u) != -1)) {
        const u32 fnAddr = readGuestU32(readU32(self + 0x0cu) + 0x214u);
        callVoid(fnAddr, self, guestPtr(0x1022d0f0u));
    }
}

} // namespace uking::act

BOTW_EXPORT(0x02f45618, &uking::act::constructCameraOverlayCtrl_02f45618);
BOTW_EXPORT(0x02f46518, &uking::act::updateTargetReticleLayout_02f46518);
