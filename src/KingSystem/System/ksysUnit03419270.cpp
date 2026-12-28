#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

namespace ksys {

namespace detail_03419270 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kMgrCa64PtrAddr = 0x1046ca64u;
constexpr u32 kFocusMgrPtrAddr = 0x1046cf88u;
constexpr u32 kMgrD3acPtrAddr = 0x1046d3acu;
constexpr u32 kJobQueueOwnerPtrAddr = 0x1046d594u;
constexpr u32 kSystemMgrPtrAddr = 0x1046f428u;
constexpr u32 kSceneReadyFlagAddr = 0x1046f495u;
constexpr u32 kAtexitJob0Addr = 0x1046f4d4u;
constexpr u32 kAtexitJob1Addr = 0x1046f4e0u;
constexpr u32 kAtexitJobArrayAddr = 0x1046f4ecu;
constexpr u32 kAtexitJob2Addr = 0x1046f4f8u;
constexpr u32 kAtexitJob3Addr = 0x1046f504u;
constexpr u32 kUpdateDisabledFlagAddr = 0x1046f550u;
constexpr u32 kOverrideCamFlagAddr = 0x1046f588u;
constexpr u32 kOverridePosFlagAddr = 0x1046f58cu;
constexpr u32 kMgrAff0PtrAddr = 0x1047aff0u;
constexpr u32 kMgrBe88PtrAddr = 0x1047be88u;
constexpr u32 kGraphicsMgrPtrAddr = 0x1047bf14u;
constexpr u32 kMgrC210PtrAddr = 0x1047c210u;
constexpr u32 kSceneWorkPtrAddr = 0x1047c244u;
constexpr u32 kRateTablePtrAddr = 0x1047c258u;
constexpr u32 kMgrC350PtrAddr = 0x1047c350u;
constexpr u32 kWorkerMgrPtrAddr = 0x1047c370u;
constexpr u32 kMgrC6e0PtrAddr = 0x1047c6e0u;
constexpr u32 kResListMgrPtrAddr = 0x1047ec78u;

constexpr u32 kLazyCamRttiFlagAddr = 0x10490b68u;
constexpr u32 kLazyCamRttiNameAddr = 0x10490b6cu;

constexpr u32 kCoreSlotMapAddr = 0x1054aba0u;
constexpr u32 kJob0Addr = 0x1055330cu;
constexpr u32 kJob1Addr = 0x10553318u;
constexpr u32 kJob2Addr = 0x10553324u;
constexpr u32 kJob3Addr = 0x10553330u;
constexpr u32 kOverridePosXAddr = 0x1055333cu;
constexpr u32 kOverridePosZAddr = 0x10553344u;
constexpr u32 kJobArrayAddr = 0x10553348u;
constexpr u32 kJob0InitFlagAddr = 0x10553820u;
constexpr u32 kJob1InitFlagAddr = 0x10553824u;
constexpr u32 kJobArrayInitFlagAddr = 0x10553828u;
constexpr u32 kJob2InitFlagAddr = 0x1055382cu;
constexpr u32 kJob3InitFlagAddr = 0x10553830u;

constexpr u32 kJob0TagAddr = 0x102c0e65u;
constexpr u32 kJob1TagAddr = 0x102c0e66u;
constexpr u32 kJob2TagAddr = 0x102c0e68u;
constexpr u32 kJob3TagAddr = 0x102c0e69u;
constexpr u32 kCamRttiStrAddr = 0x102c1054u;
constexpr u32 kJob0VtblAddr = 0x102c1424u;
constexpr u32 kJob1VtblAddr = 0x102c143cu;
constexpr u32 kJob2VtblAddr = 0x102c146cu;
constexpr u32 kJob3VtblAddr = 0x102c1484u;
constexpr u32 kJobDenomF32Addr = 0x102c2430u;
constexpr u32 kJobIntBiasF64Addr = 0x102c2438u;
constexpr u32 kJobGroupANameAddr = 0x102c2440u;
constexpr u32 kJobGroupBNameAddr = 0x102c2454u;
constexpr u32 kJobGroupCNameAddr = 0x102c2468u;

constexpr u32 kFnCalcCamPos = 0x030bedb8u;
constexpr u32 kFnCamCtxCtor = 0x030c174cu;
constexpr u32 kFnCamCtxDtor = 0x030c18dcu;
constexpr u32 kFnPushJobQueue = 0x030cb7dcu;
constexpr u32 kFnPushJobQueueSync = 0x030cb8f0u;
constexpr u32 kFnWaitJobQueueStart = 0x030cb940u;
constexpr u32 kFnWaitJobQueueEnd = 0x030cbb84u;
constexpr u32 kFnJobQueueEnqueue = 0x030df7e8u;
constexpr u32 kFnJobQueueClear = 0x030df838u;
constexpr u32 kFnGetFocusNode = 0x03191b70u;
constexpr u32 kFnPostUpdateA = 0x031fd370u;
constexpr u32 kFnPostUpdateB = 0x031fd394u;
constexpr u32 kFnUpdateAudioRate = 0x03409478u;
constexpr u32 kFnCheckUpdateAllowed = 0x03414668u;
constexpr u32 kFnUpdateSceneTick = 0x03415af8u;
constexpr u32 kFnPostFlagTick = 0x03415c6cu;
constexpr u32 kFnFlushFlagTick = 0x0340f03cu;
constexpr u32 kFnJobArrayElemCtor = 0x0341acc4u;
constexpr u32 kFnFallbackTick = 0x0367920cu;
constexpr u32 kFnGfxMgrSetCamPos = 0x036f3768u;
constexpr u32 kFnPrepareSceneA = 0x03783f74u;
constexpr u32 kFnQuerySceneState = 0x0378f190u;
constexpr u32 kFnFinalizeScene = 0x03790804u;
constexpr u32 kFnSubmitSceneJobs = 0x03790990u;
constexpr u32 kFnPrepareSceneB = 0x0383b398u;
constexpr u32 kFnOSGetCoreId = 0x04005070u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnRecordAtexit = 0x0420ce6cu;
constexpr u32 kFnOSBlockMove = 0x0434bff8u;

constexpr s32 kMaxStrScanLen = 0x80000;
constexpr u32 kJobElemStride = 0x14u;
constexpr u32 kJobElemCount = 10u;

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u32 toGuestAddr(const u8* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    botw::be<u32> raw{};
    std::memcpy(&raw, botw::guest_to_host<const void>(addr), sizeof(raw));
    return static_cast<u32>(raw);
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline f64 readGuestF64(u32 addr) {
    botw::be<u64> raw{};
    std::memcpy(&raw, botw::guest_to_host<const void>(addr), sizeof(raw));
    return std::bit_cast<f64>(static_cast<u64>(raw));
}

inline u8* readGuestPtr(u32 addr) {
    const u32 raw = readGuestU32(addr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline void writeGuestU32(u32 addr, u32 val) {
    botw::be<u32> raw(val);
    std::memcpy(botw::guest_to_host<void>(addr), &raw, sizeof(raw));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> raw{};
    std::memcpy(&raw, ptr, sizeof(raw));
    return static_cast<u32>(raw);
}

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    const u32 raw = readU32(ptr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) {
    botw::be<u16> raw(val);
    std::memcpy(ptr, &raw, sizeof(raw));
}

inline void writeU32(u8* ptr, u32 val) {
    botw::be<u32> raw(val);
    std::memcpy(ptr, &raw, sizeof(raw));
}

inline u16 floatBitsToHalf(u32 bits) {
    const u32 exp = bits & 0x7f800000u;
    u32 half = (bits >> 16) & 0x8000u;
    if (exp == 0x7f800000u) {
        const u32 mant = bits & 0x007fffffu;
        half |= 0x7c00u;
        if (mant != 0u) {
            half |= (mant > 0x003fffffu) ? 0x03ffu : 0x01ffu;
        }
        return static_cast<u16>(half);
    }
    const s32 halfExp = static_cast<s32>(exp >> 23) - 112;
    if (halfExp >= 31) {
        half |= 0x7c00u;
    } else if (halfExp > 0) {
        half |= (static_cast<u32>(halfExp) << 10) & 0x7c00u;
        half |= (bits >> 13) & 0x03ffu;
    }
    return static_cast<u16>(half);
}

inline s32 measureGuestCStr(const u8* str, u8 nul) {
    s32 len = 0;
    while (*str != nul) {
        ++len;
        ++str;
        if (len > kMaxStrScanLen) {
            return 0;
        }
    }
    return len;
}

inline void callSafeStringVtbl(u8* strObj) {
    const u8* vtbl = readPtr(offsetGuestPtr(strObj, 0x04u));
    botw::abi::call<void>(readU32(offsetGuestPtr(vtbl, 0x1cu)), strObj);
}

inline void appendGuestLiteral(u8* outMsg, u32 strAddr) {
    if (outMsg == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 8>> litStr{};
    writeU32(offsetGuestPtr(litStr.ptr()->data(), 0x00u), strAddr);
    writeU32(offsetGuestPtr(litStr.ptr()->data(), 0x04u), kSafeStringVtblAddr);

    u8* dstBuf = readPtr(outMsg);
    callSafeStringVtbl(outMsg);

    const u8 nul = readGuestU8(kNullCharAddr);
    const s32 rawLen = measureGuestCStr(readPtr(outMsg), nul);
    const s32 appendOff = rawLen < 0 ? 0 : rawLen;

    callSafeStringVtbl(litStr.ptr()->data());
    s32 litLen = measureGuestCStr(readPtr(litStr.ptr()->data()), nul);

    const s32 remaining =
        static_cast<s32>(readU32(offsetGuestPtr(outMsg, 0x08u)) - static_cast<u32>(appendOff));
    if (litLen >= remaining) {
        litLen = static_cast<s32>(static_cast<u32>(remaining) - 1u);
    }
    if (litLen > 0) {
        callSafeStringVtbl(litStr.ptr()->data());
        botw::abi::call<void>(kFnOSBlockMove, offsetGuestPtr(dstBuf, static_cast<u32>(appendOff)),
                              readPtr(litStr.ptr()->data()), static_cast<u32>(litLen), 0u);
        const s32 newEnd = appendOff + litLen;
        if (newEnd > rawLen) {
            writeU8(offsetGuestPtr(dstBuf, static_cast<u32>(newEnd)), nul);
        }
    }
}

inline void resolveCameraResource(u8*& outObj48, u8*& outPtr4c) {
    u8* listMgr = readGuestPtr(kResListMgrPtrAddr);
    const u32 count = readU32(offsetGuestPtr(listMgr, 0x20u));
    u8* slot = readPtr(offsetGuestPtr(listMgr, 0x24u));
    if (count > 1u) {
        slot = offsetGuestPtr(slot, 0x04u);
    }
    u8* obj = readPtr(slot);
    if (readGuestU32(kLazyCamRttiFlagAddr) == 0u) {
        writeGuestU32(kLazyCamRttiFlagAddr, 1u);
        writeGuestU32(kLazyCamRttiNameAddr, kCamRttiStrAddr);
    }
    if (obj != nullptr) {
        u8* rtti = readPtr(offsetGuestPtr(obj, 0x0cu));
        if (botw::abi::call<u32>(readU32(offsetGuestPtr(rtti, 0x14u)), obj,
                                 guestPtr(kLazyCamRttiNameAddr)) == 0u) {
            obj = nullptr;
        }
    }
    if (obj == nullptr) {
        outObj48 = nullptr;
        outPtr4c = nullptr;
        return;
    }
    outObj48 = readPtr(offsetGuestPtr(obj, 0x48u));
    outPtr4c = readPtr(offsetGuestPtr(obj, 0x4cu));
}

inline u32 calcElapsedTicks(u32 now, u32 start) {
    if (now >= start) {
        return now - start;
    }
    return (~start) + now;
}

#endif

} // namespace detail_03419270

void dispatchSceneUpdateJobs_03415cd0() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03419270;

    if (readGuestU32(kUpdateDisabledFlagAddr) != 0u ||
        botw::abi::call<u32>(kFnCheckUpdateAllowed) == 0u) {
        return;
    }

    u8* mgrC210 = readGuestPtr(kMgrC210PtrAddr);
    if (mgrC210 != nullptr) {
        botw::abi::call<void>(kFnPrepareSceneA, mgrC210);
    }

    u8* mgrC6e0 = readGuestPtr(kMgrC6e0PtrAddr);
    if (mgrC6e0 != nullptr) {
        botw::abi::call<void>(kFnPrepareSceneB, mgrC6e0);
    }

    u8* mgrC350 = readGuestPtr(kMgrC350PtrAddr);
    botw::abi::call<void>(readU32(offsetGuestPtr(readPtr(mgrC350), 0x54u)), mgrC350);

    if (readGuestU32(kJob0InitFlagAddr) == 0u) {
        writeGuestU32(kJob0InitFlagAddr, 1u);
        writeGuestU32(kJob0Addr + 0x00u, kJob0TagAddr);
        writeGuestU32(kJob0Addr + 0x04u, kSafeStringVtblAddr);
        writeGuestU32(kJob0Addr + 0x08u, kJob0VtblAddr);
        botw::abi::call<void>(kFnRecordAtexit, guestPtr(kAtexitJob0Addr));
    }
    if (readGuestU32(kJob1InitFlagAddr) == 0u) {
        writeGuestU32(kJob1InitFlagAddr, 1u);
        writeGuestU32(kJob1Addr + 0x00u, kJob1TagAddr);
        writeGuestU32(kJob1Addr + 0x04u, kSafeStringVtblAddr);
        writeGuestU32(kJob1Addr + 0x08u, kJob1VtblAddr);
        botw::abi::call<void>(kFnRecordAtexit, guestPtr(kAtexitJob1Addr));
    }
    if (readGuestU32(kJobArrayInitFlagAddr) == 0u) {
        writeGuestU32(kJobArrayInitFlagAddr, 1u);
        botw::abi::call<void>(kFnConstructArray, guestPtr(kJobArrayAddr), kJobElemCount,
                              kJobElemStride, kFnJobArrayElemCtor);
        botw::abi::call<void>(kFnRecordAtexit, guestPtr(kAtexitJobArrayAddr));
    }
    if (readGuestU32(kJob2InitFlagAddr) == 0u) {
        writeGuestU32(kJob2InitFlagAddr, 1u);
        writeGuestU32(kJob2Addr + 0x00u, kJob2TagAddr);
        writeGuestU32(kJob2Addr + 0x04u, kSafeStringVtblAddr);
        writeGuestU32(kJob2Addr + 0x08u, kJob2VtblAddr);
        botw::abi::call<void>(kFnRecordAtexit, guestPtr(kAtexitJob2Addr));
    }

    u8* queueOwner = readGuestPtr(kJobQueueOwnerPtrAddr);
    u8* queueA = offsetGuestPtr(queueOwner, 0x14u);
    u8* queueB = offsetGuestPtr(queueOwner, 0x11cu);
    u8* queueC = offsetGuestPtr(queueOwner, 0x1a0u);
    botw::abi::call<void>(kFnJobQueueClear, queueA);
    botw::abi::call<void>(kFnJobQueueClear, queueB);
    botw::abi::call<void>(kFnJobQueueClear, queueC);
    botw::abi::call<void>(kFnJobQueueEnqueue, queueA, guestPtr(kJob1Addr));
    botw::abi::call<void>(kFnJobQueueEnqueue, queueA, guestPtr(kJob0Addr));
    botw::abi::call<void>(kFnJobQueueEnqueue, queueA, guestPtr(kJob2Addr));

    const f32 denom = readGuestF32(kJobDenomF32Addr);
    const f64 intBias = readGuestF64(kJobIntBiasF64Addr);
    for (u32 i = 0u; i < kJobElemCount; ++i) {
        const u64 loBits = (uint64_t{0x43300000u} << 32) | (i ^ 0x80000000u);
        const u64 hiBits = (uint64_t{0x43300000u} << 32) | ((i + 1u) ^ 0x80000000u);
        const f32 startFrac = static_cast<f32>(std::bit_cast<f64>(loBits) - intBias) / denom;
        const f32 endFrac = static_cast<f32>(std::bit_cast<f64>(hiBits) - intBias) / denom;
        u8* elem = guestPtr(kJobArrayAddr + i * kJobElemStride);
        writeU32(offsetGuestPtr(elem, 0x0cu), std::bit_cast<u32>(startFrac));
        writeU32(offsetGuestPtr(elem, 0x10u), std::bit_cast<u32>(endFrac));
        botw::abi::call<void>(kFnJobQueueEnqueue, queueB, elem);
    }

    botw::abi::call<void>(kFnSubmitSceneJobs, readGuestPtr(kSceneWorkPtrAddr), queueC, 4u, 0u, 1u,
                          1u);

    u8* workerMgr = readGuestPtr(kWorkerMgrPtrAddr);
    botw::GuestLocal<botw::be<u32>> coresA(7u);
    botw::GuestLocal<botw::be<u32>> syncA(1u);
    botw::GuestLocal<botw::be<u32>> pushA(0u);
    botw::abi::call<void>(kFnPushJobQueue, workerMgr, guestPtr(kJobGroupANameAddr), queueA,
                          coresA.ptr(), syncA.ptr(), pushA.ptr(), 0u, 2u);

    botw::GuestLocal<botw::be<u32>> coresB(7u);
    botw::GuestLocal<botw::be<u32>> syncB(1u);
    botw::GuestLocal<botw::be<u32>> pushB(0u);
    botw::abi::call<void>(kFnPushJobQueue, workerMgr, guestPtr(kJobGroupBNameAddr), queueB,
                          coresB.ptr(), syncB.ptr(), pushB.ptr());

    botw::GuestLocal<botw::be<u32>> coresC(7u);
    botw::GuestLocal<botw::be<u32>> syncC(1u);
    botw::GuestLocal<botw::be<u32>> pushC(0u);
    botw::abi::call<void>(kFnPushJobQueue, workerMgr, guestPtr(kJobGroupCNameAddr), queueC,
                          coresC.ptr(), syncC.ptr(), pushC.ptr(), 1u, 2u);

    botw::abi::call<void>(kFnWaitJobQueueStart, workerMgr);
    botw::abi::call<void>(kFnUpdateSceneTick);
    botw::abi::call<void>(kFnWaitJobQueueEnd, workerMgr);
    botw::abi::call<void>(kFnFinalizeScene, readGuestPtr(kSceneWorkPtrAddr));

    if (readGuestU32(kUpdateDisabledFlagAddr) == 0u &&
        botw::abi::call<u32>(kFnCheckUpdateAllowed) != 0u) {
        writeU8(offsetGuestPtr(readGuestPtr(kSceneWorkPtrAddr), 0x112u), 1u);
    }

    u8* queueD = offsetGuestPtr(readGuestPtr(kJobQueueOwnerPtrAddr), 0x14u);
    if (readGuestU32(kJob3InitFlagAddr) == 0u) {
        writeGuestU32(kJob3InitFlagAddr, 1u);
        writeGuestU32(kJob3Addr + 0x00u, kJob3TagAddr);
        writeGuestU32(kJob3Addr + 0x04u, kSafeStringVtblAddr);
        writeGuestU32(kJob3Addr + 0x08u, kJob3VtblAddr);
        botw::abi::call<void>(kFnRecordAtexit, guestPtr(kAtexitJob3Addr));
    }
    botw::abi::call<void>(kFnJobQueueClear, queueD);
    botw::abi::call<void>(kFnJobQueueEnqueue, queueD, guestPtr(kJob3Addr));

    botw::GuestLocal<botw::be<u32>> syncFlagD(2u);
    botw::GuestLocal<botw::be<u32>> modeFlagD(1u);
    botw::GuestLocal<botw::be<u32>> zeroFlagD(0u);
    botw::abi::call<void>(kFnPushJobQueueSync, readGuestPtr(kWorkerMgrPtrAddr), queueD,
                          syncFlagD.ptr(), modeFlagD.ptr(), zeroFlagD.ptr());
    botw::abi::call<void>(kFnWaitJobQueueStart, readGuestPtr(kWorkerMgrPtrAddr));

    u8* mgrD3ac = readGuestPtr(kMgrD3acPtrAddr);
    if (readU8(offsetGuestPtr(mgrD3ac, 0x174acu)) == 0u) {
        u8* handler = readPtr(offsetGuestPtr(mgrD3ac, 0x174a0u));
        if (handler != nullptr) {
            botw::abi::call<void>(readU32(offsetGuestPtr(readPtr(handler), 0x94u)), handler);
        }
    }
    botw::abi::call<void>(kFnWaitJobQueueEnd, readGuestPtr(kWorkerMgrPtrAddr));

    u8* mgrAff0 = readGuestPtr(kMgrAff0PtrAddr);
    const bool useFocus = (mgrAff0 == nullptr || readU32(offsetGuestPtr(mgrAff0, 0x1cu)) == 0u);
    if ((readU32(offsetGuestPtr(readGuestPtr(kGraphicsMgrPtrAddr), 0x944u)) & 2u) != 0u) {
        botw::GuestLocal<std::array<u8, 184>> camCtx{};
        botw::abi::call<void>(kFnCamCtxCtor, camCtx.ptr()->data());
        const u8 camMode = readU8(offsetGuestPtr(readGuestPtr(kSystemMgrPtrAddr), 0xc1au));

        bool hasCamSource = true;
        u8* targetObj = nullptr;
        u8* targetPtr = nullptr;
        if (camMode <= 1u || camMode == 5u) {
            u8* focusNode = botw::abi::call<u8*>(kFnGetFocusNode, readGuestPtr(kFocusMgrPtrAddr));
            if (useFocus && focusNode != nullptr) {
                targetObj = focusNode;
                targetPtr = camCtx.ptr()->data();
            } else {
                resolveCameraResource(targetObj, targetPtr);
            }
        } else if (camMode <= 7u) {
            resolveCameraResource(targetObj, targetPtr);
        } else {
            hasCamSource = false;
        }

        if (hasCamSource && targetObj != nullptr && targetPtr != nullptr &&
            (readGuestU8(kOverrideCamFlagAddr) != 0u || !useFocus)) {
            u8* sysOverride = readPtr(offsetGuestPtr(readGuestPtr(kSystemMgrPtrAddr), 0xaecu));
            u8* matSrc = sysOverride != nullptr ? sysOverride : targetObj;
            botw::GuestLocal<std::array<u8, 12>> outPos{};
            botw::abi::call<void>(kFnCalcCamPos, matSrc, outPos.ptr()->data());
            if (readGuestU8(kOverridePosFlagAddr) != 0u) {
                writeU32(offsetGuestPtr(outPos.ptr()->data(), 0x00u),
                         readGuestU32(kOverridePosXAddr));
                writeU32(offsetGuestPtr(outPos.ptr()->data(), 0x08u),
                         readGuestU32(kOverridePosZAddr));
            }
            botw::abi::call<void>(kFnGfxMgrSetCamPos, readGuestPtr(kGraphicsMgrPtrAddr), 0u,
                                  outPos.ptr()->data(), 0u);
        }
        botw::abi::call<void>(kFnCamCtxDtor, camCtx.ptr()->data(), 2u);
    }

    if (botw::abi::call<u32>(kFnQuerySceneState, readGuestPtr(kSceneWorkPtrAddr), 0u) == 0u) {
        botw::abi::call<void>(kFnFallbackTick, readGuestPtr(kMgrBe88PtrAddr));
    }

    if (readGuestPtr(kSystemMgrPtrAddr) != nullptr) {
        u8* rateTbl = readGuestPtr(kRateTablePtrAddr);
        const u32 coreId = botw::abi::call<u32>(kFnOSGetCoreId);
        const u32 slotIdx = readGuestU32(kCoreSlotMapAddr + coreId * 4u);
        u8* slotPtr = offsetGuestPtr(rateTbl, 0xc0u);
        if (slotIdx < 3u) {
            slotPtr = offsetGuestPtr(slotPtr, slotIdx * 4u);
        }
        const f32 rate = readF32(readPtr(slotPtr));
        botw::abi::call<void>(kFnUpdateAudioRate, readGuestPtr(kSystemMgrPtrAddr), rate);
    }

    u8* mgrCa64 = readGuestPtr(kMgrCa64PtrAddr);
    if (mgrCa64 != nullptr && ((readU32(offsetGuestPtr(mgrCa64, 0x18u)) >> 20) & 1u) == 0u) {
        botw::abi::call<void>(kFnFlushFlagTick);
    }

    botw::abi::call<void>(kFnPostUpdateA, readGuestPtr(kJobQueueOwnerPtrAddr));
    botw::abi::call<void>(kFnPostUpdateB, readGuestPtr(kJobQueueOwnerPtrAddr));
    writeGuestU8(kSceneReadyFlagAddr, 1u);

    mgrCa64 = readGuestPtr(kMgrCa64PtrAddr);
    if (mgrCa64 != nullptr && ((readU32(offsetGuestPtr(mgrCa64, 0x18u)) >> 17) & 1u) == 0u) {
        botw::abi::call<void>(kFnPostFlagTick);
    }
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03415cd0, &ksys::dispatchSceneUpdateJobs_03415cd0);
