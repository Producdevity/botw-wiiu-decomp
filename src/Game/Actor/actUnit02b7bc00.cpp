// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kConstZeroAddr = 0x101afd00u;
constexpr u32 kConstOneAddr = 0x101afd08u;
constexpr u32 kConstHalfAddr = 0x101afd0cu;
constexpr u32 kConstThreeAddr = 0x101b01f4u;
constexpr u32 kConstBoxInitMinAddr = 0x101b0200u;
constexpr u32 kConstTurnAngleAddr = 0x101b0230u;
constexpr u32 kConstBoxInitMaxAddr = 0x101b03f0u;
constexpr u32 kConstMinDirLenAddr = 0x101b03f4u;
constexpr u32 kConstOffsetXAddr = 0x101b03f8u;
constexpr u32 kConstOffsetYAddr = 0x101b03fcu;
constexpr u32 kZeroVecAddr = 0x10549dd0u;
constexpr u32 kIdentityMtxAddr = 0x10549860u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kSafeStringAssureTermAddr = 0x1026392cu;
constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kTokenSafeStringVtblAddr = 0x101afd70u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kMaterialMaskVtblAddr = 0x102b3138u;

constexpr u32 kDefeatFlagFmtAddr = 0x101b0254u;
constexpr u32 kMainFieldSubstrAddr = 0x101b0268u;
constexpr u32 kSpecialEnemyNameAddr = 0x101b0274u;
constexpr u32 kSpecialTargetNameAddr = 0x101b0400u;
constexpr u32 kSpecialActorNameAddr = 0x101b0410u;
constexpr u32 kNodeKeyNameAddr = 0x101b042cu;
constexpr u32 kSpecialLinkNameAddr = 0x101b0430u;
constexpr u32 kTokenDelimsAddr = 0x101b0534u;

constexpr u32 kActorInfoMgrAddr = 0x1046ca84u;
constexpr u32 kDebugFlagsAddr = 0x1046ce34u;
constexpr u32 kGameDataMgrAddr = 0x1046d5b0u;
constexpr u32 kReactionMgrAddr = 0x1046dd70u;
constexpr u32 kXLinkInfoMgrAddr = 0x1047c690u;

constexpr u32 kActorCastGuardAddr = 0x10485cd8u;
constexpr u32 kActorCastInfoAddr = 0x10485cdcu;
constexpr u32 kActorCastVtblAddr = 0x101afe98u;
constexpr u32 kBodyCastGuardAddr = 0x10487348u;
constexpr u32 kBodyCastInfoAddr = 0x10487344u;
constexpr u32 kBodyCastVtblAddr = 0x101afed8u;
constexpr u32 kCompACastGuardAddr = 0x1048624cu;
constexpr u32 kCompACastInfoAddr = 0x104864acu;
constexpr u32 kCompACastVtblAddr = 0x101afee8u;
constexpr u32 kCompBCastGuardAddr = 0x10486254u;
constexpr u32 kCompBCastInfoAddr = 0x10486510u;
constexpr u32 kCompBCastVtblAddr = 0x101afef8u;

constexpr u32 kGetActorPosAddr = 0x0311e774u;
constexpr u32 kGetActorNameAddr = 0x031378ecu;
constexpr u32 kFindEffectNodeAddr = 0x031abb78u;
constexpr u32 kAcquireAccessLockAddr = 0x0378d87cu;
constexpr u32 kResolveProcLinkAddr = 0x0378d8dcu;
constexpr u32 kReleaseAccessLockAddr = 0x030bb69cu;
constexpr u32 kResetProcLinkAddr = 0x0378da14u;
constexpr u32 kInitProcLinkAddr = 0x0378dca0u;
constexpr u32 kAssignProcLinkAddr = 0x0378dc60u;
constexpr u32 kGetProcFromLinkAddr = 0x0378de50u;
constexpr u32 kSetAccessActorAddr = 0x031f9dc0u;
constexpr u32 kDestroyAccessAddr = 0x031f9d70u;
constexpr u32 kGetAccessMtxAddr = 0x030e3a9cu;
constexpr u32 kQueryAccessVecAddr = 0x030e5374u;
constexpr u32 kGetAccessScaleAddr = 0x030e85ccu;
constexpr u32 kGetAccessLinkAddr = 0x030e005cu;
constexpr u32 kGetAccessNameAddr = 0x030e0578u;
constexpr u32 kGetAccessListAAddr = 0x030e17ccu;
constexpr u32 kGetAccessListBAddr = 0x030e188cu;
constexpr u32 kGetAccessExtraAddr = 0x030e194cu;
constexpr u32 kQueryLinkStatusAAddr = 0x02b6d3f0u;
constexpr u32 kQuerySubActorObjAddr = 0x024b4054u;
constexpr u32 kBuildBasisMtxAAddr = 0x02b6d50cu;
constexpr u32 kBuildBasisMtxBAddr = 0x02b6d594u;
constexpr u32 kInitOwnerAccessAddr = 0x02b6d620u;
constexpr u32 kIsCompKindAAddr = 0x02b6c8d0u;
constexpr u32 kIsCompKindBAddr = 0x02b6c8ecu;
constexpr u32 kMakeRotMtx33Addr = 0x020344ecu;
constexpr u32 kGetBodyBoundBoxAddr = 0x0348c6c4u;
constexpr u32 kGetBodyCenterAddr = 0x03488c8cu;
constexpr u32 kGetBodyMtxAddr = 0x03488a84u;
constexpr u32 kInvertMtx34Addr = 0x03c6ff74u;
constexpr u32 kMulMtx34PosAddr = 0x03c6fdb4u;
constexpr u32 kRotateMtx34VecAddr = 0x03c6fe08u;
constexpr u32 kCopyMtx34Addr = 0x03c6fe5cu;
constexpr u32 kCheckActorCondAAddr = 0x03397364u;
constexpr u32 kActorHasTagAddr = 0x03394870u;
constexpr u32 kActorMatchesExtraAddr = 0x03394a48u;
constexpr u32 kCheckActorCondBAddr = 0x03396334u;
constexpr u32 kCheckActorCondCAddr = 0x03396614u;
constexpr u32 kCheckActorCondDAddr = 0x0339695cu;
constexpr u32 kCheckActorCondEAddr = 0x033981d0u;
constexpr u32 kCheckActorCondFAddr = 0x03397c80u;
constexpr u32 kGetActorProfileStrAddr = 0x03798bf0u;
constexpr u32 kGetDefaultLinkAddr = 0x037b4dd0u;
constexpr u32 kInitMaterialMaskAddr = 0x0333b900u;
constexpr u32 kDestroyMaterialMaskAddr = 0x0333bcecu;
constexpr u32 kDispatchReactionAddr = 0x0336b958u;
constexpr u32 kGetXLinkUserAddr = 0x0310f770u;
constexpr u32 kLookupXLinkSettingAddr = 0x03834b4cu;
constexpr u32 kIsReactionTinyEnemyAddr = 0x03834d78u;
constexpr u32 kIsReactionEnemyAddr = 0x03834d3cu;
constexpr u32 kIsReactionObjectAddr = 0x03834db4u;
constexpr u32 kHasOwnerFlagAddr = 0x02c19788u;
constexpr u32 kGetOwnerEntryAddr = 0x02c1974cu;
constexpr u32 kCheckOwnerMaskAddr = 0x02c17e84u;
constexpr u32 kAssureFixedStringTermAddr = 0x030b0fbcu;
constexpr u32 kConstructFmtFixedStrAddr = 0x02b7c6dcu;
constexpr u32 kFormatFixedStrAddr = 0x030b0e10u;
constexpr u32 kGetGdtBoolAddr = 0x0320fa14u;
constexpr u32 kSetGdtBoolAddr = 0x032002d4u;
constexpr u32 kGetDefeatFlagAAddr = 0x02e180c0u;
constexpr u32 kSetDefeatFlagAAddr = 0x02e180d0u;
constexpr u32 kSetDefeatCountAAddr = 0x02e18110u;
constexpr u32 kGetDefeatFlagBAddr = 0x02e18060u;
constexpr u32 kSetDefeatFlagBAddr = 0x02e18070u;
constexpr u32 kSetDefeatCountBAddr = 0x02e180b0u;
constexpr u32 kGetDefeatFlagCAddr = 0x02e18120u;
constexpr u32 kSetDefeatFlagCAddr = 0x02e18130u;
constexpr u32 kSetDefeatCountCAddr = 0x02e18170u;
constexpr u32 kMemMoveAddr = 0x04004fd0u;

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, const u8* val) {
    *reinterpret_cast<be<u32>*>(ptr) = botw::host_to_guest(val);
}

inline u8* addGuestOffset(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* addGuestOffset(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr)); }

inline f32 readGuestF32(u32 addr) { return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<be<u32>>(addr) = val; }

inline void writeGuestF32(u32 addr, f32 val) { *botw::guest_to_host<be<f32>>(addr) = val; }

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline void ensureRuntimeType(u32 guardAddr, u32 infoAddr, u32 vtableAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(infoAddr, vtableAddr);
    }
}

inline f32 fsel(f32 cond, f32 ifGeZero, f32 ifLtZero) { return cond >= 0.0f ? ifGeZero : ifLtZero; }

inline f32 negateF32(f32 val) { return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u); }

inline f32 invSqrt(f32 value, f32 halfF, f32 threeF) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfF));
    return std::fmaf(-estSq, value, threeF) * halfEst;
}

inline void copyVec3Raw(u8* dst, const u8* src) {
    const u32 xBits = readU32(src + 0x00u);
    const u32 yBits = readU32(src + 0x04u);
    const u32 zBits = readU32(src + 0x08u);
    writeU32(dst + 0x00u, xBits);
    writeU32(dst + 0x04u, yBits);
    writeU32(dst + 0x08u, zBits);
}

inline void copyGuestVec3Raw(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

inline void readStridedVec3Raw(u8* dst, const u8* src, u32 offX, u32 offY, u32 offZ) {
    writeU32(dst + 0x00u, readU32(src + offX));
    writeU32(dst + 0x04u, readU32(src + offY));
    writeU32(dst + 0x08u, readU32(src + offZ));
}

inline void writeStridedVec3Raw(u8* dst, u32 offX, u32 offY, u32 offZ, const u8* src) {
    writeU32(dst + offX, readU32(src + 0x00u));
    writeU32(dst + offY, readU32(src + 0x04u));
    writeU32(dst + offZ, readU32(src + 0x08u));
}

inline void writeStridedVec3F32(u8* dst, f32 xVal, f32 yVal, f32 zVal) {
    writeF32(dst + 0x0cu, xVal);
    writeF32(dst + 0x1cu, yVal);
    writeF32(dst + 0x2cu, zVal);
}

inline void fillVec3F32(u8* dst, f32 val) {
    writeF32(dst + 0x00u, val);
    writeF32(dst + 0x04u, val);
    writeF32(dst + 0x08u, val);
}

inline void copyMtx34RawFromGuest(u8* dst, u32 srcAddr) {
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) {
        writeU32(dst + offset, readGuestU32(srcAddr + offset));
    }
}

inline void initAccessData(u8* access) {
    writeU8(access + 0x00u, 0u);
    writeU32(access + 0x04u, 0u);
    writeU8(access + 0x08u, 0u);
}

inline void acquireActorAccess(u8* access, const u8* procLink) {
    if (readU32(procLink + 0x04u) == 0xffffffffu) {
        callVoid(kSetAccessActorAddr, access, nullptr);
        return;
    }
    u8* const handle = readPtr(procLink + 0x00u);
    u8* const lockObj = callPtr(kAcquireAccessLockAddr, handle);
    u8* proc = callPtr(kResolveProcLinkAddr, handle, readU32(procLink + 0x04u),
                       static_cast<u32>(readU8(procLink + 0x08u)));
    if (proc != nullptr) {
        ensureRuntimeType(kActorCastGuardAddr, kActorCastInfoAddr, kActorCastVtblAddr);
        if (callU32(readU32(readPtr(proc + 0xe8u) + 0x0cu), proc, guestPtr(kActorCastInfoAddr)) ==
            0u) {
            proc = nullptr;
        }
        callVoid(kSetAccessActorAddr, access, proc);
    }
    if (lockObj != nullptr) {
        callVoid(kReleaseAccessLockAddr, lockObj);
    }
}

inline void assureSafeStringTerm(u8* safeStr) {
    callVoid(readU32(readPtr(safeStr + 0x04u) + 0x1cu), safeStr);
}

inline s32 boundedStrlen(const u8* cstr, u8 nulChar) {
    s32 len = 0;
    const u8* cursor = cstr;
    while (readU8(cursor) != nulChar) {
        ++len;
        cursor = addGuestOffset(cursor, 1);
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline bool cstringsEqual(const u8* lhs, const u8* rhs, u8 nulChar) {
    const u8* pLhs = lhs;
    const u8* pRhs = rhs;
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        const u8 cLhs = readU8(pLhs);
        const u8 cRhs = readU8(pRhs);
        if (cLhs != cRhs) {
            return false;
        }
        if (cLhs == nulChar) {
            return true;
        }
        pLhs = addGuestOffset(pLhs, 1);
        pRhs = addGuestOffset(pRhs, 1);
    }
    return false;
}

inline bool safeStringEqualsLiteral(u8* safeStr, u32 literalAddr, u8 nulChar) {
    botw::GuestLocal<std::array<u8, 8>> literalBuf;
    u8* const litStr = literalBuf.ptr()->data();
    writeU32(litStr + 0x00u, literalAddr);
    writeU32(litStr + 0x04u, kSafeStringVtblAddr);

    assureSafeStringTerm(safeStr);
    assureSafeStringTerm(safeStr);
    const u8* const lhsCstr = readPtr(safeStr + 0x00u);
    assureSafeStringTerm(litStr);
    const u8* const rhsCstr = readPtr(litStr + 0x00u);
    if (lhsCstr == rhsCstr) {
        return true;
    }
    return cstringsEqual(lhsCstr, rhsCstr, nulChar);
}

inline bool safeStringContainsLiteral(u8* haystackStr, u32 literalAddr, u8 nulChar) {
    botw::GuestLocal<std::array<u8, 8>> needleBuf;
    botw::GuestLocal<std::array<u8, 8>> subBuf;
    u8* const needleStr = needleBuf.ptr()->data();
    u8* const subStr = subBuf.ptr()->data();
    writeU32(needleStr + 0x00u, literalAddr);
    writeU32(needleStr + 0x04u, kSafeStringVtblAddr);

    assureSafeStringTerm(haystackStr);
    const s32 haystackLen = boundedStrlen(readPtr(haystackStr + 0x00u), nulChar);
    assureSafeStringTerm(needleStr);
    const s32 needleLen = boundedStrlen(readPtr(needleStr + 0x00u), nulChar);
    const s32 maxStart = haystackLen - needleLen;
    if (maxStart < 0) {
        return false;
    }

    for (s32 start = 0; start <= maxStart; ++start) {
        const u8* const startPtr = addGuestOffset(readPtr(haystackStr + 0x00u), start);
        writePtr(subStr + 0x00u, startPtr);
        writeU32(subStr + 0x04u, kSafeStringVtblAddr);

        assureSafeStringTerm(subStr);
        assureSafeStringTerm(subStr);
        const u8* const subCstr = readPtr(subStr + 0x00u);
        assureSafeStringTerm(needleStr);
        const u8* const needleCstr = readPtr(needleStr + 0x00u);
        if (subCstr == needleCstr || needleLen <= 0) {
            return true;
        }

        const u8* pSub = subCstr;
        const u8* pNeedle = needleCstr;
        s32 remaining = needleLen;
        bool matched = true;
        while (true) {
            const u8 cSub = readU8(pSub);
            const u8 cNeedle = readU8(pNeedle);
            if (cSub != cNeedle) {
                matched = false;
                break;
            }
            if (cSub == nulChar) {
                break;
            }
            --remaining;
            if (remaining == 0) {
                break;
            }
            pSub = addGuestOffset(pSub, 1);
            pNeedle = addGuestOffset(pNeedle, 1);
        }
        if (matched) {
            return true;
        }
    }
    return false;
}

inline s32 findNextDelimiter(const u8* listStr, s32 startIdx, u8* delimStr, u8 nulChar) {
    s32 pos = startIdx;
    while (true) {
        const u8* const listCstr = readPtr(listStr + 0x00u);
        const u8 cur = readU8(addGuestOffset(listCstr, pos));
        if (cur == nulChar) {
            return pos;
        }
        assureSafeStringTerm(delimStr);
        const u8* pDelim = readPtr(delimStr + 0x00u);
        for (u32 rem = 0x80001u; rem != 0u; --rem) {
            const u8 dChar = readU8(pDelim);
            if (dChar == nulChar) {
                break;
            }
            if (dChar == cur) {
                return pos;
            }
            pDelim = addGuestOffset(pDelim, 1);
        }
        ++pos;
    }
}

inline bool matchesDelimitedList(u8* targetStr, u8* listStr, u8 nulChar) {
    botw::GuestLocal<std::array<u8, 0x2cu>> tokenBuf;
    botw::GuestLocal<std::array<u8, 8>> delimBuf;
    botw::GuestLocal<std::array<u8, 8>> delimCopyBuf;
    botw::GuestLocal<std::array<u8, 8>> subBuf;
    u8* const tokenStr = tokenBuf.ptr()->data();
    u8* const delimStr = delimBuf.ptr()->data();
    u8* const delimCopy = delimCopyBuf.ptr()->data();
    u8* const subStr = subBuf.ptr()->data();

    constexpr s32 kTokenCap = 0x20;
    writePtr(tokenStr + 0x00u, tokenStr + 0x0cu);
    writeU32(tokenStr + 0x04u, kFixedSafeStringVtblAddr);
    writeU32(tokenStr + 0x08u, static_cast<u32>(kTokenCap));
    callVoid(kAssureFixedStringTermAddr, tokenStr);
    writeU8(readPtr(tokenStr + 0x00u), nulChar);
    writeU32(tokenStr + 0x04u, kTokenSafeStringVtblAddr);

    writeU32(delimStr + 0x00u, kTokenDelimsAddr);
    writeU32(delimStr + 0x04u, kSafeStringVtblAddr);

    s32 curIdx = 0;
    while (true) {
        assureSafeStringTerm(listStr);
        const s32 endLen = boundedStrlen(readPtr(listStr + 0x00u), nulChar);
        if (curIdx == endLen + 1) {
            return false;
        }

        const s32 startIdx = curIdx;
        writeU32(delimCopy + 0x00u, readU32(delimStr + 0x00u));
        writeU32(delimCopy + 0x04u, kSafeStringVtblAddr);

        assureSafeStringTerm(listStr);
        const s32 lenBefore = boundedStrlen(readPtr(listStr + 0x00u), nulChar);
        s32 tokenLen = -1;
        if (startIdx >= 0 && startIdx <= lenBefore) {
            const s32 delimPos = findNextDelimiter(listStr, startIdx, delimCopy, nulChar);
            tokenLen = delimPos - startIdx;
        }

        assureSafeStringTerm(listStr);
        const u8* const baseCstr = readPtr(listStr + 0x00u);
        const s32 lenForSub = boundedStrlen(baseCstr, nulChar);
        const u8* subCstr = nullptr;
        if (startIdx < 0 || startIdx > lenForSub) {
            subCstr = readGuestPtr(kEmptySafeStringAddr);
        } else {
            subCstr = addGuestOffset(baseCstr, startIdx);
        }
        writePtr(subStr + 0x00u, subCstr);
        writeU32(subStr + 0x04u, kSafeStringVtblAddr);
        callVoid(readGuestU32(kSafeStringAssureTermAddr), subStr);
        subCstr = readPtr(subStr + 0x00u);

        u8* const dstCstr = readPtr(tokenStr + 0x00u);
        if (dstCstr != subCstr) {
            if (tokenLen < 0) {
                assureSafeStringTerm(subStr);
                tokenLen = boundedStrlen(readPtr(subStr + 0x00u), nulChar);
            }
            if (tokenLen >= kTokenCap) {
                tokenLen = kTokenCap - 1;
            }
            callVoid(kMemMoveAddr, dstCstr, subCstr, static_cast<u32>(tokenLen), 0u);
            writeU8(addGuestOffset(dstCstr, tokenLen), nulChar);
        }

        assureSafeStringTerm(targetStr);
        assureSafeStringTerm(targetStr);
        const u8* const targetCstr = readPtr(targetStr + 0x00u);
        assureSafeStringTerm(tokenStr);
        const u8* const tokenCstr = readPtr(tokenStr + 0x00u);
        if (targetCstr == tokenCstr || cstringsEqual(targetCstr, tokenCstr, nulChar)) {
            return true;
        }

        assureSafeStringTerm(listStr);
        const s32 lenForAdv = boundedStrlen(readPtr(listStr + 0x00u), nulChar);
        if (curIdx >= 0 && curIdx <= lenForAdv) {
            curIdx = findNextDelimiter(listStr, curIdx, delimStr, nulChar) + 1;
        }
    }
}

inline void copyEffectPayloadRaw(u8* dst, const u8* src) {
    writeU32(dst + 0x30u, readU32(src + 0x30u));
    writeU32(dst + 0x34u, readU32(src + 0x34u));
    writeU32(dst + 0x38u, readU32(src + 0x38u));
    writeU32(dst + 0x3cu, readU32(src + 0x3cu));
    writeU32(dst + 0x40u, readU32(src + 0x40u));
    writeU32(dst + 0x44u, readU32(src + 0x44u));
    writeU32(dst + 0x48u, readU32(src + 0x48u));
    writeU32(dst + 0x4cu, readU32(src + 0x4cu));
    writeU32(dst + 0x50u, readU32(src + 0x50u));
    writeU32(dst + 0x54u, readU32(src + 0x54u));
    writeU32(dst + 0x58u, readU32(src + 0x58u));
    writeU32(dst + 0x5cu, readU32(src + 0x5cu));
    writeU32(dst + 0x60u, 0u);
    writeU32(dst + 0x68u, readU32(src + 0x68u));
    writeU32(dst + 0x6cu, 0u);
    writeU32(dst + 0x74u, readU32(src + 0x74u));
    writeU32(dst + 0x78u, readU32(src + 0x78u));
    writeU32(dst + 0x7cu, readU32(src + 0x7cu));
    writeU32(dst + 0x80u, readU32(src + 0x80u));
    writeU32(dst + 0x84u, readU32(src + 0x84u));
    writeU32(dst + 0x88u, readU32(src + 0x88u));
    writeU32(dst + 0x8cu, readU32(src + 0x8cu));
    writeU32(dst + 0x90u, readU32(src + 0x90u));
    writeU32(dst + 0x94u, readU32(src + 0x94u));
    writeU32(dst + 0x98u, readU32(src + 0x98u));
    writeU8(dst + 0x9cu, readU8(src + 0x9cu));
}

inline void normalizeVec3YXZ(u8* vec, f32 zeroF, f32 halfF, f32 threeF) {
    const f32 xVal = readF32(vec + 0x00u);
    const f32 yVal = readF32(vec + 0x04u);
    const f32 zVal = readF32(vec + 0x08u);
    const f32 lenSq = std::fmaf(zVal, zVal, std::fmaf(xVal, xVal, yVal * yVal));
    if (lenSq > zeroF) {
        const f32 inv = invSqrt(lenSq, halfF, threeF);
        writeF32(vec + 0x00u, xVal * inv);
        writeF32(vec + 0x04u, yVal * inv);
        writeF32(vec + 0x08u, zVal * inv);
    }
}

inline void checkAndUpdateDefeatCounter(u8* gdtMgr, u8* flagStr, u32 getFnAddr, u32 setFlagFnAddr,
                                        u32 setCountFnAddr, u32 limitOffset) {
    const u32 current = callU32(getFnAddr, 0u);
    const u32 limit = readU32(readPtr(readPtr(gdtMgr + 0x710u)) + limitOffset);
    if (current == limit) {
        callVoid(setFlagFnAddr, 1u, 0u);
    } else {
        callVoid(setCountFnAddr, limit + 1u, 0u);
    }
    callVoid(kSetGdtBoolAddr, gdtMgr, 1u, flagStr);
}
#endif

} // namespace

namespace uking {

void computeHitEffectTransform(u8* outMtx, u8* actor, u8* effectDesc) {
#if BOTW_GUEST_LAYOUT
    const f32 zeroF = readGuestF32(kConstZeroAddr);
    const f32 halfF = readGuestF32(kConstHalfAddr);
    const f32 threeF = readGuestF32(kConstThreeAddr);
    const f32 oneF = readGuestF32(kConstOneAddr);

    if (callU32(kCheckActorCondAAddr, actor) != 0u && readU8(effectDesc + 0x1au) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> basePosBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> accessBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> deltaBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> altVecBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> dirArgBuf;
        u8* const basePos = basePosBuf.ptr()->data();
        u8* const access = accessBuf.ptr()->data();
        u8* const delta = deltaBuf.ptr()->data();
        u8* const altVec = altVecBuf.ptr()->data();
        u8* const dirArg = dirArgBuf.ptr()->data();

        callVoid(kGetActorPosAddr, basePos, actor);
        u8* const comp = callPtr(readU32(readPtr(actor + 0xe8u) + 0x3fcu), actor);
        ensureRuntimeType(kCompBCastGuardAddr, kCompBCastInfoAddr, kCompBCastVtblAddr);
        if (comp == nullptr || callU32(readU32(readPtr(comp + 0x1cu) + 0x0cu), comp,
                                       guestPtr(kCompBCastInfoAddr)) == 0u) {
            readStridedVec3Raw(dirArg, actor, 0x200u, 0x210u, 0x220u);
            callVoid(kBuildBasisMtxAAddr, outMtx, dirArg);
            writeStridedVec3Raw(outMtx, 0x0cu, 0x1cu, 0x2cu, basePos);
            return;
        }

        initAccessData(access);
        const u8* const link = callPtr(readU32(readPtr(comp + 0x1cu) + 0x124u), comp);
        acquireActorAccess(access, link);

        const u8* const targetMtx = callPtr(kGetAccessMtxAddr, access);
        writeF32(delta + 0x00u, readF32(targetMtx + 0x0cu) - readF32(basePos + 0x00u));
        writeF32(delta + 0x04u, readF32(targetMtx + 0x1cu) - readF32(basePos + 0x04u));
        writeF32(delta + 0x08u, readF32(targetMtx + 0x2cu) - readF32(basePos + 0x08u));
        normalizeVec3YXZ(delta, zeroF, halfF, threeF);

        callVoid(kQueryAccessVecAddr, access, altVec);
        writeF32(altVec + 0x00u, readF32(altVec + 0x00u) - readF32(basePos + 0x00u));
        writeF32(altVec + 0x04u, readF32(altVec + 0x04u) - readF32(basePos + 0x04u));
        writeF32(altVec + 0x08u, readF32(altVec + 0x08u) - readF32(basePos + 0x08u));
        normalizeVec3YXZ(altVec, zeroF, halfF, threeF);

        writeF32(dirArg + 0x00u, negateF32(readF32(altVec + 0x00u)));
        writeF32(dirArg + 0x04u, negateF32(readF32(altVec + 0x04u)));
        writeF32(dirArg + 0x08u, negateF32(readF32(altVec + 0x08u)));
        callVoid(kBuildBasisMtxAAddr, outMtx, dirArg);

        u8* const body = readPtr(actor + 0xf4u);
        if (body == nullptr) {
            const f32 posX = readF32(basePos + 0x00u) + readF32(delta + 0x00u) * oneF;
            const f32 posY = readF32(basePos + 0x04u) + readF32(delta + 0x04u) * oneF;
            const f32 posZ = readF32(basePos + 0x08u) + readF32(delta + 0x08u) * oneF;
            writeStridedVec3F32(outMtx, posX, posY, posZ);
            callVoid(kDestroyAccessAddr, access, 2u);
            return;
        }

        botw::GuestLocal<std::array<u8, 0x18u>> boundBoxBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> boxCenterBuf;
        botw::GuestLocal<std::array<u8, 0x30u>> bodyMtxBuf;
        botw::GuestLocal<std::array<u8, 0x30u>> invMtxBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> localDirBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> relMaxBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> relMinBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> offsetBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> posCopyBuf;
        u8* const boundBox = boundBoxBuf.ptr()->data();
        u8* const boxMin = boundBox + 0x00u;
        u8* const boxMax = boundBox + 0x0cu;
        u8* const boxCenter = boxCenterBuf.ptr()->data();
        u8* const bodyMtx = bodyMtxBuf.ptr()->data();
        u8* const invMtx = invMtxBuf.ptr()->data();
        u8* const localDir = localDirBuf.ptr()->data();
        u8* const relMax = relMaxBuf.ptr()->data();
        u8* const relMin = relMinBuf.ptr()->data();
        u8* const offset = offsetBuf.ptr()->data();
        u8* const posCopy = posCopyBuf.ptr()->data();

        const f32 initMax = readGuestF32(kConstBoxInitMaxAddr);
        const f32 initMin = readGuestF32(kConstBoxInitMinAddr);
        fillVec3F32(boxMax, initMax);
        fillVec3F32(boxMin, initMin);

        callVoid(kGetBodyBoundBoxAddr, body, boundBox);
        callVoid(kGetBodyCenterAddr, body, boxCenter);
        callVoid(kGetBodyMtxAddr, bodyMtx, body);
        callVoid(kInvertMtx34Addr, bodyMtx, invMtx);

        writeU32(invMtx + 0x0cu, readGuestU32(kZeroVecAddr + 0x00u));
        writeU32(invMtx + 0x1cu, readGuestU32(kZeroVecAddr + 0x04u));
        writeU32(invMtx + 0x2cu, readGuestU32(kZeroVecAddr + 0x08u));
        copyVec3Raw(localDir, delta);
        callVoid(kMulMtx34PosAddr, invMtx, localDir, localDir);

        for (u32 axis = 0u; axis < 3u; ++axis) {
            const u32 off = axis * 4u;
            const f32 center = readF32(boxCenter + off);
            writeF32(relMax + off, readF32(boxMax + off) - center);
            writeF32(relMin + off, readF32(boxMin + off) - center);
        }
        copyGuestVec3Raw(offset, kZeroVecAddr);

        ensureRuntimeType(kBodyCastGuardAddr, kBodyCastInfoAddr, kBodyCastVtblAddr);
        const bool isTypedBody = callU32(readU32(readPtr(body + 0x0cu) + 0x14u), body,
                                         guestPtr(kBodyCastInfoAddr)) != 0u;

        f32 dirX = readF32(localDir + 0x00u);
        f32 dirY = readF32(localDir + 0x04u);
        f32 dirZ = readF32(localDir + 0x08u);
        if (isTypedBody && (dirX != zeroF || dirY != zeroF || dirZ != zeroF)) {
            const f32 absY = std::fabs(dirY);
            const f32 absX = std::fabs(dirX);
            const f32 maxXY = fsel(absY - absX, absY, absX);
            const f32 absZ = std::fabs(dirZ);
            const f32 maxAxis = fsel(absZ - maxXY, absZ, maxXY);
            const f32 scale = oneF / maxAxis;
            dirX *= scale;
            dirY *= scale;
            dirZ *= scale;
            writeF32(localDir + 0x00u, dirX);
            writeF32(localDir + 0x04u, dirY);
            writeF32(localDir + 0x08u, dirZ);
        }

        if (dirX != zeroF || dirY != zeroF || dirZ != zeroF) {
            f32 tMinX = initMax;
            f32 tMinY = initMax;
            f32 tMinZ = initMax;
            if (dirX * readF32(relMax + 0x00u) > zeroF) {
                tMinX = readF32(relMax + 0x00u) / dirX;
            } else if (dirX * readF32(relMin + 0x00u) > zeroF) {
                tMinX = readF32(relMin + 0x00u) / dirX;
            }
            if (dirY * readF32(relMax + 0x04u) > zeroF) {
                tMinY = readF32(relMax + 0x04u) / dirY;
            } else if (dirY * readF32(relMin + 0x04u) > zeroF) {
                tMinY = readF32(relMin + 0x04u) / dirY;
            }
            if (dirZ * readF32(relMax + 0x08u) > zeroF) {
                tMinZ = readF32(relMax + 0x08u) / dirZ;
            } else if (dirZ * readF32(relMin + 0x08u) > zeroF) {
                tMinZ = readF32(relMin + 0x08u) / dirZ;
            }
            const f32 tXY = fsel(tMinY - tMinX, tMinX, tMinY);
            const f32 tBest = fsel(tMinZ - tXY, tXY, tMinZ);
            writeF32(offset + 0x00u, dirX * tBest);
            writeF32(offset + 0x04u, dirY * tBest);
            writeF32(offset + 0x08u, dirZ * tBest);
        }

        copyVec3Raw(posCopy, basePos);
        callVoid(kGetBodyMtxAddr, bodyMtx, body);
        callVoid(kRotateMtx34VecAddr, bodyMtx, offset, offset);
        const f32 outX = readF32(posCopy + 0x00u) + readF32(offset + 0x00u);
        const f32 outY = readF32(posCopy + 0x04u) + readF32(offset + 0x04u);
        const f32 outZ = readF32(posCopy + 0x08u) + readF32(offset + 0x08u);
        writeStridedVec3F32(outMtx, outX, outY, outZ);
        callVoid(kDestroyAccessAddr, access, 2u);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> dirBuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> normDirBuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> outPosBuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> basisArgBuf;
    u8* const pos = posBuf.ptr()->data();
    u8* const dir = dirBuf.ptr()->data();
    u8* const normDir = normDirBuf.ptr()->data();
    u8* const outPos = outPosBuf.ptr()->data();
    u8* const basisArg = basisArgBuf.ptr()->data();

    readStridedVec3Raw(pos, actor, 0x204u, 0x214u, 0x224u);
    readStridedVec3Raw(dir, actor, 0x200u, 0x210u, 0x220u);

    u8* comp = callPtr(readU32(readPtr(actor + 0xe8u) + 0x3fcu), actor);
    ensureRuntimeType(kCompACastGuardAddr, kCompACastInfoAddr, kCompACastVtblAddr);

    bool attachToOwner = false;
    if (comp != nullptr &&
        callU32(readU32(readPtr(comp + 0x1cu) + 0x0cu), comp, guestPtr(kCompACastInfoAddr)) != 0u) {
        const u32 compKind = callU32(readU32(readPtr(comp + 0x1cu) + 0x44u), comp);
        attachToOwner = (callU32(kIsCompKindAAddr, compKind) != 0u ||
                         callU32(kIsCompKindBAddr, compKind) != 0u);
        callVoid(readU32(readPtr(comp + 0x1cu) + 0xdcu), comp, pos);
        callVoid(readU32(readPtr(comp + 0x1cu) + 0xfcu), comp, dir);
    } else {
        comp = nullptr;
    }

    copyVec3Raw(normDir, dir);
    copyVec3Raw(outPos, pos);
    const f32 dirX = readF32(dir + 0x00u);
    const f32 dirY = readF32(dir + 0x04u);
    const f32 dirZ = readF32(dir + 0x08u);
    f32 dirLen = std::fmaf(dirZ, dirZ, std::fmaf(dirX, dirX, dirY * dirY));
    if (dirLen > zeroF) {
        const f32 inv = invSqrt(dirLen, halfF, threeF);
        writeF32(normDir + 0x00u, dirX * inv);
        writeF32(normDir + 0x04u, dirY * inv);
        writeF32(normDir + 0x08u, dirZ * inv);
        dirLen *= inv;
    }

    const f32 minDirLen = readGuestF32(kConstMinDirLenAddr);
    if (!(dirLen > minDirLen)) {
        readStridedVec3Raw(normDir, actor, 0x1f8u, 0x208u, 0x218u);
    }

    copyVec3Raw(basisArg, normDir);
    bool useAltBasis = false;
    if (comp != nullptr) {
        const u8* const flagsPtr = callPtr(readU32(readPtr(comp + 0x1cu) + 0x114u), comp);
        if (flagsPtr != nullptr && (readU32(flagsPtr) & 0x3fu) == 0x20u) {
            useAltBasis = true;
        }
    }
    callVoid(useAltBasis ? kBuildBasisMtxBAddr : kBuildBasisMtxAAddr, outMtx, basisArg);
    writeStridedVec3Raw(outMtx, 0x0cu, 0x1cu, 0x2cu, outPos);

    if (!attachToOwner) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> ownerAccessBuf;
    u8* const ownerAccess = ownerAccessBuf.ptr()->data();
    initAccessData(ownerAccess);
    callVoid(kInitOwnerAccessAddr, ownerAccess, actor);
    if (readPtr(ownerAccess + 0x04u) != nullptr) {
        botw::GuestLocal<std::array<u8, 0x0cu>> eulerBuf;
        botw::GuestLocal<std::array<u8, 0x24u>> rotMtxBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> localOffsetBuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> finalPosBuf;
        u8* const euler = eulerBuf.ptr()->data();
        u8* const rotMtx = rotMtxBuf.ptr()->data();
        u8* const localOffset = localOffsetBuf.ptr()->data();
        u8* const finalPos = finalPosBuf.ptr()->data();

        const u8* const ownerMtxA = callPtr(kGetAccessMtxAddr, ownerAccess);
        writeU32(finalPos + 0x00u, readU32(ownerMtxA + 0x0cu));
        writeU32(finalPos + 0x04u, readU32(ownerMtxA + 0x1cu));
        writeU32(finalPos + 0x08u, readU32(ownerMtxA + 0x2cu));

        writeF32(euler + 0x00u, readGuestF32(kConstTurnAngleAddr));
        writeF32(euler + 0x04u, zeroF);
        writeF32(euler + 0x08u, zeroF);
        callVoid(kMakeRotMtx33Addr, rotMtx, euler);

        (void)callPtr(kGetAccessMtxAddr, ownerAccess);

        writeF32(localOffset + 0x00u, readGuestF32(kConstOffsetXAddr));
        writeF32(localOffset + 0x04u, readGuestF32(kConstOffsetYAddr));
        writeF32(localOffset + 0x08u, zeroF);
        const f32 ownerScale = readF32(callPtr(kGetAccessScaleAddr, ownerAccess));
        writeF32(localOffset + 0x00u, readF32(localOffset + 0x00u) * ownerScale);
        writeF32(localOffset + 0x04u, readF32(localOffset + 0x04u) * ownerScale);
        writeF32(localOffset + 0x08u, readF32(localOffset + 0x08u) * ownerScale);

        u8* const ownerMtxB = callPtr(kGetAccessMtxAddr, ownerAccess);
        callVoid(kRotateMtx34VecAddr, ownerMtxB, localOffset, localOffset);

        const f32 posX = readF32(finalPos + 0x00u) + readF32(localOffset + 0x00u);
        const f32 posY = readF32(finalPos + 0x04u) + readF32(localOffset + 0x04u);
        const f32 posZ = readF32(finalPos + 0x08u) + readF32(localOffset + 0x08u);

        const u8* const ownerMtxC = callPtr(kGetAccessMtxAddr, ownerAccess);
        const f32 r00 = readF32(rotMtx + 0x00u);
        const f32 r01 = readF32(rotMtx + 0x04u);
        const f32 r02 = readF32(rotMtx + 0x08u);
        const f32 r10 = readF32(rotMtx + 0x0cu);
        const f32 r11 = readF32(rotMtx + 0x10u);
        const f32 r12 = readF32(rotMtx + 0x14u);
        const f32 r20 = readF32(rotMtx + 0x18u);
        const f32 r21 = readF32(rotMtx + 0x1cu);
        const f32 r22 = readF32(rotMtx + 0x20u);

        std::array<std::array<f32, 3>, 3> outRot{};
        for (u32 row = 0u; row < 3u; ++row) {
            const u32 rowOff = row * 0x10u;
            const f32 p0 = readF32(ownerMtxC + rowOff + 0x00u);
            const f32 p1 = readF32(ownerMtxC + rowOff + 0x04u);
            const f32 p2 = readF32(ownerMtxC + rowOff + 0x08u);
            outRot[row][0] = std::fmaf(p2, r20, std::fmaf(p1, r10, p0 * r00));
            outRot[row][1] = std::fmaf(p2, r21, std::fmaf(p1, r11, p0 * r01));
            outRot[row][2] = std::fmaf(p2, r22, std::fmaf(p0, r02, p1 * r12));
        }
        for (u32 row = 0u; row < 3u; ++row) {
            const u32 rowOff = row * 0x10u;
            writeF32(outMtx + rowOff + 0x00u, outRot[row][0]);
            writeF32(outMtx + rowOff + 0x04u, outRot[row][1]);
            writeF32(outMtx + rowOff + 0x08u, outRot[row][2]);
        }
        writeStridedVec3F32(outMtx, posX, posY, posZ);
    }
    callVoid(kDestroyAccessAddr, ownerAccess, 2u);
#else
    (void)outMtx;
    (void)actor;
    (void)effectDesc;
#endif
}

u32 dispatchHitReaction(u8* actor, u8* effectDesc, u8* outResult) {
#if BOTW_GUEST_LAYOUT
    const u8 nulChar = readGuestU8(kEmptyCharAddr);
    u32 isType27 = 0u;
    u32 hasFlagBit1 = 0u;
    u32 isSpecialLink = 0u;
    u32 extraReactionObj = 0u;

    if (callU32(kHasOwnerFlagAddr, actor) != 0u) {
        u8* const ownerEntry = callPtr(kGetOwnerEntryAddr, actor, 0u);
        if (callU32(kCheckOwnerMaskAddr, ownerEntry, 0x20u) != 0u) {
            return 1u;
        }
        hasFlagBit1 = (static_cast<u32>(readU8(ownerEntry + 0xccu)) >> 1) & 1u;
        isType27 = (readU32(ownerEntry + 0xacu) == 0x27u) ? 1u : 0u;
        const u32 linkStatus = callU32(kQueryLinkStatusAAddr, ownerEntry + 0xbcu);

        botw::GuestLocal<std::array<u8, 0x0cu>> accessABuf;
        botw::GuestLocal<std::array<u8, 0x0cu>> accessBBuf;
        u8* const accessA = accessABuf.ptr()->data();
        u8* const accessB = accessBBuf.ptr()->data();

        initAccessData(accessA);
        acquireActorAccess(accessA, ownerEntry + 0xbcu);
        isSpecialLink = 1u;
        if (linkStatus == 0u) {
            u8* const linkNameStr = callPtr(kGetAccessNameAddr, accessA);
            isSpecialLink =
                safeStringEqualsLiteral(linkNameStr, kSpecialLinkNameAddr, nulChar) ? 1u : 0u;
        }

        initAccessData(accessB);
        acquireActorAccess(accessB, ownerEntry + 0xbcu);
        extraReactionObj = callU32(kQuerySubActorObjAddr, accessB);
        callVoid(kDestroyAccessAddr, accessB, 2u);
        callVoid(kDestroyAccessAddr, accessA, 2u);
    }

    botw::GuestLocal<std::array<u8, 0x30u>> transformMtxBuf;
    u8* const transformMtx = transformMtxBuf.ptr()->data();
    computeHitEffectTransform(transformMtx, actor, effectDesc);

    const f32 oneF = readGuestF32(kConstOneAddr);
    if (((readU32(actor + 0x364u) >> 6) & 1u) == 0u) {
        const u64 nodePair = callU64(kFindEffectNodeAddr, actor, guestPtr(kNodeKeyNameAddr));
        const u32 nodeAddr = static_cast<u32>(nodePair >> 32);
        const u32 nodeGen = static_cast<u32>(nodePair);
        if (nodeAddr != 0u && readGuestU32(nodeAddr + 0x0cu) == nodeGen) {
            callVoid(kCopyMtx34Addr, transformMtx, guestPtr(nodeAddr + 0x7cu));
            writeGuestF32(nodeAddr + 0x74u, oneF);
            writeGuestF32(nodeAddr + 0x70u, oneF);
            writeGuestU32(nodeAddr + 0x138u, readGuestU32(nodeAddr + 0x138u) | 8u);
            writeGuestF32(nodeAddr + 0x78u, oneF);
        }
    }

    botw::GuestLocal<std::array<u8, 0xa0u>> eventDataBuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> maskABuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> maskBBuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> tmpMaskABuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> tmpMaskBBuf;
    u8* const eventData = eventDataBuf.ptr()->data();
    u8* const maskA = maskABuf.ptr()->data();
    u8* const maskB = maskBBuf.ptr()->data();
    u8* const tmpMaskA = tmpMaskABuf.ptr()->data();
    u8* const tmpMaskB = tmpMaskBBuf.ptr()->data();

    const f32 zeroF = readGuestF32(kConstZeroAddr);
    copyMtx34RawFromGuest(eventData, kIdentityMtxAddr);
    writeF32(eventData + 0x30u, zeroF);
    writeF32(eventData + 0x34u, oneF);
    writeF32(eventData + 0x38u, zeroF);
    writeF32(eventData + 0x3cu, oneF);
    writeF32(eventData + 0x40u, oneF);
    writeF32(eventData + 0x44u, oneF);
    writeF32(eventData + 0x48u, zeroF);
    writeF32(eventData + 0x4cu, zeroF);
    writeF32(eventData + 0x50u, zeroF);
    writeF32(eventData + 0x54u, zeroF);
    writeF32(eventData + 0x58u, zeroF);

    callVoid(kInitMaterialMaskAddr, eventData + 0x5cu, 0u);
    callVoid(kInitMaterialMaskAddr, eventData + 0x68u, 0u);
    writeU32(eventData + 0x74u, 0u);
    writeU32(eventData + 0x78u, 0u);
    writeU32(eventData + 0x7cu, 0u);
    writeF32(eventData + 0x80u, zeroF);
    writeF32(eventData + 0x84u, zeroF);
    writeU32(eventData + 0x88u, 0u);
    writeU32(eventData + 0x8cu, 0u);
    writeU32(eventData + 0x90u, 0u);
    writeU32(eventData + 0x94u, 0u);
    writeU32(eventData + 0x98u, 2u);
    writeU8(eventData + 0x9cu, 6u);

    callVoid(0x02b6e604u, eventData, actor, effectDesc, isType27, hasFlagBit1, isSpecialLink,
             extraReactionObj);

    callVoid(kInitMaterialMaskAddr, maskA, 0u);
    callVoid(kInitMaterialMaskAddr, maskB, 0u);
    const u8* const descMaskA = readPtr(effectDesc + 0x28u);
    if (descMaskA != nullptr) {
        writeU32(maskA + 0x00u, readU32(descMaskA));
        writeU32(maskA + 0x04u, 0u);
    }
    const u8* const descMaskB = readPtr(effectDesc + 0x2cu);
    if (descMaskB != nullptr) {
        writeU32(maskB + 0x00u, readU32(descMaskB));
        writeU32(maskB + 0x04u, 0u);
    }

    writeU32(tmpMaskB + 0x00u, readU32(maskB + 0x00u));
    writeU32(tmpMaskB + 0x04u, readU32(maskB + 0x04u));
    writeU32(tmpMaskB + 0x08u, kMaterialMaskVtblAddr);
    writeU32(tmpMaskA + 0x00u, readU32(maskA + 0x00u));
    writeU32(tmpMaskA + 0x04u, readU32(maskA + 0x04u));
    writeU32(tmpMaskA + 0x08u, kMaterialMaskVtblAddr);

    writeU32(eventData + 0x5cu, readU32(maskB + 0x00u));
    writeU32(eventData + 0x60u, 0u);
    writeU32(eventData + 0x68u, readU32(maskA + 0x00u));
    writeU32(eventData + 0x6cu, 0u);
    callVoid(kDestroyMaterialMaskAddr, tmpMaskA, 2u);
    callVoid(kDestroyMaterialMaskAddr, tmpMaskB, 2u);

    callVoid(kCopyMtx34Addr, transformMtx, eventData);

    bool hasOwnerActor = false;
    u8* const comp = callPtr(readU32(readPtr(actor + 0xe8u) + 0x3fcu), actor);
    ensureRuntimeType(kCompACastGuardAddr, kCompACastInfoAddr, kCompACastVtblAddr);
    if (comp != nullptr &&
        callU32(readU32(readPtr(comp + 0x1cu) + 0x0cu), comp, guestPtr(kCompACastInfoAddr)) != 0u) {
        const u32 compKind = callU32(readU32(readPtr(comp + 0x1cu) + 0x44u), comp);
        if (callU32(kIsCompKindAAddr, compKind) != 0u ||
            callU32(kIsCompKindBAddr, compKind) != 0u) {
            botw::GuestLocal<std::array<u8, 0x0cu>> ownerAccessBuf;
            u8* const ownerAccess = ownerAccessBuf.ptr()->data();
            initAccessData(ownerAccess);
            callVoid(kInitOwnerAccessAddr, ownerAccess, actor);
            if (readPtr(ownerAccess + 0x04u) != nullptr) {
                botw::GuestLocal<std::array<u8, 0x0cu>> ownerLinkBuf;
                u8* const ownerLink = ownerLinkBuf.ptr()->data();
                callVoid(kInitProcLinkAddr, ownerLink);
                callVoid(kGetAccessLinkAddr, ownerAccess, ownerLink);
                u8* ownerActor = callPtr(kGetProcFromLinkAddr, ownerLink, 0u, 0u);
                ensureRuntimeType(kActorCastGuardAddr, kActorCastInfoAddr, kActorCastVtblAddr);
                if (ownerActor != nullptr &&
                    callU32(readU32(readPtr(ownerActor + 0xe8u) + 0x0cu), ownerActor,
                            guestPtr(kActorCastInfoAddr)) == 0u) {
                    ownerActor = nullptr;
                }
                writePtr(eventData + 0x94u, ownerActor);
                hasOwnerActor = true;
                callVoid(kResetProcLinkAddr, ownerLink);
            }
            callVoid(kDestroyAccessAddr, ownerAccess, 2u);
        }
    }
    if (!hasOwnerActor) {
        writePtr(eventData + 0x94u, actor);
    }

    u8 flags = readU8(eventData + 0x9cu);
    flags = (readU8(effectDesc + 0x17u) != 0u) ? static_cast<u8>(flags | 0x04u)
                                               : static_cast<u8>(flags & 0xfbu);
    flags = (readU8(effectDesc + 0x18u) != 0u) ? static_cast<u8>(flags | 0x02u)
                                               : static_cast<u8>(flags & 0xfdu);
    writeU8(eventData + 0x9cu, flags);

    if (callPtr(readU32(readPtr(actor + 0xe8u) + 0x3fcu), actor) != nullptr) {
        u8* const compForScale = callPtr(readU32(readPtr(actor + 0xe8u) + 0x3fcu), actor);
        const f32 scaleVal = callF32(readU32(readPtr(compForScale + 0x1cu) + 0x6cu), compForScale);
        writeF32(eventData + 0x54u, scaleVal);
    }

    if ((readU8(eventData + 0x9cu) & 1u) != 0u) {
        u8* const notifySub = callPtr(readU32(readPtr(actor + 0xe8u) + 0x43cu), actor);
        if (notifySub != nullptr && readU32(notifySub + 0x04u) == 0u) {
            writeU32(notifySub + 0x04u, 1u);
        }
    }

    if (outResult == nullptr) {
        const u32 result =
            callU32(kDispatchReactionAddr, readGuestPtr(kReactionMgrAddr), eventData);
        callVoid(kDestroyMaterialMaskAddr, maskB, 2u);
        callVoid(kDestroyMaterialMaskAddr, maskA, 2u);
        callVoid(kDestroyMaterialMaskAddr, eventData + 0x68u, 2u);
        callVoid(kDestroyMaterialMaskAddr, eventData + 0x5cu, 2u);
        return result;
    }

    u8* linkSrc = readPtr(effectDesc + 0x10u);
    if (linkSrc == nullptr) {
        linkSrc = callPtr(kGetDefaultLinkAddr);
    }
    callVoid(kCopyMtx34Addr, eventData, outResult);
    copyEffectPayloadRaw(outResult, eventData);
    callVoid(kAssignProcLinkAddr, outResult + 0xa0u, linkSrc);
    writeU8(outResult + 0xacu, hasOwnerActor ? 1u : 0u);
    writeU8(outResult + 0xadu, 1u);

    callVoid(kDestroyMaterialMaskAddr, maskB, 2u);
    callVoid(kDestroyMaterialMaskAddr, maskA, 2u);
    callVoid(kDestroyMaterialMaskAddr, eventData + 0x68u, 2u);
    callVoid(kDestroyMaterialMaskAddr, eventData + 0x5cu, 2u);
    return 1u;
#else
    (void)actor;
    (void)effectDesc;
    (void)outResult;
    return 0u;
#endif
}

u32 matchesLinkedActorList(u8* actor, u8* procLink, u32 checkSecondaryList) {
#if BOTW_GUEST_LAYOUT
    const u8 nulChar = readGuestU8(kEmptyCharAddr);
    botw::GuestLocal<std::array<u8, 0x0cu>> accessBuf;
    u8* const access = accessBuf.ptr()->data();
    initAccessData(access);
    acquireActorAccess(access, procLink);

    u8* const primaryList = callPtr(kGetAccessListAAddr, access);
    u8* const actorNameStr = actor + 0x04u;
    if (matchesDelimitedList(actorNameStr, primaryList, nulChar)) {
        callVoid(kDestroyAccessAddr, access, 2u);
        return 1u;
    }

    if (checkSecondaryList != 0u) {
        u8* const secondaryList = callPtr(kGetAccessListBAddr, access);
        if (matchesDelimitedList(actorNameStr, secondaryList, nulChar)) {
            callVoid(kDestroyAccessAddr, access, 2u);
            return 1u;
        }
    }

    u8* const extraPattern = callPtr(kGetAccessExtraAddr, access);
    const u32 matchedExtra = callU32(kActorMatchesExtraAddr, actor, extraPattern);
    callVoid(kDestroyAccessAddr, access, 2u);
    return matchedExtra != 0u ? 1u : 0u;
#else
    (void)actor;
    (void)procLink;
    (void)checkSecondaryList;
    return 0u;
#endif
}

void recordDefeatedEnemyFlag(u8* actor) {
#if BOTW_GUEST_LAYOUT
    u8* const gdtMgr = readGuestPtr(kGameDataMgrAddr);
    if (gdtMgr == nullptr || actor == nullptr) {
        return;
    }
    u8* const mapObj = readPtr(actor + 0x4fcu);
    if (mapObj == nullptr) {
        return;
    }

    u8* const stageProvider = readPtr(gdtMgr + 0x7c4u);
    u8* stageStr = nullptr;
    if (stageProvider != nullptr) {
        stageStr = callPtr(readU32(readPtr(stageProvider) + 0x0cu), stageProvider);
    } else {
        stageStr = guestPtr(kEmptySafeStringAddr);
    }

    const u32 objId = readU32(mapObj + 0x34u);
    assureSafeStringTerm(stageStr);
    const u8* const stageCstr = readPtr(stageStr + 0x00u);
    assureSafeStringTerm(actor + 0x04u);
    const u8* const actorNameCstr = readPtr(actor + 0x04u);

    botw::GuestLocal<std::array<u8, 0x8cu>> flagStrBuf;
    u8* const flagStr = flagStrBuf.ptr()->data();
    callVoid(kConstructFmtFixedStrAddr, flagStr, guestPtr(kDefeatFlagFmtAddr), stageCstr,
             actorNameCstr, objId);

    const u8* const debugFlags = readGuestPtr(kDebugFlagsAddr);
    if (debugFlags != nullptr && (readU32(debugFlags + 0x18u) & 1u) != 0u) {
        assureSafeStringTerm(stageStr);
        const u8* const altStageCstr = readPtr(stageStr + 0x00u);
        const u8* const altActorName = callPtr(kGetActorNameAddr, mapObj);
        callVoid(kFormatFixedStrAddr, flagStr, guestPtr(kDefeatFlagFmtAddr), altStageCstr,
                 altActorName, objId);
    }

    botw::GuestLocal<std::array<u8, 1>> outFlagBuf;
    u8* const outFlag = outFlagBuf.ptr()->data();
    writeU8(outFlag, 0u);
    const u32 ok = callU32(kGetGdtBoolAddr, readPtr(readPtr(gdtMgr + 0x710u)), outFlag, flagStr,
                           static_cast<u32>(readU8(gdtMgr + 0x714u)), 1u);
    if (ok == 0u || readU8(outFlag) != 0u) {
        return;
    }

    const u8 nulChar = readGuestU8(kEmptyCharAddr);
    if (callU32(kActorHasTagAddr, actor, 0x2bc52291u) != 0u) {
        if (safeStringContainsLiteral(stageStr, kMainFieldSubstrAddr, nulChar)) {
            return;
        }
        if (callU32(kActorHasTagAddr, actor, 0x60cda717u) != 0u) {
            return;
        }
        checkAndUpdateDefeatCounter(gdtMgr, flagStr, kGetDefeatFlagAAddr, kSetDefeatFlagAAddr,
                                    kSetDefeatCountAAddr, 0x1f0u);
        return;
    }

    if (callU32(kActorHasTagAddr, actor, 0xe2522fb8u) != 0u) {
        if (safeStringContainsLiteral(stageStr, kMainFieldSubstrAddr, nulChar)) {
            return;
        }
        checkAndUpdateDefeatCounter(gdtMgr, flagStr, kGetDefeatFlagBAddr, kSetDefeatFlagBAddr,
                                    kSetDefeatCountBAddr, 0x1e8u);
        return;
    }

    u8* const profileStr = callPtr(kGetActorProfileStrAddr, actor);
    if (!safeStringEqualsLiteral(profileStr, kSpecialEnemyNameAddr, nulChar)) {
        callVoid(kSetGdtBoolAddr, gdtMgr, 1u, flagStr);
        return;
    }

    if (safeStringContainsLiteral(stageStr, kMainFieldSubstrAddr, nulChar)) {
        return;
    }
    if (callU32(kActorHasTagAddr, actor, 0x60cda717u) != 0u) {
        return;
    }
    checkAndUpdateDefeatCounter(gdtMgr, flagStr, kGetDefeatFlagCAddr, kSetDefeatFlagCAddr,
                                kSetDefeatCountCAddr, 0x1ecu);
#else
    (void)actor;
#endif
}

BOTW_EXPORT(0x02b6d8c4, &computeHitEffectTransform);
BOTW_EXPORT(0x02b6ee5c, &dispatchHitReaction);
BOTW_EXPORT(0x02b72c88, &matchesLinkedActorList);
BOTW_EXPORT(0x02b6a020, &recordDefeatedEnemyFlag);

} // namespace uking
