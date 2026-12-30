#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#if BOTW_GUEST_LAYOUT
namespace detail_03059f50p2 {

constexpr u32 kFnRegisterCallbackA = 0x02db03d4u;
constexpr u32 kFnRegisterCallbackC = 0x02db068cu;
constexpr u32 kFnRegisterCallbackB = 0x02db0884u;
constexpr u32 kFnFindGameSystem = 0x02de2e08u;
constexpr u32 kFnInitExtraSystem = 0x02e40268u;
constexpr u32 kFnCreateSubMgrE = 0x02e86d38u;
constexpr u32 kFnInitSubMgrE = 0x02e86edcu;
constexpr u32 kFnCreateSubMgrA = 0x02e89044u;
constexpr u32 kFnInitSubMgrA = 0x02e89220u;
constexpr u32 kFnCreateSubMgrG = 0x02e897bcu;
constexpr u32 kFnInitSubMgrG = 0x02e899c4u;
constexpr u32 kFnCreateSubMgrC = 0x02e8e03cu;
constexpr u32 kFnInitSubMgrC = 0x02e8e164u;
constexpr u32 kFnCreateSubMgrD = 0x02e9ea18u;
constexpr u32 kFnCreateSubMgrD2 = 0x02eaac00u;
constexpr u32 kFnCreateSubMgrB = 0x02eadfdcu;
constexpr u32 kFnInitSubMgrB = 0x02ec27a4u;
constexpr u32 kFnCreateSubMgrH = 0x02ec2de8u;
constexpr u32 kFnInitSubMgrH = 0x02ec2f08u;
constexpr u32 kFnCreateSubMgrF = 0x02ec89c0u;
constexpr u32 kFnInitSubMgrF = 0x02ec8ae8u;
constexpr u32 kFnCtorResFactoryItemIcon = 0x02f349a8u;
constexpr u32 kFnCtorResFactoryJpg = 0x02f3743cu;
constexpr u32 kFnCtorResFactoryAlbum = 0x02f37978u;
constexpr u32 kFnCtorResFactoryMapOpen = 0x02f3830cu;
constexpr u32 kFnCtorResFactoryMapTex = 0x02f38828u;
constexpr u32 kFnCreateLowPrioThreadMgr = 0x03047044u;
constexpr u32 kFnInitLowPrioThreadMgr = 0x03047278u;
constexpr u32 kFnInitUiSubStateA = 0x0304aaecu;
constexpr u32 kFnInitUiSubStateB = 0x0304aca8u;
constexpr u32 kFnLoadLocationData = 0x0304ad84u;
constexpr u32 kFnCanLoadUiConfigA = 0x0304cd84u;
constexpr u32 kFnLoadUiConfigA = 0x0304cdc8u;
constexpr u32 kFnCanLoadMapMaskData = 0x0304d2c0u;
constexpr u32 kFnLookupMapTargetB = 0x0304d304u;
constexpr u32 kFnLookupMapTargetC = 0x0304d3c8u;
constexpr u32 kFnLookupMapTargetA = 0x0304d468u;
constexpr u32 kFnFormatMaskKey = 0x0304d4e8u;
constexpr u32 kFnGetMapMaskTargetList = 0x0304d50cu;
constexpr u32 kFnLoadMapMaskData = 0x0304d550u;
constexpr u32 kFnInitUiLayoutState = 0x0304e540u;
constexpr u32 kFnStartMovieFadeOut = 0x0304e898u;
constexpr u32 kFnDestroyTrivialObject = 0x0305ac8cu;
constexpr u32 kFnConstructSafeString = 0x0305b148u;
constexpr u32 kFnCalcSafeStringLength = 0x0305b198u;
constexpr u32 kFnGetSafeStringPart = 0x0305b228u;
constexpr u32 kFnCopyBufferedSafeString = 0x0305b348u;
constexpr u32 kFnMakeVec2f = 0x0305b454u;
constexpr u32 kFnCopyVec2f = 0x0305b4c4u;
constexpr u32 kFnInitVec3f = 0x0305b4d8u;
constexpr u32 kFnCopyVec3f = 0x0305b588u;
constexpr u32 kFnMakeBoundBox2f = 0x0305b5a4u;
constexpr u32 kFnFormatFixedSafeString64 = 0x0305b848u;
constexpr u32 kFnInitCaptureTexture = 0x0305bb8cu;
constexpr u32 kFnGetCaptureTargetSlot = 0x0305bb98u;
constexpr u32 kFnLookupKorokFlag = 0x0305cc40u;
constexpr u32 kFnLookupLocationFlag = 0x0305ccacu;
constexpr u32 kFnInitGuideTextEntry = 0x0305ce80u;
constexpr u32 kFnCtorLocationPointer = 0x0305d024u;
constexpr u32 kFnDtorLocationPointer = 0x0305d10cu;
constexpr u32 kFnCtorKorokLocation = 0x0305d180u;
constexpr u32 kFnDtorKorokLocation = 0x0305d214u;
constexpr u32 kFnGetLocationPointerCap = 0x0305d268u;
constexpr u32 kFnClearLocationPointers = 0x0305d270u;
constexpr u32 kFnAllocLocationPointer = 0x0305d308u;
constexpr u32 kFnGetKorokLocationCap = 0x0305d498u;
constexpr u32 kFnClearKorokLocations = 0x0305d4a0u;
constexpr u32 kFnAllocKorokLocation = 0x0305d548u;
constexpr u32 kFnInitTimerDuration = 0x03060c94u;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnOperatorNewHeap = 0x0308e5a0u;
constexpr u32 kFnOperatorNewArrayHeap = 0x0308e5b4u;
constexpr u32 kFnOperatorNewArrayHeapTag = 0x0308e60cu;
constexpr u32 kFnListNodeInsertFront = 0x0308e7e8u;
constexpr u32 kFnListNodeErase = 0x0308e808u;
constexpr u32 kFnConstructDisposer = 0x030a594cu;
constexpr u32 kFnCreateFrameHeap = 0x030a5fa0u;
constexpr u32 kFnGetFrameHeapOverhead = 0x030a6124u;
constexpr u32 kFnParseEnumTextTable = 0x030ac648u;
constexpr u32 kFnGetEnumInitMutex = 0x030ac724u;
constexpr u32 kFnSafeStringAssign = 0x030b0cb8u;
constexpr u32 kFnAssureTerminationImpl = 0x030b0fbcu;
constexpr u32 kFnTryParseS32 = 0x030b3e18u;
constexpr u32 kFnLockCriticalSection = 0x030bb668u;
constexpr u32 kFnUnlockCriticalSection = 0x030bb69cu;
constexpr u32 kFnCalcStringHash = 0x030c5d30u;
constexpr u32 kFnLookupFlagIndex4 = 0x0322de10u;
constexpr u32 kFnLookupFlagIndex16 = 0x0322de18u;
constexpr u32 kFnFindResourceHandle = 0x033217f4u;
constexpr u32 kFnIsResHandleLoaded = 0x037e5f50u;
constexpr u32 kFnHasResHandleResource = 0x037e6128u;
constexpr u32 kFnGetResHandleResource = 0x037e61a8u;
constexpr u32 kFnRegisterResourceFactory = 0x037fbbf4u;
constexpr u32 kFnByamlIterCtorEmpty = 0x0396bd98u;
constexpr u32 kFnByamlIterCtorData = 0x0396bdd8u;
constexpr u32 kFnByamlIterIsValid = 0x0396bf60u;
constexpr u32 kFnByamlIterGetByKey = 0x0396c2bcu;
constexpr u32 kFnByamlIterTryGetStringByKey = 0x0396c384u;
constexpr u32 kFnByamlIterTryGetIntByKey = 0x0396c450u;
constexpr u32 kFnByamlIterTryGetUIntByKey = 0x0396c540u;
constexpr u32 kFnByamlIterGetByIndex = 0x0396c904u;
constexpr u32 kFnByamlIterTryGetStringByIndex = 0x0396cb30u;
constexpr u32 kFnByamlIterGetSize = 0x0396ce3cu;
constexpr u32 kFnByamlIterTryGetVec3ByKey = 0x0396d888u;
constexpr u32 kFnInitGpuMemoryChunk = 0x03a4d844u;
constexpr u32 kFnInitGpuMemBlockBase = 0x03a4d9f4u;
constexpr u32 kFnAllocGpuMemBlock = 0x03a4db98u;
constexpr u32 kFnInitCaptureRenderTarget = 0x03a7e618u;
constexpr u32 kFnBindCaptureColorBuffer = 0x03a7e6f8u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;

constexpr u32 kSafeStringVtbl = 0x10263910u;
constexpr u32 kBufferedSafeStringVtbl = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptyStrPtrGlobal = 0x10549fecu;
constexpr u32 kGdtMgrGlobal = 0x1046d5b0u;
constexpr u32 kUiMgrGlobal = 0x1046bdd8u;
constexpr u32 kByamlRttiGuardAddr = 0x10485eecu;
constexpr u32 kByamlRttiObjAddr = 0x104868ecu;
constexpr u32 kByamlRttiDescAddr = 0x10259d30u;
constexpr u32 kZeroF32Addr = 0x1025a66cu;
constexpr u32 kOneF32Addr = 0x1025a660u;

constexpr std::array<u32, 48> kScreenHandlerTable = {
    0x03074240u, 0x03074574u, 0x030743fcu, 0x030744acu, 0x0307cd30u, 0x0307cd5cu, 0x0307cd84u,
    0x0307cda0u, 0x03072d38u, 0x03072d58u, 0x03078278u, 0x030782f0u, 0x030783d4u, 0x0307844cu,
    0x02fc43e0u, 0x0307dff0u, 0x03076d0cu, 0x03076d2cu, 0x03076d7cu, 0x0307e084u, 0x0308987cu,
    0x0307ce78u, 0x0307d4a8u, 0x0307100cu, 0x03071040u, 0x03080a14u, 0x03080a24u, 0x03080a34u,
    0x03070fd8u, 0x03070ff0u, 0x03071058u, 0x03085370u, 0x030724fcu, 0x03071870u, 0x03071dd4u,
    0x030891bcu, 0x0308a508u, 0x0308a28cu, 0x0307cd2cu, 0x030724bcu, 0x03088cccu, 0x030890d0u,
    0x03089118u, 0x03089148u, 0x03089178u, 0x0307848cu, 0x0307e350u, 0x0307e46cu,
};

struct GuestSafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(GuestSafeString, 8);

struct GuestFixedSafeString32 {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
    botw::be<s32> bufSize;
    u8 buf[32];
};
BOTW_CHECK_SIZE(GuestFixedSafeString32, 44);

struct GuestFixedSafeString64 {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
    botw::be<s32> bufSize;
    u8 buf[64];
};
BOTW_CHECK_SIZE(GuestFixedSafeString64, 76);

struct GuestByamlIter {
    botw::be<u32> dataAddr;
    botw::be<u32> rootAddr;
};
BOTW_CHECK_SIZE(GuestByamlIter, 8);

struct GuestVec3Bits {
    botw::be<u32> x;
    botw::be<u32> y;
    botw::be<u32> z;
};
BOTW_CHECK_SIZE(GuestVec3Bits, 12);

struct GuestChunkHeader {
    botw::be<u32> w0;
    botw::be<u32> w1;
    botw::be<u32> w2;
};
BOTW_CHECK_SIZE(GuestChunkHeader, 12);

struct GuestCallbackPair {
    botw::be<u32> objAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(GuestCallbackPair, 8);

struct GuestLocationPointerBuf {
    u8 bytes[48];
};
BOTW_CHECK_SIZE(GuestLocationPointerBuf, 48);

struct GuestKorokLocationBuf {
    u8 bytes[20];
};
BOTW_CHECK_SIZE(GuestKorokLocationBuf, 20);

struct GuestLocalTargetList {
    u8 bytes[724];
};
BOTW_CHECK_SIZE(GuestLocalTargetList, 724);

struct GuestRect2Buf {
    u8 bytes[16];
};
BOTW_CHECK_SIZE(GuestRect2Buf, 16);

struct GuestVec2Buf {
    u8 bytes[8];
};
BOTW_CHECK_SIZE(GuestVec2Buf, 8);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, s32 offset) {
    return guestPtr(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline s32 readGuestS32(u32 addr) {
    return static_cast<s32>(*botw::guest_to_host<const botw::be<s32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u32 readU32(const u8* base, s32 offset) {
    botw::be<u32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* base, s32 offset) {
    botw::be<s32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<s32>(val);
}

inline u8* readPtr(const u8* base, s32 offset) { return guestPtr(readU32(base, offset)); }

inline void writeU16(u8* base, s32 offset, u16 value) {
    botw::be<u16> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    botw::be<u32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeS32(u8* base, s32 offset, s32 value) {
    botw::be<s32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    botw::be<f32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writePtr(u8* base, s32 offset, const u8* ptr) {
    writeU32(base, offset, ptr != nullptr ? botw::host_to_guest(ptr) : 0u);
}

inline void callAssureTerm(u8* safeStr) {
    const u32 vtblAddr = readU32(safeStr, 4);
    const u32 fnAddr = readGuestU32(vtblAddr + 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline void callAssureTerm(GuestSafeString* safeStr) {
    const u32 fnAddr = readGuestU32(static_cast<u32>(safeStr->vtblAddr) + 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline void callAssureTermFixed(u32 vtblAddr, GuestSafeString* safeStr) {
    const u32 fnAddr = readGuestU32(vtblAddr + 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline s32 calcCStringLen(u32 strAddr, u8 nul) {
    if (readGuestU8(strAddr) == nul)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        if (len > 0x80000)
            return 0;
        if (readGuestU8(strAddr + static_cast<u32>(len)) == nul)
            return len;
    }
}

inline u8* ensureSubObj(u8* base, s32 offset, u32 allocSize) {
    u8* ptr = offsetGuest(base, offset);
    if (ptr == nullptr)
        ptr = botw::abi::call<u8*>(kFnOperatorNew, allocSize);
    return ptr;
}

inline bool validateByamlResource(u8* res, GuestByamlIter* outIter) {
    if (readGuestU32(kByamlRttiGuardAddr) == 0u) {
        writeGuestU32(kByamlRttiGuardAddr, 1u);
        writeGuestU32(kByamlRttiObjAddr, kByamlRttiDescAddr);
    }
    if (res == nullptr)
        return false;
    const u8* vtbl = readPtr(res, 0);
    if (botw::abi::call<s32>(readU32(vtbl, 12), res, guestPtr(kByamlRttiObjAddr)) == 0)
        return false;
    botw::abi::call<void>(kFnByamlIterCtorData, outIter, readPtr(res, 4));
    return botw::abi::call<s32>(kFnByamlIterIsValid, outIter) != 0;
}

inline void copySafeStringClamped(u8* dstBuf, s32 dstCap, GuestSafeString* srcSS, u8 nul) {
    callAssureTerm(srcSS);
    const u32 srcAddr = static_cast<u32>(srcSS->cstrAddr);
    if (botw::host_to_guest(dstBuf) == srcAddr)
        return;
    callAssureTerm(srcSS);
    s32 copyLen = calcCStringLen(static_cast<u32>(srcSS->cstrAddr), nul);
    if (copyLen >= dstCap)
        copyLen = dstCap - 1;
    botw::abi::call<void>(kFnOSBlockMove, dstBuf, guestPtr(srcAddr), copyLen, 0u);
    dstBuf[copyLen] = nul;
}

inline s32 rfindSafeString(GuestSafeString* haystackSS, GuestSafeString* needleSS, u8 nul) {
    callAssureTermFixed(kSafeStringVtbl, haystackSS);
    const s32 haystackLen = calcCStringLen(static_cast<u32>(haystackSS->cstrAddr), nul);
    callAssureTerm(needleSS);
    const s32 needleLen = calcCStringLen(static_cast<u32>(needleSS->cstrAddr), nul);

    s32 pos = haystackLen - needleLen;
    if (pos < 0)
        return -1;

    botw::GuestLocal<GuestSafeString> subSS;
    for (; pos >= 0; --pos) {
        subSS->cstrAddr = static_cast<u32>(haystackSS->cstrAddr) + static_cast<u32>(pos);
        subSS->vtblAddr = kSafeStringVtbl;
        callAssureTermFixed(kSafeStringVtbl, subSS.ptr());
        callAssureTerm(subSS.ptr());
        const u32 p1Before = static_cast<u32>(subSS->cstrAddr);
        callAssureTerm(needleSS);
        const u32 p2 = static_cast<u32>(needleSS->cstrAddr);
        if (p1Before == p2 || needleLen <= 0)
            return pos;

        u32 p1 = static_cast<u32>(subSS->cstrAddr);
        u32 cur2 = p2;
        s32 rem = needleLen;
        bool matched = false;
        while (true) {
            const u8 c1 = readGuestU8(p1);
            const u8 c2 = readGuestU8(cur2);
            if (c1 != c2)
                break;
            if (c1 == nul) {
                matched = true;
                break;
            }
            --rem;
            if (rem == 0) {
                matched = true;
                break;
            }
            ++p1;
            ++cur2;
        }
        if (matched)
            return pos;
    }
    return -1;
}

inline void parseDungeonGuideEntry(u8* entry, u32 saveFlagAddr, u8* heap, u8 nul) {
    if (saveFlagAddr == 0u || readGuestU8(saveFlagAddr) == nul)
        return;

    botw::GuestLocal<GuestSafeString> sfSS;
    sfSS->cstrAddr = saveFlagAddr;
    sfSS->vtblAddr = kSafeStringVtbl;

    botw::GuestLocal<GuestSafeString> keySS;
    keySS->cstrAddr = 0x1025a6d4u;
    keySS->vtblAddr = kSafeStringVtbl;

    const s32 pos = rfindSafeString(sfSS.ptr(), keySS.ptr(), nul);
    if (pos < 0)
        return;

    callAssureTerm(sfSS.ptr());
    const u32 sfBase = static_cast<u32>(sfSS->cstrAddr);
    const s32 sfLen = calcCStringLen(sfBase, nul);

    botw::GuestLocal<GuestSafeString> sufSS;
    sufSS->vtblAddr = kSafeStringVtbl;
    sufSS->cstrAddr =
        (pos > sfLen) ? readGuestU32(kEmptyStrPtrGlobal) : (sfBase + static_cast<u32>(pos));

    botw::GuestLocal<botw::be<s32>> parsedVal;
    *parsedVal = -1;

    callAssureTerm(keySS.ptr());
    const s32 keyLen = calcCStringLen(static_cast<u32>(keySS->cstrAddr), nul);

    callAssureTerm(sufSS.ptr());
    const u32 sufBase = static_cast<u32>(sufSS->cstrAddr);
    const s32 sufLen = calcCStringLen(sufBase, nul);

    botw::GuestLocal<GuestSafeString> numSS;
    numSS->vtblAddr = kSafeStringVtbl;
    if (keyLen < 0 || keyLen > sufLen)
        numSS->cstrAddr = readGuestU32(kEmptyStrPtrGlobal);
    else
        numSS->cstrAddr = sufBase + static_cast<u32>(keyLen);

    const s32 parseRes = botw::abi::call<s32>(kFnTryParseS32, parsedVal.ptr(), numSS.ptr(), 10);
    if (parseRes != 1) {
        writeU32(entry, 0x34, 0u);
        return;
    }

    u8* obj = botw::abi::call<u8*>(kFnOperatorNewHeap, 0x54u, heap, 4u);
    if (obj == nullptr)
        return;

    writeU32(obj, 0, 0x10259e48u);
    if (u8* fixedStr = ensureSubObj(obj, 4, 0x4cu); fixedStr != nullptr) {
        if (u8* baseStr = fixedStr; baseStr != nullptr) {
            writePtr(baseStr, 0, offsetGuest(baseStr, 12));
            writeU32(baseStr, 4, kBufferedSafeStringVtbl);
            writeS32(baseStr, 8, 64);
            botw::abi::call<void>(kFnAssureTerminationImpl, baseStr);
            writeU32(baseStr, 4, 0x10259ba8u);
            *readPtr(baseStr, 0) = nul;
        }
        writeU32(fixedStr, 4, 0x10259bd8u);
    }
    writeS32(obj, 0x50, -1);

    u8* dstBuf = readPtr(obj, 4);
    callAssureTerm(sufSS.ptr());
    const u32 srcAddr = static_cast<u32>(sufSS->cstrAddr);
    if (botw::host_to_guest(dstBuf) != srcAddr) {
        callAssureTerm(sufSS.ptr());
        s32 copyLen = calcCStringLen(static_cast<u32>(sufSS->cstrAddr), nul);
        const s32 cap = readS32(obj, 12);
        if (copyLen >= cap)
            copyLen = cap - 1;
        botw::abi::call<void>(kFnOSBlockMove, dstBuf, guestPtr(srcAddr), copyLen, 0u);
        dstBuf[copyLen] = nul;
    }

    writeS32(obj, 0x50, static_cast<s32>(*parsedVal));
    writePtr(entry, 0x34, obj);
}

inline void parseMapTowerGuideEntry(u8* entry, u32 saveFlagAddr, u8* heap, u8 nul) {
    if (saveFlagAddr == 0u)
        return;

    botw::GuestLocal<GuestSafeString> sfSS;
    sfSS->cstrAddr = saveFlagAddr;
    sfSS->vtblAddr = kSafeStringVtbl;

    if (readGuestU8(saveFlagAddr) == nul) {
        botw::abi::call<void>(kFnDestroyTrivialObject, sfSS.ptr(), 2u);
        return;
    }

    botw::GuestLocal<GuestSafeString> keySS;
    keySS->cstrAddr = 0x1025a7b0u;
    keySS->vtblAddr = kSafeStringVtbl;

    const s32 pos = rfindSafeString(sfSS.ptr(), keySS.ptr(), nul);
    if (pos < 0) {
        botw::abi::call<void>(kFnDestroyTrivialObject, keySS.ptr(), 2u);
        botw::abi::call<void>(kFnDestroyTrivialObject, sfSS.ptr(), 2u);
        return;
    }

    botw::GuestLocal<GuestSafeString> subStr1;
    botw::abi::call<void>(kFnGetSafeStringPart, sfSS.ptr(), subStr1.ptr(), pos);

    botw::GuestLocal<botw::be<s32>> parsedVal;
    *parsedVal = -1;

    const u32 keyLen = botw::abi::call<u32>(kFnCalcSafeStringLength, keySS.ptr());
    botw::GuestLocal<GuestSafeString> subStr2;
    botw::abi::call<void>(kFnGetSafeStringPart, subStr1.ptr(), subStr2.ptr(), keyLen);

    const s32 parseRes = botw::abi::call<s32>(kFnTryParseS32, parsedVal.ptr(), subStr2.ptr(), 10);
    botw::abi::call<void>(kFnDestroyTrivialObject, subStr2.ptr(), 2u);

    if (parseRes != 1) {
        writeU32(entry, 0x34, 0u);
    } else {
        if (u8* raw = botw::abi::call<u8*>(kFnOperatorNewHeap, 0x54u, heap, 4u); raw != nullptr) {
            if (u8* obj = botw::abi::call<u8*>(kFnInitGuideTextEntry, raw); obj != nullptr) {
                botw::abi::call<void>(kFnCopyBufferedSafeString, offsetGuest(obj, 4), subStr1.ptr(),
                                      -1);
                writeS32(obj, 0x50, static_cast<s32>(*parsedVal));
                writePtr(entry, 0x34, obj);
            }
        }
    }

    botw::abi::call<void>(kFnDestroyTrivialObject, subStr1.ptr(), 2u);
    botw::abi::call<void>(kFnDestroyTrivialObject, keySS.ptr(), 2u);
    botw::abi::call<void>(kFnDestroyTrivialObject, sfSS.ptr(), 2u);
}

inline void initTargetPoolList(u8* listHead, s32 capacity) {
    writePtr(listHead, 4, listHead);
    writeS32(listHead, 8, 0);
    writePtr(listHead, 0, listHead);
    writeU32(listHead, 16, 0u);
    writeU32(listHead, 12, 0u);
    writeS32(listHead, 20, 0);

    u8* pool = offsetGuest(listHead, 24);
    writePtr(listHead, 12, pool);
    for (s32 i = 0; i < capacity - 1; ++i) {
        writePtr(pool, i * 28, offsetGuest(pool, (i + 1) * 28));
    }
    writeU32(pool, (capacity - 1) * 28, 0u);
    writePtr(listHead, 16, pool);
    writeS32(listHead, 20, capacity);
}

inline void populateTargetListFromByaml(u8* self, u8* targetList, GuestByamlIter* arrIter) {
    const s32 count = botw::abi::call<s32>(kFnByamlIterGetSize, arrIter);
    if (count <= 0)
        return;

    botw::GuestLocal<botw::be<u32>> strAddr;
    botw::GuestLocal<GuestSafeString> assignSS;
    botw::GuestLocal<GuestSafeString> lookupSS;

    for (s32 i = 0; i < count; ++i) {
        const s32 cap = readS32(targetList, 20);
        if (cap < count)
            break;
        if (readS32(targetList, 8) >= cap)
            continue;

        u8* entry = readPtr(targetList, 12);
        if (entry != nullptr) {
            writePtr(targetList, 12, readPtr(entry, 0));
            writeU32(entry, 0, kNullCharAddr);
            writeU32(entry, 4, kSafeStringVtbl);
            writeS32(entry, 12, -1);
            writeS32(entry, 8, -1);
            writeS32(entry, 16, -1);
            writeU32(entry, 20, 0u);
            writeU32(entry, 24, 0u);
            botw::abi::call<void>(kFnListNodeInsertFront, targetList, offsetGuest(entry, 20));
            writeS32(targetList, 8, readS32(targetList, 8) + 1);
        } else {
            botw::abi::call<void>(kFnListNodeInsertFront, targetList, 20u);
            writeS32(targetList, 8, readS32(targetList, 8) + 1);
            continue;
        }

        *strAddr = 0u;
        if (botw::abi::call<s32>(kFnByamlIterTryGetStringByIndex, arrIter, strAddr.ptr(), i) != 0) {
            assignSS->cstrAddr = static_cast<u32>(*strAddr);
            assignSS->vtblAddr = kSafeStringVtbl;
            botw::abi::call<void>(kFnSafeStringAssign, entry, assignSS.ptr());

            lookupSS->cstrAddr = static_cast<u32>(*strAddr);
            lookupSS->vtblAddr = kSafeStringVtbl;
            writeU32(entry, 8, botw::abi::call<u32>(kFnLookupMapTargetA, self, lookupSS.ptr()));

            lookupSS->cstrAddr = static_cast<u32>(*strAddr);
            lookupSS->vtblAddr = kSafeStringVtbl;
            writeU32(entry, 12, botw::abi::call<u32>(kFnLookupMapTargetB, self, lookupSS.ptr()));

            lookupSS->cstrAddr = static_cast<u32>(*strAddr);
            lookupSS->vtblAddr = kSafeStringVtbl;
            writeU32(entry, 16, botw::abi::call<u32>(kFnLookupMapTargetC, self, lookupSS.ptr()));
        }
    }
}

inline void initResourceFactoryBase(u8* obj, f32 oneVal) {
    writeU32(obj, 4, 0u);
    writePtr(obj, 8, obj);
    writeU32(obj, 0, 0u);
    writeU32(obj, 12, 0u);
    botw::abi::call<void>(kFnConstructDisposer, offsetGuest(obj, 16));
    writeU32(obj, 76, 0x1027a5dcu);
    writeU32(obj, 28, 0x1027a614u);

    if (u8* fixedStr = ensureSubObj(obj, 32, 0x2cu); fixedStr != nullptr) {
        writePtr(fixedStr, 0, offsetGuest(fixedStr, 12));
        writeU32(fixedStr, 4, kBufferedSafeStringVtbl);
        writeS32(fixedStr, 8, 32);
        botw::abi::call<void>(kFnAssureTerminationImpl, fixedStr);
        writeU32(fixedStr, 4, 0x10259c88u);
        *readPtr(fixedStr, 0) = readGuestU8(kNullCharAddr);
        writeU32(fixedStr, 4, 0x10259cb8u);
    }

    writeU32(obj, 28, 0x10259d50u);
    writeF32(obj, 80, oneVal);
    writeU32(obj, 76, 0x1025a0fcu);
    writeU32(obj, 84, 0u);
}

inline void registerResourceFactory(u8* heap, u32 allocSize, f32 oneVal, u32 vtbl4c, u32 vtbl1c,
                                    u32 subCtorAddr, u32 extStrAddr) {
    u8* obj = botw::abi::call<u8*>(kFnOperatorNewHeap, allocSize, heap, 4u);
    if (obj != nullptr) {
        initResourceFactoryBase(obj, oneVal);
        writeU32(obj, 76, vtbl4c);
        writeU32(obj, 28, vtbl1c);
        botw::abi::call<void>(subCtorAddr, offsetGuest(obj, 88));
    }
    botw::GuestLocal<GuestSafeString> extSS;
    extSS->cstrAddr = extStrAddr;
    extSS->vtblAddr = kSafeStringVtbl;
    botw::abi::call<void>(kFnRegisterResourceFactory, obj, extSS.ptr());
}

} // namespace detail_03059f50p2
#endif

namespace ksys {

s32 loadLocationData0304ad84(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50p2;

    botw::GuestLocal<GuestSafeString> pathSS;
    pathSS->cstrAddr = 0x1025a734u;
    pathSS->vtblAddr = kSafeStringVtbl;

    u8* handle = botw::abi::call<u8*>(kFnFindResourceHandle, pathSS.ptr());
    if (handle == nullptr || botw::abi::call<s32>(kFnIsResHandleLoaded, handle) == 0 ||
        botw::abi::call<s32>(kFnHasResHandleResource, handle) == 0)
        return 0;

    u8* res = botw::abi::call<u8*>(kFnGetResHandleResource, handle);
    botw::GuestLocal<GuestByamlIter> rootIter;
    if (!validateByamlResource(res, rootIter.ptr()))
        return 0;

    const u32 zeroF32Bits = readGuestU32(kZeroF32Addr);
    const f32 zeroF32 = readGuestF32(kZeroF32Addr);

    u8* markerList = offsetGuest(self, 0xc0);
    for (u8* node = readPtr(markerList, 4); node != markerList;) {
        u8* next = readPtr(node, 4);
        botw::abi::call<void>(kFnListNodeErase, node);
        writeS32(markerList, 8, readS32(markerList, 8) - 1);
        u8* entry = offsetGuest(node, -0x38);
        if (entry != nullptr) {
            u8* guide = readPtr(entry, 0x34);
            writeU32(entry, 0x10, 0u);
            writeU32(entry, 0x28, zeroF32Bits);
            writeU32(entry, 0x20, zeroF32Bits);
            writeU32(entry, 0x24, zeroF32Bits);
            writeS32(entry, 0x0c, -1);
            writeU32(entry, 0x04, 0u);
            writeU32(entry, 0x08, 0u);
            writeU32(entry, 0x18, 0u);
            writeS32(entry, 0x2c, -1);
            writeU32(entry, 0x1c, 0u);
            writeS32(entry, 0x30, -1);
            writeU32(entry, 0x00, 0u);
            entry[0x14] = 1u;
            if (guide != nullptr) {
                const u8* guideVtbl = readPtr(guide, 0);
                botw::abi::call<void>(readU32(guideVtbl, 0x1c), guide, 3u);
            }
        }
        writePtr(entry, 0, readPtr(markerList, 12));
        writePtr(markerList, 12, entry);
        node = next;
    }

    botw::GuestLocal<GuestByamlIter> markerIter;
    botw::abi::call<void>(kFnByamlIterCtorEmpty, markerIter.ptr());
    botw::abi::call<void>(kFnByamlIterGetByKey, rootIter.ptr(), markerIter.ptr(),
                          guestPtr(0x1025a774u));
    if (botw::abi::call<s32>(kFnByamlIterIsValid, markerIter.ptr()) == 0)
        return 0;

    const s32 markerCount = botw::abi::call<s32>(kFnByamlIterGetSize, markerIter.ptr());
    if (markerCount > 0) {
        const u8 nul = readGuestU8(kNullCharAddr);

        botw::GuestLocal<GuestByamlIter> elemIter;
        botw::GuestLocal<GuestVec3Bits> transVec;
        botw::GuestLocal<botw::be<u32>> iconStr;
        botw::GuestLocal<botw::be<u32>> msgStr;
        botw::GuestLocal<botw::be<u32>> saveFlagStr;
        botw::GuestLocal<botw::be<u32>> warpMapStr;
        botw::GuestLocal<botw::be<u32>> warpPosStr;
        botw::GuestLocal<botw::be<s32>> priorityVal;
        botw::GuestLocal<GuestSafeString> hashSS;
        botw::GuestLocal<GuestSafeString> iconSS;
        botw::GuestLocal<GuestSafeString> candSS;
        botw::GuestLocal<GuestSafeString> initSrcSS;
        botw::GuestLocal<GuestSafeString> saveFlagSS;
        botw::GuestLocal<GuestFixedSafeString64> fmtSS;

        for (s32 idx = 0; idx < markerCount; ++idx) {
            if (readS32(markerList, 20) < markerCount)
                break;

            botw::abi::call<void>(kFnByamlIterCtorEmpty, elemIter.ptr());
            botw::abi::call<void>(kFnByamlIterGetByIndex, markerIter.ptr(), elemIter.ptr(), idx);
            if (botw::abi::call<s32>(kFnByamlIterIsValid, elemIter.ptr()) == 0)
                continue;
            if (readS32(markerList, 8) >= readS32(markerList, 20))
                continue;

            u8* entry = readPtr(markerList, 12);
            if (entry != nullptr) {
                writePtr(markerList, 12, readPtr(entry, 0));
                writeU32(entry, 0x18, 0u);
                writeS32(entry, 0x0c, -1);
                writeU32(entry, 0x10, 0u);
                writeU32(entry, 0x08, 0u);
                writeU32(entry, 0x04, 0u);
                writeU32(entry, 0x00, 0u);
                entry[0x14] = 0u;
                writeU32(entry, 0x1c, 0u);
                if (u8* vec = ensureSubObj(entry, 0x20, 0x0cu); vec != nullptr) {
                    writeU32(vec, 4, zeroF32Bits);
                    writeU32(vec, 0, zeroF32Bits);
                    writeU32(vec, 8, zeroF32Bits);
                }
                writeU32(entry, 0x34, 0u);
                writeS32(entry, 0x2c, -1);
                writeS32(entry, 0x30, -1);
                writeU32(entry, 0x38, 0u);
                writeU32(entry, 0x3c, 0u);
                botw::abi::call<void>(kFnListNodeInsertFront, markerList, offsetGuest(entry, 0x38));
                writeS32(markerList, 8, readS32(markerList, 8) + 1);
            } else {
                botw::abi::call<void>(kFnListNodeInsertFront, markerList, 0x38u);
                writeS32(markerList, 8, readS32(markerList, 8) + 1);
                continue;
            }

            transVec->x = zeroF32Bits;
            transVec->y = zeroF32Bits;
            transVec->z = zeroF32Bits;
            *warpMapStr = 0u;
            *saveFlagStr = 0u;
            *iconStr = 0u;
            *warpPosStr = 0u;
            *msgStr = 0u;
            *priorityVal = -1;

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(), iconStr.ptr(),
                                     guestPtr(0x1025a6dcu)) != 0)
                writeU32(entry, 0x00, static_cast<u32>(*iconStr));

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(), msgStr.ptr(),
                                     guestPtr(0x1025a740u)) != 0)
                writeU32(entry, 0x04, static_cast<u32>(*msgStr));

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(),
                                     saveFlagStr.ptr(), guestPtr(0x1025a784u)) != 0) {
                writeU32(entry, 0x08, static_cast<u32>(*saveFlagStr));
                u8* gdtMgr = readGuestPtr(kGdtMgrGlobal);
                hashSS->cstrAddr = static_cast<u32>(*saveFlagStr);
                hashSS->vtblAddr = kSafeStringVtbl;
                callAssureTermFixed(kSafeStringVtbl, hashSS.ptr());
                const u32 hash = botw::abi::call<u32>(kFnCalcStringHash,
                                                      guestPtr(static_cast<u32>(hashSS->cstrAddr)));
                const u32 flagIdx = botw::abi::call<u32>(kFnLookupFlagIndex16,
                                                         readPtr(readPtr(gdtMgr, 0x70c), 0), hash);
                writeU32(entry, 0x0c, (readU32(gdtMgr, 0x740) << 24) | flagIdx);
            }

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(),
                                     warpMapStr.ptr(), guestPtr(0x1025a6ecu)) != 0)
                writeU32(entry, 0x18, static_cast<u32>(*warpMapStr));

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(),
                                     warpPosStr.ptr(), guestPtr(0x1025a6fcu)) != 0)
                writeU32(entry, 0x1c, static_cast<u32>(*warpPosStr));

            if (botw::abi::call<s32>(kFnByamlIterTryGetVec3ByKey, transVec.ptr(), elemIter.ptr(),
                                     guestPtr(0x1025a74cu)) != 0) {
                writeU32(entry, 0x20, static_cast<u32>(transVec->x));
                writeU32(entry, 0x24, static_cast<u32>(transVec->y));
                writeU32(entry, 0x28, static_cast<u32>(transVec->z));
            }

            if (botw::abi::call<s32>(kFnByamlIterTryGetIntByKey, elemIter.ptr(), priorityVal.ptr(),
                                     guestPtr(0x1025a790u)) != 0)
                writeS32(entry, 0x2c, static_cast<s32>(*priorityVal));

            const u32 iconAddr = static_cast<u32>(*iconStr);
            if (iconAddr == 0u) {
                writeS32(entry, 0x30, -1);
                writeU32(entry, 0x34, 0u);
                continue;
            }

            for (u32 iconIdx = 0u; iconIdx < 46u; ++iconIdx) {
                iconSS->cstrAddr = iconAddr;
                iconSS->vtblAddr = kSafeStringVtbl;

                if (readGuestU32(0x104865d0u) == 0u) {
                    writeGuestU32(0x104865d0u, 1u);
                    writeGuestU32(0x10491bbcu, 0u);
                }

                if (readGuestU32(0x10491bbcu) == 0u) {
                    u8* cs = botw::abi::call<u8*>(kFnGetEnumInitMutex);
                    botw::abi::call<void>(kFnLockCriticalSection, cs);
                    if (readGuestU32(0x10491bbcu) == 0u) {
                        u8* enumStr = guestPtr(0x10491bc0u);
                        if (readGuestU32(0x104865d4u) == 0u) {
                            writeGuestU32(0x104865d4u, 1u);
                            writeU32(enumStr, 0, 0x10491bccu);
                            writeU32(enumStr, 4, kBufferedSafeStringVtbl);
                            writeS32(enumStr, 8, 501);
                            botw::abi::call<void>(kFnAssureTerminationImpl, enumStr);
                            writeU32(enumStr, 4, 0x10259de0u);

                            initSrcSS->cstrAddr = 0x1025a424u;
                            initSrcSS->vtblAddr = kSafeStringVtbl;
                            copySafeStringClamped(readPtr(enumStr, 0), readS32(enumStr, 8),
                                                  initSrcSS.ptr(), nul);

                            writeU32(enumStr, 4, 0x10259e10u);
                            botw::abi::call<void>(kFnRegisterAtExit, guestPtr(0x1046bd9cu));
                        }

                        callAssureTerm(enumStr);
                        const u32 enumBufAddr = readU32(enumStr, 0);
                        s32 enumLen = 0;
                        bool overflow = false;
                        while (readGuestU8(enumBufAddr + static_cast<u32>(enumLen)) != nul) {
                            ++enumLen;
                            if (enumLen > 0x80000) {
                                overflow = true;
                                break;
                            }
                        }
                        if (!overflow && enumLen == 500) {
                            callAssureTerm(enumStr);
                            botw::abi::call<void>(kFnParseEnumTextTable, guestPtr(0x10491998u),
                                                  readPtr(enumStr, 0), 46u);
                        }
                        writeGuestU32(0x10491bbcu, 0x10491998u);
                    }
                    botw::abi::call<void>(kFnUnlockCriticalSection, cs);
                }

                const u32 tableAddr = readGuestU32(0x10491bbcu);
                candSS->cstrAddr = readGuestU32(tableAddr + iconIdx * 4u);
                candSS->vtblAddr = kSafeStringVtbl;

                callAssureTermFixed(kSafeStringVtbl, iconSS.ptr());
                callAssureTerm(iconSS.ptr());
                const u32 lhsBefore = static_cast<u32>(iconSS->cstrAddr);
                callAssureTerm(candSS.ptr());
                const u32 rhsAddr = static_cast<u32>(candSS->cstrAddr);

                bool matched = (lhsBefore == rhsAddr);
                if (!matched) {
                    u32 p1 = static_cast<u32>(iconSS->cstrAddr);
                    u32 p2 = rhsAddr;
                    for (s32 k = 0; k < 0x80001; ++k) {
                        const u8 c1 = readGuestU8(p1);
                        const u8 c2 = readGuestU8(p2);
                        if (c1 != c2)
                            break;
                        if (c1 == nul) {
                            matched = true;
                            break;
                        }
                        ++p1;
                        ++p2;
                    }
                }

                if (matched) {
                    if (iconIdx < 44u)
                        writeU32(entry, 0x30, iconIdx);
                    break;
                }
            }

            u32 iconType = readU32(entry, 0x30);
            if (iconType == 2u) {
                const u32 sfAddr = readU32(entry, 8);
                saveFlagSS->cstrAddr = sfAddr;
                saveFlagSS->vtblAddr = kSafeStringVtbl;

                bool prefixMatch = true;
                u32 prefixAddr = 0x1025a79cu;
                u32 k = 0u;
                for (u8 pc = readGuestU8(prefixAddr); pc != nul;
                     ++prefixAddr, pc = readGuestU8(prefixAddr), ++k) {
                    if (readGuestU8(sfAddr + k) != pc) {
                        prefixMatch = false;
                        break;
                    }
                }
                if (!prefixMatch)
                    continue;

                for (s32 dungeonNum = 120; dungeonNum < 136; ++dungeonNum) {
                    botw::abi::call<void>(kFnFormatFixedSafeString64, fmtSS.ptr(),
                                          guestPtr(0x1025a71cu), dungeonNum);
                    callAssureTerm(reinterpret_cast<u8*>(fmtSS.ptr()));
                    const u32 fmtAddr = static_cast<u32>(fmtSS->cstrAddr);

                    s32 fmtLen = 0;
                    bool fmtOverflow = false;
                    while (readGuestU8(fmtAddr + static_cast<u32>(fmtLen)) != nul) {
                        ++fmtLen;
                        if (fmtLen > 0x80000) {
                            fmtOverflow = true;
                            break;
                        }
                    }
                    if (fmtOverflow || fmtLen == 0) {
                        writeU32(entry, 0x30, 43u);
                        break;
                    }

                    const u32 sfBaseBefore = static_cast<u32>(saveFlagSS->cstrAddr);
                    callAssureTerm(saveFlagSS.ptr());
                    const s32 sfLen = calcCStringLen(static_cast<u32>(saveFlagSS->cstrAddr), nul);
                    if (sfLen < fmtLen)
                        continue;

                    bool suffixMatch = true;
                    const u32 startOff = static_cast<u32>(sfLen - fmtLen);
                    for (s32 j = 0; j < fmtLen; ++j) {
                        if (readGuestU8(sfBaseBefore + startOff + static_cast<u32>(j)) !=
                            readGuestU8(fmtAddr + static_cast<u32>(j))) {
                            suffixMatch = false;
                            break;
                        }
                    }
                    if (suffixMatch) {
                        writeU32(entry, 0x30, 43u);
                        break;
                    }
                }

                iconType = readU32(entry, 0x30);
            }

            if (iconType == 2u || iconType == 43u) {
                parseDungeonGuideEntry(entry, static_cast<u32>(*saveFlagStr), heap, nul);
            } else if (iconType == 3u) {
                parseMapTowerGuideEntry(entry, static_cast<u32>(*saveFlagStr), heap, nul);
            } else {
                writeU32(entry, 0x34, 0u);
            }
        }
    }

    u8* ptrList = offsetGuest(self, 0x28190);
    botw::abi::call<void>(kFnClearLocationPointers, ptrList);

    botw::GuestLocal<GuestByamlIter> ptrIter;
    botw::abi::call<void>(kFnByamlIterCtorEmpty, ptrIter.ptr());
    botw::abi::call<void>(kFnByamlIterGetByKey, rootIter.ptr(), ptrIter.ptr(),
                          guestPtr(0x1025a70cu));
    if (botw::abi::call<s32>(kFnByamlIterIsValid, ptrIter.ptr()) == 0)
        return 0;

    const s32 ptrCount = botw::abi::call<s32>(kFnByamlIterGetSize, ptrIter.ptr());
    if (ptrCount > 0) {
        botw::GuestLocal<GuestByamlIter> elemIter;
        botw::GuestLocal<GuestLocationPointerBuf> tempNode;
        botw::GuestLocal<GuestVec3Bits> transVec;
        botw::GuestLocal<botw::be<s32>> showLevel;
        botw::GuestLocal<botw::be<s32>> pointerType;
        botw::GuestLocal<botw::be<u32>> msgId;
        botw::GuestLocal<botw::be<u32>> saveFlag;
        botw::GuestLocal<botw::be<s32>> priority;
        botw::GuestLocal<GuestSafeString> tempSS;

        for (s32 idx = 0; idx < ptrCount; ++idx) {
            if (botw::abi::call<s32>(kFnGetLocationPointerCap, ptrList) < ptrCount)
                break;

            botw::abi::call<void>(kFnByamlIterCtorEmpty, elemIter.ptr());
            botw::abi::call<void>(kFnByamlIterGetByIndex, ptrIter.ptr(), elemIter.ptr(), idx);
            if (botw::abi::call<s32>(kFnByamlIterIsValid, elemIter.ptr()) == 0)
                continue;

            u8* nodeBytes = tempNode->bytes;
            botw::abi::call<void>(kFnCtorLocationPointer, nodeBytes);
            *showLevel = -1;
            *pointerType = -1;
            *msgId = 0u;
            botw::abi::call<void>(kFnInitVec3f, transVec.ptr(), zeroF32, zeroF32, zeroF32);
            *saveFlag = 0u;
            *priority = -1;

            if (botw::abi::call<s32>(kFnByamlIterTryGetIntByKey, elemIter.ptr(), showLevel.ptr(),
                                     guestPtr(0x1025a758u)) != 0)
                writeS32(nodeBytes, 0, static_cast<s32>(*showLevel));

            if (botw::abi::call<s32>(kFnByamlIterTryGetIntByKey, elemIter.ptr(), pointerType.ptr(),
                                     guestPtr(0x1025a728u)) != 0)
                writeS32(nodeBytes, 4, static_cast<s32>(*pointerType));

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(), msgId.ptr(),
                                     guestPtr(0x1025a740u)) != 0)
                writeU32(nodeBytes, 8, static_cast<u32>(*msgId));

            if (botw::abi::call<s32>(kFnByamlIterTryGetVec3ByKey, transVec.ptr(), elemIter.ptr(),
                                     guestPtr(0x1025a74cu)) != 0)
                botw::abi::call<void>(kFnCopyVec3f, offsetGuest(nodeBytes, 12), transVec.ptr());

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(), saveFlag.ptr(),
                                     guestPtr(0x1025a784u)) != 0) {
                writeU32(nodeBytes, 28, static_cast<u32>(*saveFlag));
                u8* ss = botw::abi::call<u8*>(kFnConstructSafeString, tempSS.ptr(),
                                              guestPtr(static_cast<u32>(*saveFlag)), 0u);
                const u32 flagId =
                    botw::abi::call<u32>(kFnLookupLocationFlag, readGuestPtr(kGdtMgrGlobal), ss);
                botw::abi::call<void>(kFnDestroyTrivialObject, tempSS.ptr(), 2u);
                writeU32(nodeBytes, 32, flagId);
            }

            if (botw::abi::call<s32>(kFnByamlIterTryGetIntByKey, elemIter.ptr(), priority.ptr(),
                                     guestPtr(0x1025a7bcu)) != 0)
                writeS32(nodeBytes, 44, static_cast<s32>(*priority));

            if (readU32(nodeBytes, 8) == 0u) {
                botw::abi::call<void>(kFnDtorLocationPointer, nodeBytes, 2u);
                continue;
            }

            u8* slot = botw::abi::call<u8*>(kFnAllocLocationPointer, ptrList);
            if (slot == nullptr) {
                botw::abi::call<void>(kFnDtorLocationPointer, nodeBytes, 2u);
                break;
            }

            writeU32(slot, 0, readU32(nodeBytes, 0));
            writeU32(slot, 4, readU32(nodeBytes, 4));
            writeU32(slot, 8, readU32(nodeBytes, 8));
            botw::abi::call<void>(kFnCopyVec3f, offsetGuest(slot, 12), offsetGuest(nodeBytes, 12));
            writeU32(slot, 28, readU32(nodeBytes, 28));
            writeU32(slot, 32, readU32(nodeBytes, 32));
            writeU32(slot, 44, readU32(nodeBytes, 44));

            if (readU32(nodeBytes, 0) == 4u) {
                u8* slot2 = botw::abi::call<u8*>(kFnAllocLocationPointer, ptrList);
                if (slot2 == nullptr) {
                    botw::abi::call<void>(kFnDtorLocationPointer, nodeBytes, 2u);
                    break;
                }
                writeU32(slot2, 0, 8u);
                writeU32(slot2, 4, readU32(nodeBytes, 4));
                writeU32(slot2, 8, readU32(nodeBytes, 8));
                botw::abi::call<void>(kFnCopyVec3f, offsetGuest(slot2, 12),
                                      offsetGuest(nodeBytes, 12));
                writeU32(slot2, 28, readU32(nodeBytes, 28));
                writeU32(slot2, 32, readU32(nodeBytes, 32));
                writeU32(slot2, 44, readU32(nodeBytes, 44));
            }

            botw::abi::call<void>(kFnDtorLocationPointer, nodeBytes, 2u);
        }
    }

    u8* korokList = offsetGuest(self, 0x35c68);
    botw::abi::call<void>(kFnClearKorokLocations, korokList);

    botw::GuestLocal<GuestByamlIter> korokIter;
    botw::abi::call<void>(kFnByamlIterCtorEmpty, korokIter.ptr());
    botw::abi::call<void>(kFnByamlIterGetByKey, rootIter.ptr(), korokIter.ptr(),
                          guestPtr(0x1025a764u));
    if (botw::abi::call<s32>(kFnByamlIterIsValid, korokIter.ptr()) == 0)
        return 0;

    const s32 korokCount = botw::abi::call<s32>(kFnByamlIterGetSize, korokIter.ptr());
    if (korokCount > 0) {
        botw::GuestLocal<GuestByamlIter> elemIter;
        botw::GuestLocal<GuestKorokLocationBuf> tempKorok;
        botw::GuestLocal<GuestVec3Bits> transVec;
        botw::GuestLocal<botw::be<u32>> flagStr;
        botw::GuestLocal<GuestSafeString> tempSS;

        for (s32 idx = 0; idx < korokCount; ++idx) {
            if (botw::abi::call<s32>(kFnGetKorokLocationCap, korokList) < korokCount)
                break;

            botw::abi::call<void>(kFnByamlIterCtorEmpty, elemIter.ptr());
            botw::abi::call<void>(kFnByamlIterGetByIndex, korokIter.ptr(), elemIter.ptr(), idx);
            if (botw::abi::call<s32>(kFnByamlIterIsValid, elemIter.ptr()) == 0)
                continue;

            u8* korokBytes = tempKorok->bytes;
            botw::abi::call<void>(kFnCtorKorokLocation, korokBytes);
            *flagStr = 0u;
            botw::abi::call<void>(kFnInitVec3f, transVec.ptr(), zeroF32, zeroF32, zeroF32);

            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(), flagStr.ptr(),
                                     guestPtr(0x1025a6e4u)) != 0) {
                writeU32(korokBytes, 0, static_cast<u32>(*flagStr));
                u8* ss = botw::abi::call<u8*>(kFnConstructSafeString, tempSS.ptr(),
                                              guestPtr(static_cast<u32>(*flagStr)), 0u);
                const u32 flagId =
                    botw::abi::call<u32>(kFnLookupKorokFlag, readGuestPtr(kGdtMgrGlobal), ss);
                botw::abi::call<void>(kFnDestroyTrivialObject, tempSS.ptr(), 2u);
                writeU32(korokBytes, 4, flagId);
            }

            if (botw::abi::call<s32>(kFnByamlIterTryGetVec3ByKey, transVec.ptr(), elemIter.ptr(),
                                     guestPtr(0x1025a74cu)) != 0)
                botw::abi::call<void>(kFnCopyVec3f, offsetGuest(korokBytes, 8), transVec.ptr());

            if (readU32(korokBytes, 0) == 0u) {
                botw::abi::call<void>(kFnDtorKorokLocation, korokBytes, 2u);
                continue;
            }

            u8* slot = botw::abi::call<u8*>(kFnAllocKorokLocation, korokList);
            if (slot == nullptr) {
                botw::abi::call<void>(kFnDtorKorokLocation, korokBytes, 2u);
                return 1;
            }

            writeU32(slot, 0, readU32(korokBytes, 0));
            writeU32(slot, 4, readU32(korokBytes, 4));
            botw::abi::call<void>(kFnCopyVec3f, offsetGuest(slot, 8), offsetGuest(korokBytes, 8));
            botw::abi::call<void>(kFnDtorKorokLocation, korokBytes, 2u);
        }
    }

    return 1;
#else
    static_cast<void>(self);
    static_cast<void>(heap);
    return 0;
#endif
}

s32 loadMapMaskData0304d550(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50p2;

    u8* resHandle = offsetGuest(self, 0x407cc);
    if (botw::abi::call<s32>(kFnIsResHandleLoaded, resHandle) == 0 ||
        botw::abi::call<s32>(kFnHasResHandleResource, resHandle) == 0)
        return 0;

    u8* res = botw::abi::call<u8*>(kFnGetResHandleResource, resHandle);
    botw::GuestLocal<GuestByamlIter> rootIter;
    if (!validateByamlResource(res, rootIter.ptr()))
        return 0;

    u8* mainList = offsetGuest(self, 0x3c9e0);
    for (u8* node = readPtr(mainList, 4); node != mainList;) {
        u8* next = readPtr(node, 4);
        botw::abi::call<void>(kFnListNodeErase, node);
        writeS32(mainList, 8, readS32(mainList, 8) - 1);
        u8* entry = offsetGuest(node, -0x2d4);
        writePtr(entry, 0, readPtr(mainList, 12));
        writePtr(mainList, 12, entry);
        node = next;
    }

    botw::GuestLocal<GuestByamlIter> listIter;
    botw::abi::call<void>(kFnByamlIterCtorEmpty, listIter.ptr());
    botw::abi::call<void>(kFnByamlIterGetByKey, rootIter.ptr(), listIter.ptr(),
                          guestPtr(0x1025a878u));
    if (botw::abi::call<s32>(kFnByamlIterIsValid, listIter.ptr()) == 0)
        return 0;

    const s32 listCount = botw::abi::call<s32>(kFnByamlIterGetSize, listIter.ptr());
    if (listCount > 0) {
        botw::GuestLocal<GuestByamlIter> elemIter;
        for (s32 idx = 0; idx < listCount; ++idx) {
            if (readS32(mainList, 20) < listCount)
                break;

            botw::abi::call<void>(kFnByamlIterCtorEmpty, elemIter.ptr());
            botw::abi::call<void>(kFnByamlIterGetByIndex, listIter.ptr(), elemIter.ptr(), idx);
            if (botw::abi::call<s32>(kFnByamlIterIsValid, elemIter.ptr()) == 0)
                return 0;

            if (readS32(mainList, 8) >= readS32(mainList, 20))
                continue;

            u8* entry = readPtr(mainList, 12);
            if (entry != nullptr) {
                writePtr(mainList, 12, readPtr(entry, 0));
                initTargetPoolList(entry, 25);
                writeU32(entry, 0x2d4, 0u);
                writeU32(entry, 0x2d8, 0u);
                botw::abi::call<void>(kFnListNodeInsertFront, mainList, offsetGuest(entry, 0x2d4));
                writeS32(mainList, 8, readS32(mainList, 8) + 1);
                populateTargetListFromByaml(self, entry, elemIter.ptr());
            } else {
                botw::abi::call<void>(kFnListNodeInsertFront, mainList, 0x2d4u);
                writeS32(mainList, 8, readS32(mainList, 8) + 1);
            }
        }
    }

    u8* maskList = offsetGuest(self, 0x3f4dc);
    for (u8* node = readPtr(maskList, 4); node != maskList;) {
        u8* next = readPtr(node, 4);
        botw::abi::call<void>(kFnListNodeErase, node);
        writeS32(maskList, 8, readS32(maskList, 8) - 1);
        u8* entry = offsetGuest(node, -4);
        if (entry != nullptr)
            writeU16(entry, 0, 0u);
        writePtr(entry, 0, readPtr(maskList, 12));
        writePtr(maskList, 12, entry);
        node = next;
    }

    botw::GuestLocal<GuestByamlIter> maskIter;
    botw::abi::call<void>(kFnByamlIterCtorEmpty, maskIter.ptr());
    botw::abi::call<void>(kFnByamlIterGetByKey, rootIter.ptr(), maskIter.ptr(),
                          guestPtr(0x1025a880u));
    if (botw::abi::call<s32>(kFnByamlIterIsValid, maskIter.ptr()) == 0)
        return 0;

    const s32 maskInitCap = readS32(maskList, 20);
    if (maskInitCap > 0) {
        const u8 nul = readGuestU8(kNullCharAddr);
        botw::GuestLocal<GuestFixedSafeString32> keySS;
        botw::GuestLocal<botw::be<u32>> maskVal;
        botw::GuestLocal<GuestLocalTargetList> localTargets;

        for (s32 idx = 0; idx < maskInitCap; ++idx) {
            const s32 curCap = readS32(maskList, 20);
            if (curCap < maskInitCap)
                break;
            if (readS32(maskList, 8) >= curCap)
                continue;

            u8* entry = readPtr(maskList, 12);
            if (entry != nullptr) {
                writePtr(maskList, 12, readPtr(entry, 0));
                writeU32(entry, 8, 0u);
                writeU32(entry, 4, 0u);
                writeU16(entry, 0, 0u);
                botw::abi::call<void>(kFnListNodeInsertFront, maskList, offsetGuest(entry, 4));
                writeS32(maskList, 8, readS32(maskList, 8) + 1);
            } else {
                botw::abi::call<void>(kFnListNodeInsertFront, maskList, 4u);
                writeS32(maskList, 8, readS32(maskList, 8) + 1);
                continue;
            }

            keySS->cstrAddr = botw::host_to_guest(keySS->buf);
            keySS->vtblAddr = kBufferedSafeStringVtbl;
            keySS->bufSize = 32;
            botw::abi::call<void>(kFnAssureTerminationImpl, keySS.ptr());
            *guestPtr(static_cast<u32>(keySS->cstrAddr)) = nul;
            keySS->vtblAddr = 0x10259cb8u;
            botw::abi::call<void>(kFnFormatMaskKey, self, keySS.ptr(), idx);

            *maskVal = 0u;
            callAssureTerm(reinterpret_cast<u8*>(keySS.ptr()));
            if (botw::abi::call<s32>(kFnByamlIterTryGetUIntByKey, maskIter.ptr(), maskVal.ptr(),
                                     guestPtr(static_cast<u32>(keySS->cstrAddr))) != 0) {
                writeU16(entry, 0, static_cast<u16>(static_cast<u32>(*maskVal)));
                continue;
            }

            u8* localHead = localTargets->bytes;
            for (u32 bitIdx = 0u; bitIdx < 15u; ++bitIdx) {
                u8* srcList = botw::abi::call<u8*>(kFnGetMapMaskTargetList,
                                                   readGuestPtr(kUiMgrGlobal), bitIdx);
                initTargetPoolList(localHead, 25);

                if (localHead != srcList) {
                    const s32 srcCount = readS32(srcList, 8);
                    s32 copyCount = srcCount > 25 ? 25 : srcCount;
                    u8* srcItem = nullptr;
                    if (srcCount > 0) {
                        u8* firstNode = readPtr(srcList, 4);
                        if (firstNode != nullptr)
                            srcItem = offsetGuest(firstNode, -20);
                    }

                    while (copyCount > 0 && srcItem != nullptr) {
                        if (readS32(localHead, 8) < readS32(localHead, 20)) {
                            u8* dst = readPtr(localHead, 12);
                            if (dst != nullptr) {
                                writePtr(localHead, 12, readPtr(dst, 0));
                                writeU32(dst, 4, kSafeStringVtbl);
                                writeU32(dst, 0, readU32(srcItem, 0));
                                writeU32(dst, 8, readU32(srcItem, 8));
                                writeU32(dst, 12, readU32(srcItem, 12));
                                writeU32(dst, 16, readU32(srcItem, 16));
                                writeU32(dst, 20, 0u);
                                writeU32(dst, 24, 0u);
                                botw::abi::call<void>(kFnListNodeInsertFront, localHead,
                                                      offsetGuest(dst, 20));
                                writeS32(localHead, 8, readS32(localHead, 8) + 1);
                            } else {
                                botw::abi::call<void>(kFnListNodeInsertFront, localHead, 20u);
                                writeS32(localHead, 8, readS32(localHead, 8) + 1);
                            }
                        }

                        u8* nextNode = readPtr(srcItem, 24);
                        srcItem = (nextNode == srcList) ? nullptr : offsetGuest(nextNode, -20);
                        --copyCount;
                    }
                }

                bool found = false;
                u8* endMarker = offsetGuest(localHead, -20);
                for (u8* item = offsetGuest(readPtr(localHead, 4), -20); item != endMarker;
                     item = offsetGuest(readPtr(item, 24), -20)) {
                    if (readU32(item, 8) == static_cast<u32>(idx)) {
                        writeU16(entry, 0, static_cast<u16>(1u << bitIdx));
                        found = true;
                        break;
                    }
                }
                if (found)
                    break;
            }
        }
    }

    u8* subList = offsetGuest(self, 0x3fa94);
    botw::GuestLocal<GuestSafeString> clearSS;
    for (u8* node = readPtr(subList, 4); node != subList;) {
        u8* next = readPtr(node, 4);
        botw::abi::call<void>(kFnListNodeErase, node);
        writeS32(subList, 8, readS32(subList, 8) - 1);
        u8* entry = offsetGuest(node, -0x94);
        if (entry != nullptr) {
            clearSS->cstrAddr = kNullCharAddr;
            clearSS->vtblAddr = kSafeStringVtbl;
            botw::abi::call<void>(kFnSafeStringAssign, entry, clearSS.ptr());
            writeS32(entry, 8, -1);
        }
        writePtr(entry, 0, readPtr(subList, 12));
        writePtr(subList, 12, entry);
        node = next;
    }

    botw::GuestLocal<GuestByamlIter> subListIter;
    botw::abi::call<void>(kFnByamlIterCtorEmpty, subListIter.ptr());
    botw::abi::call<void>(kFnByamlIterGetByKey, rootIter.ptr(), subListIter.ptr(),
                          guestPtr(0x1025a860u));
    if (botw::abi::call<s32>(kFnByamlIterIsValid, subListIter.ptr()) == 0)
        return 0;

    const s32 subListCount = botw::abi::call<s32>(kFnByamlIterGetSize, subListIter.ptr());
    if (subListCount > 0) {
        botw::GuestLocal<GuestByamlIter> elemIter;
        botw::GuestLocal<GuestByamlIter> targetsIter;
        botw::GuestLocal<botw::be<u32>> flagNameAddr;
        botw::GuestLocal<GuestSafeString> tempSS;
        botw::GuestLocal<GuestSafeString> hashSS;

        for (s32 idx = 0; idx < subListCount; ++idx) {
            if (readS32(subList, 20) < subListCount)
                break;

            botw::abi::call<void>(kFnByamlIterCtorEmpty, elemIter.ptr());
            botw::abi::call<void>(kFnByamlIterGetByIndex, subListIter.ptr(), elemIter.ptr(), idx);
            if (botw::abi::call<s32>(kFnByamlIterIsValid, elemIter.ptr()) == 0)
                return 0;

            if (readS32(subList, 8) >= readS32(subList, 20))
                continue;

            u8* entry = readPtr(subList, 12);
            if (entry != nullptr) {
                writePtr(subList, 12, readPtr(entry, 0));
                writeU32(entry, 0, kNullCharAddr);
                writeU32(entry, 4, kSafeStringVtbl);
                writeS32(entry, 8, -1);
                if (u8* inner = ensureSubObj(entry, 12, 0x88u); inner != nullptr)
                    initTargetPoolList(inner, 4);
                writeU32(entry, 0x94, 0u);
                writeU32(entry, 0x98, 0u);
                botw::abi::call<void>(kFnListNodeInsertFront, subList, offsetGuest(entry, 0x94));
                writeS32(subList, 8, readS32(subList, 8) + 1);
            } else {
                botw::abi::call<void>(kFnListNodeInsertFront, subList, 0x94u);
                writeS32(subList, 8, readS32(subList, 8) + 1);
                continue;
            }

            *flagNameAddr = 0u;
            if (botw::abi::call<s32>(kFnByamlIterTryGetStringByKey, elemIter.ptr(),
                                     flagNameAddr.ptr(), guestPtr(0x1025a89cu)) != 0) {
                tempSS->cstrAddr = static_cast<u32>(*flagNameAddr);
                tempSS->vtblAddr = kSafeStringVtbl;
                botw::abi::call<void>(kFnSafeStringAssign, entry, tempSS.ptr());

                u8* gdtMgr = readGuestPtr(kGdtMgrGlobal);
                hashSS->cstrAddr = static_cast<u32>(*flagNameAddr);
                hashSS->vtblAddr = kSafeStringVtbl;
                callAssureTermFixed(kSafeStringVtbl, hashSS.ptr());
                const u32 hash = botw::abi::call<u32>(kFnCalcStringHash,
                                                      guestPtr(static_cast<u32>(hashSS->cstrAddr)));
                const u32 flagIdx = botw::abi::call<u32>(kFnLookupFlagIndex4,
                                                         readPtr(readPtr(gdtMgr, 0x70c), 0), hash);
                writeU32(entry, 8, (readU32(gdtMgr, 0x740) << 24) | flagIdx);
            }

            u8* innerList = offsetGuest(entry, 12);
            for (u8* node = readPtr(innerList, 4); node != innerList;) {
                u8* next = readPtr(node, 4);
                botw::abi::call<void>(kFnListNodeErase, node);
                writeS32(innerList, 8, readS32(innerList, 8) - 1);
                u8* sub = offsetGuest(node, -20);
                if (sub != nullptr) {
                    clearSS->cstrAddr = kNullCharAddr;
                    clearSS->vtblAddr = kSafeStringVtbl;
                    botw::abi::call<void>(kFnSafeStringAssign, sub, clearSS.ptr());
                    writeS32(sub, 8, -1);
                    writeS32(sub, 12, -1);
                    writeS32(sub, 16, -1);
                }
                writePtr(sub, 0, readPtr(innerList, 12));
                writePtr(innerList, 12, sub);
                node = next;
            }

            botw::abi::call<void>(kFnByamlIterCtorEmpty, targetsIter.ptr());
            botw::abi::call<void>(kFnByamlIterGetByKey, elemIter.ptr(), targetsIter.ptr(),
                                  guestPtr(0x1025a868u));
            if (botw::abi::call<s32>(kFnByamlIterIsValid, targetsIter.ptr()) == 0)
                return 0;

            populateTargetListFromByaml(self, innerList, targetsIter.ptr());
        }
    }

    u8* subMaskList = offsetGuest(self, 0x400c4);
    for (u8* node = readPtr(subMaskList, 4); node != subMaskList;) {
        u8* next = readPtr(node, 4);
        botw::abi::call<void>(kFnListNodeErase, node);
        writeS32(subMaskList, 8, readS32(subMaskList, 8) - 1);
        u8* entry = offsetGuest(node, -4);
        if (entry != nullptr) {
            writeU16(entry, 2, 0u);
            writeU16(entry, 0, 0u);
        }
        writePtr(entry, 0, readPtr(subMaskList, 12));
        writePtr(subMaskList, 12, entry);
        node = next;
    }

    botw::GuestLocal<GuestByamlIter> subMaskIter;
    botw::abi::call<void>(kFnByamlIterCtorEmpty, subMaskIter.ptr());
    botw::abi::call<void>(kFnByamlIterGetByKey, rootIter.ptr(), subMaskIter.ptr(),
                          guestPtr(0x1025a890u));
    if (botw::abi::call<s32>(kFnByamlIterIsValid, subMaskIter.ptr()) == 0)
        return 0;

    const s32 subMaskInitCap = readS32(subMaskList, 20);
    if (subMaskInitCap > 0) {
        const u8 nul = readGuestU8(kNullCharAddr);
        botw::GuestLocal<GuestFixedSafeString32> keySS;
        botw::GuestLocal<GuestByamlIter> infoIter;
        botw::GuestLocal<botw::be<u32>> filterVal;
        botw::GuestLocal<botw::be<u32>> subMaskVal;

        for (s32 idx = 0; idx < subMaskInitCap; ++idx) {
            const s32 curCap = readS32(subMaskList, 20);
            if (curCap < subMaskInitCap)
                break;
            if (readS32(subMaskList, 8) >= curCap)
                continue;

            u8* entry = readPtr(subMaskList, 12);
            if (entry != nullptr) {
                writePtr(subMaskList, 12, readPtr(entry, 0));
                writeU32(entry, 8, 0u);
                writeU16(entry, 2, 0u);
                writeU16(entry, 0, 0u);
                writeU32(entry, 4, 0u);
                botw::abi::call<void>(kFnListNodeInsertFront, subMaskList, offsetGuest(entry, 4));
                writeS32(subMaskList, 8, readS32(subMaskList, 8) + 1);
            } else {
                botw::abi::call<void>(kFnListNodeInsertFront, subMaskList, 4u);
                writeS32(subMaskList, 8, readS32(subMaskList, 8) + 1);
                continue;
            }

            keySS->cstrAddr = botw::host_to_guest(keySS->buf);
            keySS->vtblAddr = kBufferedSafeStringVtbl;
            keySS->bufSize = 32;
            botw::abi::call<void>(kFnAssureTerminationImpl, keySS.ptr());
            *guestPtr(static_cast<u32>(keySS->cstrAddr)) = nul;
            keySS->vtblAddr = 0x10259cb8u;
            botw::abi::call<void>(kFnFormatMaskKey, self, keySS.ptr(), idx);

            botw::abi::call<void>(kFnByamlIterCtorEmpty, infoIter.ptr());
            callAssureTerm(reinterpret_cast<u8*>(keySS.ptr()));
            if (botw::abi::call<s32>(kFnByamlIterGetByKey, subMaskIter.ptr(), infoIter.ptr(),
                                     guestPtr(static_cast<u32>(keySS->cstrAddr))) == 0) {
                writeU16(entry, 0, 0u);
                writeU16(entry, 2, 0u);
            } else {
                *filterVal = 0u;
                *subMaskVal = 0u;
                const u16 filter = botw::abi::call<s32>(kFnByamlIterTryGetUIntByKey, infoIter.ptr(),
                                                        filterVal.ptr(), guestPtr(0x1025a888u)) != 0
                                       ? static_cast<u16>(static_cast<u32>(*filterVal))
                                       : 0u;
                writeU16(entry, 0, filter);

                const u16 subMask =
                    botw::abi::call<s32>(kFnByamlIterTryGetUIntByKey, infoIter.ptr(),
                                         subMaskVal.ptr(), guestPtr(0x1025a870u)) != 0
                        ? static_cast<u16>(static_cast<u32>(*subMaskVal))
                        : 0u;
                writeU16(entry, 2, subMask);
            }
        }
    }

    return 1;
#else
    static_cast<void>(self);
    return 0;
#endif
}

void initializeUiManager0304e934(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50p2;

    for (u32 i = 0u; i < kScreenHandlerTable.size(); ++i)
        writeGuestU32(0x1046e140u + i * 4u, kScreenHandlerTable[i]);

    if (u8* globalObj = readGuestPtr(0x1047b014u); globalObj != nullptr)
        globalObj[0x14] = 0u;

    u8* base = offsetGuest(self, 0x40688);
    const u32 cbObjAddr = botw::host_to_guest(offsetGuest(base, 0x88));

    botw::GuestLocal<GuestCallbackPair> cbPair;
    cbPair->objAddr = cbObjAddr;
    cbPair->vtblAddr = 0x10259d80u;
    botw::abi::call<void>(kFnRegisterCallbackA, offsetGuest(base, 0xb8), cbPair.ptr());

    cbPair->objAddr = cbObjAddr;
    cbPair->vtblAddr = 0x10259d90u;
    botw::abi::call<void>(kFnRegisterCallbackB, offsetGuest(base, 0xc0), cbPair.ptr());

    cbPair->objAddr = cbObjAddr;
    cbPair->vtblAddr = 0x10259da0u;
    botw::abi::call<void>(kFnRegisterCallbackC, offsetGuest(base, 0xc8), cbPair.ptr());

    botw::GuestLocal<botw::be<u32>> sysId;
    *sysId = 2u;
    u8* gameSys = botw::abi::call<u8*>(kFnFindGameSystem, readGuestPtr(0x104640d0u), sysId.ptr());
    if (readGuestU32(0x10486754u) == 0u) {
        writeGuestU32(0x10486754u, 1u);
        writeGuestU32(0x10492180u, 0x10259dd0u);
    }
    if (gameSys != nullptr) {
        const u8* vtbl = readPtr(gameSys, 0x130);
        if (botw::abi::call<s32>(readU32(vtbl, 12), gameSys, guestPtr(0x10492180u)) == 0)
            gameSys = nullptr;
    }
    writePtr(base, 0, gameSys);

    botw::abi::call<void>(kFnInitUiSubStateA, self);
    botw::abi::call<void>(kFnInitUiSubStateB, self, readPtr(base, 0));
    botw::abi::call<s32>(kFnLoadLocationData, self, heap);

    if (botw::abi::call<s32>(kFnCanLoadUiConfigA, self) != 0)
        botw::abi::call<void>(kFnLoadUiConfigA, self);
    if (botw::abi::call<s32>(kFnCanLoadMapMaskData, self) != 0)
        botw::abi::call<s32>(kFnLoadMapMaskData, self);

    botw::abi::call<void>(kFnCreateLowPrioThreadMgr, heap);
    if (u8* lowPrioMgr = readGuestPtr(0x1046bd94u); lowPrioMgr != nullptr) {
        botw::GuestLocal<GuestSafeString> thrName;
        thrName->cstrAddr = 0x1025a8ecu;
        thrName->vtblAddr = kSafeStringVtbl;
        botw::GuestLocal<botw::be<u32>> prioArg;
        *prioArg = 2u;
        botw::abi::call<void>(kFnInitLowPrioThreadMgr, lowPrioMgr, thrName.ptr(), heap,
                              prioArg.ptr(), 20u);
    }

    botw::abi::call<void>(kFnCreateSubMgrA, heap);
    if (u8* mgr = readGuestPtr(0x10469894u); mgr != nullptr)
        botw::abi::call<void>(kFnInitSubMgrA, mgr, heap);

    botw::abi::call<void>(kFnCreateSubMgrB, heap);
    if (u8* mgr = readGuestPtr(0x10469978u); mgr != nullptr)
        botw::abi::call<void>(kFnInitSubMgrB, mgr, heap);

    botw::abi::call<void>(kFnCreateSubMgrC, heap);
    if (u8* mgr = readGuestPtr(0x104698d0u); mgr != nullptr)
        botw::abi::call<void>(kFnInitSubMgrC, mgr);

    botw::abi::call<void>(kFnCreateSubMgrD, heap);
    botw::abi::call<void>(kFnCreateSubMgrD2, heap);

    botw::abi::call<void>(kFnCreateSubMgrE, heap);
    if (u8* mgr = readGuestPtr(0x10469878u); mgr != nullptr)
        botw::abi::call<void>(kFnInitSubMgrE, mgr);

    botw::abi::call<void>(kFnCreateSubMgrF, heap);
    if (u8* mgr = readGuestPtr(0x10469a78u); mgr != nullptr)
        botw::abi::call<void>(kFnInitSubMgrF, mgr);

    botw::abi::call<void>(kFnCreateSubMgrG, heap);
    if (u8* mgr = readGuestPtr(0x1046989cu); mgr != nullptr)
        botw::abi::call<void>(kFnInitSubMgrG, mgr);

    if (u8* mgr = botw::abi::call<u8*>(kFnCreateSubMgrH, heap); mgr != nullptr)
        botw::abi::call<void>(kFnInitSubMgrH, mgr);

    const f32 oneVal = readGuestF32(kOneF32Addr);

    registerResourceFactory(heap, 0x128u, oneVal, 0x1025a1ecu, 0x10259f38u,
                            kFnCtorResFactoryItemIcon, 0x1025a900u);
    registerResourceFactory(heap, 0x1ccu, oneVal, 0x1025a23cu, 0x10259f48u, kFnCtorResFactoryJpg,
                            0x1025a8ccu);

    u8* albumFactory = botw::abi::call<u8*>(kFnOperatorNewHeap, 0x1ccu, heap, 4u);
    if (albumFactory != nullptr) {
        initResourceFactoryBase(albumFactory, oneVal);
        writeU32(albumFactory, 76, 0x1025a14cu);
        writeU32(albumFactory, 28, 0x10259f18u);
        botw::abi::call<void>(kFnCtorResFactoryAlbum, offsetGuest(albumFactory, 88));
    }
    writePtr(base, 0x5e0, albumFactory);

    registerResourceFactory(heap, 0x128u, oneVal, 0x1025a28cu, 0x10259f58u, kFnCtorResFactoryMapTex,
                            0x1025a8bcu);
    registerResourceFactory(heap, 0x128u, oneVal, 0x1025a2dcu, 0x10259f68u,
                            kFnCtorResFactoryMapOpen, 0x1025a90cu);
    registerResourceFactory(heap, 0x128u, oneVal, 0x1025a2dcu, 0x10259f68u,
                            kFnCtorResFactoryMapOpen, 0x1025a918u);
    registerResourceFactory(heap, 0x128u, oneVal, 0x1025a2dcu, 0x10259f68u,
                            kFnCtorResFactoryMapOpen, 0x1025a8c4u);

    u8* captureFactory = botw::abi::call<u8*>(kFnOperatorNewHeap, 0x1ccu, heap, 4u);
    if (captureFactory != nullptr) {
        initResourceFactoryBase(captureFactory, oneVal);
        writeU32(captureFactory, 76, 0x1025a19cu);
        writeU32(captureFactory, 28, 0x10259f28u);
        if (u8* sub = ensureSubObj(captureFactory, 88, 0x174u); sub != nullptr) {
            botw::abi::call<void>(kFnCtorResFactoryJpg, sub);
            writeU32(sub, 0, 0x1022a6bcu);
            writeU32(sub, 24, 0x1022a734u);
        }
    }
    writePtr(base, 0x5e4, captureFactory);

    botw::abi::call<void>(kFnInitUiLayoutState, self);
    writeS32(self, 0xa4, -1);
    writeU32(base, 0x188, readU32(base, 0x188) | 0x10u);

    if (u8* extraSys = readGuestPtr(0x10467c80u); extraSys != nullptr)
        botw::abi::call<void>(kFnInitExtraSystem, extraSys);

    botw::abi::call<void>(kFnInitTimerDuration, offsetGuest(base, 0x5f0),
                          readGuestF32(0x1025a8acu));
    botw::abi::call<void>(kFnInitTimerDuration, offsetGuest(base, 0x60c),
                          readGuestF32(0x1025a8b0u));
    botw::abi::call<void>(kFnInitTimerDuration, offsetGuest(base, 0x724), oneVal);

    const s32 poolCount = readGuestS32(0x10548230u);
    if (poolCount > 0) {
        const u32 totalBytes = static_cast<u32>(poolCount) * 40u;
        u8* poolMem = botw::abi::call<u8*>(kFnOperatorNewArrayHeapTag, totalBytes, heap, 4u,
                                           guestPtr(0x10259b84u));
        if (poolMem != nullptr) {
            writePtr(base, 0x650, poolMem);
            for (s32 i = 0; i < poolCount - 1; ++i)
                writePtr(poolMem, i * 40, offsetGuest(poolMem, (i + 1) * 40));
            writeU32(poolMem, static_cast<s32>(totalBytes) - 40, 0u);
            writePtr(base, 0x654, poolMem);
            writeS32(base, 0x658, poolCount);
        }
    }

    botw::abi::call<void>(kFnInitCaptureRenderTarget, offsetGuest(base, 0x1d0), 1u, 0x1du, 0x100u,
                          0x90u, 1u, 1u, 0u, 0u, 1u);

    const u32 overhead = botw::abi::call<u32>(kFnGetFrameHeapOverhead, 32u);
    const u32 capHeapSize = overhead + readU32(base, 0x208) + 0x5686cu;

    botw::GuestLocal<GuestSafeString> capHeapName;
    capHeapName->cstrAddr = 0x1025a8d0u;
    capHeapName->vtblAddr = kSafeStringVtbl;
    u8* capHeap =
        botw::abi::call<u8*>(kFnCreateFrameHeap, capHeapSize, capHeapName.ptr(), heap, 4u, 1u, 0u);
    writePtr(base, 0x5c4, capHeap);

    botw::GuestLocal<GuestChunkHeader> chunkHdr;
    u8* memBlock1 = botw::abi::call<u8*>(kFnOperatorNewHeap, 0x1cu, capHeap, 4u);
    if (memBlock1 != nullptr) {
        botw::abi::call<void>(kFnInitGpuMemBlockBase, memBlock1);
        writeU32(memBlock1, 24, 0x10259fe8u);
    }
    botw::abi::call<void>(kFnAllocGpuMemBlock, memBlock1, 0x24000u, capHeap, 0x800u, 8u);
    botw::abi::call<void>(kFnInitGpuMemoryChunk, chunkHdr.ptr(), memBlock1, 0u);
    writeU32(base, 0x5c8, static_cast<u32>(chunkHdr->w0));
    writeU32(base, 0x5cc, static_cast<u32>(chunkHdr->w1));
    writeU32(base, 0x5d0, static_cast<u32>(chunkHdr->w2));

    writePtr(base, 0x5d4,
             botw::abi::call<u8*>(kFnOperatorNewArrayHeap, 0x7c6cu, readPtr(base, 0x5c4), 4u));
    writePtr(base, 0x5d8,
             botw::abi::call<u8*>(kFnOperatorNewArrayHeap, 0x3c00u, readPtr(base, 0x5c4), 0x40u));

    u8* capHeap2 = readPtr(base, 0x5c4);
    const u32 texSize = readU32(base, 0x208);
    const u32 texAlign = readU32(base, 0x220);

    botw::GuestLocal<GuestChunkHeader> chunkHdr2;
    u8* memBlock2 = botw::abi::call<u8*>(kFnOperatorNewHeap, 0x1cu, capHeap2, 4u);
    if (memBlock2 != nullptr) {
        botw::abi::call<void>(kFnInitGpuMemBlockBase, memBlock2);
        writeU32(memBlock2, 24, 0x10259fe8u);
    }
    botw::abi::call<void>(kFnAllocGpuMemBlock, memBlock2, texSize, capHeap2, texAlign, 0u);
    botw::abi::call<void>(kFnInitGpuMemoryChunk, chunkHdr2.ptr(), memBlock2, 0u);

    botw::GuestLocal<GuestChunkHeader> chunkArg;
    chunkArg->w0 = static_cast<u32>(chunkHdr2->w0);
    chunkArg->w1 = static_cast<u32>(chunkHdr2->w1);
    chunkArg->w2 = static_cast<u32>(chunkHdr2->w2);
    botw::abi::call<void>(kFnBindCaptureColorBuffer, offsetGuest(base, 0x1d0), chunkArg.ptr(), 0u);

    botw::abi::call<void>(kFnInitCaptureTexture, offsetGuest(base, 0x270),
                          offsetGuest(base, 0x1d0));
    u8* targetSlot = botw::abi::call<u8*>(kFnGetCaptureTargetSlot, offsetGuest(base, 0x3e4), 0u);
    writePtr(targetSlot, 0, offsetGuest(base, 0x270));

    const f32 zeroF32 = readGuestF32(kZeroF32Addr);
    const f32 heightF32 = readGuestF32(0x1025a8b8u);
    const f32 widthF32 = readGuestF32(0x1025a8b4u);

    botw::GuestLocal<GuestRect2Buf> rectBuf;
    u8* rectPtr = botw::abi::call<u8*>(kFnMakeBoundBox2f, rectBuf.ptr(), zeroF32, zeroF32, widthF32,
                                       heightF32);
    botw::abi::call<void>(kFnCopyVec2f, offsetGuest(base, 0x3d0), rectPtr);
    botw::abi::call<void>(kFnCopyVec2f, offsetGuest(base, 0x3d8), offsetGuest(rectPtr, 8));

    botw::GuestLocal<GuestVec2Buf> sizeBuf;
    u8* sizePtr = botw::abi::call<u8*>(kFnMakeVec2f, sizeBuf.ptr(), widthF32, heightF32);
    botw::abi::call<void>(kFnCopyVec2f, offsetGuest(base, 0x3c8), sizePtr);

    u8* capHeapFinal = readPtr(base, 0x5c4);
    const u8* capHeapVtbl = readPtr(capHeapFinal, 12);
    botw::abi::call<void>(readU32(capHeapVtbl, 44), capHeapFinal);

    botw::abi::call<void>(kFnStartMovieFadeOut, self);

    u8* sysCfg = readGuestPtr(0x104640c0u);
    const u8 flagA = sysCfg[0x6f3];
    base[0x721] = flagA;
    base[0x720] = flagA;
    sysCfg = readGuestPtr(0x104640c0u);
    base[0x722] = sysCfg[0x580];
#else
    static_cast<void>(self);
    static_cast<void>(heap);
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0304ad84, &ksys::loadLocationData0304ad84);
BOTW_EXPORT(0x0304d550, &ksys::loadMapMaskData0304d550);
BOTW_EXPORT(0x0304e934, &ksys::initializeUiManager0304e934);
