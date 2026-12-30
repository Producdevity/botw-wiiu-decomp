#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cstdint>

namespace ksys {

namespace detail_03419270_part2 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kDotThresholdF32Addr = 0x102c0db8u;
constexpr u32 kWaitTagCAddr = 0x102c25f8u;
constexpr u32 kWaitTagTimerAddr = 0x102c260cu;
constexpr u32 kWaitTagAAddr = 0x102c2620u;
constexpr u32 kWaitTagBAddr = 0x102c2638u;
constexpr u32 kWaitTagDAddr = 0x102c264cu;

constexpr u32 kMgrE110PtrAddr = 0x1046e110u;
constexpr u32 kSystemMgrPtrAddr = 0x1046f428u;
constexpr u32 kFrameCounterAddr = 0x1046f560u;
constexpr u32 kWaitStartTickAddr = 0x1046f570u;
constexpr u32 kWaitLimitTicksAddr = 0x1046f574u;
constexpr u32 kSceneObjPtrAddr = 0x1046f580u;

constexpr u32 kGraphicsMgrPtrAddr = 0x1047bf14u;
constexpr u32 kMgrC318PtrAddr = 0x1047c318u;

constexpr u32 kPrevDirDefaultAddr = 0x10549db0u;
constexpr u32 kPrevDirVecAddr = 0x10553280u;
constexpr u32 kPrevDirInitFlagAddr = 0x10553288u;

constexpr u32 kFnCheckMgrE110 = 0x033c9f98u;
constexpr u32 kFnWaitPrepHelper = 0x034187c8u;
constexpr u32 kFnGfxMgrIsReady = 0x036f3bfcu;
constexpr u32 kFnGfxMgrGetSub = 0x036f3c04u;
constexpr u32 kFnGfxSubIsReady = 0x036feeb8u;
constexpr u32 kFnMgrC318IsReady = 0x037c6728u;
constexpr u32 kFnForceTimeout = 0x03844170u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;

inline u32 readBeU32(const u8* ptr) {
    return (static_cast<u32>(ptr[0]) << 24) | (static_cast<u32>(ptr[1]) << 16) |
           (static_cast<u32>(ptr[2]) << 8) | static_cast<u32>(ptr[3]);
}

inline void writeBeU32(u8* ptr, u32 value) {
    ptr[0] = static_cast<u8>((value >> 24) & 0xffu);
    ptr[1] = static_cast<u8>((value >> 16) & 0xffu);
    ptr[2] = static_cast<u8>((value >> 8) & 0xffu);
    ptr[3] = static_cast<u8>(value & 0xffu);
}

inline void writeBeU16(u8* ptr, u16 value) {
    ptr[0] = static_cast<u8>((value >> 8) & 0xffu);
    ptr[1] = static_cast<u8>(value & 0xffu);
}

inline f32 readBeF32(const u8* ptr) { return std::bit_cast<f32>(readBeU32(ptr)); }

inline void writeBeF32(u8* ptr, f32 value) { writeBeU32(ptr, std::bit_cast<u32>(value)); }

inline u32 readGlobalU32(u32 guestAddr) { return readBeU32(botw::guest_to_host<u8>(guestAddr)); }

inline void writeGlobalU32(u32 guestAddr, u32 value) {
    writeBeU32(botw::guest_to_host<u8>(guestAddr), value);
}

inline u8* offsetGuestPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetGuestPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u16 floatToHalfBits(f32 value) {
    const u32 bits = std::bit_cast<u32>(value);
    const u32 exp = bits & 0x7f800000u;
    u32 half = (bits >> 16) & 0x8000u;
    if (exp == 0x7f800000u) {
        const u32 mantissa = bits & 0x007fffffu;
        half |= 0x7c00u;
        if (mantissa != 0u)
            half |= (mantissa > 0x003fffffu) ? 0x03ffu : 0x01ffu;
        return static_cast<u16>(half);
    }

    const s32 biasedExp = static_cast<s32>(exp >> 23) - 112;
    if (biasedExp >= 31)
        return static_cast<u16>(half | 0x7c00u);
    if (biasedExp > 0) {
        half |= (static_cast<u32>(biasedExp) & 0x1fu) << 10;
        half |= (bits >> 13) & 0x03ffu;
    }
    return static_cast<u16>(half);
}

inline void storeHalfFromGuestF32(u8* dst, const u8* src) {
    writeBeU16(dst, floatToHalfBits(readBeF32(src)));
}

inline void writeHalfSegment(u8* dst, const u8* first, const u8* second) {
    storeHalfFromGuestF32(offsetGuestPtr(dst, 0), offsetGuestPtr(first, 0));
    storeHalfFromGuestF32(offsetGuestPtr(dst, 2), offsetGuestPtr(first, 4));
    storeHalfFromGuestF32(offsetGuestPtr(dst, 4), offsetGuestPtr(second, 0));
    storeHalfFromGuestF32(offsetGuestPtr(dst, 6), offsetGuestPtr(second, 4));
}

inline s32 measureCString(u32 strAddr, u8 nulChar) {
    const u8* cursor = botw::guest_to_host<u8>(strAddr);
    if (*cursor == nulChar)
        return 0;

    s32 length = 0;
    while (true) {
        ++length;
        cursor = offsetGuestPtr(cursor, 1);
        if (length > 0x80000)
            return 0;
        if (*cursor == nulChar)
            return length;
    }
}

inline void appendSafeStringLiteral(u8* dstStr, u32 literalAddr) {
    botw::GuestLocal<std::array<u8, 8>> srcStr;
    writeBeU32(srcStr.ptr()->data() + 0, literalAddr);
    writeBeU32(srcStr.ptr()->data() + 4, kSafeStringVtblAddr);

    const u32 dstVtblAddr = readBeU32(offsetGuestPtr(dstStr, 4));
    const u32 dstAssureFn = readGlobalU32(dstVtblAddr + 28u);
    const u32 dstBufAddr = readBeU32(dstStr);
    botw::abi::call<void>(dstAssureFn, dstStr);

    const u8 nulChar = *botw::guest_to_host<u8>(kNullCharAddr);
    const s32 origLen = measureCString(readBeU32(dstStr), nulChar);
    const s32 pos = (origLen < 0) ? 0 : origLen;

    const u32 srcVtblAddr = readBeU32(srcStr.ptr()->data() + 4);
    const u32 srcAssureFn = readGlobalU32(srcVtblAddr + 28u);
    botw::abi::call<void>(srcAssureFn, srcStr.ptr()->data());
    const s32 srcLen = measureCString(readBeU32(srcStr.ptr()->data()), nulChar);

    const s32 bufSize = static_cast<s32>(readBeU32(offsetGuestPtr(dstStr, 8)));
    const s32 avail = bufSize - pos;
    const s32 copyLen = (srcLen < avail) ? srcLen : (avail - 1);
    if (copyLen > 0) {
        const u32 srcVtblAddr2 = readBeU32(srcStr.ptr()->data() + 4);
        const u32 srcAssureFn2 = readGlobalU32(srcVtblAddr2 + 28u);
        botw::abi::call<void>(srcAssureFn2, srcStr.ptr()->data());
        const u32 srcBufAddr = readBeU32(srcStr.ptr()->data());
        u8* dstWritePtr = botw::guest_to_host<u8>(dstBufAddr + static_cast<u32>(pos));
        botw::abi::call<void>(kFnOSBlockMove, dstWritePtr, botw::guest_to_host<u8>(srcBufAddr),
                              static_cast<u32>(copyLen), 0u);
        const s32 endPos = pos + copyLen;
        if (endPos > origLen)
            *botw::guest_to_host<u8>(dstBufAddr + static_cast<u32>(endPos)) = nulChar;
    }
}

#endif

} // namespace detail_03419270_part2

void pushLineSegmentHalf0340e1ac(u8* self, const u8* p0, const u8* p1, u8 tagValue) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03419270_part2;

    const u8 activeIdx = *offsetGuestPtr(self, 568);
    u8* countPtr =
        offsetGuestPtr(self, 432 + (activeIdx < 2u ? static_cast<s32>(activeIdx) * 4 : 0));
    u8* bufDesc =
        offsetGuestPtr(self, 440 + (activeIdx < 2u ? static_cast<s32>(activeIdx) * 28 : 0));

    const u32 curCount = readBeU32(countPtr);
    const u32 maxHalfs = (readBeU32(offsetGuestPtr(bufDesc, 4)) >> 1) - 4u;
    if (curCount >= maxHalfs)
        return;

    const u32 halfBufAddr = readBeU32(offsetGuestPtr(self, 496 + static_cast<s32>(activeIdx) * 4));
    u8* dstHalf = botw::guest_to_host<u8>(halfBufAddr + (curCount << 1));

    if (readBeU32(offsetGuestPtr(self, 376)) == 0u) {
        if (readGlobalU32(kPrevDirInitFlagAddr) == 0u) {
            writeGlobalU32(kPrevDirInitFlagAddr, 1u);
            writeGlobalU32(kPrevDirVecAddr + 0u, readGlobalU32(kPrevDirDefaultAddr + 0u));
            writeGlobalU32(kPrevDirVecAddr + 4u, readGlobalU32(kPrevDirDefaultAddr + 4u));
        }

        const f32 p0x = readBeF32(offsetGuestPtr(p0, 0));
        const f32 p0y = readBeF32(offsetGuestPtr(p0, 4));
        const f32 p1x = readBeF32(offsetGuestPtr(p1, 0));
        const f32 p1y = readBeF32(offsetGuestPtr(p1, 4));
        const f32 diffX = static_cast<f32>(p1x - p0x);
        const f32 diffY = static_cast<f32>(p1y - p0y);

        bool flipOrder = false;
        if (curCount != 0u) {
            const f32 prevX = readBeF32(botw::guest_to_host<u8>(kPrevDirVecAddr + 0u));
            const f32 prevY = readBeF32(botw::guest_to_host<u8>(kPrevDirVecAddr + 4u));
            const f32 dot =
                static_cast<f32>(static_cast<f32>(prevX * diffX) + static_cast<f32>(prevY * diffY));
            const f32 threshold = readBeF32(botw::guest_to_host<u8>(kDotThresholdF32Addr));
            if (dot < threshold)
                flipOrder = true;
        }

        if (flipOrder) {
            writeHalfSegment(dstHalf, p0, p1);
            writeGlobalU32(kPrevDirVecAddr + 0u, std::bit_cast<u32>(diffX) ^ 0x80000000u);
            writeGlobalU32(kPrevDirVecAddr + 4u, std::bit_cast<u32>(diffY) ^ 0x80000000u);
        } else {
            writeHalfSegment(dstHalf, p1, p0);
            writeBeF32(botw::guest_to_host<u8>(kPrevDirVecAddr + 4u), diffY);
            writeBeF32(botw::guest_to_host<u8>(kPrevDirVecAddr + 0u), diffX);
        }
    } else {
        writeHalfSegment(dstHalf, p0, p1);
    }

    const u8 activeIdx2 = *offsetGuestPtr(self, 568);
    const u32 curCount2 = readBeU32(countPtr);
    const u32 tagBufAddr = readBeU32(offsetGuestPtr(self, 560 + static_cast<s32>(activeIdx2) * 4));
    u8* tagDst = botw::guest_to_host<u8>(tagBufAddr + (curCount2 >> 1));
    *tagDst = tagValue;
    *offsetGuestPtr(tagDst, 1) = tagValue;
    writeBeU32(countPtr, readBeU32(countPtr) + 4u);
#else
    (void)self;
    (void)p0;
    (void)p1;
    (void)tagValue;
#endif
}

bool checkSceneReady03418858(u8* outStatusStr, u32 skipChecks) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03419270_part2;

    if (readGlobalU32(kWaitStartTickAddr) == 0u) {
        botw::abi::call<void>(kFnWaitPrepHelper, 1u);
        u32 curTick = readGlobalU32(kFrameCounterAddr);
        if (curTick == 0u) {
            curTick = 1u;
            writeGlobalU32(kFrameCounterAddr, 1u);
        }
        writeGlobalU32(kWaitStartTickAddr, curTick);

        const u32 sysMgrAddr = readGlobalU32(kSystemMgrPtrAddr);
        const u32 subPtr = readGlobalU32(sysMgrAddr + 2120u);
        const u32 stepVal = readGlobalU32(subPtr);
        const u32 diff = 10u - stepVal;
        writeGlobalU32(kWaitLimitTicksAddr, (diff % 10u) + 30u);

        const u32 sceneAddr = readGlobalU32(kSceneObjPtrAddr);
        if (sceneAddr != 0u) {
            const u32 nodeOffset = readGlobalU32(sceneAddr + 180u);
            const u32 headAddr = sceneAddr + 168u;
            const u32 sentinel = headAddr - nodeOffset;
            u32 curAddr = readGlobalU32(sceneAddr + 172u) - nodeOffset;
            while (curAddr != sentinel) {
                u8* obj = botw::guest_to_host<u8>(curAddr);
                writeBeU32(offsetGuestPtr(obj, 452), readBeU32(offsetGuestPtr(obj, 452)) | 8u);
                const u32 nextNode = readGlobalU32(curAddr + nodeOffset + 4u);
                curAddr = nextNode - nodeOffset;
            }
        }

        const u32 gfxMgrAddr = readGlobalU32(kGraphicsMgrPtrAddr);
        if (gfxMgrAddr != 0u) {
            const u32 mgrC318Addr = readGlobalU32(kMgrC318PtrAddr);
            if (mgrC318Addr != 0u && readGlobalU32(mgrC318Addr + 252u) != 0u) {
                u8* sub =
                    botw::abi::call<u8*>(kFnGfxMgrGetSub, botw::guest_to_host<u8>(gfxMgrAddr));
                writeBeU32(offsetGuestPtr(sub, 4), readBeU32(offsetGuestPtr(sub, 4)) | 0x8000u);
            }
        }
    }

    bool isReady = true;
    if (skipChecks == 0u) {
        const u32 gfxMgrAddr = readGlobalU32(kGraphicsMgrPtrAddr);
        if (gfxMgrAddr != 0u && (readGlobalU32(gfxMgrAddr + 2372u) & 6u) == 6u &&
            readGlobalU32(kSceneObjPtrAddr) != 0u) {
            if (botw::abi::call<u32>(kFnGfxMgrIsReady, botw::guest_to_host<u8>(gfxMgrAddr)) == 0u) {
                if (outStatusStr != nullptr)
                    appendSafeStringLiteral(outStatusStr, kWaitTagAAddr);
                isReady = false;
            }
        }

        const u32 gfxMgrAddr2 = readGlobalU32(kGraphicsMgrPtrAddr);
        if (gfxMgrAddr2 != 0u) {
            const u32 mgrC318Addr = readGlobalU32(kMgrC318PtrAddr);
            if (mgrC318Addr != 0u && readGlobalU32(mgrC318Addr + 252u) != 0u) {
                u8* sub =
                    botw::abi::call<u8*>(kFnGfxMgrGetSub, botw::guest_to_host<u8>(gfxMgrAddr2));
                if (botw::abi::call<u32>(kFnGfxSubIsReady, sub) == 0u) {
                    if (outStatusStr != nullptr)
                        appendSafeStringLiteral(outStatusStr, kWaitTagBAddr);
                    isReady = false;
                }
            }
        }

        const u32 mgrE110Addr = readGlobalU32(kMgrE110PtrAddr);
        const u32 sub36Addr = readGlobalU32(mgrE110Addr + 36u);
        if (sub36Addr != 0u &&
            botw::abi::call<u32>(kFnCheckMgrE110, botw::guest_to_host<u8>(sub36Addr)) != 0u) {
            if (outStatusStr != nullptr)
                appendSafeStringLiteral(outStatusStr, kWaitTagCAddr);
            isReady = false;
        }

        const u32 mgrC318Addr = readGlobalU32(kMgrC318PtrAddr);
        if (mgrC318Addr != 0u &&
            botw::abi::call<u32>(kFnMgrC318IsReady, botw::guest_to_host<u8>(mgrC318Addr)) == 0u) {
            if (outStatusStr != nullptr)
                appendSafeStringLiteral(outStatusStr, kWaitTagDAddr);
            isReady = false;
        }
    }

    u32 curTick = readGlobalU32(kFrameCounterAddr);
    u32 startTick = readGlobalU32(kWaitStartTickAddr);
    const u32 waitLimit = readGlobalU32(kWaitLimitTicksAddr);
    const u32 elapsed = (curTick >= startTick) ? (curTick - startTick) : ((~startTick) + curTick);

    if (elapsed < waitLimit) {
        if (outStatusStr != nullptr)
            appendSafeStringLiteral(outStatusStr, kWaitTagTimerAddr);
        startTick = readGlobalU32(kWaitStartTickAddr);
        curTick = readGlobalU32(kFrameCounterAddr);
        isReady = false;
    } else if (isReady) {
        return true;
    }

    const u32 elapsedTotal =
        (curTick >= startTick) ? (curTick - startTick) : ((~startTick) + curTick);
    if (elapsedTotal > 1800u) {
        const u32 mgrC318Addr = readGlobalU32(kMgrC318PtrAddr);
        if (mgrC318Addr != 0u) {
            botw::abi::call<void>(kFnForceTimeout,
                                  botw::guest_to_host<u8>(readGlobalU32(mgrC318Addr + 1600u)));
        }
        return true;
    }

    return isReady;
#else
    (void)outStatusStr;
    (void)skipChecks;
    return false;
#endif
}

BOTW_EXPORT(0x0340e1ac, &pushLineSegmentHalf0340e1ac);
BOTW_EXPORT(0x03418858, &checkSceneReady03418858);

} // namespace ksys
