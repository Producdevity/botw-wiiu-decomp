#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033d2260 {

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kAddrZeroF32 = 0x102bc1ecu;
constexpr u32 kAddrOneF32 = 0x102bc48cu;
constexpr u32 kAddrHalfF32 = 0x102bc4a0u;
constexpr u32 kAddrThreeF32 = 0x102bc4a4u;
constexpr u32 kAddrFiveF32 = 0x102bc490u;
constexpr u32 kAddrTenF32 = 0x102bc494u;
constexpr u32 kAddrTwoFiftyFourF32 = 0x102bc498u;
constexpr u32 kAddrTwoFiftyFiveF32 = 0x102bc4b0u;
constexpr u32 kAddrMaxU16F32 = 0x102bc49cu;
constexpr u32 kAddrThreshold095F32 = 0x102bc488u;

constexpr u32 kAddrGlobalTerrainMgrPtr = 0x1046d688u;
constexpr u32 kAddrGlobalEnvMgrPtr = 0x1047be88u;
constexpr u32 kAddrGlobalForestSysPtr = 0x1047bf14u;
constexpr u32 kAddrGlobalTerrainArg = 0x10552eb8u;

constexpr u32 kAddrForestParamTable = 0x1046edfcu;
constexpr u32 kAddrMaxDistF32 = 0x1046ed58u;
constexpr u32 kAddrFadeMarginF32 = 0x1046ed5cu;
constexpr u32 kAddrGridStepF32 = 0x1046ed60u;
constexpr u32 kAddrGridScaleF32 = 0x1046ed64u;
constexpr u32 kAddrSpecialGridScaleF32 = 0x1046ed68u;
constexpr u32 kAddrHeightScaleF32 = 0x1046ed6cu;
constexpr u32 kAddrOverrideDist1F32 = 0x1046ed70u;
constexpr u32 kAddrOverrideDist2F32 = 0x1046ed74u;

constexpr u32 kAddrFlagForceFull = 0x1046ed80u;
constexpr u32 kAddrFlagForceShow = 0x1046ed84u;
constexpr u32 kAddrFlagForceHide = 0x1046ed85u;
constexpr u32 kAddrFlagUseHeightFade = 0x1046ed86u;
constexpr u32 kAddrFlagUseLod = 0x1046ed87u;
constexpr u32 kAddrFlagUseOverride1 = 0x1046ed88u;
constexpr u32 kAddrFlagUseOverride2 = 0x1046ed89u;
constexpr u32 kAddrFlagUseHeightScale = 0x1046ed8au;
constexpr u32 kAddrFlagSkipGrid = 0x1046ed8bu;
constexpr u32 kAddrFlagForceFull2 = 0x1046ed93u;

constexpr u32 kFnSampleTerrainHeight = 0x03294778u;
constexpr u32 kFnCheckUnitHidden = 0x033c8728u;
constexpr u32 kFnLookupInstance = 0x033cac7cu;
constexpr u32 kFnDestroySafeString = 0x033d2a0cu;
constexpr u32 kFnConstructSafeString = 0x033d2b24u;
constexpr u32 kFnSafeStringIncludes = 0x033d2b74u;
constexpr u32 kFnIsCmdQueueBusy = 0x035ce968u;
constexpr u32 kFnSetInstanceVisibility = 0x035cea8cu;
constexpr u32 kFnSetInstanceFadeFlag = 0x035ceb58u;
constexpr u32 kFnGetInstanceFadeDist = 0x035cec08u;
constexpr u32 kFnSetInstanceFadeDist = 0x035cecd0u;
constexpr u32 kFnGetForestCmdMgr = 0x036f3c28u;
constexpr u32 kFnGetForestVisMgr = 0x036f3c04u;
constexpr u32 kFnCheckVisRange = 0x036ff64cu;
constexpr u32 kFnCheckVisPoint = 0x03700b74u;

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* base, u32 offset) { return *guestConstOffset(base, offset); }

inline u16 readGuestU16(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return static_cast<u16>((static_cast<u16>(p[0]) << 8) | static_cast<u16>(p[1]));
}

inline u32 readGuestU32(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return (static_cast<u32>(p[0]) << 24) | (static_cast<u32>(p[1]) << 16) |
           (static_cast<u32>(p[2]) << 8) | static_cast<u32>(p[3]);
}

inline s32 readGuestS32(const u8* base, u32 offset) {
    return static_cast<s32>(readGuestU32(base, offset));
}

inline f32 readGuestF32(const u8* base, u32 offset) {
    return std::bit_cast<f32>(readGuestU32(base, offset));
}

inline u8* readGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<u8>(readGuestU32(base, offset));
}

inline void writeGuestU8(u8* base, u32 offset, u8 val) { *guestOffset(base, offset) = val; }

inline void writeGuestU16(u8* base, u32 offset, u16 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 8);
    p[1] = static_cast<u8>(val);
}

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 24);
    p[1] = static_cast<u8>(val >> 16);
    p[2] = static_cast<u8>(val >> 8);
    p[3] = static_cast<u8>(val);
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGlobalU32(u32 addr) { return readGuestU32(botw::guest_to_host<const u8>(addr), 0u); }

inline f32 readGlobalF32(u32 addr) { return std::bit_cast<f32>(readGlobalU32(addr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline f32 fsel(f32 cmp, f32 pos, f32 neg) { return cmp >= 0.0f ? pos : neg; }

inline f32 fmadds(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(b), static_cast<f64>(c)));
}

inline f32 fnmsubs(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(b), -static_cast<f64>(c)));
}

inline s32 fctiwz(f64 d) {
    if (std::isnan(d)) {
        return static_cast<s32>(0x80000000u);
    }
    if (d >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (d <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(d);
}

inline void callSafeStringCheck(u8* safeStr) {
    const u8* vtable = readGuestPtr(safeStr, 0x04u);
    const u32 fnAddr = readGuestU32(vtable, 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline s32 calcSafeStringLength(u32 strAddr, u8 terminator) {
    s32 len = 0;
    if (*botw::guest_to_host<const u8>(strAddr) != terminator) {
        while (true) {
            ++len;
            strAddr += 1u;
            if (len > 0x80000) {
                return 0;
            }
            if (*botw::guest_to_host<const u8>(strAddr) == terminator) {
                break;
            }
        }
    }
    return len;
}

inline bool safeStringIncludesInline(u8* hayStr, u32 needleAddr, bool callDtor = false) {
    botw::GuestLocal<std::array<u8, 8>> needleBuf;
    u8* needleStr = needleBuf.ptr()->data();
    writeGuestU32(needleStr, 0x00u, needleAddr);
    writeGuestU32(needleStr, 0x04u, kVtableSafeString);

    callSafeStringCheck(hayStr);
    const u8 terminator = readGlobalU8(kAddrNullChar);
    const s32 hayLen = calcSafeStringLength(readGuestU32(hayStr, 0x00u), terminator);
    callSafeStringCheck(needleStr);
    const s32 needleLen = calcSafeStringLength(readGuestU32(needleStr, 0x00u), terminator);

    bool found = false;
    const s32 maxIdx = hayLen - needleLen;
    if (maxIdx >= 0) {
        const u32 defaultCheckFn =
            readGuestU32(botw::guest_to_host<const u8>(kVtableSafeString), 0x1cu);
        botw::GuestLocal<std::array<u8, 8>> subBuf;
        u8* subStr = subBuf.ptr()->data();

        for (s32 idx = 0; idx <= maxIdx; ++idx) {
            const u32 startAddr = readGuestU32(hayStr, 0x00u) + static_cast<u32>(idx);
            writeGuestU32(subStr, 0x00u, startAddr);
            writeGuestU32(subStr, 0x04u, kVtableSafeString);

            botw::abi::call<void>(defaultCheckFn, subStr);
            callSafeStringCheck(subStr);
            const u32 subPtr = readGuestU32(subStr, 0x00u);
            callSafeStringCheck(needleStr);
            const u32 needlePtr = readGuestU32(needleStr, 0x00u);

            if (subPtr == needlePtr || needleLen <= 0) {
                found = true;
                break;
            }

            u32 pSub = readGuestU32(subStr, 0x00u);
            u32 pNeedle = readGuestU32(needleStr, 0x00u);
            bool matched = true;
            s32 rem = needleLen;
            while (true) {
                const u8 cSub = *botw::guest_to_host<const u8>(pSub);
                const u8 cNeedle = *botw::guest_to_host<const u8>(pNeedle);
                if (cSub != cNeedle) {
                    matched = false;
                    break;
                }
                if (cSub == terminator) {
                    break;
                }
                --rem;
                if (rem == 0) {
                    break;
                }
                pSub += 1u;
                pNeedle += 1u;
            }
            if (matched) {
                found = true;
                break;
            }
        }
    }

    if (callDtor) {
        botw::abi::call<void>(kFnDestroySafeString, needleStr, 2u);
    }
    return found;
}

inline bool safeStringIncludesCall(u8* hayStr, u32 needleAddr, bool useCtor, bool useDtor) {
    botw::GuestLocal<std::array<u8, 8>> needleBuf;
    u8* needleStr = needleBuf.ptr()->data();
    u8* argNeedle = needleStr;
    if (useCtor) {
        argNeedle = botw::abi::call<u8*>(kFnConstructSafeString, needleStr, needleAddr);
    } else {
        writeGuestU32(needleStr, 0x00u, needleAddr);
        writeGuestU32(needleStr, 0x04u, kVtableSafeString);
    }
    const u32 res = botw::abi::call<u32>(kFnSafeStringIncludes, hayStr, argNeedle);
    if (useDtor) {
        botw::abi::call<void>(kFnDestroySafeString, needleStr, 2u);
    }
    return res != 0u;
}

inline void copyVec3Words(u8* dst, const u8* src) {
    writeGuestU32(dst, 0x00u, readGuestU32(src, 0x00u));
    writeGuestU32(dst, 0x04u, readGuestU32(src, 0x04u));
    writeGuestU32(dst, 0x08u, readGuestU32(src, 0x08u));
}

inline void setSubElementsFlagAndZero(u8* self, u8* inst) {
    const u8* mgr = readGuestPtr(self, 0x24u);
    s32 count = readGuestS32(mgr, 0x98u);
    for (s32 i = 0; i < count; ++i) {
        u8* sub = guestOffset(readGuestPtr(inst, 0x0cu), static_cast<u32>(i) * 0x14u);
        writeGuestU8(sub, 0x09u, static_cast<u8>(readGuestU8(sub, 0x09u) | 0x01u));
        u8* sub2 = guestOffset(readGuestPtr(inst, 0x0cu), static_cast<u32>(i) * 0x14u);
        writeGuestU8(sub2, 0x08u, 0u);
        count = readGuestS32(readGuestPtr(self, 0x24u), 0x98u);
    }
}

inline void finalizeUnitFlags(u8* self, u16 flags) {
    if ((flags & 0x0004u) != 0u) {
        writeGuestU16(self, 0x04u, static_cast<u16>(flags | 0x0008u));
    } else {
        writeGuestU16(self, 0x04u, static_cast<u16>(flags & 0xfff7u));
    }
}

} // namespace detail_033d2260
#endif

s32 classifyModelUnitType(u8* nameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033d2260;

    if (safeStringIncludesInline(nameStr, 0x102bc2d4u)) {
        if (safeStringIncludesInline(nameStr, 0x102bc210u)) {
            return 44;
        }
        if (safeStringIncludesInline(nameStr, 0x102bc218u)) {
            return 45;
        }
    }

    if (!safeStringIncludesInline(nameStr, 0x102bc260u)) {
        return -1;
    }

    if (safeStringIncludesInline(nameStr, 0x102bc34cu)) {
        if (safeStringIncludesInline(nameStr, 0x102bc35cu)) {
            return -1;
        }
        if (safeStringIncludesInline(nameStr, 0x102bc368u)) {
            return 3;
        }
        if (safeStringIncludesInline(nameStr, 0x102bc220u)) {
            return 2;
        }
        if (safeStringIncludesInline(nameStr, 0x102bc268u)) {
            return 0;
        }
        if (safeStringIncludesInline(nameStr, 0x102bc2f0u)) {
            return 0;
        }
        if (safeStringIncludesInline(nameStr, 0x102bc1f0u)) {
            return 4;
        }
        if (safeStringIncludesInline(nameStr, 0x102bc1f8u)) {
            return 5;
        }
    }

    if (safeStringIncludesInline(nameStr, 0x102bc374u)) {
        if (safeStringIncludesInline(nameStr, 0x102bc1f0u)) {
            return 6;
        }
    }

    if (safeStringIncludesInline(nameStr, 0x102bc388u)) {
        if (safeStringIncludesInline(nameStr, 0x102bc1f0u, true)) {
            return 7;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc39cu, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 46;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc278u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 47;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 48;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc228u, true, true)) {
            return 49;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc230u, true, true)) {
            return 50;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc238u, true, true)) {
            return 51;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc240u, true, true)) {
            return 52;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc248u, true, true)) {
            return 53;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc3b8u, true, true)) {
            return 54;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc3c4u, true, true)) {
            return 55;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc3d0u, true, true)) {
            return 56;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc2a8u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 57;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 58;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc3b8u, true, true)) {
            return 59;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc288u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 8;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 9;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc228u, true, true)) {
            return 10;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc230u, true, true)) {
            return 11;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc3dcu, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 12;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 13;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc250u, true, true)) {
            return 14;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc258u, true, true)) {
            return 15;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc238u, true, true)) {
            return 16;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc240u, true, true)) {
            return 17;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc3e8u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 21;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 22;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc228u, true, true)) {
            return 23;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc230u, true, true)) {
            return 24;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc300u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 18;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc30cu, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc3f4u, true, true)) {
            return 20;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 19;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc2bcu, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 25;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc250u, true, true)) {
            return 60;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc258u, true, true)) {
            return 61;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc400u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc200u, true, true)) {
            return 26;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc208u, true, true)) {
            return 27;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc31cu, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc3f4u, true, true)) {
            return 28;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc298u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc3f4u, true, true)) {
            return 29;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc32cu, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 30;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 31;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc40cu, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 32;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 33;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc228u, true, true)) {
            return 34;
        }
    }

    if (safeStringIncludesCall(nameStr, 0x102bc2c8u, true, true)) {
        if (safeStringIncludesCall(nameStr, 0x102bc210u, true, true)) {
            return 35;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc218u, true, true)) {
            return 36;
        }
        if (safeStringIncludesCall(nameStr, 0x102bc228u, true, true)) {
            return 37;
        }
    }

    if (!safeStringIncludesCall(nameStr, 0x102bc338u, true, true)) {
        return -1;
    }

    if (safeStringIncludesCall(nameStr, 0x102bc270u, true, false)) {
        return -1;
    }
    if (safeStringIncludesCall(nameStr, 0x102bc420u, false, false)) {
        return -1;
    }
    if (safeStringIncludesCall(nameStr, 0x102bc210u, true, false)) {
        return 38;
    }
    if (safeStringIncludesCall(nameStr, 0x102bc218u, false, false)) {
        return 39;
    }
    if (safeStringIncludesCall(nameStr, 0x102bc250u, false, false)) {
        return 40;
    }
    if (safeStringIncludesCall(nameStr, 0x102bc258u, true, false)) {
        return 41;
    }
    if (safeStringIncludesCall(nameStr, 0x102bc238u, false, false)) {
        return 42;
    }
    if (safeStringIncludesCall(nameStr, 0x102bc240u, false, true)) {
        return 43;
    }
    return -1;
#else
    (void)nameStr;
    return -1;
#endif
}
BOTW_EXPORT(0x033c5184, &classifyModelUnitType);

void updateForestUnitLod(u8* self, const u8* refPos, const u8* entryList) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033d2260;

    if (readGuestU32(self, 0x00u) != 3u) {
        return;
    }
    const u8* envMgr = readGlobalPtr(kAddrGlobalEnvMgrPtr);
    if (envMgr == nullptr) {
        return;
    }
    const u8* envEntry = nullptr;
    if (readGuestU32(envMgr, 0x45cu) > 3u) {
        const u8* envArr = readGuestPtr(envMgr, 0x464u);
        envEntry = readGuestPtr(envArr, 0x0cu);
    }
    if (envEntry == nullptr) {
        return;
    }

    const f32 threshold095 = readGlobalF32(kAddrThreshold095F32);
    const bool envOver1 = readGuestF32(envEntry, 0x2d4u) > threshold095;
    const bool envOver2 = readGuestF32(envEntry, 0x2ecu) > threshold095;

    u8* cmdMgr = botw::abi::call<u8*>(kFnGetForestCmdMgr, readGlobalPtr(kAddrGlobalForestSysPtr));
    u8* visMgr = botw::abi::call<u8*>(kFnGetForestVisMgr, readGlobalPtr(kAddrGlobalForestSysPtr));

    const u8* rangePtr = readGuestPtr(self, 0x30u);
    const u32 rangeStart = readGuestU16(rangePtr, 0x00u);
    const u32 rangeCount = readGuestU16(rangePtr, 0x02u);

    const u32 unitHidden = botw::abi::call<u32>(kFnCheckUnitHidden, self);
    if (unitHidden == 0u) {
        const u16 flags6 = readGuestU16(self, 0x06u);
        if ((flags6 & 0x0002u) != 0u) {
            writeGuestU16(self, 0x04u, static_cast<u16>(readGuestU16(self, 0x04u) | 0x0002u));
        }
        writeGuestU16(self, 0x06u, static_cast<u16>(readGuestU16(self, 0x06u) & 0xfffdu));
    } else {
        writeGuestU16(self, 0x06u, static_cast<u16>(readGuestU16(self, 0x06u) | 0x0002u));
    }

    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* pos = posBuf.ptr()->data();

    const bool forceBranch = (readGlobalU8(kAddrFlagForceShow) != 0u) ||
                             (readGlobalU8(kAddrFlagForceHide) != 0u) || (unitHidden != 0u);
    if (forceBranch) {
        u16 curIdx = readGuestU16(self, 0x28u);
        bool enterLoop = static_cast<s32>(curIdx) < static_cast<s32>(rangeCount);
        if (!enterLoop) {
            writeGuestU16(self, 0x28u, 0u);
            enterLoop = 0 < static_cast<s32>(rangeCount);
        }
        if (enterLoop) {
            if (unitHidden != 0u) {
                do {
                    if (botw::abi::call<u32>(kFnIsCmdQueueBusy, cmdMgr) != 0u) {
                        break;
                    }
                    const u32 listIdx = rangeStart + readGuestU16(self, 0x28u);
                    u8* entry = readGuestPtr(entryList, 0x04u);
                    if (listIdx < readGuestU32(entryList, 0x00u)) {
                        entry = guestOffset(entry, listIdx * 0x1cu);
                    }
                    copyVec3Words(pos, guestConstOffset(entry, 0x10u));
                    u8* inst = botw::abi::call<u8*>(kFnLookupInstance, self, entry);
                    if (inst != nullptr) {
                        botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                              static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 0u,
                                              0u);
                        writeGuestU8(inst, 0x02u,
                                     static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                        setSubElementsFlagAndZero(self, inst);
                    }
                    const u16 nextIdx = static_cast<u16>(readGuestU16(self, 0x28u) + 1u);
                    writeGuestU16(self, 0x28u, nextIdx);
                } while (static_cast<s32>(readGuestU16(self, 0x28u)) <
                         static_cast<s32>(rangeCount));
            } else {
                do {
                    if (botw::abi::call<u32>(kFnIsCmdQueueBusy, cmdMgr) != 0u) {
                        break;
                    }
                    const u32 listIdx = rangeStart + readGuestU16(self, 0x28u);
                    u8* entry = readGuestPtr(entryList, 0x04u);
                    if (listIdx < readGuestU32(entryList, 0x00u)) {
                        entry = guestOffset(entry, listIdx * 0x1cu);
                    }
                    copyVec3Words(pos, guestConstOffset(entry, 0x10u));
                    u8* inst = botw::abi::call<u8*>(kFnLookupInstance, self, entry);
                    if (inst != nullptr) {
                        const u8 flagShow = readGlobalU8(kAddrFlagForceShow);
                        const u8 curByte = readGuestU8(inst, 0x02u);
                        if (flagShow != 0u) {
                            writeGuestU8(inst, 0x02u, static_cast<u8>(curByte | 0x01u));
                        } else {
                            writeGuestU8(inst, 0x02u, static_cast<u8>(curByte & 0xfeu));
                        }
                        if (readGlobalU8(kAddrFlagForceHide) != 0u) {
                            botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                                  static_cast<u32>(readGuestU16(entry, 0x02u)), pos,
                                                  1u, 0u);
                        }
                        if (readGlobalU8(kAddrFlagForceShow) != 0u) {
                            botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                                  static_cast<u32>(readGuestU16(entry, 0x02u)), pos,
                                                  0u, 0u);
                        }
                    }
                    const u16 nextIdx = static_cast<u16>(readGuestU16(self, 0x28u) + 1u);
                    writeGuestU16(self, 0x28u, nextIdx);
                } while (static_cast<s32>(readGuestU16(self, 0x28u)) <
                         static_cast<s32>(rangeCount));
            }
        }
        finalizeUnitFlags(self, readGuestU16(self, 0x04u));
        return;
    }

    const u16 flags4 = readGuestU16(self, 0x04u);
    if ((flags4 & 0x0004u) != 0u) {
        bool enterLoop = false;
        if ((flags4 & 0x0008u) != 0u &&
            static_cast<s32>(readGuestU16(self, 0x28u)) < static_cast<s32>(rangeCount)) {
            enterLoop = true;
        } else {
            writeGuestU16(self, 0x28u, 0u);
            enterLoop = static_cast<s32>(rangeCount) > 0;
        }
        if (enterLoop) {
            do {
                if (botw::abi::call<u32>(kFnIsCmdQueueBusy, cmdMgr) != 0u) {
                    break;
                }
                const u32 listIdx = rangeStart + readGuestU16(self, 0x28u);
                u8* entry = readGuestPtr(entryList, 0x04u);
                if (listIdx < readGuestU32(entryList, 0x00u)) {
                    entry = guestOffset(entry, listIdx * 0x1cu);
                }
                copyVec3Words(pos, guestConstOffset(entry, 0x10u));
                u8* inst = botw::abi::call<u8*>(kFnLookupInstance, self, entry);
                if (inst != nullptr) {
                    botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                          static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 0u,
                                          0u);
                    writeGuestU8(inst, 0x02u, static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                    setSubElementsFlagAndZero(self, inst);
                    const u8 entryFlags =
                        static_cast<u8>((readGuestU8(entry, 0x04u) & 0xefu) | 0x08u);
                    writeGuestU8(entry, 0x04u, entryFlags);
                    if ((entryFlags & 0x04u) != 0u) {
                        writeGuestU8(inst, 0x02u,
                                     static_cast<u8>(readGuestU8(inst, 0x02u) & 0xfeu));
                        botw::abi::call<void>(kFnSetInstanceFadeFlag, cmdMgr,
                                              static_cast<u32>(readGuestU16(entry, 0x02u)), pos,
                                              0u);
                    }
                }
                const u16 nextIdx = static_cast<u16>(readGuestU16(self, 0x28u) + 1u);
                writeGuestU16(self, 0x28u, nextIdx);
            } while (static_cast<s32>(readGuestU16(self, 0x28u)) < static_cast<s32>(rangeCount));
        }
        finalizeUnitFlags(self, readGuestU16(self, 0x04u));
        return;
    }

    const bool fullRefresh = ((flags4 & 0x0002u) != 0u) || ((flags4 & 0x0008u) != 0u);
    s32 batchLimit = 10;
    if (fullRefresh || readGlobalU8(kAddrFlagForceFull2) != 0u ||
        readGlobalU8(kAddrFlagForceFull) != 0u) {
        writeGuestU16(self, 0x28u, 0u);
        batchLimit = static_cast<s32>(rangeCount);
        if (fullRefresh) {
            const u8* terrainMgr = readGlobalPtr(kAddrGlobalTerrainMgrPtr);
            if (terrainMgr == nullptr || readGuestU32(terrainMgr, 0x44u) != 0u) {
                return;
            }
        }
        if (batchLimit <= 0) {
            finalizeUnitFlags(self, static_cast<u16>(readGuestU16(self, 0x04u) & 0xfffdu));
            return;
        }
    }

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 one = readGlobalF32(kAddrOneF32);
    const f32 five = readGlobalF32(kAddrFiveF32);
    const f32 ten = readGlobalF32(kAddrTenF32);
    const f32 twoFiftyFour = readGlobalF32(kAddrTwoFiftyFourF32);
    const f32 maxU16F32 = readGlobalF32(kAddrMaxU16F32);

    botw::GuestLocal<std::array<u8, 12>> samplePosBuf;
    botw::GuestLocal<std::array<u8, 4>> outHeightBuf;
    u8* samplePos = samplePosBuf.ptr()->data();
    u8* outHeight = outHeightBuf.ptr()->data();

    for (s32 iter = 0; iter < batchLimit; ++iter) {
        if (botw::abi::call<u32>(kFnIsCmdQueueBusy, cmdMgr) != 0u) {
            break;
        }
        const u16 curIdx = readGuestU16(self, 0x28u);
        if (static_cast<s32>(curIdx) >= static_cast<s32>(rangeCount)) {
            const u16 cleared = static_cast<u16>(readGuestU16(self, 0x04u) & 0xfffdu);
            writeGuestU16(self, 0x28u, 0u);
            finalizeUnitFlags(self, cleared);
            return;
        }

        const u32 listIdx = rangeStart + curIdx;
        u8* entry = readGuestPtr(entryList, 0x04u);
        if (listIdx < readGuestU32(entryList, 0x00u)) {
            entry = guestOffset(entry, listIdx * 0x1cu);
        }

        const f32 posX = readGuestF32(entry, 0x10u);
        const f32 posY = readGuestF32(entry, 0x14u);
        const f32 posZ = readGuestF32(entry, 0x18u);
        writeGuestF32(pos, 0x00u, posX);
        writeGuestF32(pos, 0x04u, posY);
        writeGuestF32(pos, 0x08u, posZ);

        const f32 dx = static_cast<f32>(posX - readGuestF32(refPos, 0x00u));
        const f32 dz = static_cast<f32>(posZ - readGuestF32(refPos, 0x08u));
        const f32 distSq = fmadds(dx, dx, static_cast<f32>(dz * dz));

        f32 dist;
        if (distSq > zero) {
            const f32 threeVal = readGlobalF32(kAddrThreeF32);
            const f32 halfVal = readGlobalF32(kAddrHalfF32);
            const f64 est = 1.0 / std::sqrt(static_cast<f64>(distSq));
            f32 invSqrt = static_cast<f32>(est);
            if (!std::isinf(est)) {
                const f32 estSq = static_cast<f32>(est * est);
                const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfVal));
                const f32 nr = fnmsubs(estSq, distSq, threeVal);
                invSqrt = static_cast<f32>(nr * halfEst);
            }
            dist = static_cast<f32>(invSqrt * distSq);
        } else {
            dist = static_cast<f32>(zero * distSq);
        }

        const u32 entryType = readGuestU8(entry, 0x05u);
        const u8* tableEntry =
            botw::guest_to_host<const u8>(kAddrForestParamTable + entryType * 20u);
        if (readGuestU8(tableEntry, 0x02u) != 0u &&
            (fullRefresh || readGuestU8(entry, 0x06u) == 0u)) {
            bool failed = false;
            bool isSpecial = false;
            f32 minVal = one;
            bool skipGrid = false;

            if (entryType >= 28u && entryType <= 29u) {
                isSpecial = true;
            } else if ((readGuestU16(self, 0x06u) & 0x0001u) != 0u &&
                       readGlobalU8(kAddrFlagSkipGrid) != 0u) {
                skipGrid = true;
                minVal = static_cast<f32>(zero * readGlobalF32(kAddrGridScaleF32));
            }

            if (!skipGrid) {
                const f32 step = readGlobalF32(kAddrGridStepF32);
                const f32 negStep = -step;
                const f32 offsetsX[9] = {negStep, zero,    step, negStep, zero,
                                         step,    negStep, zero, step};
                const s32 zMode[9] = {-1, -1, -1, 0, 0, 0, 1, 1, 1};

                for (s32 s = 0; s < 9; ++s) {
                    const f32 sx = static_cast<f32>(readGuestF32(pos, 0x00u) + offsetsX[s]);
                    const f32 sy = static_cast<f32>(readGuestF32(pos, 0x04u) + zero);
                    f32 sz;
                    if (zMode[s] < 0) {
                        sz = static_cast<f32>(readGuestF32(pos, 0x08u) + negStep);
                    } else if (zMode[s] > 0) {
                        sz = static_cast<f32>(readGuestF32(pos, 0x08u) + step);
                    } else {
                        sz = readGuestF32(pos, 0x08u);
                    }
                    writeGuestF32(samplePos, 0x00u, sx);
                    writeGuestF32(samplePos, 0x04u, sy);
                    writeGuestF32(samplePos, 0x08u, sz);

                    u8* terrainMgr = readGlobalPtr(kAddrGlobalTerrainMgrPtr);
                    f32 sampled = zero;
                    if (terrainMgr != nullptr) {
                        writeGuestF32(outHeight, 0x00u, zero);
                        const u32 ok =
                            botw::abi::call<u32>(kFnSampleTerrainHeight, terrainMgr, outHeight, 1u,
                                                 readGlobalU32(kAddrGlobalTerrainArg), samplePos);
                        sampled = readGuestF32(outHeight, 0x00u);
                        if (ok == 0u) {
                            failed = true;
                        }
                    }
                    const f32 prevMin = (s == 0) ? one : minVal;
                    minVal = fsel(static_cast<f32>(sampled - prevMin), prevMin, sampled);
                    if (failed) {
                        break;
                    }
                }
                if (!failed) {
                    minVal = static_cast<f32>(minVal * readGlobalF32(kAddrGridScaleF32));
                    if (isSpecial) {
                        minVal = static_cast<f32>(minVal * readGlobalF32(kAddrSpecialGridScaleF32));
                    }
                }
            }

            if (!failed) {
                if (!(minVal >= zero)) {
                    const s32 iv = fctiwz(static_cast<f64>(static_cast<f32>(zero * twoFiftyFour)));
                    writeGuestU8(entry, 0x06u, static_cast<u8>(static_cast<u32>(iv) + 1u));
                } else {
                    if (minVal > one) {
                        minVal = one;
                    }
                    const s32 iv =
                        fctiwz(static_cast<f64>(static_cast<f32>(minVal * twoFiftyFour)));
                    writeGuestU8(entry, 0x06u, static_cast<u8>(static_cast<u32>(iv) + 1u));
                }
            }
        }

        if ((readGuestU8(entry, 0x04u) & 0x80u) == 0u) {
            if (botw::abi::call<u32>(kFnCheckVisPoint, visMgr, pos, refPos) != 0u) {
                writeGuestU8(entry, 0x04u, static_cast<u8>(readGuestU8(entry, 0x04u) | 0x80u));
            }
        } else {
            if (botw::abi::call<u32>(kFnCheckVisRange, visMgr, pos, ten) == 0u) {
                writeGuestU8(entry, 0x04u, static_cast<u8>(readGuestU8(entry, 0x04u) & 0x7fu));
            }
        }

        const u32 curType = readGuestU8(entry, 0x05u);
        f32 threshold = readGuestF32(
            botw::guest_to_host<const u8>(kAddrForestParamTable + curType * 20u), 0x04u);
        if (readGlobalU8(kAddrFlagUseOverride1) != 0u && envOver1) {
            threshold = readGlobalF32(kAddrOverrideDist1F32);
        }
        if (readGlobalU8(kAddrFlagUseOverride2) != 0u && envOver2) {
            threshold = readGlobalF32(kAddrOverrideDist2F32);
        }
        if (readGlobalU8(kAddrFlagUseHeightFade) != 0u) {
            const f32 hByte = static_cast<f32>(static_cast<f64>(readGuestU8(entry, 0x06u)));
            const f32 ratio = static_cast<f32>(hByte / readGlobalF32(kAddrTwoFiftyFiveF32));
            const f32 maxDist = readGlobalF32(kAddrMaxDistF32);
            threshold = fmadds(static_cast<f32>(maxDist - threshold), ratio, threshold);
        }
        if (readGlobalU8(kAddrFlagUseHeightScale) != 0u) {
            const f32 dy = static_cast<f32>(readGuestF32(refPos, 0x04u) - readGuestF32(pos, 0x04u));
            const f32 slope = static_cast<f32>(dy / dist);
            const f32 scaled = static_cast<f32>(static_cast<f32>(threshold * slope) *
                                                readGlobalF32(kAddrHeightScaleF32));
            threshold = fsel(static_cast<f32>(scaled - threshold), scaled, threshold);
        }

        u8* inst = botw::abi::call<u8*>(kFnLookupInstance, self, entry);
        if (inst != nullptr) {
            const f32 fadeMargin = readGlobalF32(kAddrFadeMarginF32);
            const bool withinDist = dist < threshold;
            const bool pastInner = dist > static_cast<f32>(threshold - fadeMargin);
            const u8 eFlags = readGuestU8(entry, 0x04u);

            if ((eFlags & 0x02u) == 0u || fullRefresh) {
                if (withinDist) {
                    writeGuestU8(entry, 0x04u, static_cast<u8>(eFlags | 0x08u));
                    writeGuestU8(inst, 0x02u, static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                    if (pastInner) {
                        writeGuestU8(entry, 0x04u,
                                     static_cast<u8>(readGuestU8(entry, 0x04u) | 0x10u));
                        botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                              static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 1u,
                                              0u);
                        botw::abi::call<void>(
                            kFnSetInstanceFadeDist, cmdMgr,
                            static_cast<u32>(readGuestU16(entry, 0x02u)), pos,
                            static_cast<f32>(dist - readGlobalF32(kAddrFadeMarginF32)));
                    } else {
                        botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                              static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 0u,
                                              0u);
                    }
                } else {
                    writeGuestU8(entry, 0x04u, static_cast<u8>(eFlags & 0xf7u));
                    writeGuestU8(inst, 0x02u, static_cast<u8>(readGuestU8(inst, 0x02u) & 0xfeu));
                    botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                          static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 1u,
                                          0u);
                }
                writeGuestU8(entry, 0x04u, static_cast<u8>(readGuestU8(entry, 0x04u) | 0x02u));
            } else if ((eFlags & 0x10u) != 0u) {
                const f32 fadeDist =
                    botw::abi::call<f32>(kFnGetInstanceFadeDist, cmdMgr,
                                         static_cast<u32>(readGuestU16(entry, 0x02u)), pos);
                if (fadeDist >= zero) {
                    if (dist > static_cast<f32>(threshold + one)) {
                        writeGuestU8(entry, 0x04u,
                                     static_cast<u8>(readGuestU8(entry, 0x04u) & 0xe7u));
                        writeGuestU8(inst, 0x02u,
                                     static_cast<u8>(readGuestU8(inst, 0x02u) & 0xfeu));
                        botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                              static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 1u,
                                              0u);
                    } else {
                        f32 fadeMin = static_cast<f32>(fadeDist - one);
                        if (!(fadeMin >= five)) {
                            fadeMin = five;
                        }
                        if (dist < fadeMin) {
                            writeGuestU8(
                                entry, 0x04u,
                                static_cast<u8>((readGuestU8(entry, 0x04u) & 0xefu) | 0x08u));
                            writeGuestU8(inst, 0x02u,
                                         static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                            botw::abi::call<void>(kFnSetInstanceVisibility, cmdMgr,
                                                  static_cast<u32>(readGuestU16(entry, 0x02u)), pos,
                                                  0u, 0u);
                        }
                    }
                } else {
                    const u8 cleared10 = static_cast<u8>(readGuestU8(entry, 0x04u) & 0xefu);
                    if (withinDist) {
                        writeGuestU8(entry, 0x04u, static_cast<u8>(cleared10 | 0x08u));
                        writeGuestU8(inst, 0x02u,
                                     static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                    } else {
                        writeGuestU8(entry, 0x04u, static_cast<u8>(cleared10 & 0xf7u));
                        writeGuestU8(inst, 0x02u,
                                     static_cast<u8>(readGuestU8(inst, 0x02u) & 0xfeu));
                    }
                }
            } else if ((eFlags & 0x08u) != 0u) {
                if (pastInner) {
                    writeGuestU8(entry, 0x04u, static_cast<u8>(eFlags | 0x10u));
                    writeGuestU8(inst, 0x02u, static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                    botw::abi::call<void>(kFnSetInstanceFadeFlag, cmdMgr,
                                          static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 1u);
                    botw::abi::call<void>(kFnSetInstanceFadeDist, cmdMgr,
                                          static_cast<u32>(readGuestU16(entry, 0x02u)), pos, dist);
                }
            } else if (withinDist) {
                const f32 maxMinusMargin =
                    static_cast<f32>(readGlobalF32(kAddrMaxDistF32) - fadeMargin);
                if (dist < maxMinusMargin) {
                    writeGuestU8(entry, 0x04u, static_cast<u8>(eFlags | 0x08u));
                    writeGuestU8(inst, 0x02u, static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                    botw::abi::call<void>(kFnSetInstanceFadeDist, cmdMgr,
                                          static_cast<u32>(readGuestU16(entry, 0x02u)), pos,
                                          maxU16F32);
                } else {
                    writeGuestU8(entry, 0x04u, static_cast<u8>(eFlags | 0x10u));
                    writeGuestU8(inst, 0x02u, static_cast<u8>(readGuestU8(inst, 0x02u) | 0x01u));
                    botw::abi::call<void>(
                        kFnSetInstanceFadeDist, cmdMgr,
                        static_cast<u32>(readGuestU16(entry, 0x02u)), pos,
                        static_cast<f32>(dist - readGlobalF32(kAddrFadeMarginF32)));
                }
            }

            if ((readGuestU8(entry, 0x04u) & 0x08u) != 0u) {
                const bool useLod = (readGlobalU8(kAddrFlagUseHeightFade) != 0u) &&
                                    (readGlobalU8(kAddrFlagUseLod) != 0u);
                s32 subCount = readGuestS32(readGuestPtr(self, 0x24u), 0x98u);
                if (!useLod) {
                    for (s32 si = 0; si < subCount; ++si) {
                        u8* sub =
                            guestOffset(readGuestPtr(inst, 0x0cu), static_cast<u32>(si) * 0x14u);
                        writeGuestU8(sub, 0x09u, static_cast<u8>(readGuestU8(sub, 0x09u) | 0x01u));
                        subCount = readGuestS32(readGuestPtr(self, 0x24u), 0x98u);
                    }
                } else if (subCount > 0) {
                    const f32 distRatio = static_cast<f32>(dist / threshold);
                    for (s32 si = 0; si < subCount; ++si) {
                        u8* sub =
                            guestOffset(readGuestPtr(inst, 0x0cu), static_cast<u32>(si) * 0x14u);
                        writeGuestU8(sub, 0x09u, static_cast<u8>(readGuestU8(sub, 0x09u) | 0x01u));

                        const u32 subType = readGuestU8(entry, 0x05u);
                        const s32 lodMaxRaw = readGuestS32(
                            botw::guest_to_host<const u8>(kAddrForestParamTable + subType * 20u),
                            0x08u);
                        const f32 lodMaxF = static_cast<f32>(static_cast<f64>(lodMaxRaw));

                        f32 prod;
                        if (!(distRatio >= zero)) {
                            prod = static_cast<f32>(zero * lodMaxF);
                        } else {
                            f32 clamped = distRatio;
                            if (clamped > one) {
                                clamped = one;
                            }
                            prod = static_cast<f32>(clamped * lodMaxF);
                        }

                        const s32 iv = fctiwz(static_cast<f64>(prod));
                        const f32 ivF = static_cast<f32>(static_cast<f64>(iv));
                        s32 lod = iv;
                        if (ivF != prod && prod < zero) {
                            lod = iv - 1;
                        }

                        u8* subOut =
                            guestOffset(readGuestPtr(inst, 0x0cu), static_cast<u32>(si) * 0x14u);
                        if (lod < 0) {
                            writeGuestU8(subOut, 0x08u, 0u);
                        } else {
                            const s32 maxLod = fctiwz(static_cast<f64>(lodMaxF)) - 1;
                            if (lod > maxLod) {
                                lod = maxLod;
                            }
                            writeGuestU8(subOut, 0x08u, static_cast<u8>(lod));
                        }
                        subCount = readGuestS32(readGuestPtr(self, 0x24u), 0x98u);
                    }
                }
            }

            if ((readGuestU8(entry, 0x04u) & 0x04u) != 0u) {
                writeGuestU8(inst, 0x02u, static_cast<u8>(readGuestU8(inst, 0x02u) & 0xfeu));
                botw::abi::call<void>(kFnSetInstanceFadeFlag, cmdMgr,
                                      static_cast<u32>(readGuestU16(entry, 0x02u)), pos, 0u);
            }
        }

        writeGuestU16(self, 0x28u, static_cast<u16>(readGuestU16(self, 0x28u) + 1u));
    }

    finalizeUnitFlags(self, static_cast<u16>(readGuestU16(self, 0x04u) & 0xfffdu));
#else
    (void)self;
    (void)refPos;
    (void)entryList;
#endif
}
BOTW_EXPORT(0x033cad2c, &updateForestUnitLod);

} // namespace ksys
