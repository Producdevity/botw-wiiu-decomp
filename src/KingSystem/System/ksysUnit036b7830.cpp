#include <array>
#include <bit>
#include <cmath>
#include <limits>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit036b7830 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

struct GuestPendingOut {
    botw::be<u32> ptr;
    u8 flag;
    std::array<u8, 3> pad;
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

u16 readGlobalU16(u32 addr) { return *reinterpret_cast<botw::be<u16>*>(guestPtr(addr)); }

void writeGlobalU16(u32 addr, u16 value) {
    *reinterpret_cast<botw::be<u16>*>(guestPtr(addr)) = value;
}

u32 readGlobalU32(u32 addr) { return *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)); }

void writeGlobalU32(u32 addr, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)) = value;
}

s32 readGlobalS32(u32 addr) { return *reinterpret_cast<botw::be<s32>*>(guestPtr(addr)); }

s64 readGlobalS64(u32 addr) { return *reinterpret_cast<botw::be<s64>*>(guestPtr(addr)); }

void writeGlobalU64(u32 addr, u64 value) {
    *reinterpret_cast<botw::be<u64>*>(guestPtr(addr)) = value;
}

f32 readGlobalF32(u32 addr) { return *reinterpret_cast<botw::be<f32>*>(guestPtr(addr)); }

void writeGlobalF32(u32 addr, f32 value) {
    *reinterpret_cast<botw::be<f32>*>(guestPtr(addr)) = value;
}

f64 readGlobalF64(u32 addr) { return *reinterpret_cast<botw::be<f64>*>(guestPtr(addr)); }

void vcallSafeStrTerm(u8* strObj) {
    const u32 vtbl = readU32(strObj, 4u);
    const u32 fnAddr = readGlobalU32(vtbl + 0x1cu);
    botw::abi::call<void>(fnAddr, strObj);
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

bool safeStringContains(u8* haystackObj, u32 needleCstrAddr, u8 nullChar) {
    botw::GuestLocal<GuestSafeString> needleObj;
    needleObj.ptr()->cstr = needleCstrAddr;
    needleObj.ptr()->vtbl = 0x10263910u;

    vcallSafeStrTerm(haystackObj);
    const s32 hayLen = calcSafeStringLength(readU32(haystackObj, 0u), nullChar);

    vcallSafeStrTerm(reinterpret_cast<u8*>(needleObj.ptr()));
    const s32 needleLen = calcSafeStringLength(needleObj.ptr()->cstr, nullChar);

    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0)
        return false;

    const u32 safeStrTermFn = readGlobalU32(0x10263910u + 0x1cu);
    botw::GuestLocal<GuestSafeString> subObj;
    for (s32 idx = 0; idx <= maxStart; ++idx) {
        subObj.ptr()->cstr = readU32(haystackObj, 0u) + static_cast<u32>(idx);
        subObj.ptr()->vtbl = 0x10263910u;
        botw::abi::call<void>(safeStrTermFn, subObj.ptr());
        vcallSafeStrTerm(reinterpret_cast<u8*>(subObj.ptr()));
        const u32 subCstr = subObj.ptr()->cstr;
        vcallSafeStrTerm(reinterpret_cast<u8*>(needleObj.ptr()));
        const u32 needleCstr = needleObj.ptr()->cstr;

        if (subCstr == needleCstr || needleLen <= 0)
            return true;

        s32 rem = needleLen;
        u32 p1 = subCstr;
        u32 p2 = needleCstr;
        u8 c1 = readGlobalU8(p1);
        u8 c2 = readGlobalU8(p2);
        if (c1 == c2) {
            while (true) {
                if (c1 == nullChar)
                    return true;
                --rem;
                if (rem == 0)
                    return true;
                ++p1;
                ++p2;
                c1 = readGlobalU8(p1);
                c2 = readGlobalU8(p2);
                if (c1 != c2)
                    break;
            }
        }
    }
    return false;
}

s32 safeStringRfindIndex(u8* haystackObj, u32 needleCstrAddr, u8 nullChar) {
    botw::GuestLocal<GuestSafeString> needleObj;
    needleObj.ptr()->cstr = needleCstrAddr;
    needleObj.ptr()->vtbl = 0x10263910u;

    vcallSafeStrTerm(haystackObj);
    const s32 hayLen = calcSafeStringLength(readU32(haystackObj, 0u), nullChar);

    vcallSafeStrTerm(reinterpret_cast<u8*>(needleObj.ptr()));
    const s32 needleLen = calcSafeStringLength(needleObj.ptr()->cstr, nullChar);

    const s32 startPos = hayLen - needleLen;
    if (startPos < 0)
        return -1;

    const u32 safeStrTermFn = readGlobalU32(0x10263910u + 0x1cu);
    botw::GuestLocal<GuestSafeString> subObj;
    for (s32 pos = startPos; pos >= 0; --pos) {
        subObj.ptr()->cstr = readU32(haystackObj, 0u) + static_cast<u32>(pos);
        subObj.ptr()->vtbl = 0x10263910u;
        botw::abi::call<void>(safeStrTermFn, subObj.ptr());
        vcallSafeStrTerm(reinterpret_cast<u8*>(subObj.ptr()));
        const u32 subCstr = subObj.ptr()->cstr;
        vcallSafeStrTerm(reinterpret_cast<u8*>(needleObj.ptr()));
        const u32 needleCstr = needleObj.ptr()->cstr;

        if (subCstr == needleCstr || needleLen <= 0)
            return pos;

        s32 rem = needleLen;
        u32 p1 = subCstr;
        u32 p2 = needleCstr;
        u8 c1 = readGlobalU8(p1);
        u8 c2 = readGlobalU8(p2);
        if (c1 == c2) {
            while (true) {
                if (c1 == nullChar)
                    return pos;
                --rem;
                if (rem == 0)
                    return pos;
                ++p1;
                ++p2;
                c1 = readGlobalU8(p1);
                c2 = readGlobalU8(p2);
                if (c1 != c2)
                    break;
            }
        }
    }
    return -1;
}

void flushUniformBlock(u32 uboAddr) {
    const u32 curIdx = readGlobalU8(uboAddr + 0x21u);
    const u32 curStride = readGlobalU16(uboAddr + 0x24u);
    const u32 curBlockSize = readGlobalU32(uboAddr + 0x0cu);
    botw::GuestLocal<std::array<botw::be<u32>, 3>> range;
    (*range.ptr())[0] = readGlobalU32(uboAddr + 0x14u);
    (*range.ptr())[1] = curBlockSize * (curIdx * curStride) + readGlobalU32(uboAddr + 0x18u);
    (*range.ptr())[2] = readGlobalU32(uboAddr + 0x1cu);
    botw::abi::call<void>(0x03a4d724u, range.ptr(), readGlobalU32(uboAddr + 8u));
}

f32 u32ToF32ViaMagic(u32 val, f64 magic) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(val);
    return static_cast<f32>(std::bit_cast<f64>(bits) - magic);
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

void queryXmlAttr(u32 nodeAddr, GuestSafeString* outStr, u32 keyCstrAddr) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr.ptr()->cstr = keyCstrAddr;
    keyStr.ptr()->vtbl = 0x10263910u;
    botw::abi::call<void>(0x030d5278u, guestPtr(nodeAddr), outStr, keyStr.ptr());
}

void markSlotUrgentFlags(u32 itemAddr) {
    const u32 slot1 = botw::abi::call<u32>(0x03693c9cu, guestPtr(itemAddr));
    writeGlobalU32(slot1, readGlobalU32(slot1) | 0x10u);
    const u32 slot2 = botw::abi::call<u32>(0x03693c9cu, guestPtr(itemAddr));
    writeGlobalU32(slot2, readGlobalU32(slot2) | 0x20u);
    const u32 slot3 = botw::abi::call<u32>(0x03693c9cu, guestPtr(itemAddr));
    writeGlobalU32(slot3, readGlobalU32(slot3) | 0x01u);
}

} // namespace detail_ksysUnit036b7830
#endif

void updateTerrainUniformBlock_036ab434(u8* scene, u32 viewIdx, u32 updateBoth) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036b7830;

    u32 entryAddr = readU32(scene, 0xbcu);
    if (viewIdx < readU32(scene, 0xb8u))
        entryAddr += viewIdx * 0x38u;

    const u32 ctrlAddr = readGlobalU32(entryAddr);
    const f64 cMagicU32 = readGlobalF64(0x10305178u);
    const f32 size0 =
        u32ToF32ViaMagic(static_cast<u32>(readGlobalU16(ctrlAddr + 0x22u)) - 1u, cMagicU32);
    const f32 size1 =
        u32ToF32ViaMagic(static_cast<u32>(readGlobalU16(ctrlAddr + 0x48eu)) - 1u, cMagicU32);
    const f32 size2 =
        u32ToF32ViaMagic(static_cast<u32>(readGlobalU16(ctrlAddr + 0x8fau)) - 1u, cMagicU32);
    const f32 worldScale = readF32(scene, 0x1cu);

    std::array<f32, 2> extraSizes{};
    for (u32 i = 0u; i < 2u; ++i) {
        const f64 magic = readGlobalF64(0x10305178u);
        const u32 off = 0xd44u + i * 0x46cu + 0x22u;
        extraSizes[i] =
            u32ToF32ViaMagic(static_cast<u32>(readGlobalU16(ctrlAddr + off)) - 1u, magic);
    }

    botw::GuestLocal<std::array<botw::be<f32>, 512>> matBuf;
    botw::GuestLocal<std::array<botw::be<f32>, 8>> extraClipBuf;
    botw::abi::call<void>(0x0420cbd8u, matBuf.ptr(), 128u, 16u, 0x036b798cu);
    botw::abi::call<void>(0x0420cbd8u, extraClipBuf.ptr(), 2u, 16u, 0x036b798cu);

    const f32 cOne = readGlobalF32(0x1030514cu);
    const u32 sysMgr = readGlobalU32(0x1047bf14u);
    botw::GuestLocal<std::array<botw::be<f32>, 4>> vec0;
    (*vec0.ptr())[0] = worldScale;
    (*vec0.ptr())[1] = readGlobalF32(sysMgr + 0x310u);
    (*vec0.ptr())[2] = cOne / worldScale;
    (*vec0.ptr())[3] = cOne / readGlobalF32(sysMgr + 0x310u);

    const f32 cHalf = readGlobalF32(0x1030516cu);
    for (u32 i = 0u; i < 2u; ++i) {
        const f32 s = extraSizes[i];
        const f32 invS = cOne / s;
        (*extraClipBuf.ptr())[i * 4u + 0u] = s;
        (*extraClipBuf.ptr())[i * 4u + 1u] = invS;
        (*extraClipBuf.ptr())[i * 4u + 2u] = cOne - invS;
        (*extraClipBuf.ptr())[i * 4u + 3u] = cHalf / s;
    }

    const f64 tanVal =
        botw::abi::call<f64>(0x04210340u, static_cast<f64>(readGlobalF32(0x10305184u)));
    botw::GuestLocal<std::array<botw::be<f32>, 4>> vec5;
    botw::abi::call<void>(0x036ab204u, scene, vec5.ptr(), tanVal);

    const f32 cZero = readGlobalF32(0x10305154u);
    const u32 matCount = readGlobalU32(
        readGlobalU32(readGlobalU32(readGlobalU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu) + 0x618u);
    if (matCount != 0u) {
        const f32 cScale = readGlobalF32(0x10305188u);
        const f32 cClamp = readGlobalF32(0x1030518cu);
        for (u32 i = 0u; i < matCount; ++i) {
            const u32 srcOff = 0xc0u + i * 24u;
            (*matBuf.ptr())[i * 4u + 0u] = readF32(scene, srcOff + 4u);
            (*matBuf.ptr())[i * 4u + 1u] = readF32(scene, srcOff + 8u);
            (*matBuf.ptr())[i * 4u + 2u] =
                u32ToF32ViaMagic(readU32(scene, srcOff + 0u), readGlobalF64(0x10305178u));
            const f32 scaled = readF32(scene, srcOff + 16u) * cScale;
            s32 truncVal = ppcFctiwz(scaled);
            const f32 truncF = s32ToF32ViaMagic(truncVal, readGlobalF64(0x10305190u));
            if (truncF != scaled && scaled < cZero)
                --truncVal;
            const f32 flooredF = s32ToF32ViaMagic(truncVal, readGlobalF64(0x10305190u));
            const f32 v3 = readF32(scene, srcOff + 12u);
            const f32 clamped = ((cClamp - v3) >= 0.0f) ? v3 : cClamp;
            (*matBuf.ptr())[i * 4u + 3u] = flooredF + clamped;
        }
    }

    const u32 uboAddr = entryAddr + 8u;
    const u32 reps = (updateBoth != 0u) ? 2u : 1u;
    const f32 inv0 = cOne / size0;
    const f32 inv1 = cOne / size1;
    const f32 inv2 = cOne / size2;
    const f32 oneMinus0 = cOne - inv0;
    const f32 oneMinus1 = cOne - inv1;
    const f32 oneMinus2 = cOne - inv2;
    const f32 half0 = cHalf / size0;
    const f32 half1 = cHalf / size1;
    const f32 half2 = cHalf / size2;

    botw::GuestLocal<std::array<botw::be<f32>, 4>> tmpVec;
    for (u32 rep = 0u; rep < reps; ++rep) {
        if (updateBoth != 0u) {
            const u32 stride = readGlobalU16(uboAddr + 0x24u);
            *guestPtr(uboAddr + 0x21u) = static_cast<u8>(rep);
            writeGlobalU32(uboAddr + 4u, readGlobalU32(uboAddr + 0x14u) +
                                             readGlobalU32(uboAddr + 0x0cu) * (rep * stride) +
                                             readGlobalU32(uboAddr + 0x18u));
            botw::abi::call<void>(0x03a83cbcu, guestPtr(uboAddr), 0u);
        }

        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              0u, vec0.ptr(), 0u, 1u);

        (*tmpVec.ptr())[0] = size0;
        (*tmpVec.ptr())[1] = inv0;
        (*tmpVec.ptr())[2] = oneMinus0;
        (*tmpVec.ptr())[3] = half0;
        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              1u, tmpVec.ptr(), 0u, 1u);

        (*tmpVec.ptr())[0] = size1;
        (*tmpVec.ptr())[1] = inv1;
        (*tmpVec.ptr())[2] = oneMinus1;
        (*tmpVec.ptr())[3] = half1;
        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              2u, tmpVec.ptr(), 0u, 1u);

        (*tmpVec.ptr())[0] = size2;
        (*tmpVec.ptr())[1] = inv2;
        (*tmpVec.ptr())[2] = oneMinus2;
        (*tmpVec.ptr())[3] = half2;
        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              3u, tmpVec.ptr(), 0u, 1u);

        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              4u, extraClipBuf.ptr(), 0u, 2u);
        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              5u, vec5.ptr(), 0u, 1u);

        (*tmpVec.ptr())[0] = readGlobalF32(readGlobalU32(0x1047bf14u) + 0x33cu);
        (*tmpVec.ptr())[1] = cZero;
        (*tmpVec.ptr())[2] = cZero;
        (*tmpVec.ptr())[3] = cZero;
        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              7u, tmpVec.ptr(), 0u, 1u);

        const u32 curMatCount = readGlobalU32(
            readGlobalU32(readGlobalU32(readGlobalU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu) + 0x618u);
        botw::abi::call<void>(0x03a83f6cu, guestPtr(uboAddr), guestPtr(readGlobalU32(uboAddr + 4u)),
                              8u, matBuf.ptr(), 0u, curMatCount);

        flushUniformBlock(uboAddr);
    }

    if (updateBoth != 0u) {
        const u32 curBuf = readU8(scene, 0x11a0u);
        const u32 stride = readGlobalU16(uboAddr + 0x24u);
        *guestPtr(uboAddr + 0x21u) = static_cast<u8>(curBuf);
        writeGlobalU32(uboAddr + 4u, readGlobalU32(uboAddr + 0x14u) +
                                         readGlobalU32(uboAddr + 0x0cu) * (curBuf * stride) +
                                         readGlobalU32(uboAddr + 0x18u));
    }
#else
    (void)scene;
    (void)viewIdx;
    (void)updateBoth;
#endif
}

u32 requestTerrainAreaSlot_036ae4fc(u8* mgr, u8* ctx, u8* area, u8* keyPtr, u32 reqId, u32 isUrgent,
                                    f64 priority) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036b7830;

    const u32 areaAddr = botw::host_to_guest(area);
    const u16 subId = *reinterpret_cast<botw::be<u16>*>(keyPtr);
    const u32 sentinel = areaAddr + 0x58u;

    u32 itemAddr = 0u;
    for (u32 node = readGlobalU32(areaAddr + 0x5cu); node != sentinel;
         node = readGlobalU32(node + 4u)) {
        const u32 desc = botw::abi::call<u32>(0x03693c24u, guestPtr(readGlobalU32(node + 8u)));
        if (readGlobalU16(readGlobalU32(desc + 4u)) == subId) {
            itemAddr = readGlobalU32(node + 8u);
            break;
        }
    }

    if (itemAddr != 0u) {
        if (isUrgent != 0u &&
            ((readGlobalU32(readGlobalU32(0x1047bf14u) + 0x944u) >> 10) & 1u) != 0u) {
            u32 slotPtr = 0u;
            bool foundSlot = false;
            for (u32 node = readGlobalU32(sentinel + 4u); node != sentinel;
                 node = readGlobalU32(node + 4u)) {
                const u32 desc =
                    botw::abi::call<u32>(0x03693c24u, guestPtr(readGlobalU32(node + 8u)));
                if (readGlobalU16(readGlobalU32(desc + 4u)) == subId) {
                    slotPtr = botw::abi::call<u32>(0x03693c94u, guestPtr(readGlobalU32(node + 8u)));
                    foundSlot = true;
                    break;
                }
            }
            if (!foundSlot)
                slotPtr = botw::abi::call<u32>(0x03693c94u, static_cast<u8*>(nullptr));
            if (slotPtr == 0u || (readGlobalU32(slotPtr) & 1u) == 0u)
                return 0u;
        }

        if (botw::abi::call<u32>(0x03695054u, guestPtr(itemAddr)) != 0u) {
            const u32 slot = botw::abi::call<u32>(0x03693c9cu, guestPtr(itemAddr));
            if (readGlobalU32(slot + 0x14u) == reqId)
                return 0u;
        }

        s32 readyCount = 0;
        for (u32 c = 0u; c < 4u; ++c) {
            const u32 childArea = readU32(area, 0x1cu + c * 4u);
            if (childArea == 0u)
                continue;
            const u32 childSentinel = childArea + 0x58u;
            for (u32 node = readGlobalU32(childArea + 0x5cu); node != childSentinel;
                 node = readGlobalU32(node + 4u)) {
                const u32 desc =
                    botw::abi::call<u32>(0x03693c24u, guestPtr(readGlobalU32(node + 8u)));
                if (readGlobalU16(readGlobalU32(desc + 4u)) == subId) {
                    const u32 childItem = readGlobalU32(node + 8u);
                    if (childItem != 0u) {
                        if (botw::abi::call<u32>(0x03695054u, guestPtr(childItem)) != 0u ||
                            botw::abi::call<u32>(0x036ae4fcu, mgr, ctx, guestPtr(childArea), keyPtr,
                                                 reqId, isUrgent, priority) != 0u) {
                            ++readyCount;
                        }
                    }
                    break;
                }
            }
        }
        if (readyCount == 4)
            return 1u;

        botw::GuestLocal<botw::be<u32>> keyWord;
        *keyWord.ptr() = (2u << 16) | static_cast<u32>(subId);
        botw::abi::call<void>(0x036dba5cu,
                              guestPtr(readGlobalU32(readGlobalU32(0x1047bf14u) + 0x2c4u)), mgr,
                              area, keyWord.ptr(), 0u, 0u);
        botw::abi::call<void>(0x03694298u, area, guestPtr(itemAddr), ctx, reqId, priority);
        if (isUrgent != 0u)
            markSlotUrgentFlags(itemAddr);
        return 1u;
    }

    const u32 parentArea = readU32(area, 0x18u);
    u32 createdItem = 0u;
    bool alreadyCreated = false;
    if (parentArea != 0u) {
        if (botw::abi::call<u32>(0x03694114u, guestPtr(parentArea), static_cast<u32>(subId)) ==
            0u) {
            if (botw::abi::call<u32>(0x036ae3d0u, mgr, ctx, guestPtr(parentArea), keyPtr,
                                     isUrgent) == 0u) {
                return 0u;
            }
        } else {
            const u32 parentSentinel = parentArea + 0x58u;
            u32 parentItem = 0u;
            bool foundParent = false;
            for (u32 node = readGlobalU32(parentArea + 0x5cu); node != parentSentinel;
                 node = readGlobalU32(node + 4u)) {
                const u32 desc =
                    botw::abi::call<u32>(0x03693c24u, guestPtr(readGlobalU32(node + 8u)));
                if (readGlobalU16(readGlobalU32(desc + 4u)) == subId) {
                    parentItem = readGlobalU32(node + 8u);
                    foundParent = true;
                    break;
                }
            }
            if (!foundParent || parentItem == 0u) {
                if (botw::abi::call<u32>(0x036ae4fcu, mgr, ctx, guestPtr(parentArea), keyPtr, reqId,
                                         isUrgent, priority) == 0u) {
                    return 0u;
                }
            } else {
                if (isUrgent != 0u &&
                    ((readGlobalU32(readGlobalU32(0x1047bf14u) + 0x944u) >> 10) & 1u) != 0u) {
                    const u32 pSlot = botw::abi::call<u32>(0x03693c9cu, guestPtr(parentItem));
                    if ((readGlobalU32(pSlot) & 1u) == 0u)
                        return 0u;
                }
                botw::abi::call<void>(0x036ae270u, mgr, guestPtr(parentArea),
                                      static_cast<u32>(subId));
                createdItem = botw::abi::call<u32>(0x036943c8u, area, ctx, keyPtr, reqId, priority);
                alreadyCreated = true;
            }
        }
    }

    if (!alreadyCreated)
        createdItem = botw::abi::call<u32>(0x036943c8u, area, ctx, keyPtr, reqId, priority);
    if (isUrgent != 0u)
        markSlotUrgentFlags(createdItem);
    return 1u;
#else
    (void)mgr;
    (void)ctx;
    (void)area;
    (void)keyPtr;
    (void)reqId;
    (void)isUrgent;
    (void)priority;
    return 0u;
#endif
}

void setTerrainScenePath_036af720(u8* scene, u8* pathStr, u32 stripDir) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036b7830;

    u8 nullChar = 0u;
    if (stripDir != 0u) {
        botw::abi::call<void>(0x036bddd4u, ptrAt(scene, 0xfb4u), pathStr, 0x2fu, 0u);
        nullChar = readGlobalU8(0x10263a00u);
    } else {
        const u32 dstCstr = readU32(scene, 0xfb4u);
        vcallSafeStrTerm(pathStr);
        const u32 srcCstr = readU32(pathStr, 0u);
        if (dstCstr == srcCstr) {
            nullChar = readGlobalU8(0x10263a00u);
        } else {
            vcallSafeStrTerm(pathStr);
            nullChar = readGlobalU8(0x10263a00u);
            s32 len = calcSafeStringLength(readU32(pathStr, 0u), nullChar);
            const s32 bufSize = readS32(scene, 0xfbcu);
            if (len >= bufSize)
                len = bufSize - 1;
            botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstCstr), guestPtr(srcCstr),
                                  static_cast<u32>(len), 0u);
            *guestPtr(dstCstr + static_cast<u32>(len)) = nullChar;
        }
    }

    u8* scenePathObj = ptrAt(scene, 0xfb4u);
    const s32 slashIdx = safeStringRfindIndex(scenePathObj, 0x1030527cu, nullChar);
    vcallSafeStrTerm(scenePathObj);
    const u32 baseCstr = readU32(scene, 0xfb4u);
    const s32 curLen = calcSafeStringLength(baseCstr, nullChar);

    botw::GuestLocal<GuestSafeString> subName;
    subName.ptr()->vtbl = 0x10263910u;
    if (slashIdx + 1 < 0 || slashIdx + 1 > curLen)
        subName.ptr()->cstr = readGlobalU32(0x10549fecu);
    else
        subName.ptr()->cstr = baseCstr + static_cast<u32>(slashIdx + 1);
    botw::abi::call<void>(0x030b0cb8u, ptrAt(scene, 0x10c0u), subName.ptr());

    if (safeStringContains(scenePathObj, 0x1030527eu, nullChar))
        writeU32(scene, 0x11b0u, readU32(scene, 0x11b0u) | 0x80000000u);
    else
        writeU32(scene, 0x11b0u, readU32(scene, 0x11b0u) & 0x7fffffffu);
#else
    (void)scene;
    (void)pathStr;
    (void)stripDir;
#endif
}

void parseTerrainAreaConfig_036b11a8(u8* mgr, u32 contextArg, u8* rootNode) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036b7830;

    (void)mgr;
    u32 node = readU32(rootNode, 4u);
    if (node == 0u)
        return;

    const f64 ticksF = botw::abi::call<f64>(0x04211484u, readGlobalS64(0x1054ab18u));
    const u8 nullChar = readGlobalU8(0x10263a00u);
    const u64 timeoutTicks = botw::abi::call<u64>(0x04211720u, readGlobalF64(0x103051a0u) * ticksF);

    botw::GuestLocal<GuestSafeString> nameStr;
    botw::GuestLocal<GuestSafeString> idStr;
    botw::GuestLocal<GuestSafeString> xStr;
    botw::GuestLocal<GuestSafeString> zStr;
    botw::GuestLocal<GuestSafeString> flagStr;
    botw::GuestLocal<GuestSafeString> subName;
    botw::GuestLocal<GuestSafeString> subA;
    botw::GuestLocal<GuestSafeString> subB;
    botw::GuestLocal<GuestSafeString> subC;
    botw::GuestLocal<GuestSafeString> subD;

    for (; node != 0u; node = readGlobalU32(node + 8u)) {
        queryXmlAttr(node, nameStr.ptr(), 0x103053c0u);
        queryXmlAttr(node, idStr.ptr(), 0x103053c8u);
        queryXmlAttr(node, xStr.ptr(), 0x103053a8u);
        queryXmlAttr(node, zStr.ptr(), 0x1030539cu);

        if (readGlobalU8(nameStr.ptr()->cstr) == nullChar ||
            readGlobalU8(idStr.ptr()->cstr) == nullChar ||
            readGlobalU8(xStr.ptr()->cstr) == nullChar ||
            readGlobalU8(zStr.ptr()->cstr) == nullChar) {
            continue;
        }

        queryXmlAttr(node, flagStr.ptr(), 0x103053ecu);
        bool isFlagSet = false;
        if (readGlobalU8(flagStr.ptr()->cstr) != nullChar) {
            botw::GuestLocal<GuestSafeString> cmpStr;
            cmpStr.ptr()->cstr = 0x103053ccu;
            cmpStr.ptr()->vtbl = 0x10263910u;
            vcallSafeStrTerm(reinterpret_cast<u8*>(flagStr.ptr()));
            vcallSafeStrTerm(reinterpret_cast<u8*>(flagStr.ptr()));
            const u32 p1 = flagStr.ptr()->cstr;
            vcallSafeStrTerm(reinterpret_cast<u8*>(cmpStr.ptr()));
            const u32 p2 = cmpStr.ptr()->cstr;
            if (p1 == p2) {
                isFlagSet = true;
            } else {
                for (u32 i = 0u; i < 0x80001u; ++i) {
                    const u8 c1 = readGlobalU8(p1 + i);
                    const u8 c2 = readGlobalU8(p2 + i);
                    if (c1 != c2)
                        break;
                    if (c1 == nullChar) {
                        isFlagSet = true;
                        break;
                    }
                }
            }
        }

        const u32 areaAddr = botw::abi::call<u32>(
            0x036de660u, guestPtr(readGlobalU32(readGlobalU32(0x1047bf14u) + 0x2c8u)));
        const u32 idVal = botw::abi::call<u32>(0x030b3e28u, idStr.ptr(), 0xffffffffu);
        const f32 xVal = static_cast<f32>(botw::abi::call<f64>(0x030b3e30u, xStr.ptr()));
        const f32 zVal = static_cast<f32>(botw::abi::call<f64>(0x030b3e30u, zStr.ptr()));

        vcallSafeStrTerm(reinterpret_cast<u8*>(nameStr.ptr()));
        botw::GuestLocal<GuestSafeString> tmpStr;
        tmpStr.ptr()->cstr = nameStr.ptr()->cstr;
        tmpStr.ptr()->vtbl = 0x10263910u;
        const u32 dstCstr = readGlobalU32(areaAddr + 4u);
        vcallSafeStrTerm(reinterpret_cast<u8*>(tmpStr.ptr()));
        const u32 srcCstr = tmpStr.ptr()->cstr;
        if (dstCstr != srcCstr) {
            vcallSafeStrTerm(reinterpret_cast<u8*>(tmpStr.ptr()));
            s32 len = calcSafeStringLength(tmpStr.ptr()->cstr, nullChar);
            const s32 bufSize = readGlobalS32(areaAddr + 0x0cu);
            if (len >= bufSize)
                len = bufSize - 1;
            botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstCstr), guestPtr(srcCstr),
                                  static_cast<u32>(len), 0u);
            *guestPtr(dstCstr + static_cast<u32>(len)) = nullChar;
        }

        writeGlobalU16(areaAddr + 0u, static_cast<u16>(idVal));
        writeGlobalF32(areaAddr + 0x94u, zVal);
        writeGlobalF32(areaAddr + 0x90u, xVal);
        const u32 areaFlags = readGlobalU32(areaAddr + 0x2acu);
        writeGlobalU32(areaAddr + 0x2acu, isFlagSet ? (areaFlags | 1u) : (areaFlags & ~1u));

        for (u32 sub = readGlobalU32(node + 4u); sub != 0u; sub = readGlobalU32(sub + 8u)) {
            queryXmlAttr(sub, subName.ptr(), 0x103053a4u);
            queryXmlAttr(sub, subA.ptr(), 0x103053b0u);
            queryXmlAttr(sub, subB.ptr(), 0x103053e0u);
            queryXmlAttr(sub, subC.ptr(), 0x103053d4u);
            queryXmlAttr(sub, subD.ptr(), 0x103053b8u);

            if (readGlobalU8(subName.ptr()->cstr) == nullChar ||
                readGlobalU8(subA.ptr()->cstr) == nullChar ||
                readGlobalU8(subB.ptr()->cstr) == nullChar ||
                readGlobalU8(subC.ptr()->cstr) == nullChar ||
                readGlobalU8(subD.ptr()->cstr) == nullChar) {
                continue;
            }

            const f64 vA = botw::abi::call<f64>(0x030b3e30u, subA.ptr());
            const f64 vB = botw::abi::call<f64>(0x030b3e30u, subB.ptr());
            const f64 vC = botw::abi::call<f64>(0x030b3e30u, subC.ptr());
            const f32 vBC = static_cast<f32>(vB + vC);
            const u32 entryAddr = botw::abi::call<u32>(
                0x03941484u, guestPtr(areaAddr), subName.ptr(), vA, vB, static_cast<f64>(vBC));
            if (readGlobalS32(entryAddr) == -1) {
                const u32 sysMgr = readGlobalU32(0x1047bf14u);
                if ((readGlobalU32(sysMgr + 0x944u) & 1u) == 0u) {
                    const s32 eraseIdx =
                        botw::abi::call<s32>(0x03941668u, guestPtr(areaAddr), guestPtr(entryAddr));
                    const s32 endIdx = eraseIdx + 1;
                    if (endIdx <= readGlobalS32(areaAddr + 0x98u) && eraseIdx < endIdx) {
                        u32 freeHead = readGlobalU32(areaAddr + 0xa4u);
                        const u32 itemPtr = readGlobalU32(readGlobalU32(areaAddr + 0xa0u) +
                                                          static_cast<u32>(eraseIdx) * 4u);
                        writeGlobalU32(itemPtr, freeHead);
                        writeGlobalU32(areaAddr + 0xa4u, itemPtr);
                    }
                    botw::abi::call<void>(0x0308eb18u, guestPtr(areaAddr + 0x98u),
                                          static_cast<u32>(eraseIdx), 1u);
                } else {
                    const u32 obj = readGlobalU32(readGlobalU32(sysMgr + 0x2c0u) + 0x4a50u);
                    writeGlobalU32(entryAddr, readGlobalU32(obj + 0x1804u));
                    const u32 obj2 =
                        readGlobalU32(readGlobalU32(readGlobalU32(0x1047bf14u) + 0x2c0u) + 0x4a50u);
                    const u32 resStr = botw::abi::call<u32>(0x036e9f2cu, guestPtr(obj2), contextArg,
                                                            subName.ptr());
                    botw::GuestLocal<GuestSafeString> assigned;
                    assigned.ptr()->cstr = resStr;
                    assigned.ptr()->vtbl = 0x10263910u;
                    botw::abi::call<void>(0x030b0cb8u, guestPtr(entryAddr + 4u), assigned.ptr());
                }
            }
        }

        if (readGlobalS32(areaAddr + 0x98u) == 0) {
            const u32 pendingMgr = readGlobalU32(readGlobalU32(0x1047bf14u) + 0x940u);
            if (pendingMgr != 0u) {
                vcallSafeStrTerm(guestPtr(areaAddr + 4u));
                botw::GuestLocal<GuestPendingOut> pendingOut;
                botw::abi::call<void>(0x036b8534u, guestPtr(pendingMgr + 0x58u), pendingOut.ptr(),
                                      guestPtr(0x103053fcu),
                                      guestPtr(readGlobalU32(areaAddr + 4u)));
                const u32 handle = pendingOut.ptr()->ptr;
                if (handle != 0u) {
                    writeGlobalU64(handle + 0x20u, timeoutTicks);
                    if (pendingOut.ptr()->flag != 0u)
                        *guestPtr(handle + 0x2cu) = 1u;
                }
            }
        }
    }
#else
    (void)mgr;
    (void)contextArg;
    (void)rootNode;
#endif
}

BOTW_EXPORT(0x036ab434, &updateTerrainUniformBlock_036ab434);
BOTW_EXPORT(0x036ae4fc, &requestTerrainAreaSlot_036ae4fc);
BOTW_EXPORT(0x036af720, &setTerrainScenePath_036af720);
BOTW_EXPORT(0x036b11a8, &parseTerrainAreaConfig_036b11a8);

} // namespace ksys
