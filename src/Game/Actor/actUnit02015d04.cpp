#include <array>
#include <cmath>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actUnit02015d04 {

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

struct GuestFixedSafeString64 {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, 64> buf;
};

struct GuestVec3f {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

u8* ptrAt(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u32 readU32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)); }

void writeU32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)) = value;
}

s32 readS32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<s32>*>(ptrAt(base, offset)); }

f32 readF32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<f32>*>(ptrAt(base, offset)); }

u8 readGlobalU8(u32 addr) { return *guestPtr(addr); }

u32 readGlobalU32(u32 addr) { return *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)); }

f32 readGlobalF32(u32 addr) { return *reinterpret_cast<botw::be<f32>*>(guestPtr(addr)); }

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

void appendSafeString(GuestFixedSafeString64* dstObj, u8* srcObj, u8 nullChar) {
    const u32 dst = dstObj->cstr;
    vcallSafeStrTerm(reinterpret_cast<u8*>(dstObj));
    const s32 dstLen = calcSafeStringLength(dstObj->cstr, nullChar);
    const s32 startPos = (dstLen < 0) ? 0 : dstLen;

    vcallSafeStrTerm(srcObj);
    s32 copyLen = calcSafeStringLength(readU32(srcObj, 0u), nullChar);
    const s32 avail = static_cast<s32>(dstObj->bufSize) - startPos;
    if (copyLen >= avail)
        copyLen = avail - 1;

    if (copyLen > 0) {
        vcallSafeStrTerm(srcObj);
        botw::abi::call<void>(0x0200bfccu, guestPtr(dst + static_cast<u32>(startPos)),
                              guestPtr(readU32(srcObj, 0u)), static_cast<u32>(copyLen), 0u);
        if (startPos + copyLen > dstLen)
            *guestPtr(dst + static_cast<u32>(startPos + copyLen)) = nullChar;
    }
}

void buildActorGdtKey(u8* actor, u8* suffixStr, GuestFixedSafeString64* keyBuf, u32 altNameAddr,
                      u32 targetAddr, u32 replaceAddr, u32 sepAddr) {
    keyBuf->cstr = botw::host_to_guest(keyBuf->buf.data());
    keyBuf->vtbl = 0x10263950u;
    keyBuf->bufSize = 64;
    botw::abi::call<void>(0x030b0fbcu, keyBuf);

    keyBuf->vtbl = 0x10002e90u;
    u32 dstCstr = keyBuf->cstr;
    u8* actorNameObj = ptrAt(actor, 4u);
    vcallSafeStrTerm(actorNameObj);
    const u32 srcCstr = readU32(actor, 4u);
    u8 nullChar = 0u;
    if (dstCstr == srcCstr) {
        nullChar = readGlobalU8(0x10263a00u);
    } else {
        vcallSafeStrTerm(actorNameObj);
        nullChar = readGlobalU8(0x10263a00u);
        s32 len = calcSafeStringLength(readU32(actor, 4u), nullChar);
        const s32 bufSize = keyBuf->bufSize;
        if (len >= bufSize)
            len = bufSize - 1;
        botw::abi::call<void>(0x0200bfccu, guestPtr(dstCstr), guestPtr(srcCstr),
                              static_cast<u32>(len), 0u);
        *guestPtr(dstCstr + static_cast<u32>(len)) = nullChar;
    }

    keyBuf->vtbl = 0x10002ec0u;
    if (readS32(actor, 0x16dcu) == 3) {
        botw::GuestLocal<GuestSafeString> altName;
        altName.ptr()->cstr = altNameAddr;
        altName.ptr()->vtbl = 0x10263910u;
        dstCstr = keyBuf->cstr;
        vcallSafeStrTerm(reinterpret_cast<u8*>(altName.ptr()));
        const u32 altCstr = altName.ptr()->cstr;
        if (dstCstr != altCstr) {
            vcallSafeStrTerm(reinterpret_cast<u8*>(altName.ptr()));
            s32 len = calcSafeStringLength(altName.ptr()->cstr, nullChar);
            const s32 bufSize = keyBuf->bufSize;
            if (len >= bufSize)
                len = bufSize - 1;
            botw::abi::call<void>(0x0200bfccu, guestPtr(dstCstr), guestPtr(altCstr),
                                  static_cast<u32>(len), 0u);
            *guestPtr(dstCstr + static_cast<u32>(len)) = nullChar;
        }
    }

    botw::GuestLocal<GuestSafeString> targetStr;
    botw::GuestLocal<GuestSafeString> replaceStr;
    botw::GuestLocal<u8> isReplaced;
    targetStr.ptr()->cstr = targetAddr;
    targetStr.ptr()->vtbl = 0x10263910u;
    replaceStr.ptr()->cstr = replaceAddr;
    replaceStr.ptr()->vtbl = 0x10263910u;
    *isReplaced.ptr() = 0u;

    vcallSafeStrTerm(reinterpret_cast<u8*>(keyBuf));
    const u32 curCstr1 = keyBuf->cstr;
    vcallSafeStrTerm(reinterpret_cast<u8*>(keyBuf));
    const u32 curCstr2 = keyBuf->cstr;
    const s32 curLen = calcSafeStringLength(curCstr2, nullChar);
    botw::abi::call<void>(0x030b1314u, guestPtr(curCstr2), 0u,
                          static_cast<u32>(static_cast<s32>(keyBuf->bufSize)), guestPtr(curCstr1),
                          static_cast<u32>(curLen), targetStr.ptr(), replaceStr.ptr(),
                          isReplaced.ptr());

    replaceStr.ptr()->cstr = sepAddr;
    replaceStr.ptr()->vtbl = 0x10263910u;
    appendSafeString(keyBuf, reinterpret_cast<u8*>(replaceStr.ptr()), nullChar);
    appendSafeString(keyBuf, suffixStr, nullChar);
}

} // namespace detail_actUnit02015d04
#endif

u32 setActorGdtBoolFlag_0200c13c(u8* actor, u32 value, u8* suffixStr, s32 arrayIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02015d04;

    const u32 gdtMgr = readGlobalU32(0x1046d5b0u);
    if (gdtMgr == 0u)
        return 0u;

    botw::GuestLocal<GuestFixedSafeString64> keyBuf;
    buildActorGdtKey(actor, suffixStr, keyBuf.ptr(), 0x100030f0u, 0x100030e8u, 0x100030e6u,
                     0x100030e4u);

    if (arrayIdx < 0)
        return botw::abi::call<u32>(0x032002d4u, guestPtr(gdtMgr), value, keyBuf.ptr());
    return botw::abi::call<u32>(0x03204498u, guestPtr(gdtMgr), value, keyBuf.ptr(),
                                static_cast<u32>(arrayIdx));
#else
    (void)actor;
    (void)value;
    (void)suffixStr;
    (void)arrayIdx;
    return 0u;
#endif
}

void stopEffectSlotIfNotPlaying_0200f01c(u8* actor, u32 slot) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02015d04;

    const u32 flags = readU32(actor, 0x1804u);
    if (((flags >> 19) & 1u) != 1u)
        return;

    const u32 shift = slot & 0x3fu;
    const u32 activeMask = (shift < 32u) ? (0x8000u << shift) : 0u;
    if ((flags & activeMask) == 0u)
        return;

    const u32 lockMask = (shift < 32u) ? (0x800u << shift) : 0u;
    if ((flags & lockMask) != 0u)
        return;

    writeU32(actor, 0x1804u, flags & ~activeMask);
    if (slot > 3u)
        return;

    const u32 channel = slot + 1u;
    const u32 strObjAddr =
        botw::abi::call<u32>(0x0370e458u, guestPtr(readU32(actor, 0x394u)), channel, 0u);
    const u8 nullChar = readGlobalU8(0x10263a00u);
    if (safeStringContains(guestPtr(strObjAddr), 0x1000329cu, nullChar))
        return;

    botw::GuestLocal<GuestSafeString> animName;
    animName.ptr()->cstr = 0x1000329cu;
    animName.ptr()->vtbl = 0x10263910u;
    const f32 blendVal = readGlobalF32(0x1000310cu);
    botw::abi::call<void>(0x0370dcf8u, guestPtr(readU32(actor, 0x394u)), animName.ptr(), channel,
                          0u, 1u, blendVal, blendVal);
#else
    (void)actor;
    (void)slot;
#endif
}

void updateBodyPartsVisibility_0200fdd8(u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02015d04;

    if (((readU32(actor, 0x1804u) >> 21) & 1u) != 1u)
        return;

    const u8 nullChar = readGlobalU8(0x10263a00u);
    constexpr std::array<u32, 4> kPartNames = {0x100032c8u, 0x100032d8u, 0x100032e4u, 0x100032d0u};
    constexpr std::array<u32, 4> kPartBits = {4u, 5u, 6u, 7u};

    for (u32 slotIdx = 0u; slotIdx < 3u; ++slotIdx) {
        const u32 nameObjAddr = 0x10499538u + slotIdx * 8u;
        vcallSafeStrTerm(guestPtr(nameObjAddr));
        const u32 listAddr = botw::abi::call<u32>(0x037a7ef0u, actor, readGlobalU32(nameObjAddr));
        if (listAddr == 0u)
            continue;

        s32 count = static_cast<s32>(readGlobalU32(listAddr + 0x0cu));
        for (s32 idx = 0; idx < count; ++idx) {
            const u32 itemAddr =
                (static_cast<u32>(idx) < static_cast<u32>(count))
                    ? readGlobalU32(readGlobalU32(listAddr + 0x14u) + static_cast<u32>(idx) * 4u)
                    : 0u;
            botw::GuestLocal<GuestSafeString> bodyName;
            botw::abi::call<void>(0x03485b3cu, guestPtr(itemAddr), bodyName.ptr());
            if (safeStringContains(reinterpret_cast<u8*>(bodyName.ptr()), 0x100032c0u, nullChar)) {
                botw::GuestLocal<GuestSafeString> partName;
                for (u32 part = 0u; part < 4u; ++part) {
                    botw::abi::call<void>(0x03485b3cu, guestPtr(itemAddr), partName.ptr());
                    if (safeStringContains(reinterpret_cast<u8*>(partName.ptr()), kPartNames[part],
                                           nullChar)) {
                        if (((readU32(actor, 0x1804u) >> kPartBits[part]) & 1u) != 0u)
                            botw::abi::call<void>(0x03485e4cu, guestPtr(itemAddr));
                        else
                            botw::abi::call<void>(0x03485f68u, guestPtr(itemAddr));
                    }
                }
            }
            count = static_cast<s32>(readGlobalU32(listAddr + 0x0cu));
        }
    }
#else
    (void)actor;
#endif
}

void syncRigidBodiesAndVisibility_02011ce8(u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02015d04;

    const u32 flags = readU32(actor, 0x1804u);
    if (((flags >> 30) & 1u) != 1u || ((flags >> 21) & 1u) != 1u || ((flags >> 22) & 1u) != 0u)
        return;

    writeU32(actor, 0x1804u, flags | 0x00400000u);
    const u8 nullChar = readGlobalU8(0x10263a00u);
    const f32 distSqThreshold = readGlobalF32(0x1000348cu);

    for (u32 slotIdx = 0u; slotIdx < 3u; ++slotIdx) {
        const u32 nameObjAddr = 0x10499538u + slotIdx * 8u;
        vcallSafeStrTerm(guestPtr(nameObjAddr));
        const u32 listAddr = botw::abi::call<u32>(0x037a7ef0u, actor, readGlobalU32(nameObjAddr));
        if (listAddr == 0u)
            continue;

        s32 count = static_cast<s32>(readGlobalU32(listAddr + 0x0cu));
        for (s32 idx = 0; idx < count; ++idx) {
            const u32 itemAddr =
                (static_cast<u32>(idx) < static_cast<u32>(count))
                    ? readGlobalU32(readGlobalU32(listAddr + 0x14u) + static_cast<u32>(idx) * 4u)
                    : 0u;
            if (itemAddr != 0u) {
                if (botw::abi::call<s32>(0x03486c10u, guestPtr(itemAddr)) == 0 &&
                    botw::abi::call<s32>(0x03485c18u, guestPtr(itemAddr)) == 0) {
                    const f32 ax = readF32(actor, 0x204u);
                    const f32 ay = readF32(actor, 0x214u);
                    const f32 az = readF32(actor, 0x224u);
                    botw::GuestLocal<GuestVec3f> bodyPos;
                    botw::abi::call<void>(0x034895d0u, bodyPos.ptr(), guestPtr(itemAddr));

                    const f32 dx = ax - static_cast<f32>(bodyPos.ptr()->x);
                    const f32 dy = ay - static_cast<f32>(bodyPos.ptr()->y);
                    const f32 dz = az - static_cast<f32>(bodyPos.ptr()->z);
                    const f32 dySq = dy * dy;
                    const f32 xySq = std::fma(dx, dx, dySq);
                    const f32 distSq = std::fma(dz, dz, xySq);
                    if (distSq > distSqThreshold) {
                        botw::GuestLocal<GuestVec3f> resetPos;
                        resetPos.ptr()->x = readF32(actor, 0x204u);
                        resetPos.ptr()->y = readF32(actor, 0x214u);
                        resetPos.ptr()->z = readF32(actor, 0x224u);
                        botw::abi::call<void>(0x03486d80u, guestPtr(itemAddr), resetPos.ptr(), 1u);
                    }

                    botw::GuestLocal<GuestSafeString> bodyName;
                    botw::abi::call<void>(0x03485b3cu, guestPtr(itemAddr), bodyName.ptr());
                    if (safeStringContains(reinterpret_cast<u8*>(bodyName.ptr()), 0x10003490u,
                                           nullChar)) {
                        const u32 actorState = readU32(actor, 0x16dcu);
                        u32 stateNeedle = 0u;
                        if (actorState == 0u)
                            stateNeedle = 0x10003494u;
                        else if (actorState == 2u)
                            stateNeedle = 0x10003498u;
                        else if (actorState == 1u || actorState == 3u)
                            stateNeedle = 0x1000349cu;

                        if (stateNeedle != 0u) {
                            botw::GuestLocal<GuestSafeString> stateName;
                            botw::abi::call<void>(0x03485b3cu, guestPtr(itemAddr), stateName.ptr());
                            if (safeStringContains(reinterpret_cast<u8*>(stateName.ptr()),
                                                   stateNeedle, nullChar)) {
                                botw::abi::call<void>(0x03485e4cu, guestPtr(itemAddr));
                            }
                        }
                    }
                }
                count = static_cast<s32>(readGlobalU32(listAddr + 0x0cu));
            }
        }
    }

    botw::abi::call<void>(0x0200fdd8u, actor);
#else
    updateBodyPartsVisibility_0200fdd8(actor);
#endif
}

u8 getActorGdtBoolFlag_020132ac(u8* actor, u8* suffixStr, s32 arrayIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02015d04;

    const u32 gdtMgr = readGlobalU32(0x1046d5b0u);
    if (gdtMgr == 0u)
        return 0u;

    botw::GuestLocal<GuestFixedSafeString64> keyBuf;
    buildActorGdtKey(actor, suffixStr, keyBuf.ptr(), 0x10003640u, 0x10003638u, 0x10003636u,
                     0x10003634u);

    const u32 holderPtr = readGlobalU32(gdtMgr + 0x710u);
    const u8 flagByte = readGlobalU8(gdtMgr + 0x714u);
    const u32 subObj = readGlobalU32(holderPtr);
    botw::GuestLocal<u8> outVal;
    if (arrayIdx < 0) {
        if (botw::abi::call<s32>(0x0320fa14u, guestPtr(subObj), outVal.ptr(), keyBuf.ptr(),
                                 static_cast<u32>(flagByte), 1u) != 0) {
            return *outVal.ptr();
        }
    } else {
        if (botw::abi::call<s32>(0x0320fdf0u, guestPtr(subObj), outVal.ptr(), keyBuf.ptr(),
                                 static_cast<u32>(arrayIdx), static_cast<u32>(flagByte), 1u) != 0) {
            return *outVal.ptr();
        }
    }
    return 0u;
#else
    (void)actor;
    (void)suffixStr;
    (void)arrayIdx;
    return 0u;
#endif
}

BOTW_EXPORT(0x0200c13c, &setActorGdtBoolFlag_0200c13c);
BOTW_EXPORT(0x0200f01c, &stopEffectSlotIfNotPlaying_0200f01c);
BOTW_EXPORT(0x0200fdd8, &updateBodyPartsVisibility_0200fdd8);
BOTW_EXPORT(0x02011ce8, &syncRigidBodiesAndVisibility_02011ce8);
BOTW_EXPORT(0x020132ac, &getActorGdtBoolFlag_020132ac);

} // namespace uking
