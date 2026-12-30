#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_036b7830_part2 {

constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kAddrTerrainMgrPtr = 0x1047bf14u;

constexpr u32 kAddrF32One = 0x1030514cu;
constexpr u32 kAddrF32Zero = 0x10305154u;
constexpr u32 kAddrF64Zero = 0x103054d0u;
constexpr u32 kAddrF32Int32Limit = 0x103054d8u;

constexpr u32 kFnParseU32Attr = 0x030b3e28u;
constexpr u32 kFnParseF32Str = 0x030b3e30u;
constexpr u32 kFnXmlFindChild = 0x030d5274u;
constexpr u32 kFnXmlGetAttr = 0x030d5278u;
constexpr u32 kFnUpdateTerrainScale = 0x036aaf24u;
constexpr u32 kFnParseAreaArray = 0x036b0f40u;
constexpr u32 kFnParseExtraInfoArray = 0x036b11a8u;
constexpr u32 kFnCheckSceneVersion = 0x036b17a0u;
constexpr u32 kFnDestroyTrivialObj = 0x036b789cu;
constexpr u32 kFnSafeStringCtor = 0x036b791cu;
constexpr u32 kFnSafeStringIsEmpty = 0x036b796cu;
constexpr u32 kFnPendingSetTimeout = 0x036b8458u;
constexpr u32 kFnPendingDtor = 0x036b8500u;
constexpr u32 kFnMovePendingHandle = 0x036b8534u;
constexpr u32 kFnParseMatIndex = 0x036b8664u;
constexpr u32 kFnParseMatFloat = 0x036b8a58u;
constexpr u32 kFnParseNumber = 0x036bd5b4u;
constexpr u32 kFnWriteMatCount = 0x036ea1f8u;

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return *botw::guest_to_host<const botw::gptr<u8>>(addr); }

inline u8 readU8(const u8* base, u32 off) { return *guestConstOffset(base, off); }

inline u32 readU32(const u8* base, u32 off) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(guestConstOffset(base, off)));
}

inline u8* readPtr(const u8* base, u32 off) {
    return *reinterpret_cast<const botw::gptr<u8>*>(guestConstOffset(base, off));
}

inline void writeU32(u8* base, u32 off, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(guestOffset(base, off)) = val;
}

inline void writeF32(u8* base, u32 off, f32 val) { writeU32(base, off, std::bit_cast<u32>(val)); }

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
    const u32 vtbl = readU32(obj, vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline s32 fctiwzF32(f32 x) {
    if (std::isnan(x)) {
        return static_cast<s32>(0x80000000u);
    }
    if (x >= 2147483648.0f) {
        return 0x7fffffff;
    }
    if (x <= -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(x);
}

inline u32 f32ToU32Ppc(f32 val, f32 limit) {
    if (!(val < limit)) {
        const s32 sub = fctiwzF32(val - limit);
        return static_cast<u32>(sub) + 0x80000000u;
    }
    return static_cast<u32>(fctiwzF32(val));
}

inline s32 safeStrLen(const u8* str, u8 nullChar) {
    s32 len = 0;
    while (*str != nullChar) {
        ++len;
        ++str;
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline void vcallSafeStrTerm(u8* strObj) { vcallAt<void>(strObj, 0x04u, 0x1cu); }

inline bool inlinedSafeStringEquals(u8* lhsObj, u32 literalAddr) {
    botw::GuestLocal<std::array<u8, 8>> rhsLocal{};
    u8* const rhs = rhsLocal.ptr()->data();
    writeU32(rhs, 0x00u, literalAddr);
    writeU32(rhs, 0x04u, kVtblSafeString);

    vcallSafeStrTerm(lhsObj);
    vcallSafeStrTerm(lhsObj);
    const u32 lhsTop = readU32(lhsObj, 0x00u);
    vcallSafeStrTerm(rhs);
    const u32 rhsTop = readU32(rhs, 0x00u);
    if (lhsTop == rhsTop) {
        return true;
    }
    const u8 nullChar = readGuestU8(kNullCharAddr);
    const u8* pL = readPtr(lhsObj, 0x00u);
    const u8* pR = readPtr(rhs, 0x00u);
    for (s32 rem = 0x80001; rem != 0; --rem) {
        if (*pL != *pR) {
            return false;
        }
        if (*pL == nullChar) {
            return true;
        }
        ++pL;
        ++pR;
    }
    return false;
}

inline void xmlGetAttrLiteral(u8* xmlElem, u8* outStr, u32 attrNameAddr) {
    botw::GuestLocal<std::array<u8, 8>> keyLocal{};
    u8* const key = keyLocal.ptr()->data();
    writeU32(key, 0x00u, attrNameAddr);
    writeU32(key, 0x04u, kVtblSafeString);
    callVoid(kFnXmlGetAttr, xmlElem, outStr, key);
}

inline u8* xmlFindChildLiteral(u8* xmlElem, u32 childNameAddr) {
    botw::GuestLocal<std::array<u8, 8>> keyLocal{};
    u8* const key = keyLocal.ptr()->data();
    writeU32(key, 0x00u, childNameAddr);
    writeU32(key, 0x04u, kVtblSafeString);
    return callPtr(kFnXmlFindChild, xmlElem, key);
}

inline void advancePastDelimiter(u8* strObj, u8* delimObj, s32& pos, u8 nullChar) {
    vcallSafeStrTerm(strObj);
    const s32 curLen = safeStrLen(readPtr(strObj, 0x00u), nullChar);
    if (pos >= 0 && pos <= curLen) {
        while (true) {
            const u8 ch = readU8(readPtr(strObj, 0x00u), static_cast<u32>(pos));
            if (ch == nullChar) {
                break;
            }
            vcallSafeStrTerm(delimObj);
            const u8* delim = readPtr(delimObj, 0x00u);
            bool isDelim = false;
            for (s32 rem = 0x80001; rem != 0; --rem) {
                if (*delim == nullChar) {
                    break;
                }
                if (*delim == ch) {
                    isDelim = true;
                    break;
                }
                ++delim;
            }
            if (isDelim) {
                break;
            }
            ++pos;
        }
        ++pos;
    }
}

inline void skipToNumberToken(u8* strObj, u8* delimObj, s32& pos, s32 endPos, u8 nullChar) {
    while (pos != endPos) {
        vcallSafeStrTerm(strObj);
        const s32 curLen = safeStrLen(readPtr(strObj, 0x00u), nullChar);
        u8 ch = readGuestU8(kNullCharAddr);
        if (pos >= 0 && pos <= curLen) {
            ch = readU8(readPtr(strObj, 0x00u), static_cast<u32>(pos));
        }
        const u32 chU = static_cast<u32>(ch);
        if ((chU - 0x30u < 10u) || chU == 0x2eu || chU == 0x2du || chU == 0x2bu) {
            break;
        }
        advancePastDelimiter(strObj, delimObj, pos, nullChar);
    }
}

inline bool parseNextTokenF32(u8* strObj, u8* delimObj, s32& pos, s32 endPos, u8 nullChar,
                              f64 initZero, f32& outVal) {
    if (pos == endPos) {
        return false;
    }
    vcallSafeStrTerm(strObj);
    const s32 curLen = safeStrLen(readPtr(strObj, 0x00u), nullChar);
    botw::GuestLocal<botw::be<f64>> parsedLocal{};
    botw::GuestLocal<u8> isFloatLocal{};
    *isFloatLocal.ptr() = 0u;
    *parsedLocal.ptr() = initZero;
    u8* const startPtr = (pos < 0 || pos > curLen)
                             ? guestPtr(kNullCharAddr)
                             : guestOffset(readPtr(strObj, 0x00u), static_cast<u32>(pos));
    u8* const endPtr = callPtr(kFnParseNumber, parsedLocal.ptr(), startPtr, isFloatLocal.ptr());
    if (endPtr == startPtr) {
        return false;
    }
    outVal = static_cast<f32>(static_cast<f64>(*parsedLocal.ptr()));
    advancePastDelimiter(strObj, delimObj, pos, nullChar);
    return true;
}

} // namespace detail_036b7830_part2
#endif

u32 parseTerrainSceneXml_036b1cc0(u8* self, u8* heap, u8* xmlRoot) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_036b7830_part2;

    if (!inlinedSafeStringEquals(guestOffset(xmlRoot, 0x10u), 0x103054e4u)) {
        return 0u;
    }

    u8* const fileInfoNode = xmlFindChildLiteral(xmlRoot, 0x10305520u);
    if (fileInfoNode == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> versionStrLocal{};
    u8* const versionStr = versionStrLocal.ptr()->data();
    xmlGetAttrLiteral(fileInfoNode, versionStr, 0x103054dcu);
    if (callS32(kFnCheckSceneVersion, self, versionStr) != 1) {
        return 0u;
    }

    u8* const sceneInfoNode = xmlFindChildLiteral(xmlRoot, 0x10305568u);
    if (sceneInfoNode != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> worldScaleLocal{};
        botw::GuestLocal<std::array<u8, 8>> heightScaleLocal{};
        u8* const worldScaleStr = worldScaleLocal.ptr()->data();
        u8* const heightScaleStr = heightScaleLocal.ptr()->data();
        xmlGetAttrLiteral(sceneInfoNode, worldScaleStr, 0x103054ecu);
        xmlGetAttrLiteral(sceneInfoNode, heightScaleStr, 0x10305574u);

        const u8 nullChar = readGuestU8(kNullCharAddr);
        u8* terrainMgr = readGuestPtr(kAddrTerrainMgrPtr);
        if (readU8(readPtr(worldScaleStr, 0x00u), 0x00u) != nullChar) {
            const f32 worldScale = callF32(kFnParseF32Str, worldScaleStr);
            writeF32(terrainMgr, 0x30cu, worldScale);
            callVoid(kFnUpdateTerrainScale, self);
        }

        terrainMgr = readGuestPtr(kAddrTerrainMgrPtr);
        if (readU8(readPtr(heightScaleStr, 0x00u), 0x00u) != nullChar) {
            const f32 heightScale = callF32(kFnParseF32Str, heightScaleStr);
            writeF32(terrainMgr, 0x310u, heightScale);
            callVoid(kFnUpdateTerrainScale, self);
        }

        u8* const matInfoArr = xmlFindChildLiteral(sceneInfoNode, 0x103054f8u);
        if (matInfoArr != nullptr) {
            if ((readU32(readGuestPtr(kAddrTerrainMgrPtr), 0x944u) & 1u) != 0u) {
                u32 matCount = 0u;
                for (u8* it = readPtr(matInfoArr, 0x04u); it != nullptr; it = readPtr(it, 0x08u)) {
                    if (inlinedSafeStringEquals(guestOffset(it, 0x10u), 0x1030552cu)) {
                        ++matCount;
                    }
                }
                u8* const matMgr =
                    readPtr(readPtr(readGuestPtr(kAddrTerrainMgrPtr), 0x2c0u), 0x4a4cu);
                callVoid(kFnWriteMatCount, guestOffset(matMgr, 0x08u), matCount);
            }

            const f32 int32Limit = readGuestF32(kAddrF32Int32Limit);
            const f64 initZeroD = readGuestF64(kAddrF64Zero);
            const f32 zeroF = readGuestF32(kAddrF32Zero);
            const f32 oneF = readGuestF32(kAddrF32One);
            const u32 maxMatCount = readU32(
                readPtr(readPtr(readGuestPtr(kAddrTerrainMgrPtr), 0x2c0u), 0x4a4cu), 0x618u);

            for (u8* matNode = readPtr(matInfoArr, 0x04u); matNode != nullptr;
                 matNode = readPtr(matNode, 0x08u)) {
                botw::GuestLocal<std::array<u8, 8>> matIdxLocal{};
                botw::GuestLocal<std::array<u8, 8>> texIdxLocal{};
                botw::GuestLocal<std::array<u8, 8>> uvScaleLocal{};
                botw::GuestLocal<std::array<u8, 8>> fabMicroLocal{};
                botw::GuestLocal<std::array<u8, 8>> fabTilingLocal{};
                botw::GuestLocal<std::array<u8, 8>> uvwInfoLocal{};
                u8* const matIdxStr = matIdxLocal.ptr()->data();
                u8* const texIdxStr = texIdxLocal.ptr()->data();
                u8* const uvScaleStr = uvScaleLocal.ptr()->data();
                u8* const fabMicroStr = fabMicroLocal.ptr()->data();
                u8* const fabTilingStr = fabTilingLocal.ptr()->data();
                u8* const uvwInfoStr = uvwInfoLocal.ptr()->data();

                xmlGetAttrLiteral(matNode, matIdxStr, 0x1030553cu);
                xmlGetAttrLiteral(matNode, texIdxStr, 0x10305548u);
                xmlGetAttrLiteral(matNode, uvScaleStr, 0x10305584u);
                xmlGetAttrLiteral(matNode, fabMicroStr, 0x10305554u);
                xmlGetAttrLiteral(matNode, fabTilingStr, 0x1030550cu);
                xmlGetAttrLiteral(matNode, uvwInfoStr, 0x10305590u);

                const u32 matIndex = callU32(kFnParseU32Attr, matIdxStr, 0xffffffffu);
                if (matIndex < maxMatCount) {
                    u8* const entry = guestOffset(self, 0xc0u + matIndex * 0x18u);

                    if (readU8(readPtr(uvwInfoStr, 0x00u), 0x00u) != nullChar) {
                        botw::GuestLocal<std::array<u8, 8>> delimLocal{};
                        u8* const delimObj = delimLocal.ptr()->data();
                        writeU32(delimObj, 0x00u, 0x10304a40u);
                        writeU32(delimObj, 0x04u, kVtblSafeString);

                        vcallSafeStrTerm(uvwInfoStr);
                        const s32 endPos = safeStrLen(readPtr(uvwInfoStr, 0x00u), nullChar) + 1;
                        s32 pos = 0;
                        f32 v2 = zeroF;
                        f32 v3 = oneF;

                        skipToNumberToken(uvwInfoStr, delimObj, pos, endPos, nullChar);
                        f32 v0 = 0.0f;
                        if (parseNextTokenF32(uvwInfoStr, delimObj, pos, endPos, nullChar,
                                              initZeroD, v0)) {
                            writeF32(entry, 0x04u, v0);
                            skipToNumberToken(uvwInfoStr, delimObj, pos, endPos, nullChar);
                            f32 v1 = 0.0f;
                            if (parseNextTokenF32(uvwInfoStr, delimObj, pos, endPos, nullChar,
                                                  initZeroD, v1)) {
                                writeF32(entry, 0x08u, v1);
                                skipToNumberToken(uvwInfoStr, delimObj, pos, endPos, nullChar);
                                if (parseNextTokenF32(uvwInfoStr, delimObj, pos, endPos, nullChar,
                                                      initZeroD, v2)) {
                                    skipToNumberToken(uvwInfoStr, delimObj, pos, endPos, nullChar);
                                    parseNextTokenF32(uvwInfoStr, delimObj, pos, endPos, nullChar,
                                                      initZeroD, v3);
                                }
                            }
                        }

                        writeF32(entry, 0x0cu, v3);
                        writeF32(entry, 0x10u, oneF);
                        writeU32(entry, 0x00u, f32ToU32Ppc(v2, int32Limit));
                    }

                    if (readU8(readPtr(uvScaleStr, 0x00u), 0x00u) != nullChar) {
                        botw::GuestLocal<std::array<u8, 8>> delimLocal{};
                        u8* const delimObj = delimLocal.ptr()->data();
                        writeU32(delimObj, 0x00u, 0x10304a48u);
                        writeU32(delimObj, 0x04u, kVtblSafeString);

                        vcallSafeStrTerm(uvScaleStr);
                        const s32 endPos = safeStrLen(readPtr(uvScaleStr, 0x00u), nullChar) + 1;
                        s32 pos = 0;

                        skipToNumberToken(uvScaleStr, delimObj, pos, endPos, nullChar);
                        f32 sx = 0.0f;
                        if (parseNextTokenF32(uvScaleStr, delimObj, pos, endPos, nullChar,
                                              initZeroD, sx)) {
                            writeF32(entry, 0x04u, sx);
                            skipToNumberToken(uvScaleStr, delimObj, pos, endPos, nullChar);
                            f32 sy = 0.0f;
                            if (parseNextTokenF32(uvScaleStr, delimObj, pos, endPos, nullChar,
                                                  initZeroD, sy)) {
                                writeF32(entry, 0x08u, sy);
                            }
                        }
                    }

                    if (callS32(kFnSafeStringIsEmpty, texIdxStr) == 0) {
                        callVoid(kFnParseMatIndex, entry, matIdxStr);
                    }
                    if (callS32(kFnSafeStringIsEmpty, fabMicroStr) == 0) {
                        callVoid(kFnParseMatFloat, guestOffset(entry, 0x0cu), fabMicroStr);
                    }
                    if (callS32(kFnSafeStringIsEmpty, fabTilingStr) == 0) {
                        callVoid(kFnParseMatFloat, guestOffset(entry, 0x10u), fabTilingStr);
                    }

                    callVoid(kFnDestroyTrivialObj, uvwInfoStr, 2u);
                    callVoid(kFnDestroyTrivialObj, fabTilingStr, 2u);
                    callVoid(kFnDestroyTrivialObj, fabMicroStr, 2u);
                    callVoid(kFnDestroyTrivialObj, uvScaleStr, 2u);
                    callVoid(kFnDestroyTrivialObj, texIdxStr, 2u);
                    callVoid(kFnDestroyTrivialObj, matIdxStr, 2u);
                }
            }
        }

        callVoid(kFnDestroyTrivialObj, heightScaleStr, 2u);
        callVoid(kFnDestroyTrivialObj, worldScaleStr, 2u);
    }

    botw::GuestLocal<std::array<u8, 8>> extraKeyLocal{};
    u8* const extraKey = callPtr(kFnSafeStringCtor, extraKeyLocal.ptr()->data(), 0x1030559cu);
    u8* const extraArr = callPtr(kFnXmlFindChild, xmlRoot, extraKey);
    callVoid(kFnDestroyTrivialObj, extraKeyLocal.ptr()->data(), 2u);
    if (extraArr != nullptr) {
        callVoid(kFnParseExtraInfoArray, self, heap, extraArr);
    }

    botw::GuestLocal<std::array<u8, 8>> areaKeyLocal{};
    u8* const areaKey = callPtr(kFnSafeStringCtor, areaKeyLocal.ptr()->data(), 0x103055b0u);
    u8* const areaArr = callPtr(kFnXmlFindChild, xmlRoot, areaKey);
    callVoid(kFnDestroyTrivialObj, areaKeyLocal.ptr()->data(), 2u);
    if (callS32(kFnParseAreaArray, self, heap, areaArr) == 0) {
        u8* const logMgr = readPtr(readGuestPtr(kAddrTerrainMgrPtr), 0x940u);
        if (logMgr != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> pendingLocal{};
            u8* const pending = pendingLocal.ptr()->data();
            callVoid(kFnMovePendingHandle, guestOffset(logMgr, 0x58u), pending,
                     guestPtr(0x103055bcu));
            callVoid(kFnPendingSetTimeout, pending, 300u);
            callVoid(kFnPendingDtor, pending, 2u);
        }
    }
    return 1u;
#else
    (void)self;
    (void)heap;
    (void)xmlRoot;
    return 0u;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x036b1cc0, &ksys::parseTerrainSceneXml_036b1cc0);
