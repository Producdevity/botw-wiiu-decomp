#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit0319f610 {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kChemMgrGlobalAddr = 0x1046d224u;
constexpr u32 kChemMatTableGlobalAddr = 0x1046d21cu;
constexpr u32 kOsThreadMgrGlobalAddr = 0x1046c920u;
constexpr u32 kOsGetThreadSpecificAddr = 0x040050c0u;
constexpr u32 kZeroVec3GlobalAddr = 0x10549dd0u;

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

inline void writeU16(u8* ptr, u16 value) { *reinterpret_cast<botw::be<u16>*>(ptr) = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline void writeGuestPtr(u8* ptr, const u8* target) { writeU32(ptr, botw::host_to_guest(target)); }

inline f32 ppcFsel(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return (cond >= 0.0f) ? ifGeZero : ifLtOrNan;
}

inline f32 ppcFabs(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) & 0x7fffffffu);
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

inline f32 invSqrtSingle(f32 value, f32 halfConst, f32 threeConst) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 corr = ppcFnmsubs(estSq, value, threeConst);
    return corr * halfEst;
}

inline void copyGlobalVec3Bits(u8* dst, u32 globalAddr) {
    const u8* src = botw::guest_to_host<const u8>(globalAddr);
    writeU32(dst, readU32(src));
    writeU32(offsetPtr(dst, 4), readU32(offsetPtr(src, 4)));
    writeU32(offsetPtr(dst, 8), readU32(offsetPtr(src, 8)));
}

inline void zeroCacheLines(u32 baseAddr, s32 byteSize) {
    if (byteSize <= 0)
        return;
    for (s32 off = 0; off < byteSize; off = static_cast<s32>(static_cast<u32>(off) + 32u)) {
        const u32 lineAddr = (baseAddr + static_cast<u32>(off)) & ~31u;
        u8* linePtr = botw::guest_to_host<u8>(lineAddr);
        for (u32 i = 0u; i < 32u; ++i)
            linePtr[i] = 0u;
    }
}

inline void callAssureTermination(u8* safeStr) {
    const u32 vtbl = readU32(offsetPtr(safeStr, 4));
    botw::abi::call<void>(readGlobalU32(vtbl + 0x1cu), safeStr);
}

inline bool safeStringEqualsLiteral(u8* lhsStr, u32 literalAddr, u8 nullChar) {
    botw::GuestLocal<std::array<u8, 8>> rhsBuf;
    u8* rhsStr = rhsBuf.ptr()->data();
    writeU32(rhsStr, literalAddr);
    writeU32(offsetPtr(rhsStr, 4), kSafeStringVtable);

    callAssureTermination(lhsStr);
    callAssureTermination(lhsStr);
    const u32 lhsAddrFirst = readU32(lhsStr);
    callAssureTermination(rhsStr);
    const u32 rhsAddrFirst = readU32(rhsStr);
    if (lhsAddrFirst == rhsAddrFirst)
        return true;

    u32 scanLhs = readU32(lhsStr);
    u32 scanRhs = readU32(rhsStr);
    for (u32 step = 0u; step < 0x80001u; ++step) {
        const u8 chLhs = readGlobalU8(scanLhs);
        const u8 chRhs = readGlobalU8(scanRhs);
        if (chLhs != chRhs)
            return false;
        if (chLhs == nullChar)
            return true;
        ++scanLhs;
        ++scanRhs;
    }
    return false;
}

inline void checkChemThreadGuard(u8* body) {
    if (botw::abi::call<u32>(0x031a3fbcu, readGuestPtr(offsetPtr(body, 76)), body) == 0u)
        return;
    u8* chemMgr = readGlobalPtr(kChemMgrGlobalAddr);
    if ((readU8(offsetPtr(chemMgr, 100)) & 1u) == 0u)
        return;
    u8* osMgr = readGlobalPtr(kOsThreadMgrGlobalAddr);
    botw::abi::call<void>(kOsGetThreadSpecificAddr, readGuestPtr(offsetPtr(osMgr, 96)));
    u8* chemMgrAfter = readGlobalPtr(kChemMgrGlobalAddr);
    if (body != chemMgrAfter)
        writeU8(offsetPtr(chemMgrAfter, 101), 100u);
}

inline f32 getEffectiveEnvTemp(const u8* envCtx, f32 clampMax) {
    const u32 envFlags = readU32(offsetPtr(envCtx, 4));
    const f32 rawTemp = readF32(offsetPtr(envCtx, 8));
    if ((envFlags & 0x40u) != 0u && (envFlags & 1u) != 0u)
        return ppcFsel(rawTemp - clampMax, clampMax, rawTemp);
    return rawTemp;
}

inline void addElemIntensityToAccum(u8* body, u32 elemLevel) {
    if (elemLevel < 1u)
        return;
    u32 getterAddr = 0x031a7084u;
    if (elemLevel == 1u)
        getterAddr = 0x031a706cu;
    else if (elemLevel == 2u)
        getterAddr = 0x031a7078u;
    const f32 addVal = botw::abi::call<f32>(getterAddr, readGuestPtr(offsetPtr(body, 76)));
    botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
    u8* accum = readGuestPtr(offsetPtr(body, 92));
    writeF32(offsetPtr(accum, 40), readF32(offsetPtr(accum, 40)) + addVal);
}

} // namespace detail_ksysUnit0319f610
#endif

void applyChemWindOrAirContact(u8* body, u8* contact, f32 dt) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0319f610;

    checkChemThreadGuard(body);
    if (botw::abi::call<u32>(0x03198f64u, body, contact, 0u) != 0u)
        return;

    f32 scaledDt = dt / readGlobalF32(0x1028c568u);

    botw::GuestLocal<std::array<u8, 12>> posBuf;
    botw::GuestLocal<std::array<u8, 12>> windDirBuf;
    u8* pos = posBuf.ptr()->data();
    u8* windDir = windDirBuf.ptr()->data();

    u8* contactShapeInit = readGuestPtr(offsetPtr(contact, 4));
    const u32 contactVtblInit = readU32(offsetPtr(contactShapeInit, 8));
    botw::abi::call<void>(0x03196594u, pos, body);

    const f32 windStrength =
        botw::abi::call<f32>(readGlobalU32(contactVtblInit + 124u),
                             readGuestPtr(offsetPtr(contact, 4)), windDir, pos, body);

    u8* contactShapeFlag = readGuestPtr(offsetPtr(contact, 4));
    const u32 contactVtblFlag = readU32(offsetPtr(contactShapeFlag, 8));
    if (botw::abi::call<u32>(readGlobalU32(contactVtblFlag + 156u), contactShapeFlag) != 0u) {
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 0x00100000u);
    }

    const u16 contactFlags = readU16(offsetPtr(contact, 8));
    const f32 zeroF = readGlobalF32(0x1028c564u);
    if ((contactFlags & 0x100u) != 0u) {
        if (windStrength > zeroF) {
            botw::GuestLocal<std::array<u8, 12>> scaledWindBuf;
            u8* scaledWind = scaledWindBuf.ptr()->data();
            writeF32(scaledWind, readF32(windDir) * windStrength);
            writeF32(offsetPtr(scaledWind, 4), readF32(offsetPtr(windDir, 4)) * windStrength);
            writeF32(offsetPtr(scaledWind, 8), readF32(offsetPtr(windDir, 8)) * windStrength);
            botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
            botw::abi::call<void>(0x031a25a8u, offsetPtr(readGuestPtr(offsetPtr(body, 92)), 64),
                                  scaledWind);
        }
        return;
    }

    if ((readU32(offsetPtr(readGuestPtr(offsetPtr(body, 20)), 412)) & 0x01000000u) != 0u &&
        readU8(offsetPtr(body, 136)) == 2u) {
        writeF32(offsetPtr(windDir, 4), zeroF);
    }

    if (windStrength > zeroF) {
        botw::GuestLocal<std::array<u8, 12>> scaledWindBuf;
        u8* scaledWind = scaledWindBuf.ptr()->data();
        writeF32(scaledWind, readF32(windDir) * windStrength);
        writeF32(offsetPtr(scaledWind, 4), readF32(offsetPtr(windDir, 4)) * windStrength);
        writeF32(offsetPtr(scaledWind, 8), readF32(offsetPtr(windDir, 8)) * windStrength);
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        botw::abi::call<void>(0x031a25a8u, offsetPtr(readGuestPtr(offsetPtr(body, 92)), 52),
                              scaledWind);
    }

    const f32 bodyTemp = readF32(offsetPtr(body, 316));
    botw::GuestLocal<std::array<u8, 12>> posBuf2;
    u8* pos2 = posBuf2.ptr()->data();
    botw::abi::call<void>(0x03196594u, pos2, body);

    u8* envCtx = readGuestPtr(offsetPtr(body, 80));
    const f32 refTemp = readGlobalF32(0x1028c6b0u);
    const f32 oneF = readGlobalF32(0x1028c400u);
    const f32 envClampMax = readGlobalF32(0x1028c590u);
    u8* contactShapeTemp = readGuestPtr(offsetPtr(contact, 4));
    f32 targetTemp = 0.0f;

    if (contactShapeTemp != nullptr) {
        botw::GuestLocal<botw::be<f32>> weightLocal;
        *weightLocal.ptr() = oneF;
        const u32 vtblTemp = readU32(offsetPtr(contactShapeTemp, 8));
        targetTemp = botw::abi::call<f32>(readGlobalU32(vtblTemp + 116u), contactShapeTemp,
                                          weightLocal.ptr(), pos2, body);
        f32 weight = static_cast<f32>(*weightLocal.ptr());
        if (weight < zeroF)
            weight = zeroF;
        else if (weight > oneF)
            weight = oneF;
        *weightLocal.ptr() = weight;

        if (envCtx != nullptr) {
            const f32 envTemp = getEffectiveEnvTemp(envCtx, envClampMax);
            const f32 blendWeight =
                botw::abi::call<f32>(0x0421067cu, weight, readGlobalF32(0x1028c57cu));
            const f32 blended = ppcFmadds(targetTemp - envTemp, blendWeight, envTemp);
            const f32 diff = blended - envTemp;
            if (targetTemp > refTemp)
                targetTemp = ppcFsel(diff, blended, envTemp);
            else
                targetTemp = ppcFsel(diff, envTemp, blended);
        }
    } else {
        targetTemp = readF32(offsetPtr(contact, 32));
    }

    f32 windFactor = ppcFsel(windStrength, windStrength, zeroF) / readGlobalF32(0x1028c588u);
    if (windFactor < zeroF)
        windFactor = zeroF;
    else if (windFactor > oneF)
        windFactor = oneF;

    const f32 heatCoeff = readF32(offsetPtr(body, 36)) * (targetTemp - bodyTemp);
    const f32 windScale =
        ppcFmadds(readGlobalF32(0x1028c568u), windFactor, readGlobalF32(0x1028c640u));
    scaledDt = ((heatCoeff * windScale) * scaledDt) *
               botw::abi::call<f32>(0x031a700cu, readGuestPtr(offsetPtr(body, 76)));
    botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
    if (!(readGlobalF32(0x1028c408u) < ppcFabs(scaledDt))) {
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeF32(offsetPtr(accum, 28), readF32(offsetPtr(accum, 28)) + scaledDt);
    }

    botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
    const f32 minTemp = readF32(offsetPtr(body, 112));
    const f32 maxTemp = readF32(offsetPtr(body, 116));
    if (minTemp < targetTemp)
        writeF32(offsetPtr(body, 112), targetTemp);
    if (maxTemp > targetTemp)
        writeF32(offsetPtr(body, 116), targetTemp);

    const u32 bodyFlags8 = readU32(offsetPtr(body, 8));
    u8* otherBody = readGuestPtr(offsetPtr(contact, 108));
    if ((bodyFlags8 & 0x8000u) != 0u && otherBody != nullptr &&
        (readU32(offsetPtr(otherBody, 8)) & 0x8000u) != 0u &&
        (readU32(offsetPtr(otherBody, 8)) & 0x800u) != 0u) {
        const u8 otherState = readU8(offsetPtr(otherBody, 135));
        u8 elemKind = 0u;
        u8 elemPower = 0u;
        if ((otherState & 4u) != 0u) {
            elemPower = readU8(offsetPtr(otherBody, 157));
            elemKind = 2u;
        } else if ((otherState & 8u) != 0u) {
            elemPower = readU8(offsetPtr(otherBody, 157));
            elemKind = 3u;
        } else if (readU8(offsetPtr(otherBody, 136)) == 2u) {
            elemKind = 1u;
            elemPower = static_cast<u8>(botw::abi::call<u32>(0x03198594u, otherBody));
        }
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeU8(offsetPtr(accum, 12), elemKind);
        writeU8(offsetPtr(accum, 13), elemPower);
    } else {
        const u8 contactMode = readU8(offsetPtr(contact, 11));
        u8* envAdjust = readGuestPtr(offsetPtr(body, 80));
        if (contactMode <= 1u) {
            if (targetTemp < refTemp) {
                if (getEffectiveEnvTemp(envAdjust, envClampMax) > readGlobalF32(0x1028c608u)) {
                    const f32 envT = getEffectiveEnvTemp(envAdjust, envClampMax);
                    f32 damp = (readGlobalF32(0x1028c60cu) - envT) * readGlobalF32(0x1028c584u);
                    if (damp < zeroF)
                        damp = zeroF;
                    else if (damp > oneF)
                        damp = oneF;
                    targetTemp =
                        ppcFmadds(readGlobalF32(0x1028c6b4u) - targetTemp, oneF - damp, targetTemp);
                }
            } else {
                if (getEffectiveEnvTemp(envAdjust, envClampMax) < zeroF) {
                    const f32 envT = getEffectiveEnvTemp(envAdjust, envClampMax);
                    f32 damp =
                        ppcFneg((readGlobalF32(0x1028c610u) - envT) * readGlobalF32(0x1028c584u));
                    if (damp < zeroF)
                        damp = zeroF;
                    else if (damp > oneF)
                        damp = oneF;
                    targetTemp =
                        ppcFmadds(readGlobalF32(0x1028c654u) - targetTemp, oneF - damp, targetTemp);
                }
            }
        }
        const f32 envBase = getEffectiveEnvTemp(envAdjust, envClampMax);
        targetTemp = targetTemp - envBase;
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        if (targetTemp > zeroF) {
            const f32 curHot = readF32(offsetPtr(accum, 32));
            writeF32(offsetPtr(accum, 32), ppcFsel(targetTemp - curHot, targetTemp, curHot));
        } else {
            const f32 curCold = readF32(offsetPtr(accum, 36));
            writeF32(offsetPtr(accum, 36), ppcFsel(targetTemp - curCold, curCold, targetTemp));
        }
    }

    u8* envEnd = readGuestPtr(offsetPtr(body, 80));
    if (envEnd == nullptr || (readU32(offsetPtr(envEnd, 4)) & 0x40u) == 0u) {
        if (readU32(offsetPtr(contact, 104)) == 2u && readF32(offsetPtr(contact, 32)) > refTemp) {
            const f32 addVal = botw::abi::call<f32>(0x031a706cu, readGuestPtr(offsetPtr(body, 76)));
            botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
            u8* accum = readGuestPtr(offsetPtr(body, 92));
            writeF32(offsetPtr(accum, 40), readF32(offsetPtr(accum, 40)) + addVal);
        }
    }
#else
    (void)body;
    (void)contact;
    (void)dt;
#endif
}

void applyChemElementContact(u8* body, u8* contact, u32 skipThreshCheck, u32 elemLevel,
                             u32 modeFlag, f32 dt) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0319f610;

    checkChemThreadGuard(body);
    if (botw::abi::call<u32>(0x03198f64u, body, contact, 0u) != 0u)
        return;

    const f32 scaledDt = dt / readGlobalF32(0x1028c568u);

    u8 suppressWet = 1u;
    if ((readU16(offsetPtr(body, 132)) & 0x400u) == 0u) {
        const u32 mgrFlags = readU32(offsetPtr(readGuestPtr(offsetPtr(body, 76)), 184));
        if ((mgrFlags & 0x80000u) == 0u && (mgrFlags & 0x100000u) == 0u)
            suppressWet = 0u;
    }

    u8* otherBody = (contact != nullptr) ? readGuestPtr(offsetPtr(contact, 108)) : nullptr;

    if (modeFlag != 0u) {
        const f32 curMoisture = readF32(offsetPtr(body, 152));
        if (readU8(offsetPtr(body, 136)) == 2u) {
            if (curMoisture > readGlobalF32(0x1028c5e0u))
                return;
        } else {
            if (curMoisture > readGlobalF32(0x1028c5dcu))
                return;
        }
        if ((readU32(offsetPtr(readGuestPtr(offsetPtr(body, 20)), 412)) & 0x200000u) != 0u)
            return;
    }

    if (skipThreshCheck == 0u &&
        (readU32(offsetPtr(readGuestPtr(offsetPtr(body, 20)), 412)) & 0x10000u) != 0u &&
        (readU32(offsetPtr(body, 8)) & 0x8000u) != 0u && contact != nullptr) {
        u8* shapeB = readGuestPtr(offsetPtr(contact, 4));
        if (shapeB != nullptr) {
            const u32 vtblB = readU32(offsetPtr(shapeB, 8));
            const f32 val = botw::abi::call<f32>(readGlobalU32(vtblB + 180u), shapeB, body);
            const f32 thresh = botw::abi::call<f32>(0x031a7150u, readGuestPtr(offsetPtr(body, 76)));
            if (val < thresh)
                return;
        }
    }

    if (otherBody != nullptr) {
        if (contact != readGuestPtr(offsetPtr(body, 400))) {
            if ((readU32(offsetPtr(readGuestPtr(offsetPtr(otherBody, 20)), 412)) & 0x2000u) != 0u)
                return;
        }
        const u32 otherFlags8 = readU32(offsetPtr(otherBody, 8));
        if ((otherFlags8 & 0x800u) != 0u) {
            if ((otherFlags8 & 0x00050000u) != 0u && (otherFlags8 & 0x40u) == 0u)
                return;
            if ((readU32(offsetPtr(body, 8)) & 0x800u) != 0u)
                return;
        }
    }

    if (contact != nullptr)
        elemLevel = readU8(offsetPtr(contact, 10));

    botw::abi::call<void>(0x03199c20u, offsetPtr(body, 84), contact, elemLevel, modeFlag);
    if (modeFlag == 0u) {
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 32u);
    }

    if (botw::abi::call<u32>(0x03199cc0u, elemLevel, static_cast<u32>(readU8(offsetPtr(body, 328))),
                             modeFlag) != 0u) {
        return;
    }

    if (modeFlag == 0u) {
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 64u);
    }

    const f32 zeroF = readGlobalF32(0x1028c564u);
    const f32 oneF = readGlobalF32(0x1028c400u);
    f32 levelWeight = zeroF;
    if (elemLevel == 1u)
        levelWeight = readGlobalF32(0x1028c57cu);
    else if (elemLevel > 1u)
        levelWeight = oneF;
    if (botw::abi::call<u32>(0x03198f20u, body) != 0u)
        levelWeight = zeroF;

    if (contact == nullptr) {
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 4u);

        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        accum = readGuestPtr(offsetPtr(body, 92));
        writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 1u);

        if ((readU32(offsetPtr(readGuestPtr(offsetPtr(body, 20)), 412)) & 1u) != 0u &&
            (readU8(offsetPtr(body, 134)) & 1u) == 0u && suppressWet == 0u) {
            botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
            accum = readGuestPtr(offsetPtr(body, 92));
            writeF32(offsetPtr(accum, 48),
                     ppcFmadds(dt, levelWeight, readF32(offsetPtr(accum, 48))));
        }

        botw::abi::call<void>(0x03199cf4u, offsetPtr(body, 84), static_cast<u8*>(nullptr),
                              elemLevel, modeFlag, oneF);
        addElemIntensityToAccum(body, elemLevel);
        return;
    }

    const f32 bodyTemp = readF32(offsetPtr(body, 316));
    botw::GuestLocal<botw::be<f32>> weightLocal;
    botw::GuestLocal<std::array<u8, 12>> posBuf;
    *weightLocal.ptr() = oneF;
    u8* pos = posBuf.ptr()->data();

    u8* contactShapeInit = readGuestPtr(offsetPtr(contact, 4));
    const u32 contactVtblInit = readU32(offsetPtr(contactShapeInit, 8));
    botw::abi::call<void>(0x03196594u, pos, body);

    const f32 contactTemp =
        botw::abi::call<f32>(readGlobalU32(contactVtblInit + 116u),
                             readGuestPtr(offsetPtr(contact, 4)), weightLocal.ptr(), pos, body);
    if (!(static_cast<f32>(*weightLocal.ptr()) > zeroF))
        return;

    if (contact != readGuestPtr(offsetPtr(body, 400))) {
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 4u);

        if (otherBody != nullptr) {
            if ((readU32(offsetPtr(otherBody, 8)) & 0x40u) != 0u) {
                botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
                accum = readGuestPtr(offsetPtr(body, 92));
                writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 0x4000u);
            }
            const u32 otherFlags8 = readU32(offsetPtr(otherBody, 8));
            if (readU8(offsetPtr(otherBody, 136)) == 2u && (otherFlags8 & 0x100000u) != 0u) {
                const u32 bodyFlags8 = readU32(offsetPtr(body, 8));
                bool triggerFlag2 = false;
                if ((bodyFlags8 & 0x800u) == 0u && (bodyFlags8 & 0x4000u) == 0u) {
                    const u32 matFlags = readU32(offsetPtr(readGuestPtr(offsetPtr(body, 20)), 412));
                    if ((matFlags & 0x200000u) != 0u)
                        triggerFlag2 = true;
                } else {
                    u8* mat = readGuestPtr(offsetPtr(body, 20));
                    bool allow = false;
                    if ((readU32(offsetPtr(mat, 412)) & 8u) == 0u)
                        allow = true;
                    else if ((readU8(offsetPtr(body, 134)) & 4u) != 0u)
                        allow = true;
                    if ((readU32(offsetPtr(mat, 412)) & 0x200000u) != 0u || allow)
                        triggerFlag2 = true;
                }
                if (triggerFlag2) {
                    checkChemThreadGuard(body);
                    botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
                    accum = readGuestPtr(offsetPtr(body, 92));
                    writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 2u);
                }
            }
        }
    }

    if (otherBody != nullptr && (readU32(offsetPtr(otherBody, 8)) & 0x40u) != 0u) {
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 8u);
    }

    if ((readU32(offsetPtr(readGuestPtr(offsetPtr(body, 20)), 412)) & 1u) != 0u &&
        (readU8(offsetPtr(body, 134)) & 1u) == 0u && suppressWet == 0u) {
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        u8* accum = readGuestPtr(offsetPtr(body, 92));
        writeF32(offsetPtr(accum, 48), ppcFmadds(dt, levelWeight, readF32(offsetPtr(accum, 48))));
    }

    f32 resistFactor = oneF - readF32(offsetPtr(body, 340));
    if (contact != readGuestPtr(offsetPtr(body, 400))) {
        u8* shapeResist = readGuestPtr(offsetPtr(contact, 4));
        const u32 vtblResist = readU32(offsetPtr(shapeResist, 8));
        resistFactor = resistFactor *
                       botw::abi::call<f32>(readGlobalU32(vtblResist + 140u), shapeResist, body);
    }

    f32 heatScale = zeroF;
    u8* shapeHasHeat = readGuestPtr(offsetPtr(contact, 4));
    const u32 vtblHasHeat = readU32(offsetPtr(shapeHasHeat, 8));
    if (botw::abi::call<u32>(readGlobalU32(vtblHasHeat + 92u), shapeHasHeat) != 0u) {
        u8* shapeHeat = readGuestPtr(offsetPtr(contact, 4));
        const u32 vtblHeat = readU32(offsetPtr(shapeHeat, 8));
        heatScale = botw::abi::call<f32>(readGlobalU32(vtblHeat + 164u), shapeHeat, body);
    }

    if (contactTemp > bodyTemp) {
        const f32 diff = contactTemp - bodyTemp;
        const f32 clampedDiff = ppcFsel(diff, diff, zeroF);
        f32 heatDelta = (heatScale * clampedDiff) * readGlobalF32(0x1028c61cu);
        heatDelta =
            (heatDelta * botw::abi::call<f32>(0x031a7018u, readGuestPtr(offsetPtr(body, 76)))) *
            scaledDt;
        heatDelta =
            (heatDelta * botw::abi::call<f32>(0x031a700cu, readGuestPtr(offsetPtr(body, 76)))) *
            resistFactor;
        botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
        if (!(readGlobalF32(0x1028c408u) < ppcFabs(heatDelta))) {
            u8* accum = readGuestPtr(offsetPtr(body, 92));
            writeF32(offsetPtr(accum, 28), readF32(offsetPtr(accum, 28)) + heatDelta);
        }
    }

    botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
    const f32 minTemp = readF32(offsetPtr(body, 112));
    const f32 maxTemp = readF32(offsetPtr(body, 116));
    if (minTemp < contactTemp)
        writeF32(offsetPtr(body, 112), contactTemp);
    if (maxTemp > contactTemp)
        writeF32(offsetPtr(body, 116), contactTemp);

    botw::abi::call<void>(0x03199cf4u, offsetPtr(body, 84), contact, elemLevel, modeFlag,
                          heatScale);
    addElemIntensityToAccum(body, elemLevel);

    botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));
    u8* accum = readGuestPtr(offsetPtr(body, 92));
    writeU32(offsetPtr(accum, 8), readU32(offsetPtr(accum, 8)) | 1u);
#else
    (void)body;
    (void)contact;
    (void)skipThreshCheck;
    (void)elemLevel;
    (void)modeFlag;
    (void)dt;
#endif
}

void initChemRigidBody(u8* body, u8* paramObj, u8* shapeObj) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0319f610;

    checkChemThreadGuard(body);

    const u32 paramVtbl = readU32(paramObj);
    u8* matNameStr = botw::abi::call<u8*>(readGlobalU32(paramVtbl + 12u), paramObj);
    const u8 nullChar = readGlobalU8(kNullCharAddr);
    if (readU8(readGuestPtr(matNameStr)) != nullChar) {
        u8* matNameStr2 = botw::abi::call<u8*>(readGlobalU32(readU32(paramObj) + 12u), paramObj);
        (void)safeStringEqualsLiteral(matNameStr2, 0x1028c598u, nullChar);
    }

    u8* matNameStr3 = botw::abi::call<u8*>(readGlobalU32(readU32(paramObj) + 12u), paramObj);
    u8* mat =
        botw::abi::call<u8*>(0x031a01dcu, readGlobalPtr(kChemMatTableGlobalAddr), matNameStr3);
    const u32 bodyId = botw::abi::call<u32>(0x031a23f0u, readGlobalPtr(kChemMgrGlobalAddr));

    writeGuestPtr(offsetPtr(body, 24), paramObj);
    writeU32(offsetPtr(body, 12), bodyId);
    writeU8(offsetPtr(body, 4), 0u);
    writeGuestPtr(offsetPtr(body, 16), shapeObj);
    writeGuestPtr(offsetPtr(body, 20), mat);
    writeU32(offsetPtr(body, 8), 0u);

    bool setSpecialFlag = true;
    if ((readU32(offsetPtr(mat, 412)) & 0x40u) == 0u &&
        (readU32(offsetPtr(mat, 412)) & 0x80000u) == 0u) {
        u8* paramStored = readGuestPtr(offsetPtr(body, 24));
        u8* actorNameStr =
            botw::abi::call<u8*>(readGlobalU32(readU32(paramStored) + 20u), paramStored);
        setSpecialFlag = safeStringEqualsLiteral(actorNameStr, 0x1028c5a0u, nullChar);
    }

    u8* matReload = readGuestPtr(offsetPtr(body, 20));
    if (setSpecialFlag)
        writeU32(offsetPtr(body, 8), readU32(offsetPtr(body, 8)) | 2u);

    if (safeStringEqualsLiteral(offsetPtr(matReload, 44), 0x1028c5a8u, nullChar))
        writeU32(offsetPtr(body, 8), readU32(offsetPtr(body, 8)) | 0x10000000u);

    u8* matReload2 = readGuestPtr(offsetPtr(body, 20));
    if (safeStringEqualsLiteral(offsetPtr(matReload2, 44), 0x1028c5b0u, nullChar))
        writeU32(offsetPtr(body, 8), readU32(offsetPtr(body, 8)) | 0x30000000u);

    u8* shapeStored = readGuestPtr(offsetPtr(body, 16));
    const f32 initVal =
        botw::abi::call<f32>(readGlobalU32(readU32(shapeStored) + 196u), shapeStored);
    writeF32(offsetPtr(body, 28), initVal);
    writeU32(offsetPtr(body, 80), 0u);
    writeU32(offsetPtr(body, 76), 0u);

    u8* shapeStored2 = readGuestPtr(offsetPtr(body, 16));
    u8* shapeNameStr =
        botw::abi::call<u8*>(readGlobalU32(readU32(shapeStored2) + 108u), shapeStored2);
    callAssureTermination(shapeNameStr);

    const s32 bufSize = static_cast<s32>(readU32(offsetPtr(body, 84)));
    const u32 bufBase = readU32(offsetPtr(body, 88));
    writeU32(offsetPtr(body, 100), readU32(shapeNameStr));
    zeroCacheLines(bufBase, bufSize);

    const f32 c404 = readGlobalF32(0x1028c404u);
    const f32 c408 = readGlobalF32(0x1028c408u);
    writeF32(offsetPtr(body, 112), c404);
    writeF32(offsetPtr(body, 116), c408);
    writeF32(offsetPtr(body, 120), c408);
    writeU8(offsetPtr(body, 106), 255u);
    botw::abi::call<void>(0x03194b3cu, offsetPtr(body, 84));

    writeU8(offsetPtr(body, 104), static_cast<u8>((readU8(offsetPtr(body, 104)) | 1u) & 0xfdu));
    writeU32(offsetPtr(body, 128), 0u);
    writeU16(offsetPtr(body, 132), 0u);
    writeU8(offsetPtr(body, 134), 0u);
    writeU8(offsetPtr(body, 136), 0u);
    writeU8(offsetPtr(body, 137), 0u);
    writeU8(offsetPtr(body, 138), 0u);
    writeU8(offsetPtr(body, 139), 0u);

    const f32 oneF = readGlobalF32(0x1028c400u);
    const f32 zeroF = readGlobalF32(0x1028c564u);
    const f32 c594 = readGlobalF32(0x1028c594u);

    writeF32(offsetPtr(body, 140), oneF);
    writeF32(offsetPtr(body, 144), zeroF);
    writeF32(offsetPtr(body, 148), zeroF);
    writeF32(offsetPtr(body, 152), zeroF);
    writeU8(offsetPtr(body, 156), 0u);
    writeU8(offsetPtr(body, 157), 1u);

    for (s32 off = 160; off <= 252; off += 4)
        writeF32(offsetPtr(body, off), zeroF);
    writeU32(offsetPtr(body, 256), 0u);
    for (s32 off = 260; off <= 272; off += 4)
        writeF32(offsetPtr(body, off), zeroF);
    writeF32(offsetPtr(body, 276), oneF);
    writeF32(offsetPtr(body, 280), oneF);
    for (s32 off = 284; off <= 304; off += 4)
        writeF32(offsetPtr(body, off), zeroF);
    for (s32 off = 308; off <= 324; off += 4)
        writeF32(offsetPtr(body, off), c594);

    u8* matFinal = readGuestPtr(offsetPtr(body, 20));
    writeU8(offsetPtr(body, 328), static_cast<u8>(readU32(offsetPtr(matFinal, 508))));
    writeU8(offsetPtr(body, 329), 0u);
    writeU8(offsetPtr(body, 330), 2u);
    for (s32 off = 332; off <= 360; off += 4)
        writeF32(offsetPtr(body, off), zeroF);
    writeU8(offsetPtr(body, 364), 255u);
    writeU32(offsetPtr(body, 368), 0u);
    writeU32(offsetPtr(body, 372), 0u);
    writeU32(offsetPtr(body, 376), 0u);
    writeF32(offsetPtr(body, 380), zeroF);
    writeF32(offsetPtr(body, 384), zeroF);
    writeF32(offsetPtr(body, 388), zeroF);
    writeU32(offsetPtr(body, 392), 0u);
    writeF32(offsetPtr(body, 396), zeroF);
    writeF32(offsetPtr(body, 456), zeroF);

    botw::abi::call<void>(0x03195b04u, body);
#else
    (void)body;
    (void)paramObj;
    (void)shapeObj;
#endif
}

u8* constructChemRigidBody(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0319f610;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(0x0308e578u, 460u);
        if (self == nullptr)
            return nullptr;
    }

    const f32 zeroF = readGlobalF32(0x1028c564u);
    const f32 oneF = readGlobalF32(0x1028c400u);
    const f32 c568 = readGlobalF32(0x1028c568u);

    writeU32(self, 0x1028c758u);
    writeU8(offsetPtr(self, 4), 0u);
    writeU32(offsetPtr(self, 8), 0u);
    writeU32(offsetPtr(self, 12), 0u);
    writeU32(offsetPtr(self, 16), 0u);
    writeU32(offsetPtr(self, 20), 0u);
    writeU32(offsetPtr(self, 24), 0u);
    for (s32 off = 28; off <= 72; off += 4)
        writeF32(offsetPtr(self, off), zeroF);
    writeU32(offsetPtr(self, 76), 0u);
    writeU32(offsetPtr(self, 80), 0u);

    u8* sub = offsetPtr(self, 84);
    writeU32(offsetPtr(sub, 40), 0x1028c4b8u);
    writeU32(sub, 0u);
    writeU32(offsetPtr(sub, 4), 0u);
    writeU32(offsetPtr(sub, 8), 0u);
    writeU32(offsetPtr(sub, 12), 0x1028c4c8u);
    writeU8(offsetPtr(sub, 20), 0u);
    writeU8(offsetPtr(sub, 21), 0u);
    writeU32(offsetPtr(sub, 16), 0x1028c490u);
    writeU32(offsetPtr(sub, 24), 0u);

    const f32 c404 = readGlobalF32(0x1028c404u);
    const f32 c408 = readGlobalF32(0x1028c408u);
    writeU8(offsetPtr(sub, 22), 255u);
    writeF32(offsetPtr(sub, 28), c404);
    writeF32(offsetPtr(sub, 32), c408);
    writeF32(offsetPtr(sub, 36), c408);
    botw::abi::call<void>(0x03194b3cu, sub);
    writeU8(offsetPtr(sub, 20), static_cast<u8>((readU8(offsetPtr(sub, 20)) | 1u) & 0xfdu));

    writeU32(offsetPtr(self, 128), 0u);
    writeU16(offsetPtr(self, 132), 0u);
    writeU8(offsetPtr(self, 134), 0u);
    writeU8(offsetPtr(self, 135), 0u);
    writeU8(offsetPtr(self, 136), 0u);
    writeU8(offsetPtr(self, 137), 0u);
    writeU8(offsetPtr(self, 138), 0u);
    writeU8(offsetPtr(self, 139), 0u);
    writeF32(offsetPtr(self, 140), oneF);
    writeF32(offsetPtr(self, 144), zeroF);
    writeF32(offsetPtr(self, 148), zeroF);
    writeF32(offsetPtr(self, 152), zeroF);
    writeU8(offsetPtr(self, 156), 0u);
    writeU8(offsetPtr(self, 157), 1u);

    copyGlobalVec3Bits(offsetPtr(self, 160), kZeroVec3GlobalAddr);
    writeF32(offsetPtr(self, 212), zeroF);
    writeF32(offsetPtr(self, 208), zeroF);
    writeF32(offsetPtr(self, 216), zeroF);
    writeF32(offsetPtr(self, 224), zeroF);
    writeF32(offsetPtr(self, 220), zeroF);
    writeF32(offsetPtr(self, 228), zeroF);
    copyGlobalVec3Bits(offsetPtr(self, 232), kZeroVec3GlobalAddr);
    copyGlobalVec3Bits(offsetPtr(self, 244), kZeroVec3GlobalAddr);
    writeU32(offsetPtr(self, 256), 0u);
    writeF32(offsetPtr(self, 260), zeroF);
    copyGlobalVec3Bits(offsetPtr(self, 264), kZeroVec3GlobalAddr);
    writeF32(offsetPtr(self, 276), oneF);
    writeF32(offsetPtr(self, 280), oneF);
    writeF32(offsetPtr(self, 284), zeroF);
    copyGlobalVec3Bits(offsetPtr(self, 288), kZeroVec3GlobalAddr);
    writeF32(offsetPtr(self, 300), zeroF);

    writeF32(offsetPtr(self, 304), zeroF);
    writeF32(offsetPtr(self, 308), zeroF);
    writeF32(offsetPtr(self, 312), zeroF);
    writeF32(offsetPtr(self, 316), c568);
    writeF32(offsetPtr(self, 320), c568);
    writeF32(offsetPtr(self, 324), c568);
    writeU8(offsetPtr(self, 328), 0u);
    writeU8(offsetPtr(self, 329), 0u);
    writeU8(offsetPtr(self, 330), 2u);
    for (s32 off = 332; off <= 360; off += 4)
        writeF32(offsetPtr(self, off), zeroF);
    writeU8(offsetPtr(self, 364), 255u);
    writeU32(offsetPtr(self, 368), 0u);
    writeU32(offsetPtr(self, 372), 0u);
    writeU32(offsetPtr(self, 376), 0u);
    writeF32(offsetPtr(self, 380), zeroF);
    writeF32(offsetPtr(self, 384), zeroF);
    writeF32(offsetPtr(self, 388), zeroF);
    writeU32(offsetPtr(self, 392), 0u);
    writeF32(offsetPtr(self, 396), zeroF);
    for (s32 off = 400; off <= 444; off += 4)
        writeU32(offsetPtr(self, off), 0u);
    writeF32(offsetPtr(self, 456), zeroF);

    checkChemThreadGuard(self);
    return self;
#else
    (void)self;
    return nullptr;
#endif
}

void updateChemRigidBodyThermalProps(u8* body) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0319f610;

    u8* shape0 = readGuestPtr(offsetPtr(body, 16));
    const f32 baseVol = botw::abi::call<f32>(readGlobalU32(readU32(shape0) + 212u), shape0);
    writeF32(offsetPtr(body, 44), baseVol);

    u8* mat = readGuestPtr(offsetPtr(body, 20));
    const f32 oneF = readGlobalF32(0x1028c400u);
    const f32 c56c = readGlobalF32(0x1028c56cu);
    f32 volForRadius = 0.0f;

    if ((readU32(offsetPtr(mat, 412)) & 0x40u) != 0u ||
        (readU32(offsetPtr(mat, 412)) & 0x80000u) != 0u) {
        writeF32(offsetPtr(body, 356), oneF);
        writeF32(offsetPtr(body, 344), oneF);
        u8* shape1 = readGuestPtr(offsetPtr(body, 16));
        const f32 v188 = botw::abi::call<f32>(readGlobalU32(readU32(shape1) + 188u), shape1);
        writeF32(offsetPtr(body, 60), v188);
        writeF32(offsetPtr(body, 352), v188);
        writeF32(offsetPtr(body, 348), v188);
        u8* shape2 = readGuestPtr(offsetPtr(body, 16));
        const f32 v212 = botw::abi::call<f32>(readGlobalU32(readU32(shape2) + 212u), shape2);
        writeF32(offsetPtr(body, 44), v212);
        writeF32(offsetPtr(body, 48), v212);
        volForRadius = v212;
    } else if ((readU32(offsetPtr(mat, 412)) & 0x800u) != 0u) {
        const f32 scaled = baseVol * c56c;
        volForRadius = readF32(offsetPtr(body, 44));
        writeF32(offsetPtr(body, 348), scaled);
        writeF32(offsetPtr(body, 60), scaled);
        writeF32(offsetPtr(body, 48), baseVol);
    } else {
        u8* paramObj = readGuestPtr(offsetPtr(body, 24));
        const f32 scaleFactor =
            botw::abi::call<f32>(readGlobalU32(readU32(paramObj) + 28u), paramObj);
        volForRadius = readF32(offsetPtr(body, 44));
        writeF32(offsetPtr(body, 48), baseVol * scaleFactor);
    }

    const f32 c570 = readGlobalF32(0x1028c570u);
    const f32 piFactor = readGlobalF32(0x1054ba80u);
    const f32 radius = botw::abi::call<f32>(0x0421067cu, (c570 * volForRadius) / piFactor,
                                            readGlobalF32(0x1028c574u));
    const f32 area = readGlobalF32(0x1054ba80u) * radius;
    const f32 surface = area * readGlobalF32(0x1028c578u);
    writeF32(offsetPtr(body, 40), area);
    writeF32(offsetPtr(body, 36), surface);

    const f32 normSurf = surface / readGlobalF32(0x1054ba7cu);
    const f32 zeroF = readGlobalF32(0x1028c564u);
    if (normSurf > zeroF) {
        const f32 inv =
            invSqrtSingle(normSurf, readGlobalF32(0x1028c57cu), readGlobalF32(0x1028c570u));
        writeF32(offsetPtr(body, 32), inv * normSurf);
    } else {
        writeF32(offsetPtr(body, 32), zeroF * normSurf);
    }

    u8* shapeCap = readGuestPtr(offsetPtr(body, 16));
    const f32 mat428 = readF32(offsetPtr(readGuestPtr(offsetPtr(body, 20)), 428));
    const f32 capV188 = botw::abi::call<f32>(readGlobalU32(readU32(shapeCap) + 188u), shapeCap);
    const f32 heatCap = (mat428 * capV188) * c56c;
    const f32 heatRate = ((heatCap * readF32(offsetPtr(body, 40))) * readGlobalF32(0x1028c580u)) /
                         readF32(offsetPtr(body, 44));
    writeF32(offsetPtr(body, 56), heatRate);
    writeF32(offsetPtr(body, 52), heatCap);
    if (heatRate > heatCap)
        writeF32(offsetPtr(body, 56), heatCap);

    u8* matAfter = readGuestPtr(offsetPtr(body, 20));
    if ((readU32(offsetPtr(matAfter, 412)) & 0x40u) == 0u &&
        (readU32(offsetPtr(matAfter, 412)) & 0x80000u) == 0u &&
        (readU32(offsetPtr(matAfter, 412)) & 0x800u) == 0u) {
        const f32 areaVal = readF32(offsetPtr(body, 40));
        if ((readU32(offsetPtr(matAfter, 412)) & 4u) != 0u)
            writeF32(offsetPtr(body, 60), areaVal * readF32(offsetPtr(matAfter, 556)));
        else
            writeF32(offsetPtr(body, 60), areaVal * readGlobalF32(0x1028c584u));
    }

    if ((readU32(offsetPtr(body, 8)) & 0x100u) != 0u) {
        writeF32(offsetPtr(body, 332), readF32(offsetPtr(body, 64)));
    } else {
        u8* shapeDiv = readGuestPtr(offsetPtr(body, 16));
        const f32 divV188 = botw::abi::call<f32>(readGlobalU32(readU32(shapeDiv) + 188u), shapeDiv);
        writeF32(offsetPtr(body, 332), divV188 / readF32(offsetPtr(body, 40)));
    }

    u8* matBurn = readGuestPtr(offsetPtr(body, 20));
    if ((readU32(offsetPtr(matBurn, 412)) & 8u) != 0u &&
        (readU8(offsetPtr(body, 134)) & 4u) == 0u && readF32(offsetPtr(body, 44)) > zeroF) {
        const f32 baseConst = readGlobalF32(0x1028c588u);
        const f32 p1 =
            botw::abi::call<f32>(0x0421067cu, baseConst, readF32(offsetPtr(matBurn, 460)));
        const f32 burnRate = p1 * (readF32(offsetPtr(body, 32)) / readF32(offsetPtr(body, 36)));
        writeF32(offsetPtr(body, 72), burnRate);

        u8* matBurn2 = readGuestPtr(offsetPtr(body, 20));
        f32 burnDur = 0.0f;
        if ((readU32(offsetPtr(matBurn2, 412)) & 0x80u) != 0u) {
            const f32 p2 =
                botw::abi::call<f32>(0x0421067cu, baseConst, readF32(offsetPtr(matBurn2, 476)));
            burnDur = (p2 > zeroF) ? p2 : oneF;
        } else {
            burnDur = (readGlobalF32(0x1054ba80u) * readF32(offsetPtr(body, 32))) *
                      readGlobalF32(0x1028c58cu);
        }
        const f32 burnRatio = readF32(offsetPtr(body, 380)) / burnDur;
        writeF32(offsetPtr(body, 68), burnDur);
        writeF32(offsetPtr(body, 384), burnRatio);
    }
#else
    (void)body;
#endif
}

BOTW_EXPORT(0x0319db08, &applyChemWindOrAirContact);
BOTW_EXPORT(0x03199e28, &applyChemElementContact);
BOTW_EXPORT(0x03195df4, &initChemRigidBody);
BOTW_EXPORT(0x03194bcc, &constructChemRigidBody);
BOTW_EXPORT(0x03195418, &updateChemRigidBodyThermalProps);

} // namespace ksys
