#include <array>
#include <bit>
#include <cmath>
#include <limits>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit033aba40 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

template <u32 N> struct GuestFixedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, N> buf;
};

u8* ptrAt(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u8 readU8(u8* base, u32 offset) { return *ptrAt(base, offset); }

u32 readU32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)); }

void writeU32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)) = value;
}

s32 readS32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<s32>*>(ptrAt(base, offset)); }

f32 readF32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<f32>*>(ptrAt(base, offset)); }

u8 readGlobalU8(u32 addr) { return *guestPtr(addr); }

u32 readGlobalU32(u32 addr) { return *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)); }

s32 readGlobalS32(u32 addr) { return *reinterpret_cast<botw::be<s32>*>(guestPtr(addr)); }

f32 readGlobalF32(u32 addr) { return *reinterpret_cast<botw::be<f32>*>(guestPtr(addr)); }

f64 readGlobalF64(u32 addr) { return *reinterpret_cast<botw::be<f64>*>(guestPtr(addr)); }

void vcallSafeStrTerm(u8* strObj) {
    const u32 vtbl = readU32(strObj, 4u);
    const u32 fnAddr = readGlobalU32(vtbl + 0x1cu);
    botw::abi::call<void>(fnAddr, strObj);
}

void vcallRouteReset(u8* route) {
    const u32 vtbl = readU32(route, 0x44u);
    botw::abi::call<void>(readGlobalU32(vtbl + 0x14u), route);
}

s32 calcSafeStringLength(u32 strAddr, u8 nullChar) {
    s32 len = 0;
    if (readGlobalU8(strAddr) != nullChar) {
        while (true) {
            ++len;
            ++strAddr;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            if (readGlobalU8(strAddr) == nullChar)
                break;
        }
    }
    return len;
}

bool safeStringEqualsCstr(u8* lhsObj, u32 rhsCstrAddr, u8 nullChar) {
    botw::GuestLocal<GuestSafeString> rhsObj;
    rhsObj.ptr()->cstr = rhsCstrAddr;
    rhsObj.ptr()->vtbl = 0x10263910u;

    vcallSafeStrTerm(lhsObj);
    vcallSafeStrTerm(lhsObj);
    const u32 lhsCstr = readU32(lhsObj, 0u);
    vcallSafeStrTerm(reinterpret_cast<u8*>(rhsObj.ptr()));
    const u32 rhsCstr = rhsObj.ptr()->cstr;
    if (lhsCstr == rhsCstr)
        return true;

    const u32 p1 = readU32(lhsObj, 0u);
    const u32 p2 = rhsCstr;
    for (u32 k = 0u; k < 0x80001u; ++k) {
        const u8 c1 = readGlobalU8(p1 + k);
        const u8 c2 = readGlobalU8(p2 + k);
        if (c1 != c2)
            return false;
        if (c1 == nullChar)
            return true;
    }
    return false;
}

f32 s32ToF32ViaMagic(s32 val, f64 magic) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(static_cast<u32>(val) ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - magic);
}

s32 ppcFctiwz(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f)
        return std::numeric_limits<s32>::min();
    if (val >= 2147483647.0f)
        return std::numeric_limits<s32>::max();
    return static_cast<s32>(val);
}

f32 addUnfusedMul(f32 base, f32 lhs, f32 rhs) {
    const volatile f32 prod = lhs * rhs;
    return base + prod;
}

f32 ppcInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 cHalf = readGlobalF32(0x102b9ec4u);
    const f32 cThree = readGlobalF32(0x102b9ec8u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(cHalf));
    const f32 step = std::fma(-estSq, x, cThree);
    return step * halfEst;
}

} // namespace detail_ksysUnit033aba40
#endif

s32 selectNextRailDirection_033a7408(u8* mgr, u8* cursor, s32 curDir, u8* desiredDir,
                                     u8* outFlags) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit033aba40;

    const f32 curParam = readF32(cursor, 0x18u);
    const s32 curParamIdx = ppcFctiwz(curParam);
    if (curParam != s32ToF32ViaMagic(curParamIdx, readGlobalF64(0x102b9ea0u)))
        return curDir;

    const u32 curNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(curParamIdx));
    if (curNode == 0u)
        return curDir;

    botw::GuestLocal<botw::be<u32>> prevNodeLocal;
    botw::GuestLocal<botw::be<u32>> nextNodeLocal;
    botw::abi::call<void>(0x033a6dc4u, cursor, prevNodeLocal.ptr(), nextNodeLocal.ptr());

    const f32 cNegOne = readGlobalF32(0x102b9eb8u);
    const f32 cOne = readGlobalF32(0x102b9ea8u);
    std::array<u32, 16> candStart{};
    std::array<u32, 16> candNext{};
    std::array<f32, 16> candDir{};
    u32 candCount = 0u;

    if (static_cast<u32>(*prevNodeLocal.ptr()) != 0u && static_cast<s8>(readU8(mgr, 0x40u)) < 0) {
        candStart[0] = curNode;
        candNext[0] = *prevNodeLocal.ptr();
        candDir[0] = cNegOne;
        candCount = 1u;
    }
    if (static_cast<u32>(*nextNodeLocal.ptr()) != 0u && static_cast<s8>(readU8(mgr, 0x40u)) >= 0) {
        const u32 idx = (candCount < 16u) ? candCount : 0u;
        candStart[idx] = curNode;
        candNext[idx] = *nextNodeLocal.ptr();
        candDir[idx] = cOne;
        ++candCount;
    }

    const u32 linksPtr = botw::abi::call<u32>(0x0314e9fcu, guestPtr(curNode));
    if (linksPtr != 0u) {
        for (u32 slot = linksPtr;; slot += 4u) {
            const u32 linkNode = readGlobalU32(slot);
            if (linkNode == 0u)
                break;
            const u32 railObj = botw::abi::call<u32>(0x0314e9f4u, guestPtr(linkNode));
            const u32 vtbl = readU32(mgr, 0x44u);
            if (botw::abi::call<u32>(readGlobalU32(vtbl + 0x4cu), mgr, guestPtr(railObj)) != 0u) {
                botw::GuestLocal<std::array<u8, 0x20>> tmpCursor;
                botw::abi::call<void>(0x033a5d50u, tmpCursor.ptr()->data());
                botw::abi::call<void>(0x033a6964u, tmpCursor.ptr()->data(), guestPtr(linkNode));
                botw::abi::call<void>(0x033a6dc4u, tmpCursor.ptr()->data(), prevNodeLocal.ptr(),
                                      nextNodeLocal.ptr());
                if (static_cast<u32>(*prevNodeLocal.ptr()) != 0u) {
                    if (static_cast<s32>(candCount) >= 16)
                        break;
                    const u32 idx = (candCount < 16u) ? candCount : 0u;
                    candStart[idx] = linkNode;
                    candNext[idx] = *prevNodeLocal.ptr();
                    candDir[idx] = cNegOne;
                    ++candCount;
                }
                if (static_cast<u32>(*nextNodeLocal.ptr()) != 0u) {
                    if (static_cast<s32>(candCount) >= 16)
                        break;
                    const u32 idx = (candCount < 16u) ? candCount : 0u;
                    candStart[idx] = linkNode;
                    candNext[idx] = *nextNodeLocal.ptr();
                    candDir[idx] = cOne;
                    ++candCount;
                }
            }
        }
    }

    f32 chosenDirF = cNegOne;
    u32 newNode = 0u;
    if (candCount == 0u) {
        writeU32(outFlags, 0u, readU32(outFlags, 0u) | 4u);
        const s32 pIdx = ppcFctiwz(readF32(cursor, 0x18u));
        if (pIdx == 0)
            chosenDirF = cOne;
        newNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(pIdx));
    } else {
        s32 bestIdx = -1;
        if (desiredDir != nullptr) {
            f32 bestDot = readGlobalF32(0x102b9ec0u);
            const f32 cZero = readGlobalF32(0x102b9cf8u);
            for (u32 i = 0u; i < candCount; ++i) {
                const u32 idx = (i < 16u) ? i : 0u;
                const u32 p0Addr = botw::abi::call<u32>(0x0314d6a0u, guestPtr(candStart[idx]));
                const u32 p1Addr = botw::abi::call<u32>(0x0314d6a0u, guestPtr(candNext[idx]));
                f32 dx = readGlobalF32(p1Addr + 0u) - readGlobalF32(p0Addr + 0u);
                f32 dy = cZero;
                f32 dz = readGlobalF32(p1Addr + 8u) - readGlobalF32(p0Addr + 8u);
                const f32 lenSq = std::fma(dx, dx, dz * dz);
                if (lenSq > cZero) {
                    const f32 inv = ppcInvSqrt(lenSq);
                    dx *= inv;
                    dy *= inv;
                    dz *= inv;
                }
                const f32 desX = readF32(desiredDir, 0u);
                const f32 desY = readF32(desiredDir, 4u);
                const f32 desZ = readF32(desiredDir, 8u);
                const f32 xyDot = addUnfusedMul(dx * desX, dy, desY);
                const f32 dot = std::fma(dz, desZ, xyDot);
                if (bestDot < dot) {
                    bestDot = dot;
                    bestIdx = static_cast<s32>(i);
                }
            }
            if (bestIdx < 0) {
                const u32 rnd =
                    botw::abi::call<u32>(0x030c499cu, guestPtr(readGlobalU32(0x1046c948u)));
                bestIdx =
                    static_cast<s32>((static_cast<u64>(rnd) * static_cast<u64>(candCount)) >> 32);
            }
        } else {
            const u32 rnd = botw::abi::call<u32>(0x030c499cu, guestPtr(readGlobalU32(0x1046c948u)));
            bestIdx = static_cast<s32>((static_cast<u64>(rnd) * static_cast<u64>(candCount)) >> 32);
        }

        const u32 pickIdx = (static_cast<u32>(bestIdx) < 16u) ? static_cast<u32>(bestIdx) : 0u;
        chosenDirF = candDir[pickIdx];
        botw::abi::call<void>(0x033a6ad0u, cursor, guestPtr(candStart[pickIdx]));
        const s32 pIdx = ppcFctiwz(readF32(cursor, 0x18u));
        newNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(pIdx));
    }

    if (newNode != 0u) {
        const u32 newRail = botw::abi::call<u32>(0x0314e9f4u, guestPtr(newNode));
        const u32 oldRail = botw::abi::call<u32>(0x0314e9f4u, guestPtr(curNode));
        if (newRail != oldRail)
            writeU32(outFlags, 0u, readU32(outFlags, 0u) | 8u);
    }

    return ppcFctiwz(chosenDirF);
#else
    (void)mgr;
    (void)cursor;
    (void)desiredDir;
    (void)outFlags;
    return curDir;
#endif
}

u32 initRailRoute_033a7ee8(u8* route, u8* namesBuf, u8* outErr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit033aba40;

    const u32 routeAddr = botw::host_to_guest(route);
    const s32 count = readS32(namesBuf, 0u);
    if (count < 2) {
        botw::GuestLocal<GuestSafeString> errStr;
        errStr.ptr()->cstr = 0x102b9f08u;
        errStr.ptr()->vtbl = 0x10263910u;
        botw::abi::call<void>(0x033a7c28u, outErr, errStr.ptr());
        vcallRouteReset(route);
        return 0u;
    }
    if (count >= 32) {
        vcallRouteReset(route);
        return 0u;
    }

    const u8 nullChar = readGlobalU8(0x10263a00u);
    for (s32 i = 0; i < count; ++i) {
        const u32 curCount = (i == 0) ? static_cast<u32>(count) : readU32(namesBuf, 0u);
        const u32 dstSlotAddr =
            routeAddr + 0x54u + ((static_cast<u32>(i) < 32u) ? static_cast<u32>(i) * 44u : 0u);
        const u32 srcSlotAddr = readU32(namesBuf, 4u) +
                                ((static_cast<u32>(i) < curCount) ? static_cast<u32>(i) * 8u : 0u);
        const u32 dstCstr = readGlobalU32(dstSlotAddr);
        vcallSafeStrTerm(guestPtr(srcSlotAddr));
        const u32 srcCstr = readGlobalU32(srcSlotAddr);
        if (dstCstr != srcCstr) {
            vcallSafeStrTerm(guestPtr(srcSlotAddr));
            s32 len = calcSafeStringLength(readGlobalU32(srcSlotAddr), nullChar);
            const s32 bufSize = readGlobalS32(dstSlotAddr + 8u);
            if (len >= bufSize)
                len = bufSize - 1;
            botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstCstr), guestPtr(srcCstr),
                                  static_cast<u32>(len), 0u);
            *guestPtr(dstCstr + static_cast<u32>(len)) = nullChar;
        }
    }

    for (s32 i = 0; i < count - 1; ++i) {
        const u32 idx = (static_cast<u32>(i) < 31u) ? static_cast<u32>(i) : 0u;
        *ptrAt(route, 0x5d4u + idx) = 0u;
        *ptrAt(route, 0x5f3u + idx) = 0u;
    }

    *ptrAt(route, 0x51u) = static_cast<u8>(count);
    s32 limit = static_cast<s32>(static_cast<s8>(count));
    botw::GuestLocal<botw::be<s32>> dirLocal;
    *dirLocal.ptr() = 0;
    u8 prevFlag = 0u;
    u32 prevNode = 0u;

    const auto getSlotAddr = [&](u32 idx) -> u32 {
        return routeAddr + 0x54u + ((idx < 32u) ? idx * 44u : 0u);
    };

    const auto fail128 = [&](u32 slotAddr, u32 fmtAddr) -> u32 {
        botw::GuestLocal<GuestFixedSafeString<128>> errBuf;
        errBuf.ptr()->cstr = botw::host_to_guest(errBuf.ptr()->buf.data());
        errBuf.ptr()->vtbl = 0x10263950u;
        errBuf.ptr()->bufSize = 128;
        botw::abi::call<void>(0x030b0fbcu, errBuf.ptr());
        *guestPtr(errBuf.ptr()->cstr) = nullChar;
        errBuf.ptr()->vtbl = 0x102b9e68u;
        vcallSafeStrTerm(guestPtr(slotAddr));
        botw::abi::call<void>(0x030b0e10u, errBuf.ptr(), guestPtr(fmtAddr),
                              guestPtr(readGlobalU32(slotAddr)));
        botw::abi::call<void>(0x033a7c28u, outErr, errBuf.ptr());
        vcallRouteReset(route);
        return 0u;
    };

    for (s32 i = 0; i < limit; ++i) {
        const u32 slotAddr = getSlotAddr(static_cast<u32>(i));
        const u32 curNode = botw::abi::call<u32>(0x037c6890u, guestPtr(readGlobalU32(0x1047c318u)),
                                                 guestPtr(slotAddr));
        if (curNode == 0u)
            return fail128(slotAddr, 0x102b9edcu);

        const u32 rail = botw::abi::call<u32>(0x0314e9f4u, guestPtr(curNode));
        if (botw::abi::call<u32>(0x0314eea0u, guestPtr(rail)) == 0u)
            return fail128(slotAddr, 0x102b9f70u);

        botw::abi::call<void>(0x033a6a50u, guestPtr(curNode));

        if (prevNode != 0u) {
            if (prevNode == curNode) {
                botw::GuestLocal<GuestFixedSafeString<256>> errBuf;
                errBuf.ptr()->cstr = botw::host_to_guest(errBuf.ptr()->buf.data());
                errBuf.ptr()->vtbl = 0x10263950u;
                errBuf.ptr()->bufSize = 256;
                botw::abi::call<void>(0x030b0fbcu, errBuf.ptr());
                *guestPtr(errBuf.ptr()->cstr) = nullChar;
                errBuf.ptr()->vtbl = 0x102b9e00u;
                vcallSafeStrTerm(guestPtr(slotAddr));
                botw::abi::call<void>(0x030b0e10u, errBuf.ptr(), guestPtr(0x102b9fb8u),
                                      guestPtr(readGlobalU32(slotAddr)));
                botw::abi::call<void>(0x033a7c28u, outErr, errBuf.ptr());
                vcallRouteReset(route);
                return 0u;
            }

            botw::GuestLocal<u8> branchFlag;
            *branchFlag.ptr() = 0u;
            s32 chosenDir = *dirLocal.ptr();
            bool foundPath = false;
            if (i == 1) {
                if (botw::abi::call<u32>(0x033a7cc0u, route, guestPtr(prevNode), guestPtr(curNode),
                                         1, dirLocal.ptr(), 1u, branchFlag.ptr()) != 0u) {
                    chosenDir = 1;
                    foundPath = true;
                } else if (botw::abi::call<u32>(0x033a7cc0u, route, guestPtr(prevNode),
                                                guestPtr(curNode), -1, dirLocal.ptr(), 1u,
                                                branchFlag.ptr()) != 0u) {
                    chosenDir = -1;
                    foundPath = true;
                }
            } else {
                if (botw::abi::call<u32>(0x033a7cc0u, route, guestPtr(prevNode), guestPtr(curNode),
                                         chosenDir, dirLocal.ptr(), 1u, branchFlag.ptr()) != 0u) {
                    foundPath = true;
                } else {
                    chosenDir = -chosenDir;
                    if (botw::abi::call<u32>(0x033a7cc0u, route, guestPtr(prevNode),
                                             guestPtr(curNode), chosenDir, dirLocal.ptr(), 1u,
                                             branchFlag.ptr()) != 0u) {
                        foundPath = true;
                    }
                }
            }

            if (!foundPath) {
                botw::GuestLocal<GuestFixedSafeString<256>> errBuf;
                errBuf.ptr()->cstr = botw::host_to_guest(errBuf.ptr()->buf.data());
                errBuf.ptr()->vtbl = 0x10263950u;
                errBuf.ptr()->bufSize = 256;
                botw::abi::call<void>(0x030b0fbcu, errBuf.ptr());
                *guestPtr(errBuf.ptr()->cstr) = nullChar;
                errBuf.ptr()->vtbl = 0x102b9e00u;

                const u32 prevSlot = getSlotAddr(static_cast<u32>(i - 1));
                vcallSafeStrTerm(guestPtr(prevSlot));
                const u32 prevNameCstr = readGlobalU32(prevSlot);

                vcallSafeStrTerm(guestPtr(slotAddr));
                const u32 curNameCstr = readGlobalU32(slotAddr);

                const f64 p0x = static_cast<f64>(
                    readGlobalF32(botw::abi::call<u32>(0x0314d6a0u, guestPtr(prevNode)) + 0u));
                const f64 p0y = static_cast<f64>(
                    readGlobalF32(botw::abi::call<u32>(0x0314d6a0u, guestPtr(prevNode)) + 4u));
                const f64 p0z = static_cast<f64>(
                    readGlobalF32(botw::abi::call<u32>(0x0314d6a0u, guestPtr(prevNode)) + 8u));
                const f64 p1x = static_cast<f64>(
                    readGlobalF32(botw::abi::call<u32>(0x0314d6a0u, guestPtr(curNode)) + 0u));
                const f64 p1y = static_cast<f64>(
                    readGlobalF32(botw::abi::call<u32>(0x0314d6a0u, guestPtr(curNode)) + 4u));
                const f64 p1z = static_cast<f64>(
                    readGlobalF32(botw::abi::call<u32>(0x0314d6a0u, guestPtr(curNode)) + 8u));

                botw::abi::call<void>(0x030b0e10u, errBuf.ptr(), guestPtr(0x102b9ffcu),
                                      guestPtr(prevNameCstr), guestPtr(curNameCstr), p0x, p0y, p0z,
                                      p1x, p1y, p1z);
                botw::abi::call<void>(0x033a7c28u, outErr, errBuf.ptr());
                vcallRouteReset(route);
                return 0u;
            }

            if (*branchFlag.ptr() == 0u) {
                const u32 edgeIdx = (static_cast<u32>(i - 1) < 31u) ? static_cast<u32>(i - 1) : 0u;
                *ptrAt(route, 0x5d4u + edgeIdx) = static_cast<u8>(chosenDir);
                *ptrAt(route, 0x5f3u + edgeIdx) =
                    static_cast<u8>(-static_cast<s32>(*dirLocal.ptr()));
                prevFlag = *branchFlag.ptr();
            } else {
                if (prevFlag != 0u) {
                    botw::GuestLocal<GuestFixedSafeString<256>> errBuf;
                    errBuf.ptr()->cstr = botw::host_to_guest(errBuf.ptr()->buf.data());
                    errBuf.ptr()->vtbl = 0x10263950u;
                    errBuf.ptr()->bufSize = 256;
                    botw::abi::call<void>(0x030b0fbcu, errBuf.ptr());
                    *guestPtr(errBuf.ptr()->cstr) = nullChar;
                    errBuf.ptr()->vtbl = 0x102b9e00u;

                    const u32 slotM2 = getSlotAddr(static_cast<u32>(i - 2));
                    const u32 slotM1 = getSlotAddr(static_cast<u32>(i - 1));
                    vcallSafeStrTerm(guestPtr(slotM2));
                    const u32 nameM2 = readGlobalU32(slotM2);
                    vcallSafeStrTerm(guestPtr(slotM1));
                    const u32 nameM1 = readGlobalU32(slotM1);
                    vcallSafeStrTerm(guestPtr(slotAddr));
                    const u32 nameCur = readGlobalU32(slotAddr);
                    vcallSafeStrTerm(guestPtr(slotM1));
                    const u32 nameM1Again = readGlobalU32(slotM1);

                    botw::abi::call<void>(0x030b0e10u, errBuf.ptr(), guestPtr(0x102ba04cu),
                                          guestPtr(nameM2), guestPtr(nameM1), guestPtr(nameCur),
                                          guestPtr(nameM1Again));
                    botw::abi::call<void>(0x033a7c28u, outErr, errBuf.ptr());
                    vcallRouteReset(route);
                    return 0u;
                }
                const u32 edgeIdx = (static_cast<u32>(i - 1) < 31u) ? static_cast<u32>(i - 1) : 0u;
                *ptrAt(route, 0x5d4u + edgeIdx) = 0u;
                *ptrAt(route, 0x5f3u + edgeIdx) = 0u;
                prevFlag = *branchFlag.ptr();
            }
        }

        prevNode = curNode;
        limit = static_cast<s32>(static_cast<s8>(readU8(route, 0x51u)));
    }

    return 1u;
#else
    (void)route;
    (void)namesBuf;
    (void)outErr;
    return 0u;
#endif
}

s32 advanceRailRoute_033a900c(u8* route, u8* cursor, s32 moveDir, u8* curIdxPtr, u8* routeDirPtr,
                              u8* outFlags) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit033aba40;

    const u32 routeAddr = botw::host_to_guest(route);
    const f32 curParam = readF32(cursor, 0x18u);
    const s32 curParamIdx = ppcFctiwz(curParam);
    if (curParam != s32ToF32ViaMagic(curParamIdx, readGlobalF64(0x102b9ea0u)))
        return moveDir;

    const u32 curNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(curParamIdx));
    if (curNode == 0u)
        return moveDir;

    const u32 targetIdx =
        botw::abi::call<u32>(0x033a8d04u, route, static_cast<s32>(static_cast<s8>(*curIdxPtr)),
                             static_cast<s32>(static_cast<s8>(*routeDirPtr)));
    bool matchedTarget = false;
    if (botw::abi::call<u32>(0x0314ed34u, guestPtr(curNode)) != 0u) {
        const u32 slotAddr = routeAddr + 0x54u + ((targetIdx < 32u) ? targetIdx * 44u : 0u);
        const u32 nodeName = botw::abi::call<u32>(0x0314ed34u, guestPtr(curNode));
        matchedTarget =
            safeStringEqualsCstr(guestPtr(slotAddr), nodeName, readGlobalU8(0x10263a00u));
    }

    u32 newNode = 0u;
    bool handled = false;
    if (matchedTarget) {
        *curIdxPtr = static_cast<u8>(targetIdx);
        writeU32(outFlags, 0u, readU32(outFlags, 0u) | 0x10u);
        const s32 newIdxVal = static_cast<s32>(static_cast<s8>(*curIdxPtr));
        if (newIdxVal == 0 ||
            newIdxVal == static_cast<s32>(static_cast<s8>(readU8(route, 0x51u))) - 1) {
            *routeDirPtr = static_cast<u8>(-static_cast<s8>(*routeDirPtr));
            moveDir = -moveDir;
            writeU32(outFlags, 0u, readU32(outFlags, 0u) | 0x24u);
            botw::abi::call<void>(0x033a6ad0u, cursor, guestPtr(curNode));
            const s32 pIdx = ppcFctiwz(readF32(cursor, 0x18u));
            newNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(pIdx));
            handled = true;
        } else {
            const u32 nextTargetIdx = botw::abi::call<u32>(
                0x033a8d04u, route, newIdxVal, static_cast<s32>(static_cast<s8>(*routeDirPtr)));
            const u32 linksPtr = botw::abi::call<u32>(0x0314e9fcu, guestPtr(curNode));
            if (linksPtr != 0u) {
                const u8 nullChar = readGlobalU8(0x10263a00u);
                for (u32 slot = linksPtr;; slot += 4u) {
                    const u32 linkNode = readGlobalU32(slot);
                    if (linkNode == 0u)
                        break;
                    bool matchLink = false;
                    if (botw::abi::call<u32>(0x0314ed34u, guestPtr(linkNode)) != 0u) {
                        const u32 linkRail = botw::abi::call<u32>(0x0314e9f4u, guestPtr(linkNode));
                        if (botw::abi::call<u32>(0x0314eea0u, guestPtr(linkRail)) != 0u) {
                            const u32 nameSlot = routeAddr + 0x54u +
                                                 ((nextTargetIdx < 32u) ? nextTargetIdx * 44u : 0u);
                            const u32 linkName =
                                botw::abi::call<u32>(0x0314ed34u, guestPtr(linkNode));
                            matchLink =
                                safeStringEqualsCstr(guestPtr(nameSlot), linkName, nullChar);
                        }
                    }
                    if (matchLink) {
                        moveDir =
                            botw::abi::call<s32>(0x033a8cbcu, route, nextTargetIdx,
                                                 static_cast<s32>(static_cast<s8>(*routeDirPtr)));
                        botw::abi::call<void>(0x033a6f98u, guestPtr(linkNode));
                        if (moveDir == 0)
                            moveDir = 1;
                        *curIdxPtr = static_cast<u8>(nextTargetIdx);
                        botw::abi::call<void>(0x033a6ad0u, cursor, guestPtr(linkNode));
                        const s32 pIdx = ppcFctiwz(readF32(cursor, 0x18u));
                        newNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(pIdx));
                        handled = true;
                        break;
                    }
                }
            }
        }
    }

    if (!handled) {
        const u32 linksPtr = botw::abi::call<u32>(0x0314e9fcu, guestPtr(curNode));
        bool allowFollow = false;
        if (linksPtr != 0u) {
            if (botw::abi::call<u32>(0x0314ed34u, guestPtr(curNode)) == 0u) {
                allowFollow = true;
            } else {
                const u32 n0 = botw::abi::call<u32>(0x0314ed34u, guestPtr(curNode));
                if (!safeStringEqualsCstr(ptrAt(route, 0x54u), n0, readGlobalU8(0x10263a00u))) {
                    const u32 lastIdx = static_cast<u32>(
                        static_cast<s32>(static_cast<s8>(readU8(route, 0x51u))) - 1);
                    const u32 lastSlot = routeAddr + 0x54u + ((lastIdx < 32u) ? lastIdx * 44u : 0u);
                    const u32 n1 = botw::abi::call<u32>(0x0314ed34u, guestPtr(curNode));
                    if (!safeStringEqualsCstr(guestPtr(lastSlot), n1, readGlobalU8(0x10263a00u)))
                        allowFollow = true;
                }
            }
        }

        if (allowFollow) {
            u32 uniqueLink = 0u;
            bool tooMany = false;
            for (u32 slot = linksPtr;; slot += 4u) {
                const u32 linkNode = readGlobalU32(slot);
                if (linkNode == 0u)
                    break;
                const u32 linkRail = botw::abi::call<u32>(0x0314e9f4u, guestPtr(linkNode));
                if (botw::abi::call<u32>(0x0314eea0u, guestPtr(linkRail)) != 0u) {
                    if (uniqueLink != 0u) {
                        tooMany = true;
                        break;
                    }
                    uniqueLink = linkNode;
                }
            }
            if (!tooMany && uniqueLink != 0u) {
                botw::GuestLocal<botw::be<s32>> dummyDir;
                botw::GuestLocal<u8> dummyFlag;
                if (botw::abi::call<u32>(0x033a7cc0u, route, guestPtr(curNode),
                                         guestPtr(uniqueLink), moveDir, dummyDir.ptr(), 0u,
                                         dummyFlag.ptr()) != 0u) {
                    moveDir = botw::abi::call<s32>(0x033a6f98u, guestPtr(uniqueLink));
                    if (moveDir == 0)
                        moveDir = 1;
                    botw::abi::call<void>(0x033a6ad0u, cursor, guestPtr(uniqueLink));
                    const s32 pIdx = ppcFctiwz(readF32(cursor, 0x18u));
                    newNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(pIdx));
                    handled = true;
                }
            }
        }

        if (!handled) {
            botw::GuestLocal<botw::be<u32>> prevNodeLocal;
            botw::GuestLocal<botw::be<u32>> nextNodeLocal;
            botw::abi::call<void>(0x033a6dc4u, cursor, prevNodeLocal.ptr(), nextNodeLocal.ptr());
            const u32 aheadNode = (moveDir < 0) ? static_cast<u32>(*prevNodeLocal.ptr())
                                                : static_cast<u32>(*nextNodeLocal.ptr());
            if (aheadNode == 0u) {
                writeU32(outFlags, 0u, readU32(outFlags, 0u) | 4u);
                moveDir = -moveDir;
            }
            botw::abi::call<void>(0x033a6ad0u, cursor, guestPtr(curNode));
            const s32 pIdx = ppcFctiwz(readF32(cursor, 0x18u));
            newNode = botw::abi::call<u32>(0x033a6c34u, cursor, static_cast<u32>(pIdx));
        }
    }

    if (newNode != 0u) {
        const u32 newRail = botw::abi::call<u32>(0x0314e9f4u, guestPtr(newNode));
        const u32 oldRail = botw::abi::call<u32>(0x0314e9f4u, guestPtr(curNode));
        if (newRail != oldRail)
            writeU32(outFlags, 0u, readU32(outFlags, 0u) | 8u);
    }

    return ppcFctiwz(s32ToF32ViaMagic(moveDir, readGlobalF64(0x102b9ea0u)));
#else
    (void)route;
    (void)cursor;
    (void)curIdxPtr;
    (void)routeDirPtr;
    (void)outFlags;
    return moveDir;
#endif
}

s32 chooseBranchDirection_033a9a64(u8* mgr, u8* curNode, u8* nodeA, u8* nodeB, u8* desiredDir) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit033aba40;

    const u32 posAAddr = botw::abi::call<u32>(0x0314d6a0u, nodeA);
    f32 posAx = readGlobalF32(posAAddr + 0u);
    f32 posAy = readGlobalF32(posAAddr + 4u);
    f32 posAz = readGlobalF32(posAAddr + 8u);

    const u32 posBAddr = botw::abi::call<u32>(0x0314d6a0u, nodeB);
    f32 posBx = readGlobalF32(posBAddr + 0u);
    f32 posBy = readGlobalF32(posBAddr + 4u);
    f32 posBz = readGlobalF32(posBAddr + 8u);

    const u32 curPos1 = botw::abi::call<u32>(0x0314d6a0u, curNode);
    const f32 dzA = readGlobalF32(curPos1 + 8u) - posAz;
    const f32 dxA = readGlobalF32(curPos1 + 0u) - posAx;
    const f32 cEps = readGlobalF32(0x102ba0a4u);
    if (std::fma(dxA, dxA, dzA * dzA) < cEps) {
        const u32 railA = botw::abi::call<u32>(0x0314e9f4u, nodeA);
        if (botw::abi::call<s32>(0x0314dae8u, guestPtr(railA)) >= 2) {
            u32 altNodeA = 0u;
            if (botw::abi::call<u32>(0x0314daf0u, guestPtr(railA), 0u) ==
                botw::host_to_guest(nodeA)) {
                altNodeA = botw::abi::call<u32>(0x0314daf0u, guestPtr(railA), 1u);
            } else {
                const s32 cnt = botw::abi::call<s32>(0x0314dae8u, guestPtr(railA));
                altNodeA =
                    botw::abi::call<u32>(0x0314daf0u, guestPtr(railA), static_cast<u32>(cnt - 2));
            }
            const u32 altPosA = botw::abi::call<u32>(0x0314d6a0u, guestPtr(altNodeA));
            posAx = readGlobalF32(altPosA + 0u);
            posAy = readGlobalF32(altPosA + 4u);
            posAz = readGlobalF32(altPosA + 8u);
        }
    }

    const u32 curPos2 = botw::abi::call<u32>(0x0314d6a0u, curNode);
    const f32 dzB = readGlobalF32(curPos2 + 8u) - posBz;
    const f32 dxB = readGlobalF32(curPos2 + 0u) - posBx;
    if (std::fma(dxB, dxB, dzB * dzB) < cEps) {
        const u32 railB = botw::abi::call<u32>(0x0314e9f4u, nodeB);
        if (botw::abi::call<s32>(0x0314dae8u, guestPtr(railB)) >= 2) {
            u32 altNodeB = 0u;
            if (botw::abi::call<u32>(0x0314daf0u, guestPtr(railB), 0u) ==
                botw::host_to_guest(nodeB)) {
                altNodeB = botw::abi::call<u32>(0x0314daf0u, guestPtr(railB), 1u);
            } else {
                const s32 cnt = botw::abi::call<s32>(0x0314dae8u, guestPtr(railB));
                altNodeB =
                    botw::abi::call<u32>(0x0314daf0u, guestPtr(railB), static_cast<u32>(cnt - 2));
            }
            const u32 altPosB = botw::abi::call<u32>(0x0314d6a0u, guestPtr(altNodeB));
            posBx = readGlobalF32(altPosB + 0u);
            posBy = readGlobalF32(altPosB + 4u);
            posBz = readGlobalF32(altPosB + 8u);
        }
    }

    const u32 curPos3 = botw::abi::call<u32>(0x0314d6a0u, curNode);
    f32 dirAx = posAx - readGlobalF32(curPos3 + 0u);
    f32 dirAz = posAz - readGlobalF32(curPos3 + 8u);
    (void)posAy;
    (void)posBy;

    const u32 curPos4 = botw::abi::call<u32>(0x0314d6a0u, curNode);
    f32 dirBx = posBx - readGlobalF32(curPos4 + 0u);
    f32 dirBz = posBz - readGlobalF32(curPos4 + 8u);

    const f32 cZero = readGlobalF32(0x102b9cf8u);
    f32 dirAy = cZero;
    f32 dirBy = cZero;

    const f32 lenSqA = std::fma(dirAx, dirAx, dirAz * dirAz);
    if (lenSqA > cZero) {
        const f32 inv = ppcInvSqrt(lenSqA);
        dirAx *= inv;
        dirAy *= inv;
        dirAz *= inv;
    }

    const f32 lenSqB = std::fma(dirBx, dirBx, dirBz * dirBz);
    if (lenSqB > cZero) {
        const f32 inv = ppcInvSqrt(lenSqB);
        dirBx *= inv;
        dirBy *= inv;
        dirBz *= inv;
    }

    const f32 desX = readF32(desiredDir, 0u);
    const f32 desY = readF32(desiredDir, 4u);
    const f32 desZ = readF32(desiredDir, 8u);
    const f32 dotA = std::fma(dirAz, desZ, addUnfusedMul(dirAx * desX, dirAy, desY));
    const f32 dotB = std::fma(dirBz, desZ, addUnfusedMul(dirBx * desX, dirBy, desY));

    u8* chosenNode = (dotA > dotB) ? nodeA : nodeB;
    botw::GuestLocal<botw::be<s32>> dummyDir;
    botw::GuestLocal<u8> dummyFlag;
    if (botw::abi::call<u32>(0x033a7cc0u, mgr, curNode, chosenNode, 1, dummyDir.ptr(), 1u,
                             dummyFlag.ptr()) != 0u) {
        return 1;
    }
    return -1;
#else
    (void)mgr;
    (void)curNode;
    (void)nodeA;
    (void)nodeB;
    (void)desiredDir;
    return -1;
#endif
}

BOTW_EXPORT(0x033a7408, &selectNextRailDirection_033a7408);
BOTW_EXPORT(0x033a7ee8, &initRailRoute_033a7ee8);
BOTW_EXPORT(0x033a900c, &advanceRailRoute_033a900c);
BOTW_EXPORT(0x033a9a64, &chooseBranchDirection_033a9a64);

} // namespace ksys
