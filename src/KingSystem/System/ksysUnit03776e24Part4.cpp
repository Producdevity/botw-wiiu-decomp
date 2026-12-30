#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit03776e24Part4 {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString128Vtable = 0x1030bd38u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kRttiBaseValue = 0x1030bf18u;
constexpr u32 kDummyNameAddr = 0x1030d8f8u;
constexpr u32 kOsBlockMoveAddr = 0x04004fd0u;

struct ParamLoadConfig {
    u32 dummyStr1Addr;
    u32 fmtDummyAddr;
    u32 fmtPathAddr;
    u32 dummyStr2Addr;
    u32 fmtFallbackAddr;
    u32 rttiFlagAddr;
    u32 rttiInfoAddr;
};

constexpr ParamLoadConfig kLoadConfig03731ec0 = {
    0x1030dad0u, 0x1030dad8u, 0x1030dae4u, 0x1030daf0u, 0x1030daf8u, 0x10493254u, 0x10495df0u,
};

constexpr ParamLoadConfig kLoadConfig037316b0 = {
    0x1030da98u, 0x1030daa0u, 0x1030daacu, 0x1030dab8u, 0x1030dac0u, 0x10486ab8u, 0x10495858u,
};

constexpr ParamLoadConfig kLoadConfig03730ea0 = {
    0x1030da60u, 0x1030da68u, 0x1030da74u, 0x1030da80u, 0x1030da88u, 0x104927bcu, 0x10495a54u,
};

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline void writeGlobalU32(u32 addr, u32 value) { writeU32(botw::guest_to_host<u8>(addr), value); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline void writeGuestPtr(u8* ptr, const u8* target) { writeU32(ptr, botw::host_to_guest(target)); }

inline void callAssureTermination(u8* safeStr) {
    const u32 vtbl = readU32(offsetPtr(safeStr, 4));
    botw::abi::call<void>(readGlobalU32(vtbl + 0x1cu), safeStr);
}

inline void initSafeString(u8* storage, u32 strGuestAddr) {
    writeU32(storage, strGuestAddr);
    writeU32(offsetPtr(storage, 4), kSafeStringVtable);
}

inline u8* initFixedPathBuffer(u8* storage, u8 nullChar) {
    const u32 bufGuestAddr = botw::host_to_guest(storage) + 12u;
    writeU32(storage, bufGuestAddr);
    writeU32(offsetPtr(storage, 4), kBufferedSafeStringVtable);
    writeU32(offsetPtr(storage, 8), 128u);
    botw::abi::call<void>(0x030b0fbcu, storage);
    writeU8(readGuestPtr(storage), nullChar);
    writeU32(offsetPtr(storage, 4), kFixedSafeString128Vtable);
    return storage;
}

inline u8* rttiCastResource(u8* resource, u32 rttiFlagAddr, u32 rttiInfoAddr) {
    if (readGlobalU32(rttiFlagAddr) == 0u) {
        writeGlobalU32(rttiInfoAddr, kRttiBaseValue);
        writeGlobalU32(rttiFlagAddr, 1u);
    }
    if (resource == nullptr)
        return nullptr;
    const u32 vtbl = readU32(resource);
    const u32 matched = botw::abi::call<u32>(readGlobalU32(vtbl + 0x0cu), resource,
                                             botw::guest_to_host<u8>(rttiInfoAddr));
    if (matched == 0u)
        return nullptr;
    return offsetPtr(resource, -544);
}

inline u8* rttiCastResourceFlagFirst(u8* resource, u32 rttiFlagAddr, u32 rttiInfoAddr) {
    if (readGlobalU32(rttiFlagAddr) == 0u) {
        writeGlobalU32(rttiFlagAddr, 1u);
        writeGlobalU32(rttiInfoAddr, kRttiBaseValue);
    }
    if (resource == nullptr)
        return nullptr;
    const u32 vtbl = readU32(resource);
    const u32 matched = botw::abi::call<u32>(readGlobalU32(vtbl + 0x0cu), resource,
                                             botw::guest_to_host<u8>(rttiInfoAddr));
    if (matched == 0u)
        return nullptr;
    return offsetPtr(resource, -544);
}

inline bool safeStringsEqual(u8* lhsStr, u8* rhsStr, u8 nullChar, bool treatEmptyLhsAsMatch) {
    callAssureTermination(lhsStr);
    callAssureTermination(lhsStr);
    const u32 lhsAddrFirst = readU32(lhsStr);
    callAssureTermination(rhsStr);
    const u32 rhsAddr = readU32(rhsStr);
    if (lhsAddrFirst == rhsAddr)
        return true;

    const u32 lhsAddr = readU32(lhsStr);
    u32 scanLhs = lhsAddr;
    u32 scanRhs = rhsAddr;
    for (u32 step = 0u; step < 0x80001u; ++step) {
        const u8 chLhs = readGlobalU8(scanLhs);
        const u8 chRhs = readGlobalU8(scanRhs);
        if (chLhs != chRhs)
            break;
        if (chLhs == nullChar)
            return true;
        ++scanLhs;
        ++scanRhs;
    }
    if (treatEmptyLhsAsMatch && readGlobalU8(lhsAddr) == nullChar)
        return true;
    return false;
}

inline bool entryStringIsDummy(u8* entryStr, u32 cachedAssureFn, u8 nullChar) {
    callAssureTermination(entryStr);
    const u32 strAddr = readU32(entryStr);

    botw::GuestLocal<std::array<u8, 8>> lhsBuf;
    botw::GuestLocal<std::array<u8, 8>> rhsBuf;
    u8* lhs = lhsBuf.ptr()->data();
    u8* rhs = rhsBuf.ptr()->data();
    initSafeString(lhs, strAddr);
    initSafeString(rhs, kDummyNameAddr);

    botw::abi::call<void>(cachedAssureFn, lhs);
    callAssureTermination(lhs);
    const u32 lhsAddrFirst = readU32(lhs);
    callAssureTermination(rhs);
    const u32 rhsAddrFirst = readU32(rhs);
    if (lhsAddrFirst == rhsAddrFirst)
        return true;

    const u32 lhsAddr = readU32(lhs);
    const u32 rhsAddr = readU32(rhs);
    u32 scanLhs = lhsAddr;
    u32 scanRhs = rhsAddr;
    for (u32 step = 0u; step < 0x80001u; ++step) {
        const u8 chLhs = readGlobalU8(scanLhs);
        const u8 chRhs = readGlobalU8(scanRhs);
        if (chLhs != chRhs)
            break;
        if (chLhs == nullChar)
            return true;
        ++scanLhs;
        ++scanRhs;
    }
    return readGlobalU8(lhsAddr) == nullChar;
}

inline void copyFormattedPathToResource(u8* result, u8* pathBuf, u8 nullChar) {
    const u32 dstAddr = readU32(offsetPtr(result, 404));
    callAssureTermination(pathBuf);
    const u32 srcAddr = readU32(pathBuf);
    if (dstAddr == srcAddr)
        return;

    callAssureTermination(pathBuf);
    u32 scanAddr = readU32(pathBuf);
    s32 length = 0;
    if (readGlobalU8(scanAddr) != nullChar) {
        do {
            ++length;
            ++scanAddr;
            if (length > 0x80000) {
                length = 0;
                break;
            }
        } while (readGlobalU8(scanAddr) != nullChar);
    }

    const s32 dstCapacity = static_cast<s32>(readU32(offsetPtr(result, 412)));
    if (length >= dstCapacity)
        length = static_cast<s32>(static_cast<u32>(dstCapacity) - 1u);

    botw::abi::call<void>(kOsBlockMoveAddr, botw::guest_to_host<u8>(dstAddr),
                          botw::guest_to_host<u8>(srcAddr), static_cast<u32>(length), 0u);
    writeU8(botw::guest_to_host<u8>(dstAddr + static_cast<u32>(length)), nullChar);
}

inline u8* loadActorParamResourceImpl(u8* mgr, u8* actorParam, u32 resType, const u8* folderName,
                                      const u8* extName, const u8* resName, u8* archiveHandle,
                                      u8* loadArg, u8* extraArg, const ParamLoadConfig& cfg) {
    botw::GuestLocal<std::array<u8, 8>> nameStrBuf;
    botw::GuestLocal<std::array<u8, 8>> extStrBuf;
    botw::GuestLocal<std::array<u8, 8>> dummyStrBuf;
    botw::GuestLocal<std::array<u8, 140>> pathBufStorage;

    u8* nameStr = nameStrBuf.ptr()->data();
    u8* extStr = extStrBuf.ptr()->data();
    u8* dummyStr = dummyStrBuf.ptr()->data();
    u8* pathBuf = pathBufStorage.ptr()->data();

    initSafeString(nameStr, botw::host_to_guest(resName));
    initSafeString(extStr, botw::host_to_guest(extName));

    const u32 bufGuestAddr = botw::host_to_guest(pathBuf) + 12u;
    writeU32(pathBuf, bufGuestAddr);
    writeU32(offsetPtr(pathBuf, 4), kBufferedSafeStringVtable);
    writeU32(offsetPtr(pathBuf, 8), 128u);
    botw::abi::call<void>(0x030b0fbcu, pathBuf);

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    writeU8(readGuestPtr(pathBuf), nullChar);
    initSafeString(dummyStr, cfg.dummyStr1Addr);
    writeU32(offsetPtr(pathBuf, 4), kFixedSafeString128Vtable);

    const bool useDummy = safeStringsEqual(nameStr, dummyStr, nullChar, true);
    u8* result = nullptr;
    bool enterFallback = false;

    if (useDummy) {
        botw::abi::call<void>(0x030b0e10u, pathBuf, botw::guest_to_host<const u8>(cfg.fmtDummyAddr),
                              folderName, resName, extName);
        u8* defaultSlotBase = offsetPtr(mgr, 176);
        u8* slotArg = (resType < 28u) ? offsetPtr(defaultSlotBase, static_cast<s32>(resType * 48u))
                                      : defaultSlotBase;
        u8* res = botw::abi::call<u8*>(0x037e61a8u, slotArg);
        result = rttiCastResource(res, cfg.rttiFlagAddr, cfg.rttiInfoAddr);
        if (result != nullptr) {
            if (resType == 9u)
                return result;
        } else {
            enterFallback = true;
        }
    } else {
        u8* resHandle = botw::abi::call<u8*>(0x03743b58u, actorParam);
        botw::abi::call<void>(0x030b0e10u, pathBuf, botw::guest_to_host<const u8>(cfg.fmtPathAddr),
                              folderName, resName, extName);

        botw::GuestLocal<std::array<u8, 32>> quickArgBuf;
        u8* quickArg = quickArgBuf.ptr()->data();
        botw::abi::call<void>(0x037e5dd4u, quickArg);
        writeU8(quickArg, 1u);
        botw::abi::call<void>(0x030b0cb8u, offsetPtr(quickArg, 8), offsetPtr(actorParam, 8));
        botw::abi::call<void>(0x030b0cb8u, offsetPtr(quickArg, 20), pathBuf);
        writeU32(offsetPtr(quickArg, 4), 2u);

        u8* res = botw::abi::call<u8*>(0x037e6210u, resHandle, pathBuf, quickArg, 0u);
        result = rttiCastResource(res, cfg.rttiFlagAddr, cfg.rttiInfoAddr);
        botw::abi::call<void>(0x037e5be8u, quickArg, 0u);

        if (result == nullptr) {
            if (botw::abi::call<u32>(0x037e6128u, archiveHandle) == 0u) {
                botw::abi::call<void>(0x0371e954u, mgr, archiveHandle, offsetPtr(actorParam, 8),
                                      extraArg);
            }

            botw::GuestLocal<std::array<u8, 80>> fullArgBuf;
            botw::GuestLocal<std::array<u8, 8>> folderArgStrBuf;
            botw::GuestLocal<std::array<u8, 8>> extArgStrBuf;
            botw::GuestLocal<std::array<u8, 8>> nameArgStrBuf;

            u8* fullArg = fullArgBuf.ptr()->data();
            u8* folderArgStr = folderArgStrBuf.ptr()->data();
            u8* extArgStr = extArgStrBuf.ptr()->data();
            u8* nameArgStr = nameArgStrBuf.ptr()->data();

            botw::abi::call<void>(0x037e5bfcu, fullArg);
            initSafeString(folderArgStr, botw::host_to_guest(folderName));
            initSafeString(extArgStr, botw::host_to_guest(extName));
            initSafeString(nameArgStr, botw::host_to_guest(resName));

            botw::abi::call<void>(0x0371eb40u, mgr, pathBuf, fullArg, loadArg, folderArgStr,
                                  extArgStr, nameArgStr, archiveHandle, extraArg,
                                  offsetPtr(actorParam, 8));

            u8* res2 = botw::abi::call<u8*>(0x037e6210u, resHandle, pathBuf, fullArg, 0u);
            result = rttiCastResource(res2, cfg.rttiFlagAddr, cfg.rttiInfoAddr);
            if (result == nullptr) {
                botw::abi::call<void>(0x037e6128u, resHandle);
                if (readU32(offsetPtr(fullArg, 60)) != 0u) {
                    writeU32(offsetPtr(fullArg, 60), 0u);
                    writeU8(offsetPtr(fullArg, 24), 0u);
                    u8* res3 = botw::abi::call<u8*>(0x037e6210u, resHandle, pathBuf, fullArg, 0u);
                    result = rttiCastResource(res3, cfg.rttiFlagAddr, cfg.rttiInfoAddr);
                    if (result == nullptr)
                        botw::abi::call<void>(0x037e6128u, resHandle);
                }
            }
            botw::abi::call<void>(0x037e5be8u, fullArg, 0u);
        }

        if (result != nullptr) {
            if (resType == 9u) {
                botw::abi::call<void>(0x037e6fbcu, resHandle);
                return result;
            }
        } else {
            botw::abi::call<void>(0x03743b94u, actorParam);
            enterFallback = true;
        }
    }

    if (enterFallback) {
        botw::GuestLocal<std::array<u8, 8>> dummyStr2Buf;
        u8* dummyStr2 = dummyStr2Buf.ptr()->data();
        initSafeString(dummyStr2, cfg.dummyStr2Addr);
        if (!safeStringsEqual(extStr, dummyStr2, nullChar, false))
            writeU8(offsetPtr(actorParam, 6), 1u);

        u8* defaultSlotBase = offsetPtr(mgr, 176);
        u8* slotArg = (resType < 28u) ? offsetPtr(defaultSlotBase, static_cast<s32>(resType * 48u))
                                      : defaultSlotBase;
        u8* res = botw::abi::call<u8*>(0x037e61a8u, slotArg);
        result = rttiCastResource(res, cfg.rttiFlagAddr, cfg.rttiInfoAddr);

        botw::GuestLocal<std::array<u8, 140>> fallbackPathBufStorage;
        u8* fallbackPathBuf = initFixedPathBuffer(fallbackPathBufStorage.ptr()->data(), nullChar);
        botw::abi::call<void>(0x030b0e10u, fallbackPathBuf,
                              botw::guest_to_host<const u8>(cfg.fmtFallbackAddr), folderName,
                              extName);
        if (result == nullptr)
            return nullptr;

        copyFormattedPathToResource(result, fallbackPathBuf, nullChar);
    } else {
        copyFormattedPathToResource(result, pathBuf, nullChar);
    }

    if (static_cast<s32>(resType) < 25)
        botw::abi::call<void>(0x03743a18u, actorParam, resType, result);
    return result;
}

inline f32 strictMulF32(f32 a, f32 b) {
    volatile f32 prod = a * b;
    return prod;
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

inline f32 invSqrtScaled(f32 value, f32 scale, f32 halfConst, f32 threeConst) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 scaledEst = static_cast<f32>(est * static_cast<f64>(scale));
    const f32 corr = ppcFnmsubs(estSq, value, threeConst);
    const f32 halfScaledEst = scaledEst * halfConst;
    return corr * halfScaledEst;
}

} // namespace detail_ksysUnit03776e24Part4
#endif

u8* loadActorParamResourceA(u8* mgr, u8* actorParam, u32 resType, const u8* folderName,
                            const u8* extName, const u8* resName, u8* archiveHandle, u8* loadArg,
                            u8* extraArg) {
#if BOTW_GUEST_LAYOUT
    return detail_ksysUnit03776e24Part4::loadActorParamResourceImpl(
        mgr, actorParam, resType, folderName, extName, resName, archiveHandle, loadArg, extraArg,
        detail_ksysUnit03776e24Part4::kLoadConfig03731ec0);
#else
    (void)mgr;
    (void)actorParam;
    (void)resType;
    (void)folderName;
    (void)extName;
    (void)resName;
    (void)archiveHandle;
    (void)loadArg;
    (void)extraArg;
    return nullptr;
#endif
}

u8* loadActorParamResourceB(u8* mgr, u8* actorParam, u32 resType, const u8* folderName,
                            const u8* extName, const u8* resName, u8* archiveHandle, u8* loadArg,
                            u8* extraArg) {
#if BOTW_GUEST_LAYOUT
    return detail_ksysUnit03776e24Part4::loadActorParamResourceImpl(
        mgr, actorParam, resType, folderName, extName, resName, archiveHandle, loadArg, extraArg,
        detail_ksysUnit03776e24Part4::kLoadConfig037316b0);
#else
    (void)mgr;
    (void)actorParam;
    (void)resType;
    (void)folderName;
    (void)extName;
    (void)resName;
    (void)archiveHandle;
    (void)loadArg;
    (void)extraArg;
    return nullptr;
#endif
}

u8* loadActorParamResourceC(u8* mgr, u8* actorParam, u32 resType, const u8* folderName,
                            const u8* extName, const u8* resName, u8* archiveHandle, u8* loadArg,
                            u8* extraArg) {
#if BOTW_GUEST_LAYOUT
    return detail_ksysUnit03776e24Part4::loadActorParamResourceImpl(
        mgr, actorParam, resType, folderName, extName, resName, archiveHandle, loadArg, extraArg,
        detail_ksysUnit03776e24Part4::kLoadConfig03730ea0);
#else
    (void)mgr;
    (void)actorParam;
    (void)resType;
    (void)folderName;
    (void)extName;
    (void)resName;
    (void)archiveHandle;
    (void)loadArg;
    (void)extraArg;
    return nullptr;
#endif
}

bool loadActorSubParamResources(u8* mgr, u8* actorParam, u8* loadContext) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03776e24Part4;

    botw::GuestLocal<botw::be<u32>> resourceIndex;
    *resourceIndex.ptr() = 0u;

    u8* aiProgram = readGuestPtr(offsetPtr(actorParam, 0x70));
    if (aiProgram != nullptr) {
        const s32 totalCount = static_cast<s32>(readU32(offsetPtr(aiProgram, 0x244)));
        if (totalCount > 0) {
            const u8 nullChar = readGlobalU8(kNullCharAddr);
            const u32 cachedAssureFn = readGlobalU32(kSafeStringVtable + 0x1cu);
            u32 remaining = static_cast<u32>(totalCount);
            u32 idx = 0u;
            u32 byteOffset = 0u;
            u32 curCount = static_cast<u32>(totalCount);

            for (;;) {
                u8* entry = readGuestPtr(offsetPtr(aiProgram, 0x248));
                if (idx < curCount)
                    entry = offsetPtr(entry, static_cast<s32>(byteOffset));

                if (entryStringIsDummy(offsetPtr(entry, 0x20), cachedAssureFn, nullChar)) {
                    u8* res = botw::abi::call<u8*>(0x037e61a8u, offsetPtr(mgr, 0x560));
                    u8* casted = rttiCastResourceFlagFirst(res, 0x1048892cu, 0x10495decu);
                    writeU32(offsetPtr(casted, 400), 25u);
                    botw::abi::call<void>(0x03779668u, aiProgram, idx, casted);
                    *resourceIndex.ptr() = static_cast<u32>(*resourceIndex.ptr()) + 1u;
                } else {
                    const u32 curIdx = static_cast<u32>(*resourceIndex.ptr());
                    const u32 listCount = readU32(offsetPtr(actorParam, 0xd4));
                    u8* handleEntry = readGuestPtr(offsetPtr(actorParam, 0xd8));
                    if (curIdx < listCount)
                        handleEntry = offsetPtr(handleEntry, static_cast<s32>(curIdx * 48u));

                    if (botw::abi::call<u32>(0x037e655cu, handleEntry) != 0u) {
                        *resourceIndex.ptr() = static_cast<u32>(*resourceIndex.ptr()) + 1u;
                    } else {
                        u8* loaded = botw::abi::call<u8*>(0x037426c0u, mgr, actorParam,
                                                          resourceIndex.ptr(), 25u, loadContext);
                        if (loaded == nullptr)
                            return false;
                        writeU32(offsetPtr(loaded, 400), 25u);
                        botw::abi::call<void>(0x03779668u, aiProgram, idx, loaded);
                    }
                }

                --remaining;
                ++idx;
                byteOffset += 72u;
                if (remaining == 0u)
                    break;
                curCount = readU32(offsetPtr(aiProgram, 0x244));
            }
        }
    }

    u8* subResB = readGuestPtr(offsetPtr(actorParam, 0x84));
    if (subResB != nullptr) {
        const s32 totalCount = static_cast<s32>(readU32(offsetPtr(subResB, 0x2e4)));
        if (totalCount > 0) {
            const u8 nullChar = readGlobalU8(kNullCharAddr);
            const u32 cachedAssureFn = readGlobalU32(kSafeStringVtable + 0x1cu);
            u32 remaining = static_cast<u32>(totalCount);
            u32 idx = 0u;
            u32 byteOffset = 0u;
            u32 curCount = static_cast<u32>(totalCount);

            for (;;) {
                u8* entry = readGuestPtr(offsetPtr(subResB, 0x2e8));
                if (idx < curCount)
                    entry = offsetPtr(entry, static_cast<s32>(byteOffset));

                if (entryStringIsDummy(offsetPtr(entry, 0x20), cachedAssureFn, nullChar)) {
                    u8* res = botw::abi::call<u8*>(0x037e61a8u, offsetPtr(mgr, 0x590));
                    u8* casted = rttiCastResourceFlagFirst(res, 0x104927bcu, 0x10495a54u);
                    writeU32(offsetPtr(casted, 400), 25u);

                    const u32 storeCount = readU32(offsetPtr(subResB, 0x2e4));
                    u8* dstEntry = readGuestPtr(offsetPtr(subResB, 0x2e8));
                    if (idx < storeCount)
                        dstEntry = offsetPtr(dstEntry, static_cast<s32>(byteOffset));
                    writeGuestPtr(offsetPtr(dstEntry, 0x54), casted);

                    *resourceIndex.ptr() = static_cast<u32>(*resourceIndex.ptr()) + 1u;
                } else {
                    const u32 curIdx = static_cast<u32>(*resourceIndex.ptr());
                    const u32 listCount = readU32(offsetPtr(actorParam, 0xd4));
                    u8* handleEntry = readGuestPtr(offsetPtr(actorParam, 0xd8));
                    if (curIdx < listCount)
                        handleEntry = offsetPtr(handleEntry, static_cast<s32>(curIdx * 48u));

                    if (botw::abi::call<u32>(0x037e655cu, handleEntry) != 0u) {
                        *resourceIndex.ptr() = static_cast<u32>(*resourceIndex.ptr()) + 1u;
                    } else {
                        u8* loaded = botw::abi::call<u8*>(0x03742a30u, mgr, actorParam,
                                                          resourceIndex.ptr(), 26u, loadContext);
                        if (loaded == nullptr)
                            return false;
                        writeU32(offsetPtr(loaded, 400), 26u);

                        const u32 storeCount = readU32(offsetPtr(subResB, 0x2e4));
                        u8* dstEntry = readGuestPtr(offsetPtr(subResB, 0x2e8));
                        if (idx < storeCount)
                            dstEntry = offsetPtr(dstEntry, static_cast<s32>(byteOffset));
                        writeGuestPtr(offsetPtr(dstEntry, 0x54), loaded);
                    }
                }

                --remaining;
                ++idx;
                byteOffset += 88u;
                if (remaining == 0u)
                    break;
                curCount = readU32(offsetPtr(subResB, 0x2e4));
            }
        }
    }

    u8* subResC = readGuestPtr(offsetPtr(actorParam, 0x94));
    if (subResC != nullptr) {
        const s32 totalCount = static_cast<s32>(readU32(offsetPtr(subResC, 0x264)));
        if (totalCount > 0) {
            const u8 nullChar = readGlobalU8(kNullCharAddr);
            const u32 cachedAssureFn = readGlobalU32(kSafeStringVtable + 0x1cu);
            s32 idx = 0;
            u32 byteOffset = 0u;
            u32 curCount = static_cast<u32>(totalCount);

            while (idx < totalCount) {
                u8* entry = readGuestPtr(offsetPtr(subResC, 0x268));
                if (static_cast<u32>(idx) < curCount)
                    entry = offsetPtr(entry, static_cast<s32>(byteOffset));

                if (entryStringIsDummy(offsetPtr(entry, 0x0c), cachedAssureFn, nullChar)) {
                    u8* res = botw::abi::call<u8*>(0x037e61a8u, offsetPtr(mgr, 0x5c0));
                    u8* casted = rttiCastResourceFlagFirst(res, 0x10493258u, 0x10495df4u);
                    writeU32(offsetPtr(casted, 400), 27u);

                    const u32 storeCount = readU32(offsetPtr(subResC, 0x264));
                    u8* dstEntry = readGuestPtr(offsetPtr(subResC, 0x268));
                    if (static_cast<u32>(idx) < storeCount)
                        dstEntry = offsetPtr(dstEntry, static_cast<s32>(byteOffset));
                    writeGuestPtr(offsetPtr(dstEntry, 0x30), casted);

                    *resourceIndex.ptr() = static_cast<u32>(*resourceIndex.ptr()) + 1u;
                } else {
                    const u32 curIdx = static_cast<u32>(*resourceIndex.ptr());
                    const u32 listCount = readU32(offsetPtr(actorParam, 0xd4));
                    u8* handleEntry = readGuestPtr(offsetPtr(actorParam, 0xd8));
                    if (curIdx < listCount)
                        handleEntry = offsetPtr(handleEntry, static_cast<s32>(curIdx * 48u));

                    if (botw::abi::call<u32>(0x037e655cu, handleEntry) != 0u) {
                        *resourceIndex.ptr() = static_cast<u32>(*resourceIndex.ptr()) + 1u;
                    } else {
                        u8* loaded = botw::abi::call<u8*>(0x03742da0u, mgr, actorParam,
                                                          resourceIndex.ptr(), 27u, loadContext);
                        if (loaded == nullptr)
                            return false;
                        writeU32(offsetPtr(loaded, 400), 27u);

                        const u32 storeCount = readU32(offsetPtr(subResC, 0x264));
                        u8* dstEntry = readGuestPtr(offsetPtr(subResC, 0x268));
                        if (static_cast<u32>(idx) < storeCount)
                            dstEntry = offsetPtr(dstEntry, static_cast<s32>(byteOffset));
                        writeGuestPtr(offsetPtr(dstEntry, 0x30), loaded);
                    }
                }

                ++idx;
                byteOffset += 52u;
                if (idx >= totalCount)
                    break;
                curCount = readU32(offsetPtr(subResC, 0x264));
            }
        }
    }

    writeU8(offsetPtr(actorParam, 5), 0u);
    botw::abi::call<void>(0x03744688u, actorParam, mgr);
    botw::abi::call<void>(0x03743d7cu, actorParam);
    return true;
#else
    (void)mgr;
    (void)actorParam;
    (void)loadContext;
    return false;
#endif
}

void slerpVector3f(u8* outVec, const u8* fromVec, const u8* toVec, f32 ratio) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03776e24Part4;

    const f32 minRatio = readGlobalF32(0x1030b4a0u);
    if (ratio < minRatio) {
        writeU32(outVec, readU32(fromVec));
        writeU32(offsetPtr(outVec, 4), readU32(offsetPtr(fromVec, 4)));
        writeU32(offsetPtr(outVec, 8), readU32(offsetPtr(fromVec, 8)));
        return;
    }

    const f32 maxRatio = readGlobalF32(0x1030b4a4u);
    if (ratio > maxRatio) {
        writeU32(outVec, readU32(toVec));
        writeU32(offsetPtr(outVec, 4), readU32(offsetPtr(toVec, 4)));
        writeU32(offsetPtr(outVec, 8), readU32(offsetPtr(toVec, 8)));
        return;
    }

    const f32 lenFrom = botw::abi::call<f32>(0x03c6fcf0u, fromVec);
    const f32 lenTo = botw::abi::call<f32>(0x03c6fcf0u, toVec);
    const f32 oneConst = readGlobalF32(0x1030b460u);

    if (lenFrom > minRatio && lenTo > minRatio) {
        botw::GuestLocal<std::array<u8, 12>> crossVecBuf;
        u8* crossVec = crossVecBuf.ptr()->data();
        botw::abi::call<void>(0x03c6fc8cu, fromVec, toVec, crossVec);

        const f32 crossY = readF32(offsetPtr(crossVec, 4));
        const f32 crossX = readF32(crossVec);
        const f32 halfConst = readGlobalF32(0x1030b458u);
        const f32 crossZ = readF32(offsetPtr(crossVec, 8));
        const f32 xySq = ppcFmadds(crossX, crossX, crossY * crossY);
        f32 crossLen = ppcFmadds(crossZ, crossZ, xySq);

        const f32 epsConst = readGlobalF32(0x1030b464u);
        const f32 threeConst = readGlobalF32(0x1030b46cu);
        if (crossLen > epsConst) {
            const f32 invLen = invSqrtSingle(crossLen, halfConst, threeConst);
            const f32 nx = readF32(crossVec) * invLen;
            const f32 ny = readF32(offsetPtr(crossVec, 4)) * invLen;
            const f32 nz = readF32(offsetPtr(crossVec, 8)) * invLen;
            writeF32(crossVec, nx);
            writeF32(offsetPtr(crossVec, 4), ny);
            crossLen = crossLen * invLen;
            writeF32(offsetPtr(crossVec, 8), nz);
        }

        const f32 crossLenMin = readGlobalF32(0x1030b4a8u);
        if (crossLen > crossLenMin) {
            const f32 toX = readF32(toVec);
            const f32 toY = readF32(offsetPtr(toVec, 4));
            const f32 fromX = readF32(fromVec);
            const f32 fromY = readF32(offsetPtr(fromVec, 4));
            const f32 toZ = readF32(offsetPtr(toVec, 8));
            const f32 fromZ = readF32(offsetPtr(fromVec, 8));

            const f32 xyDot = strictMulF32(fromX, toX) + strictMulF32(fromY, toY);
            const f32 dot = ppcFmadds(fromZ, toZ, xyDot);
            const f32 angle = botw::abi::call<f32>(0x04210e90u, crossLen, dot);
            const f32 rotAngle = angle * ratio;

            botw::GuestLocal<std::array<u8, 48>> rotMatBuf;
            u8* rotMat = rotMatBuf.ptr()->data();
            botw::abi::call<void>(0x02017804u, rotMat, crossVec, rotAngle);
            botw::abi::call<void>(0x03c6fdb4u, rotMat, fromVec, outVec);

            const f32 outY = readF32(offsetPtr(outVec, 4));
            const f32 scaledToLen = lenTo * ratio;
            const f32 outX = readF32(outVec);
            const f32 outXySq = ppcFmadds(outX, outX, outY * outY);
            const f32 outZ = readF32(offsetPtr(outVec, 8));
            const f32 outLenSq = ppcFmadds(outZ, outZ, outXySq);

            const f32 epsRescale = readGlobalF32(0x1030b464u);
            const f32 oneMinusRatio = oneConst - ratio;
            const f32 targetLen = ppcFmadds(lenFrom, oneMinusRatio, scaledToLen);
            if (outLenSq > epsRescale) {
                const f32 scale = invSqrtScaled(outLenSq, targetLen, halfConst, threeConst);
                const f32 rz = readF32(offsetPtr(outVec, 8)) * scale;
                const f32 rx = readF32(outVec) * scale;
                const f32 ry = readF32(offsetPtr(outVec, 4)) * scale;
                writeF32(offsetPtr(outVec, 8), rz);
                writeF32(outVec, rx);
                writeF32(offsetPtr(outVec, 4), ry);
            }
            return;
        }
    }

    const f32 oneMinusRatio = oneConst - ratio;
    const f32 fromX = readF32(fromVec);
    const f32 fromY = readF32(offsetPtr(fromVec, 4));
    const f32 fromZ = readF32(offsetPtr(fromVec, 8));
    const f32 toX = readF32(toVec);
    const f32 toY = readF32(offsetPtr(toVec, 4));
    const f32 toZ = readF32(offsetPtr(toVec, 8));

    const f32 outX = strictMulF32(fromX, oneMinusRatio) + strictMulF32(toX, ratio);
    const f32 outY = strictMulF32(fromY, oneMinusRatio) + strictMulF32(toY, ratio);
    const f32 outZ = strictMulF32(fromZ, oneMinusRatio) + strictMulF32(toZ, ratio);
    writeF32(outVec, outX);
    writeF32(offsetPtr(outVec, 4), outY);
    writeF32(offsetPtr(outVec, 8), outZ);
#else
    (void)outVec;
    (void)fromVec;
    (void)toVec;
    (void)ratio;
#endif
}

BOTW_EXPORT(0x03731ec0, &loadActorParamResourceA);
BOTW_EXPORT(0x037316b0, &loadActorParamResourceB);
BOTW_EXPORT(0x03730ea0, &loadActorParamResourceC);
BOTW_EXPORT(0x037209a0, &loadActorSubParamResources);
BOTW_EXPORT(0x03719768, &slerpVector3f);

} // namespace ksys
