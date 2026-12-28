#include "KingSystem/Mii/miiUMii.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

#include <array>
#include <cmath>
#include <cstddef>

namespace ksys {

namespace {

#if BOTW_GUEST_LAYOUT

constexpr u32 kUnit0343e224BufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kUnit0343e224NullCharAddr = 0x10263a00u;
constexpr u32 kUnit0343e224HeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kUnit0343e224DefaultEntryVecAddr = 0x10549dd0u;
constexpr u32 kUnit0343e224LazyFlagAddr = 0x10486344u;
constexpr u32 kUnit0343e224LazyStrAddr = 0x10486b2cu;
constexpr u32 kUnit0343e224LazyStrValueAddr = 0x102c5bacu;

constexpr u32 kUnit0343e224MakeRotMtx33Addr = 0x020344ecu;
constexpr u32 kUnit0343e224GetCurrentHeapAddr = 0x030aa1acu;
constexpr u32 kUnit0343e224ReplaceStringImplAddr = 0x030b1314u;
constexpr u32 kUnit0343e224CalcShapeScaledDeltaAddr = 0x03436204u;
constexpr u32 kUnit0343e224FormatFixedStr256Addr = 0x0343f4ecu;
constexpr u32 kUnit0343e224FormatFixedStr64Addr = 0x0343f684u;
constexpr u32 kUnit0343e224GetChannelFloatAddr = 0x03441ea4u;
constexpr u32 kUnit0343e224EvalChannelFactorAddr = 0x0370f248u;
constexpr u32 kUnit0343e224BoneRefDtorAddr = 0x039883bcu;
constexpr u32 kUnit0343e224BoneRefBindAddr = 0x0398863cu;
constexpr u32 kUnit0343e224BoneRefCtorAddr = 0x039886b4u;
constexpr u32 kUnit0343e224ResTableFindAddr = 0x03989c10u;
constexpr u32 kUnit0343e224ShapeEvalInitAddr = 0x03c0b48cu;
constexpr u32 kUnit0343e224ShapeEvalApplyAddr = 0x03c0b608u;
constexpr u32 kUnit0343e224MtxScaleBasisAddr = 0x03c700b0u;
constexpr u32 kUnit0343e224MemMoveAddr = 0x0434bff8u;

constexpr u32 kUnit0343e224ZeroAddr = 0x102c59a0u;
constexpr u32 kUnit0343e224DefaultScaleAddr = 0x102c5d10u;
constexpr u32 kUnit0343e224RatioMaxAddr = 0x102c5d14u;
constexpr u32 kUnit0343e224RatioMinAddr = 0x102c5d18u;
constexpr u32 kUnit0343e224FmtShapeKeyAddr = 0x102c5d1cu;
constexpr u32 kUnit0343e224FmtAltKeyAddr = 0x102c5d2cu;
constexpr u32 kUnit0343e224AltMatchSubstrAddr = 0x102c5d3cu;
constexpr u32 kUnit0343e224FmtWarnUserAddr = 0x102c5d48u;
constexpr u32 kUnit0343e224RatioBoneNameAddr = 0x102c5d58u;

constexpr u32 kUnit0343e224VoiceNameTableAddr = 0x10554e78u;
constexpr u32 kUnit0343e224FmtVoiceKeyAddr = 0x102c5fc8u;
constexpr u32 kUnit0343e224BoneNameVtblAddr = 0x102c5b74u;
constexpr u32 kUnit0343e224ReplaceTargetAddr = 0x102c5fc0u;
constexpr u32 kUnit0343e224ReplaceWithAddr = 0x102c5fbcu;
constexpr u32 kUnit0343e224AppendSuffixAddr = 0x102c5fdcu;

constexpr u32 kUnit0343e224FmtBoneMissingBAddr = 0x102c6370u;

constexpr u32 kUnit0343e224ScaleFemaleHylianAddr = 0x102c60d4u;
constexpr u32 kUnit0343e224ScaleGerudoNum1Addr = 0x102c635cu;
constexpr u32 kUnit0343e224PosScaleFemaleHylianAddr = 0x102c6360u;
constexpr u32 kUnit0343e224PosScaleGerudoNum1Addr = 0x102c6364u;

constexpr u32 kUnit0343e224AngleScaleAddr = 0x102c5f90u;
constexpr u32 kUnit0343e224InvertSignAddr = 0x102c6408u;
constexpr u32 kUnit0343e224InvertPatternAddr = 0x102c640cu;
constexpr u32 kUnit0343e224ExcludePatternAddr = 0x102c6410u;
constexpr u32 kUnit0343e224ChannelPattern0Addr = 0x105541dcu;
constexpr u32 kUnit0343e224ChannelPattern1Addr = 0x105541e4u;
constexpr u32 kUnit0343e224ChannelPattern2Addr = 0x105541ecu;

struct Unit0343e224BoneLookup {
    bool useSrc;
    u32 nameAddr;
};

constexpr std::array<Unit0343e224BoneLookup, 8> kUnit0343e224BoneLookupsB{{
    {true, 0x102c6368u},
    {false, 0x102c63a8u},
    {true, 0x102c6378u},
    {false, 0x102c63b8u},
    {true, 0x102c63ccu},
    {false, 0x102c6380u},
    {true, 0x102c63d8u},
    {false, 0x102c6394u},
}};

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const be<u32>>(addr));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) {
    const u32 raw = readGuestU32(addr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<be<u32>>(addr) = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(ptr));
}

inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 raw = readU32(ptr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { *reinterpret_cast<be<s32>*>(ptr) = value; }

inline void writeU16(u8* ptr, u16 value) { *reinterpret_cast<be<u16>*>(ptr) = value; }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<be<f32>*>(ptr) = value; }

inline void writePtr(u8* ptr, u8* value) {
    writeU32(ptr, value != nullptr ? botw::host_to_guest(value) : 0u);
}

inline void ensureLazyStringInit() {
    if (readGuestU32(kUnit0343e224LazyFlagAddr) == 0u) {
        writeGuestU32(kUnit0343e224LazyFlagAddr, 1u);
        writeGuestU32(kUnit0343e224LazyStrAddr, kUnit0343e224LazyStrValueAddr);
    }
}

inline void initShapeDeltaEntry(u8* entry) {
    const u32 defaultX = readGuestU32(kUnit0343e224DefaultEntryVecAddr + 0x00u);
    const u32 defaultY = readGuestU32(kUnit0343e224DefaultEntryVecAddr + 0x04u);
    const u32 defaultZ = readGuestU32(kUnit0343e224DefaultEntryVecAddr + 0x08u);
    writeU32(entry + 0x00u, defaultX);
    writeU32(entry + 0x04u, defaultY);
    writeU32(entry + 0x08u, defaultZ);
    writeU32(entry + 0x0cu, defaultX);
    writeU32(entry + 0x10u, defaultY);
    writeU32(entry + 0x14u, defaultZ);
    botw::abi::call<void>(kUnit0343e224BoneRefCtorAddr, entry + 0x18u);
}

inline u8* resolveModelBaseNode(u8* model) {
    const u8* modelVtbl = readPtr(model + 0x74u);
    const s32 isValid = botw::abi::call<s32>(readU32(modelVtbl + 0x0cu), model);
    const u32 targetGuest = isValid != 0 ? botw::host_to_guest(model) : 0u;
    u8* resData = readPtr(readPtr(readGuestPtr(targetGuest + 0x84u) + 0x2cu) + 0x08u);
    const s32 relOff = readS32(resData + 0x0cu);
    if (relOff == 0) {
        return nullptr;
    }
    return offsetGuestPtr(resData + 0x0cu, static_cast<u32>(relOff));
}

inline u32 resolveRelOffsetGuest(u8* fieldPtr) {
    const s32 relOff = readS32(fieldPtr);
    if (relOff == 0) {
        return 0u;
    }
    return botw::host_to_guest(fieldPtr) + static_cast<u32>(relOff);
}

inline void resetArraySlotFromBase(u8* elem, u32 shapeSlotGuest, u32 zeroBits) {
    const u8* shapeSlot = botw::guest_to_host<const u8>(shapeSlotGuest);
    writeU32(elem + 0x00u, readU32(shapeSlot + 0x14u));
    writeU32(elem + 0x04u, readU32(shapeSlot + 0x18u));
    writeU32(elem + 0x08u, readU32(shapeSlot + 0x1cu));
    writeU32(elem + 0x0cu, zeroBits);
    writeU32(elem + 0x10u, zeroBits);
    writeU32(elem + 0x14u, zeroBits);
    writeU16(elem + 0x1au, 0xffffu);
    writeU16(elem + 0x18u, 0xffffu);
}

inline s32 scanCStringLength(const u8* str, u8 nul) {
    if (str[0] == nul) {
        return 0;
    }
    for (s32 len = 1; len <= sead::SafeString::kMaxLength; ++len) {
        if (str[len] == nul) {
            return len;
        }
    }
    return 0;
}

inline void assignSafeStringViaMemMove(sead::BufferedSafeString* dst, const sead::SafeString* src,
                                       u8 nul) {
    const u32 dstRaw = dst->mStringTop.raw();
    src->callAssureTermination();
    const u32 srcRaw = src->mStringTop.raw();
    if (dstRaw == srcRaw) {
        return;
    }
    src->callAssureTermination();
    const u8* srcBytes = botw::guest_to_host<const u8>(src->mStringTop.raw());
    s32 length = scanCStringLength(srcBytes, nul);
    const s32 capacity = static_cast<s32>(dst->mBufferSize);
    if (length >= capacity) {
        length = capacity - 1;
    }
    botw::abi::call<void>(kUnit0343e224MemMoveAddr, dstRaw, srcRaw, static_cast<u32>(length), 0u);
    *botw::guest_to_host<u8>(dstRaw + static_cast<u32>(length)) = nul;
}

inline s32 findIndexAfterFlaggedAssure(sead::FixedSafeString<128>* haystack,
                                       const sead::SafeString* needle, u8 nul) {
    const u32 assureFn = readGuestU32(haystack->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assureFn, haystack, 1u);
    const u32 hayRaw = haystack->mStringTop.raw();
    const s32 hayLen = scanCStringLength(botw::guest_to_host<const u8>(hayRaw), nul);
    needle->callAssureTermination();
    const u32 needleRaw = needle->mStringTop.raw();
    const s32 needleLen = scanCStringLength(botw::guest_to_host<const u8>(needleRaw), nul);
    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0) {
        return -1;
    }
    for (s32 pos = 0; pos <= maxStart; ++pos) {
        botw::GuestLocal<sead::SafeString> slice(
            sead::SafeString::fromGuestAddr(hayRaw + static_cast<u32>(pos)));
        slice->callAssureTermination();
        slice->callAssureTermination();
        const u32 lhsRaw = slice->mStringTop.raw();
        needle->callAssureTermination();
        const u32 rhsRaw = needle->mStringTop.raw();
        bool matched = true;
        if (lhsRaw != rhsRaw && needleLen > 0) {
            const u8* lhs = botw::guest_to_host<const u8>(lhsRaw);
            const u8* rhs = botw::guest_to_host<const u8>(rhsRaw);
            for (s32 k = 0; k < needleLen; ++k) {
                if (lhs[k] != rhs[k]) {
                    matched = false;
                    break;
                }
                if (lhs[k] == nul) {
                    break;
                }
            }
        }
        if (matched) {
            return pos;
        }
    }
    return -1;
}

inline void appendSuffixExact(sead::FixedSafeString<128>* dst, const sead::SafeString* suffix,
                              u8 nul) {
    dst->callAssureTermination();
    const u32 dstRaw = dst->mStringTop.raw();
    dst->callAssureTermination();
    const s32 curLen = scanCStringLength(botw::guest_to_host<const u8>(dst->mStringTop.raw()), nul);
    const s32 dstPos = curLen < 0 ? 0 : curLen;
    suffix->callAssureTermination();
    const s32 suffixLen =
        scanCStringLength(botw::guest_to_host<const u8>(suffix->mStringTop.raw()), nul);
    const s32 avail = static_cast<s32>(dst->mBufferSize) - dstPos;
    const s32 copyLen = suffixLen < avail ? suffixLen : avail - 1;
    if (copyLen > 0) {
        suffix->callAssureTermination();
        const u32 suffixRaw = suffix->mStringTop.raw();
        botw::abi::call<void>(kUnit0343e224MemMoveAddr, dstRaw + static_cast<u32>(dstPos),
                              suffixRaw, static_cast<u32>(copyLen), 0u);
        if (dstPos + copyLen <= curLen) {
            *botw::guest_to_host<u8>(dstRaw + static_cast<u32>(dstPos + copyLen)) = nul;
        }
    }
}

inline s32 lookupModelBoneWithLog(u8* model, u32 keyAddr, u32 fmtAddr,
                                  sead::FixedSafeString<256>* msgBuf, sead::SafeString* modelName) {
    botw::GuestLocal<sead::SafeString> keyStr(sead::SafeString::fromGuestAddr(keyAddr));
    const u8* vtbl = readPtr(model + 0x74u);
    const s32 boneIdx = botw::abi::call<s32>(readU32(vtbl + 0x3cu), model, keyStr.ptr());
    if (boneIdx < 0) {
        const u8* vtblReload = readPtr(model + 0x74u);
        botw::abi::call<void>(readU32(vtblReload + 0x2cu), model, modelName);
        modelName->callAssureTermination();
        botw::abi::call<void>(kUnit0343e224FormatFixedStr256Addr, msgBuf, fmtAddr,
                              modelName->mStringTop.raw());
    }
    return boneIdx;
}

inline void getModelBoneSRT(u8* model, u8* outRot, u8* outVec, s32 boneIdx) {
    const u8* vtbl = readPtr(model + 0x74u);
    botw::abi::call<void>(readU32(vtbl + 0x64u), model, outRot, outVec, boneIdx);
}

inline void setModelBoneSRT(u8* model, const u8* rot, const u8* vec, s32 boneIdx) {
    const u8* vtbl = readPtr(model + 0x74u);
    botw::abi::call<void>(readU32(vtbl + 0x4cu), model, rot, vec, boneIdx);
}

inline void setModelBoneVec(u8* model, const u8* vec, s32 boneIdx) {
    const u8* vtbl = readPtr(model + 0x74u);
    botw::abi::call<void>(readU32(vtbl + 0x5cu), model, vec, boneIdx);
}

inline void scaleVec3InPlace(u8* vec, f32 scale) {
    const f32 x = readF32(vec + 0x00u);
    const f32 y = readF32(vec + 0x04u);
    const f32 z = readF32(vec + 0x08u);
    writeF32(vec + 0x00u, x * scale);
    writeF32(vec + 0x04u, y * scale);
    writeF32(vec + 0x08u, z * scale);
}

inline void scaleMtx34TranslationInPlace(u8* mtx, f32 scale) {
    const f32 tx = readF32(mtx + 0x0cu);
    const f32 ty = readF32(mtx + 0x1cu);
    const f32 tz = readF32(mtx + 0x2cu);
    writeF32(mtx + 0x0cu, tx * scale);
    writeF32(mtx + 0x1cu, ty * scale);
    writeF32(mtx + 0x2cu, tz * scale);
}

inline void applyMiiBoneScale(const mii::UMii* umii, u8* scaleVec, u8* rotMtx, bool scaleTrans,
                              f32 femaleScale, f32 gerudoScale, f32 femalePosScale,
                              f32 gerudoPosScale) {
    const bool isFemale = umii->isFemale();
    const s32 race = static_cast<s32>(umii->body.race.mValue);
    if (isFemale && race == mii::UMii::Body::Race_Hylian) {
        scaleVec3InPlace(scaleVec, femaleScale);
        if (scaleTrans) {
            scaleMtx34TranslationInPlace(rotMtx, femalePosScale);
        }
    } else if (race == mii::UMii::Body::Race_Gerudo &&
               static_cast<s32>(umii->body.number.mValue) == 1) {
        scaleVec3InPlace(scaleVec, gerudoScale);
        if (scaleTrans) {
            scaleMtx34TranslationInPlace(rotMtx, gerudoPosScale);
        }
    }
}

inline void multiplyMtx33IntoMtx34(u8* outMtx, const u8* rotMtx) {
    f32 src[3][4];
    for (std::size_t r = 0; r < 3; ++r) {
        for (std::size_t c = 0; c < 4; ++c) {
            src[r][c] = readF32(outMtx + static_cast<u32>(r * 16 + c * 4));
        }
    }
    f32 rot[3][3];
    for (std::size_t r = 0; r < 3; ++r) {
        for (std::size_t c = 0; c < 3; ++c) {
            rot[r][c] = readF32(rotMtx + static_cast<u32>(r * 12 + c * 4));
        }
    }
    for (std::size_t r = 0; r < 3; ++r) {
        for (std::size_t c = 0; c < 4; ++c) {
            f32 acc = src[0][c] * rot[r][0];
            acc = std::fmaf(src[1][c], rot[r][1], acc);
            acc = std::fmaf(src[2][c], rot[r][2], acc);
            writeF32(outMtx + static_cast<u32>(r * 16 + c * 4), acc);
        }
    }
}

inline void applyEulerRotationToMtx34(u8* outMtx, const sead::SafeString* nameStr, f32 eulerX,
                                      f32 eulerY, f32 eulerZ, bool checkInvert, f32 invertSign) {
    botw::GuestLocal<std::array<u8, 0x0c>> eulerBuf;
    botw::GuestLocal<std::array<u8, 0x24>> rotMtxBuf;
    u8* euler = eulerBuf.ptr()->data();
    u8* rotMtx = rotMtxBuf.ptr()->data();
    writeF32(euler + 0x00u, eulerX);
    writeF32(euler + 0x04u, eulerY);
    writeF32(euler + 0x08u, eulerZ);
    if (checkInvert) {
        botw::GuestLocal<sead::SafeString> invertPattern(
            sead::SafeString::fromGuestAddr(kUnit0343e224InvertPatternAddr));
        if (nameStr->findIndex(*invertPattern) != -1) {
            writeF32(euler + 0x00u, readF32(euler + 0x00u) * invertSign);
            writeF32(euler + 0x04u, readF32(euler + 0x04u) * invertSign);
            writeF32(euler + 0x08u, -readF32(euler + 0x08u));
        }
    }
    botw::abi::call<void>(kUnit0343e224MakeRotMtx33Addr, rotMtx, euler);
    multiplyMtx33IntoMtx34(outMtx, rotMtx);
}

#endif

} // namespace

void initModelShapeParams_03432754(u32 unusedCtx, u8* otherModel, u8* model, u8* resTable,
                                   const mii::UMii* umii, u8* outArray, f32* outRatio, u8* heap) {
    (void)unusedCtx;
#if BOTW_GUEST_LAYOUT
    if (outArray == nullptr) {
        return;
    }

    botw::GuestLocal<sead::SafeString> modelName(sead::SafeString::NoInitTag{});
    const u8* modelVtbl = readPtr(model + 0x74u);
    botw::abi::call<void>(readU32(modelVtbl + 0x2cu), model, modelName.ptr());
    modelName->callAssureTermination();

    botw::GuestLocal<sead::FixedSafeString<64>> shapeKeyBuf(sead::FixedSafeString<64>::NoInitTag{});
    botw::abi::call<void>(kUnit0343e224FormatFixedStr64Addr, shapeKeyBuf.ptr(),
                          kUnit0343e224FmtShapeKeyAddr, modelName->mStringTop.raw());

    u8* tableObj = nullptr;
    const s32 resHandle =
        botw::abi::call<s32>(kUnit0343e224ResTableFindAddr, resTable, shapeKeyBuf.ptr());
    if ((resHandle >> 16) != -1) {
        const s16 slotIdx = static_cast<s16>(resHandle);
        if (slotIdx != -1) {
            u8* entryPtr = readPtr(resTable + 0x3cu);
            const u32 slotU32 = static_cast<u32>(static_cast<s32>(slotIdx));
            if (slotU32 < readU32(resTable + 0x38u)) {
                entryPtr = offsetGuestPtr(entryPtr, slotU32 * 20u);
            }
            tableObj = readPtr(readPtr(entryPtr));
        }
    }

    modelName->callAssureTermination();
    botw::GuestLocal<sead::FixedSafeString<64>> altKeyBuf(sead::FixedSafeString<64>::NoInitTag{});
    botw::abi::call<void>(kUnit0343e224FormatFixedStr64Addr, altKeyBuf.ptr(),
                          kUnit0343e224FmtAltKeyAddr, modelName->mStringTop.raw());

    u32 entryCount = 0u;
    if (tableObj == nullptr) {
        botw::GuestLocal<sead::SafeString> altMatch(
            sead::SafeString::fromGuestAddr(kUnit0343e224AltMatchSubstrAddr));
        if (altKeyBuf->findIndex(*altMatch) != -1 && umii->getHeightWeightIndex() != 1) {
            umii->mUser.callAssureTermination();
            botw::GuestLocal<sead::FixedSafeString<64>> warnBuf(
                sead::FixedSafeString<64>::NoInitTag{});
            botw::abi::call<void>(kUnit0343e224FormatFixedStr64Addr, warnBuf.ptr(),
                                  kUnit0343e224FmtWarnUserAddr, umii->mUser.mStringTop.raw());
        }
    } else {
        entryCount = static_cast<u32>(readU16(tableObj + 0x14u));
    }

    const s32 boneCount = botw::abi::call<s32>(readU32(readPtr(model + 0x74u) + 0x34u), model);

    if (readPtr(outArray + 0x04u) == nullptr && boneCount > 0) {
        if (heap == nullptr) {
            heap = botw::abi::call<u8*>(kUnit0343e224GetCurrentHeapAddr,
                                        readGuestPtr(kUnit0343e224HeapMgrInstanceAddr));
        }
        const u8* heapVtbl = readPtr(heap + 0x0cu);
        u8* allocated = botw::abi::call<u8*>(readU32(heapVtbl + 0x34u), heap,
                                             static_cast<u32>(boneCount) * 0x38u, 4u);
        if (allocated != nullptr) {
            const u32 initCount = static_cast<u32>(boneCount);
            for (u32 i = 0u; i < initCount; ++i) {
                const u32 elemGuest = botw::host_to_guest(allocated) + i * 0x38u;
                if (elemGuest != 0u) {
                    initShapeDeltaEntry(botw::guest_to_host<u8>(elemGuest));
                }
            }
            writePtr(outArray + 0x04u, allocated);
            writeS32(outArray + 0x00u, boneCount);
        }
    }

    ensureLazyStringInit();

    u8* baseNode = resolveModelBaseNode(model);
    if (baseNode == nullptr) {
        return;
    }

    const f32 heightWeightF32 = static_cast<f32>(umii->getHeightWeightIndex());
    const f32 defaultScaleF32 = readGuestF32(kUnit0343e224DefaultScaleAddr);
    const u32 defaultScaleBits = readGuestU32(kUnit0343e224DefaultScaleAddr);
    const u32 zeroBits = readGuestU32(kUnit0343e224ZeroAddr);
    const f32 ratioMin = readGuestF32(kUnit0343e224RatioMinAddr);
    const f32 ratioMax = readGuestF32(kUnit0343e224RatioMaxAddr);

    auto elemAt = [outArray](u32 idx) -> u8* {
        if (idx < readU32(outArray + 0x00u)) {
            return botw::guest_to_host<u8>(readU32(outArray + 0x04u) + idx * 0x38u);
        }
        return nullptr;
    };

    s32 idx = 0;
    if (tableObj != nullptr) {
        for (; idx < boneCount; ++idx) {
            if (idx >= readS32(outArray + 0x00u)) {
                return;
            }
            const u32 uIdx = static_cast<u32>(idx);
            const u32 baseArrGuest = resolveRelOffsetGuest(baseNode + 0x14u);
            const u32 shapeSlotGuest = baseArrGuest + uIdx * 0x40u;

            resetArraySlotFromBase(elemAt(uIdx), shapeSlotGuest, zeroBits);

            if (idx < static_cast<s32>(entryCount)) {
                const u32 tblArrGuest = resolveRelOffsetGuest(tableObj + 0x20u);
                const u32 tableElemGuest = tblArrGuest + uIdx * 0x18u;
                u8* tableElem = botw::guest_to_host<u8>(tableElemGuest);
                const u32 nameGuest = resolveRelOffsetGuest(tableElem + 0x04u);

                botw::GuestLocal<sead::SafeString> boneName(
                    sead::SafeString::fromGuestAddr(nameGuest));
                botw::abi::call<void>(kUnit0343e224BoneRefBindAddr, elemAt(uIdx) + 0x1cu,
                                      otherModel, boneName.ptr());

                u8* boundElem = elemAt(uIdx);
                if (readS16(boundElem + 0x18u) != -1 && readS16(boundElem + 0x1au) != -1) {
                    botw::GuestLocal<std::array<u8, 0x30>> matDefaultBuf;
                    botw::GuestLocal<std::array<u8, 0x30>> matTargetBuf;
                    u8* matDefault = matDefaultBuf.ptr()->data();
                    u8* matTarget = matTargetBuf.ptr()->data();

                    botw::abi::call<void>(kUnit0343e224ShapeEvalInitAddr, tableElem, matDefault,
                                          shapeSlotGuest);
                    botw::abi::call<void>(kUnit0343e224ShapeEvalApplyAddr, tableElem, matDefault,
                                          defaultScaleF32);
                    botw::abi::call<void>(kUnit0343e224ShapeEvalInitAddr, tableElem, matTarget,
                                          shapeSlotGuest);
                    botw::abi::call<void>(kUnit0343e224ShapeEvalApplyAddr, tableElem, matTarget,
                                          heightWeightF32);

                    writeU32(elemAt(uIdx) + 0x00u, readU32(matTarget + 0x04u));
                    writeU32(elemAt(uIdx) + 0x04u, readU32(matTarget + 0x08u));
                    writeU32(elemAt(uIdx) + 0x08u, readU32(matTarget + 0x0cu));

                    u8* dstX = elemAt(uIdx);
                    writeF32(dstX + 0x0cu, readF32(dstX + 0x0cu) + (readF32(matTarget + 0x10u) -
                                                                    readF32(matDefault + 0x10u)));
                    u8* dstY = elemAt(uIdx);
                    writeF32(dstY + 0x10u, readF32(dstY + 0x10u) + (readF32(matTarget + 0x14u) -
                                                                    readF32(matDefault + 0x14u)));
                    u8* dstZ = elemAt(uIdx);
                    writeF32(dstZ + 0x14u, readF32(dstZ + 0x14u) + (readF32(matTarget + 0x18u) -
                                                                    readF32(matDefault + 0x18u)));

                    botw::GuestLocal<sead::SafeString> ratioBoneName(
                        sead::SafeString::fromGuestAddr(kUnit0343e224RatioBoneNameAddr));
                    if (boneName->isEqual(*ratioBoneName)) {
                        const f32 ratio = readF32(matTarget + 0x14u) / readF32(matDefault + 0x14u);
                        if ((ratio < ratioMin || ratio > ratioMax) && outRatio != nullptr) {
                            *outRatio = ratio;
                        }
                    }
                }
            }
        }
    } else {
        for (; idx < boneCount; ++idx) {
            if (idx >= readS32(outArray + 0x00u)) {
                return;
            }
            const u32 uIdx = static_cast<u32>(idx);
            const u32 baseArrGuest = resolveRelOffsetGuest(baseNode + 0x14u);
            const u32 shapeSlotGuest = baseArrGuest + uIdx * 0x40u;
            resetArraySlotFromBase(elemAt(uIdx), shapeSlotGuest, zeroBits);
        }
    }

    for (; idx < readS32(outArray + 0x00u); ++idx) {
        const u32 uIdx = static_cast<u32>(idx);
        writeU32(elemAt(uIdx) + 0x0cu, zeroBits);
        writeU32(elemAt(uIdx) + 0x10u, zeroBits);
        writeU32(elemAt(uIdx) + 0x14u, zeroBits);
        writeU32(elemAt(uIdx) + 0x00u, defaultScaleBits);
        writeU32(elemAt(uIdx) + 0x04u, defaultScaleBits);
        writeU32(elemAt(uIdx) + 0x08u, defaultScaleBits);
        u8* tailElem = elemAt(uIdx);
        writeU16(tailElem + 0x18u, 0xffffu);
        writeU16(tailElem + 0x1au, 0xffffu);
    }
#else
    (void)otherModel;
    (void)model;
    (void)resTable;
    (void)umii;
    (void)outArray;
    (void)outRatio;
    (void)heap;
#endif
}

void applyModelJawShape_03436c34(u32 self, u8* model, u8* otherModel, u8* resTable,
                                 const mii::UMii* umii) {
#if BOTW_GUEST_LAYOUT
    const u32 voiceIdx = static_cast<u32>(umii->getVoiceTypeIndex());
    const u32 voiceAddr = kUnit0343e224VoiceNameTableAddr + (voiceIdx < 3u ? voiceIdx * 8u : 0u);
    const auto* voiceStr = botw::guest_to_host<const sead::SafeString>(voiceAddr);
    voiceStr->callAssureTermination();

    botw::GuestLocal<sead::FixedSafeString<64>> keyBuf(sead::FixedSafeString<64>::NoInitTag{});
    botw::abi::call<void>(kUnit0343e224FormatFixedStr64Addr, keyBuf.ptr(),
                          kUnit0343e224FmtVoiceKeyAddr, voiceStr->mStringTop.raw());

    const s32 firstHandle =
        botw::abi::call<s32>(kUnit0343e224ResTableFindAddr, resTable, keyBuf.ptr());
    if ((firstHandle >> 16) == -1 || static_cast<s16>(firstHandle) == -1) {
        return;
    }

    const s16 slotIdx = static_cast<s16>(
        botw::abi::call<s32>(kUnit0343e224ResTableFindAddr, resTable, keyBuf.ptr()));
    u8* entryPtr = readPtr(resTable + 0x3cu);
    const u32 slotU32 = static_cast<u32>(static_cast<s32>(slotIdx));
    if (slotU32 < readU32(resTable + 0x38u)) {
        entryPtr = offsetGuestPtr(entryPtr, slotU32 * 20u);
    }
    u8* tableObj = readPtr(readPtr(entryPtr));
    const u32 entryCount = static_cast<u32>(readU16(tableObj + 0x14u));

    const s32 boneCount = botw::abi::call<s32>(readU32(readPtr(model + 0x74u) + 0x34u), model);

    botw::GuestLocal<std::array<u8, 0x38>> entryStorage;
    u8* entryBuf = entryStorage.ptr()->data();
    initShapeDeltaEntry(entryBuf);

    ensureLazyStringInit();

    u8* baseNode = resolveModelBaseNode(model);
    if (baseNode != nullptr && boneCount > 0) {
        const f32 jawF32 = static_cast<f32>(static_cast<s32>(umii->face.shape.jaw.mValue));
        const u32 zeroBits = readGuestU32(kUnit0343e224ZeroAddr);
        const u8 nul = readGuestU8(kUnit0343e224NullCharAddr);

        botw::GuestLocal<sead::FixedSafeString<128>> boneNameBuf(
            sead::FixedSafeString<128>::NoInitTag{});
        botw::GuestLocal<sead::SafeString> replaceTarget(
            sead::SafeString::fromGuestAddr(kUnit0343e224ReplaceTargetAddr));
        botw::GuestLocal<sead::SafeString> replaceWith(
            sead::SafeString::fromGuestAddr(kUnit0343e224ReplaceWithAddr));
        botw::GuestLocal<sead::SafeString> appendSuffix(
            sead::SafeString::fromGuestAddr(kUnit0343e224AppendSuffixAddr));
        botw::GuestLocal<u8> truncatedFlag;
        botw::GuestLocal<std::array<u8, 0x30>> rotMtxBuf;
        botw::GuestLocal<std::array<u8, 0x0c>> transVecBuf;
        botw::GuestLocal<f32> jawScaleLocal;
        botw::GuestLocal<u32> baseScaleLocal;

        for (s32 idx = 0; idx < boneCount; ++idx) {
            if (idx >= static_cast<s32>(entryCount)) {
                continue;
            }
            const u32 uIdx = static_cast<u32>(idx);

            boneNameBuf->mStringTop = boneNameBuf->mBuffer;
            boneNameBuf->mVtable =
                gptr<const void>::from_raw(kUnit0343e224BufferedSafeStringVtblAddr);
            boneNameBuf->mBufferSize = 128;
            boneNameBuf->assureTerminationImpl_();
            boneNameBuf->mBuffer[0] = static_cast<char>(nul);
            boneNameBuf->mVtable = gptr<const void>::from_raw(kUnit0343e224BoneNameVtblAddr);

            const u32 baseArrGuest = resolveRelOffsetGuest(baseNode + 0x14u);
            const u32 shapeSlotGuest = baseArrGuest + uIdx * 0x40u;

            const u32 tblArrGuest = resolveRelOffsetGuest(tableObj + 0x20u);
            const u32 tableElemGuest = tblArrGuest + uIdx * 0x18u;
            u8* tableElem = botw::guest_to_host<u8>(tableElemGuest);
            const u32 nameGuest = resolveRelOffsetGuest(tableElem + 0x04u);

            botw::GuestLocal<sead::SafeString> srcName(sead::SafeString::fromGuestAddr(nameGuest));
            assignSafeStringViaMemMove(boneNameBuf.ptr(), srcName.ptr(), nul);

            const s32 boneIdx = botw::abi::call<s32>(readU32(readPtr(model + 0x74u) + 0x3cu), model,
                                                     boneNameBuf.ptr());
            if (boneIdx < 0) {
                continue;
            }

            const u32 shapeObjGuest = resolveRelOffsetGuest(tableObj + 0x20u) + uIdx * 0x18u;
            *jawScaleLocal = jawF32;
            *baseScaleLocal = zeroBits;
            botw::abi::call<void>(kUnit0343e224CalcShapeScaledDeltaAddr, self, entryBuf,
                                  shapeSlotGuest, shapeObjGuest, jawScaleLocal.ptr(),
                                  baseScaleLocal.ptr());

            u8* rotMtx = rotMtxBuf.ptr()->data();
            u8* transVec = transVecBuf.ptr()->data();
            getModelBoneSRT(model, rotMtx, transVec, boneIdx);
            botw::abi::call<void>(kUnit0343e224MtxScaleBasisAddr, rotMtx, rotMtx,
                                  readF32(entryBuf + 0x0cu), readF32(entryBuf + 0x10u),
                                  readF32(entryBuf + 0x14u));

            writeF32(transVec + 0x00u, readF32(transVec + 0x00u) + readF32(entryBuf + 0x00u));
            writeF32(transVec + 0x04u, readF32(transVec + 0x04u) + readF32(entryBuf + 0x04u));
            writeF32(transVec + 0x08u, readF32(transVec + 0x08u) + readF32(entryBuf + 0x08u));

            setModelBoneSRT(model, rotMtx, transVec, boneIdx);

            bool shouldApplyOther = false;
            if (otherModel != nullptr) {
                if (findIndexAfterFlaggedAssure(boneNameBuf.ptr(), replaceTarget.ptr(), nul) !=
                    -1) {
                    shouldApplyOther = true;
                }
            }
            if (!shouldApplyOther) {
                continue;
            }

            *truncatedFlag = 0u;
            boneNameBuf->callAssureTermination();
            const u32 srcTopRaw = boneNameBuf->mStringTop.raw();
            boneNameBuf->callAssureTermination();
            const s32 srcLen = scanCStringLength(
                botw::guest_to_host<const u8>(boneNameBuf->mStringTop.raw()), nul);
            botw::abi::call<void>(kUnit0343e224ReplaceStringImplAddr, boneNameBuf->mStringTop.raw(),
                                  0u, static_cast<s32>(boneNameBuf->mBufferSize), srcTopRaw, srcLen,
                                  replaceTarget.ptr(), replaceWith.ptr(), truncatedFlag.ptr());

            appendSuffixExact(boneNameBuf.ptr(), appendSuffix.ptr(), nul);

            const s32 otherBoneIdx = botw::abi::call<s32>(
                readU32(readPtr(otherModel + 0x74u) + 0x3cu), otherModel, boneNameBuf.ptr());
            if (otherBoneIdx >= 0) {
                setModelBoneSRT(otherModel, rotMtx, transVec, otherBoneIdx);
            }
        }
    }

    botw::abi::call<void>(kUnit0343e224BoneRefDtorAddr, entryBuf + 0x18u, 2u);
#else
    (void)self;
    (void)model;
    (void)otherModel;
    (void)resTable;
    (void)umii;
#endif
}

void copyModelBoneTransformsB_0343bd48(u32 unusedCtx, u8* dstModel, u8* srcModel,
                                       const mii::UMii* umii) {
    (void)unusedCtx;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::FixedSafeString<256>> msgBuf(sead::FixedSafeString<256>::NoInitTag{});
    botw::GuestLocal<sead::SafeString> modelName(sead::SafeString::NoInitTag{});
    std::array<s32, 8> indices{};
    bool missingAny = false;
    for (std::size_t i = 0; i < kUnit0343e224BoneLookupsB.size(); ++i) {
        const auto& spec = kUnit0343e224BoneLookupsB[i];
        u8* target = spec.useSrc ? srcModel : dstModel;
        indices[i] = lookupModelBoneWithLog(target, spec.nameAddr, kUnit0343e224FmtBoneMissingBAddr,
                                            msgBuf.ptr(), modelName.ptr());
        if (i + 1 < kUnit0343e224BoneLookupsB.size() && indices[i] < 0) {
            missingAny = true;
        }
    }
    if (indices[7] < 0 || missingAny) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x30>> rotMtxBuf;
    botw::GuestLocal<std::array<u8, 0x0c>> vec0Buf;
    botw::GuestLocal<std::array<u8, 0x0c>> vec1Buf;
    botw::GuestLocal<std::array<u8, 0x0c>> vec2Buf;
    botw::GuestLocal<std::array<u8, 0x0c>> vec3Buf;
    u8* rotMtx = rotMtxBuf.ptr()->data();
    u8* vec0 = vec0Buf.ptr()->data();
    u8* vec1 = vec1Buf.ptr()->data();
    u8* vec2 = vec2Buf.ptr()->data();
    u8* vec3 = vec3Buf.ptr()->data();

    getModelBoneSRT(srcModel, rotMtx, vec0, indices[0]);
    const f32 femaleScale = readGuestF32(kUnit0343e224ScaleFemaleHylianAddr);
    const f32 gerudoScale = readGuestF32(kUnit0343e224ScaleGerudoNum1Addr);
    applyMiiBoneScale(umii, vec0, rotMtx, false, femaleScale, gerudoScale, 0.0f, 0.0f);
    setModelBoneVec(dstModel, vec0, indices[1]);

    getModelBoneSRT(srcModel, rotMtx, vec1, indices[2]);
    const f32 femalePosScale = readGuestF32(kUnit0343e224PosScaleFemaleHylianAddr);
    const f32 gerudoPosScale = readGuestF32(kUnit0343e224PosScaleGerudoNum1Addr);
    applyMiiBoneScale(umii, vec1, rotMtx, true, femaleScale, gerudoScale, femalePosScale,
                      gerudoPosScale);
    setModelBoneSRT(dstModel, rotMtx, vec1, indices[3]);

    getModelBoneSRT(srcModel, rotMtx, vec2, indices[4]);
    applyMiiBoneScale(umii, vec2, rotMtx, true, femaleScale, gerudoScale, femalePosScale,
                      gerudoPosScale);
    setModelBoneSRT(dstModel, rotMtx, vec2, indices[5]);

    getModelBoneSRT(srcModel, rotMtx, vec3, indices[6]);
    applyMiiBoneScale(umii, vec3, rotMtx, true, femaleScale, gerudoScale, femalePosScale,
                      gerudoPosScale);
    setModelBoneSRT(dstModel, rotMtx, vec3, indices[7]);
#else
    (void)dstModel;
    (void)srcModel;
    (void)umii;
#endif
}

void applyBoneRotationFromChannel_0343cfa0(u8* self, u32 unusedArg, u32 channelObj, u8* ctxObj,
                                           u8* outMtx, u32 unusedArg2,
                                           const sead::SafeString* nameStr) {
    (void)unusedArg;
    (void)unusedArg2;
#if BOTW_GUEST_LAYOUT
    f32 factor = readGuestF32(kUnit0343e224DefaultScaleAddr);
    if (ctxObj != nullptr) {
        factor = botw::abi::call<f32>(kUnit0343e224EvalChannelFactorAddr, ctxObj, nameStr);
    }

    const f32 zero = readGuestF32(kUnit0343e224ZeroAddr);
    const f32 angleScale = readGuestF32(kUnit0343e224AngleScaleAddr);
    const f32 invertSign = readGuestF32(kUnit0343e224InvertSignAddr);

    const auto* pattern0 =
        botw::guest_to_host<const sead::SafeString>(kUnit0343e224ChannelPattern0Addr);
    if (nameStr->findIndex(*pattern0) != -1) {
        const f32 angle = botw::abi::call<f32>(kUnit0343e224GetChannelFloatAddr,
                                               readPtr(self + 0x84u), channelObj, 0u);
        applyEulerRotationToMtx34(outMtx, nameStr, zero, (angle * angleScale) * factor, zero, true,
                                  invertSign);
        return;
    }

    const auto* pattern1 =
        botw::guest_to_host<const sead::SafeString>(kUnit0343e224ChannelPattern1Addr);
    bool matchedChannel1 = false;
    if (nameStr->findIndex(*pattern1) != -1) {
        botw::GuestLocal<sead::SafeString> excludePattern(
            sead::SafeString::fromGuestAddr(kUnit0343e224ExcludePatternAddr));
        if (nameStr->findIndex(*excludePattern) == -1) {
            matchedChannel1 = true;
        }
    }
    if (matchedChannel1) {
        const f32 angle = botw::abi::call<f32>(kUnit0343e224GetChannelFloatAddr,
                                               readPtr(self + 0x84u), channelObj, 1u);
        applyEulerRotationToMtx34(outMtx, nameStr, zero, (angle * angleScale) * factor, zero, false,
                                  invertSign);
        return;
    }

    const auto* pattern2 =
        botw::guest_to_host<const sead::SafeString>(kUnit0343e224ChannelPattern2Addr);
    if (nameStr->findIndex(*pattern2) != -1) {
        const f32 angleX = botw::abi::call<f32>(kUnit0343e224GetChannelFloatAddr,
                                                readPtr(self + 0x84u), channelObj, 2u);
        const f32 angleY = botw::abi::call<f32>(kUnit0343e224GetChannelFloatAddr,
                                                readPtr(self + 0x84u), channelObj, 3u);
        applyEulerRotationToMtx34(outMtx, nameStr, (angleX * angleScale) * factor,
                                  (angleY * angleScale) * factor, zero, true, invertSign);
    }
#else
    (void)self;
    (void)channelObj;
    (void)ctxObj;
    (void)outMtx;
    (void)nameStr;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03432754, &ksys::initModelShapeParams_03432754);
BOTW_EXPORT(0x03436c34, &ksys::applyModelJawShape_03436c34);
BOTW_EXPORT(0x0343bd48, &ksys::copyModelBoneTransformsB_0343bd48);
BOTW_EXPORT(0x0343cfa0, &ksys::applyBoneRotationFromChannel_0343cfa0);
