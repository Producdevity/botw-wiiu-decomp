#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_uiUnit02fb6410Part2 {

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline u8* ptrArrayAt(u8* arrayBase, u32 index) {
    const u32 count = readU32(arrayBase);
    if (index >= count)
        return nullptr;
    const u32 tableAddr = readU32(offsetPtr(arrayBase, 8));
    return readGlobalPtr(tableAddr + index * 4u);
}

inline f32 invSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est) * readGlobalF32(0x102412c0u);
    const f32 estSq = static_cast<f32>(est) * static_cast<f32>(est);
    const f32 refined = std::fmaf(-estSq, x, readGlobalF32(0x102413a4u));
    return refined * halfEst;
}

inline u8 floatToU8Trunc(f32 x) {
    if (std::isnan(x) || x <= -2147483648.0f)
        return 0u;
    if (x >= 2147483648.0f)
        return 0xffu;
    return static_cast<u8>(static_cast<u32>(static_cast<s32>(x)) & 0xffu);
}

inline bool inEpsilonRange(f32 a, f32 b, f32 minEps, f32 maxEps) {
    const f32 diff = a - b;
    return !(minEps > diff) && !(diff > maxEps);
}

inline void copyVec3Bits(u8* dst, const u8* src) {
    writeU32(dst, readU32(src));
    writeU32(offsetPtr(dst, 4), readU32(offsetPtr(src, 4)));
    writeU32(offsetPtr(dst, 8), readU32(offsetPtr(src, 8)));
}

} // namespace detail_uiUnit02fb6410Part2
#endif

void registerEnemyGaugeEntry(u8* self, const u8* entry) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02fb6410Part2;

    if (((readU16(offsetPtr(self, 386)) >> 1) & 1u) == 0u)
        return;

    const u32 camMgr = readGlobalU32(0x1046cf88u);
    u8* cam = botw::abi::call<u8*>(0x03191b70u, camMgr);
    if (cam == nullptr)
        return;

    const f32 camPosX = readF32(offsetPtr(cam, 52));
    const f32 camPosY = readF32(offsetPtr(cam, 56));
    const f32 camPosZ = readF32(offsetPtr(cam, 60));

    const f32 camDirX = readF32(offsetPtr(cam, 64)) - camPosX;
    const f32 camDirY = readF32(offsetPtr(cam, 68)) - camPosY;
    const f32 camDirZ = readF32(offsetPtr(cam, 72)) - camPosZ;

    const f32 toEntryX = readF32(entry) - camPosX;
    const f32 toEntryY = readF32(offsetPtr(entry, 4)) - camPosY;
    const f32 toEntryZ = readF32(offsetPtr(entry, 8)) - camPosZ;

    u8* lockObj = offsetPtr(self, 7016);
    botw::abi::call<void>(0x030bb668u, lockObj);

    u8* arrayBase = offsetPtr(lockObj, 60);
    u8* curIds = readGuestPtr(offsetPtr(self, 7820));

    s32 freeSlot = -1;
    for (u32 slotIdx = 0; slotIdx < 50u; ++slotIdx) {
        if (readU32(offsetPtr(curIds, static_cast<s32>(slotIdx * 4u))) == 0xffffffffu) {
            freeSlot = static_cast<s32>(slotIdx);
            break;
        }
    }

    u8 isTracked = 0u;
    const f32 zeroConst = readGlobalF32(0x102412b4u);
    const f32 dotXY = camDirX * toEntryX + camDirY * toEntryY;
    const f32 viewDot = std::fmaf(camDirZ, toEntryZ, dotXY);

    if (freeSlot >= 0) {
        const u32 entryId = readU32(offsetPtr(entry, 20));
        u8* prevIds = readGuestPtr(offsetPtr(self, 7824));
        bool matchedPrev = false;
        for (u32 prevIdx = 0; prevIdx < 50u; ++prevIdx) {
            const u32 prevId = readU32(offsetPtr(prevIds, static_cast<s32>(prevIdx * 4u)));
            if (prevId == entryId) {
                writeU32(offsetPtr(curIds, freeSlot * 4), entryId);
                isTracked = 1u;
                matchedPrev = true;
                break;
            }
            if (prevId == 0xffffffffu)
                break;
        }
        if (matchedPrev) {
            if (viewDot < zeroConst) {
                botw::abi::call<void>(0x030bb69cu, lockObj);
                return;
            }
        } else if (viewDot < zeroConst) {
            botw::abi::call<void>(0x030bb69cu, lockObj);
            return;
        }
    } else if (viewDot < zeroConst) {
        botw::abi::call<void>(0x030bb69cu, lockObj);
        return;
    }

    const f32 distSq =
        std::fmaf(toEntryZ, toEntryZ, std::fmaf(toEntryX, toEntryX, toEntryY * toEntryY));

    if (readU8(offsetPtr(self, 7840)) != 0u && freeSlot >= 0) {
        const f32 focusX = readF32(offsetPtr(self, 7828));
        const f32 focusY = readF32(offsetPtr(self, 7832));
        const f32 focusZ = readF32(offsetPtr(self, 7836));
        if (focusX != zeroConst || focusY != zeroConst || focusZ != zeroConst) {
            const f32 diffX = readF32(entry) - focusX;
            const f32 diffY = readF32(offsetPtr(entry, 4)) - focusY;
            const f32 diffZ = readF32(offsetPtr(entry, 8)) - focusZ;
            const f32 focusDistSq = std::fmaf(diffZ, diffZ, std::fmaf(diffX, diffX, diffY * diffY));
            if (focusDistSq < readGlobalF32(0x102412bcu)) {
                u8* curIdsReload = readGuestPtr(offsetPtr(self, 7820));
                writeU32(offsetPtr(curIdsReload, freeSlot * 4), readU32(offsetPtr(entry, 20)));
                isTracked = 1u;
            }
        }
    }

    u8* cachedTable = offsetPtr(self, 7140);
    for (s32 cacheIdx = 9; cacheIdx >= 1; --cacheIdx) {
        u8* cacheEntry = offsetPtr(cachedTable, cacheIdx * 28);
        if (readU32(offsetPtr(cacheEntry, 20)) == readU32(offsetPtr(entry, 20))) {
            writeF32(offsetPtr(cacheEntry, 8), zeroConst);
            writeF32(offsetPtr(cacheEntry, 4), zeroConst);
            writeF32(cacheEntry, zeroConst);
        }
    }

    const u32 arrayCount = readU32(arrayBase);
    for (u32 insertIdx = 9; insertIdx >= 1u; --insertIdx) {
        u8* slotElem = (insertIdx < arrayCount)
                           ? readGlobalPtr(readU32(offsetPtr(arrayBase, 8)) + insertIdx * 4u)
                           : nullptr;
        if (!(distSq < readF32(offsetPtr(slotElem, 24))))
            continue;

        for (u32 dstIdx = 0, srcIdx = 1; srcIdx <= insertIdx; ++dstIdx, ++srcIdx) {
            u8* dstElem = ptrArrayAt(arrayBase, dstIdx);
            u8* srcElem = ptrArrayAt(arrayBase, srcIdx);
            copyVec3Bits(dstElem, srcElem);
            writeU32(offsetPtr(dstElem, 12), readU32(offsetPtr(srcElem, 12)));
            writeU32(offsetPtr(dstElem, 16), readU32(offsetPtr(srcElem, 16)));
            writeU32(offsetPtr(dstElem, 20), readU32(offsetPtr(srcElem, 20)));
            writeU32(offsetPtr(dstElem, 24), readU32(offsetPtr(srcElem, 24)));
            writeU8(offsetPtr(dstElem, 28), readU8(offsetPtr(srcElem, 28)));
            writeU8(offsetPtr(dstElem, 29), readU8(offsetPtr(srcElem, 29)));
            writeU8(offsetPtr(dstElem, 30), readU8(offsetPtr(srcElem, 30)));
            writeU8(offsetPtr(dstElem, 31), readU8(offsetPtr(srcElem, 31)));
            writeU8(offsetPtr(dstElem, 32), readU8(offsetPtr(srcElem, 32)));
        }

        copyVec3Bits(slotElem, entry);
        writeU32(offsetPtr(slotElem, 12), readU32(offsetPtr(entry, 12)));
        writeU32(offsetPtr(slotElem, 16), readU32(offsetPtr(entry, 16)));
        writeF32(offsetPtr(slotElem, 24), distSq);
        writeU32(offsetPtr(slotElem, 20), readU32(offsetPtr(entry, 20)));
        writeU8(offsetPtr(slotElem, 28), readU8(offsetPtr(entry, 24)));
        writeU8(offsetPtr(slotElem, 29), readU8(offsetPtr(entry, 25)));
        writeU8(offsetPtr(slotElem, 31), readU8(offsetPtr(entry, 26)));
        writeU8(offsetPtr(slotElem, 30), isTracked);
        writeU8(offsetPtr(slotElem, 32), readU8(offsetPtr(entry, 27)));
        break;
    }

    botw::abi::call<void>(0x030bb69cu, lockObj);
#else
    (void)self;
    (void)entry;
#endif
}

void updateGaugeIndicator(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02fb6410Part2;

    u8* vtable = readGuestPtr(offsetPtr(self, 12));
    const f32 deltaTime = botw::abi::call<f32>(readU32(offsetPtr(vtable, 260)), self);
    u8* subState = offsetPtr(self, 8936);
    botw::abi::call<void>(0x02e83b0cu, offsetPtr(self, 9132), deltaTime);

    const f32 zeroConst = readGlobalF32(0x102412b4u);
    const f32 activeVal = botw::abi::call<f32>(0x03078ce8u);
    if (!(activeVal > zeroConst))
        return;

    botw::GuestLocal<std::array<u8, 8>> screenPos;
    writeF32(screenPos.ptr()->data(), zeroConst);
    writeF32(offsetPtr(screenPos.ptr()->data(), 4), zeroConst);

    u8* rootCtrl = readGuestPtr(subState);
    const bool isOpen = (rootCtrl != nullptr && readU8(offsetPtr(rootCtrl, 85)) != 0u);
    const f32 oneConst = readGlobalF32(0x102412b8u);

    u8 alpha = 255u;
    if (isOpen) {
        botw::GuestLocal<std::array<u8, 12>> worldPos;
        botw::abi::call<void>(0x02fb2014u, worldPos.ptr()->data(), self);

        botw::GuestLocal<std::array<u8, 12>> worldPosCopy;
        copyVec3Bits(worldPosCopy.ptr()->data(), worldPos.ptr()->data());

        const f32 minRange = readGlobalF32(0x1046acecu);
        const f32 maxRange = readGlobalF32(0x1046ace8u);
        const f32 distVal =
            botw::abi::call<f32>(0x02fb23d4u, self, worldPosCopy.ptr()->data(), minRange, maxRange);

        botw::abi::call<void>(0x02e8421cu, offsetPtr(subState, 196), distVal);
        const s32 itemCount = botw::abi::call<s32>(0x02e84248u, offsetPtr(subState, 196));
        const s32 itemIndex = itemCount - 1;

        f32 ratio = oneConst - (distVal - minRange) / (maxRange - minRange);
        f32 heightOffset = readGlobalF32(0x1024138cu) * static_cast<f32>(itemIndex);
        if (ratio < zeroConst)
            ratio = zeroConst;
        else if (ratio > oneConst)
            ratio = oneConst;

        const f32 scale = (itemIndex > 0) ? readGlobalF32(0x10241398u) : readGlobalF32(0x1024139cu);
        const s32 groupCount = botw::abi::call<s32>(0x02e84248u, subState);
        heightOffset =
            std::fmaf(readGlobalF32(0x102413a0u), static_cast<f32>(groupCount - 1), heightOffset);
        const f32 baseHeight =
            (readGlobalF32(0x1046acfcu) + readGlobalF32(0x1046ad08u)) + heightOffset;
        const f32 projY = std::fmaf(scale, ratio, baseHeight);
        const f32 projZ = readGlobalF32(0x1046ad0cu);

        botw::abi::call<void>(0x02fb2468u, self, screenPos.ptr()->data(), worldPos.ptr()->data(),
                              1u, projY, projZ);

        u8* refPos = botw::abi::call<u8*>(0x02fb2668u);
        const f32 dy =
            readF32(offsetPtr(refPos, 4)) - readF32(offsetPtr(screenPos.ptr()->data(), 4));
        const f32 dx = readF32(refPos) - readF32(screenPos.ptr()->data());
        const f32 distSq = std::fmaf(dx, dx, dy * dy);
        const f32 refDist =
            (distSq > zeroConst) ? (invSqrt(distSq) * distSq) : (zeroConst * distSq);
        writeF32(offsetPtr(subState, 344), refDist);

        if (botw::abi::call<s32>(0x03089b3cu) != 0)
            alpha = 255u;
    } else {
        u8* refPos = botw::abi::call<u8*>(0x02fb2668u);
        writeU32(screenPos.ptr()->data(), readU32(refPos));
        writeU32(offsetPtr(screenPos.ptr()->data(), 4), readU32(offsetPtr(refPos, 4)));
        botw::abi::call<void>(0x02e8421cu, offsetPtr(subState, 196), oneConst);

        if (botw::abi::call<s32>(0x03089b3cu) != 0 && botw::abi::call<s32>(0x02e86240u) == 0)
            alpha = 0u;
    }

    const f32 minEps = readGlobalF32(0x102413acu);
    const f32 maxEps = readGlobalF32(0x102413a8u);
    const f32 curX = readF32(offsetPtr(subState, 336));
    const f32 curY = readF32(offsetPtr(subState, 340));
    const f32 targetX = readF32(screenPos.ptr()->data());
    const f32 targetY = readF32(offsetPtr(screenPos.ptr()->data(), 4));

    if (inEpsilonRange(curX, targetX, minEps, maxEps) &&
        inEpsilonRange(curY, targetY, minEps, maxEps)) {
        botw::abi::call<void>(0x02e841c4u, offsetPtr(subState, 196), static_cast<u32>(alpha));
    } else {
        bool snapToTarget = isOpen;
        if (!snapToTarget) {
            const bool matchAnchor0 =
                inEpsilonRange(curX, readGlobalF32(0x10549db0u), minEps, maxEps) &&
                inEpsilonRange(curY, readGlobalF32(0x10549db4u), minEps, maxEps);
            const bool matchAnchor1 =
                inEpsilonRange(curX, readGlobalF32(0x10541d40u), minEps, maxEps) &&
                inEpsilonRange(curY, readGlobalF32(0x10541d44u), minEps, maxEps);
            const bool matchAnchor2 =
                inEpsilonRange(curX, readGlobalF32(0x10541d48u), minEps, maxEps) &&
                inEpsilonRange(curY, readGlobalF32(0x10541d4cu), minEps, maxEps);
            u8* subCtrl = readGuestPtr(offsetPtr(subState, 196));
            snapToTarget = matchAnchor0 || matchAnchor1 || matchAnchor2 ||
                           (subCtrl != nullptr && readU8(offsetPtr(subCtrl, 85)) == 1u);
        }

        if (snapToTarget) {
            writeU32(offsetPtr(subState, 336), readU32(screenPos.ptr()->data()));
            writeU32(offsetPtr(subState, 340), readU32(offsetPtr(screenPos.ptr()->data(), 4)));
            botw::abi::call<void>(0x02e841c4u, offsetPtr(subState, 196), static_cast<u32>(alpha));
            botw::abi::call<void>(0x02e8410cu, offsetPtr(subState, 196), offsetPtr(subState, 336));
        } else {
            botw::abi::call<void>(0x0308283cu, self, offsetPtr(subState, 336),
                                  screenPos.ptr()->data(), readGlobalF32(0x102413b0u),
                                  readGlobalF32(0x102413b4u), readGlobalF32(0x10241384u));
            const f32 dy =
                readF32(offsetPtr(screenPos.ptr()->data(), 4)) - readF32(offsetPtr(subState, 340));
            const f32 dx = readF32(screenPos.ptr()->data()) - readF32(offsetPtr(subState, 336));
            const f32 distSq = std::fmaf(dx, dx, dy * dy);
            const f32 curDist =
                (distSq > zeroConst) ? (invSqrt(distSq) * distSq) : (zeroConst * distSq);
            const f32 thresh = readGlobalF32(0x102413b8u);
            const f32 deltaDist = readF32(offsetPtr(subState, 344)) - curDist;

            f32 factor = zeroConst;
            if (curDist < thresh) {
                const f32 threshReload = readGlobalF32(0x102413b8u);
                factor = (threshReload - curDist) / threshReload;
            } else if (deltaDist < zeroConst) {
                factor = -(deltaDist / zeroConst);
            }

            if (factor < zeroConst)
                factor = zeroConst;
            else if (factor > oneConst)
                factor = oneConst;

            alpha = floatToU8Trunc(static_cast<f32>(alpha) * factor);
            botw::abi::call<void>(0x02e841c4u, offsetPtr(subState, 196), static_cast<u32>(alpha));
            botw::abi::call<void>(0x02e8410cu, offsetPtr(subState, 196), offsetPtr(subState, 336));
        }
    }

    if (isOpen) {
        u8* rootCtrlReload = readGuestPtr(subState);
        if (rootCtrlReload != nullptr && readU8(offsetPtr(rootCtrlReload, 85)) == 3u) {
            const f32 timer = readF32(offsetPtr(subState, 348));
            const u8 fadeStep = floatToU8Trunc(readGlobalF32(0x102413c8u) * timer);
            const u32 fadeAlpha = (timer < readGlobalF32(0x102413ccu))
                                      ? ((255u - static_cast<u32>(fadeStep)) & 0xffu)
                                      : 0u;
            botw::abi::call<void>(0x02e841c4u, offsetPtr(subState, 196), fadeAlpha);

            u8* vtableReload = readGuestPtr(offsetPtr(self, 12));
            const f32 stepDt = botw::abi::call<f32>(readU32(offsetPtr(vtableReload, 260)), self);
            writeF32(offsetPtr(subState, 348), readF32(offsetPtr(subState, 348)) + stepDt);
            if (botw::abi::call<s32>(0x02e84e54u, subState) == 0)
                writeU8(offsetPtr(subState, 298), 1u);
            return;
        }
    }

    writeF32(offsetPtr(subState, 348), zeroConst);
    if (botw::abi::call<s32>(0x02e84e54u, subState) == 0)
        writeU8(offsetPtr(subState, 298), 1u);
#else
    (void)self;
#endif
}

BOTW_EXPORT(0x02fafd30, &registerEnemyGaugeEntry);
BOTW_EXPORT(0x02fb26a8, &updateGaugeIndicator);

} // namespace uking
