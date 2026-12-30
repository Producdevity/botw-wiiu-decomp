// Dual-mode Wii U / native layout. Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02ddb044_part2 {

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kFixedStr68BaseVtableAddr = 0x101ec9f8u;
constexpr u32 kFixedStr68VtableAddr = 0x101eca28u;
constexpr u32 kFixedStr256VtableAddr = 0x101ecaf8u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptySafeStringPtrAddr = 0x10549fecu;
constexpr u32 kSafeStringMaxCompareLen = 0x80001u;
constexpr s32 kSafeStringMaxScanLen = 0x80000;

constexpr u32 kZeroFloatAddr = 0x101ec8b0u;
constexpr u32 kHalfFloatAddr = 0x101ecfc0u;
constexpr u32 kThreeFloatAddr = 0x101ecfc4u;
constexpr u32 kHundredFloatAddr = 0x101ecfc8u;
constexpr u32 kThreeSixtyFloatAddr = 0x101ecfccu;

constexpr u32 kStaticTableInitGuardAddr = 0x10490e74u;
constexpr u32 kStaticTablePtrAddr = 0x104914bcu;
constexpr u32 kStaticTableDataAddr = 0x104913d8u;
constexpr u32 kStaticNameInitGuardAddr = 0x10490e78u;
constexpr u32 kStaticNameBufAddr = 0x104914c0u;
constexpr u32 kStaticNameCharsAddr = 0x104914ccu;
constexpr u32 kStaticNameAtExitSlotAddr = 0x1046409cu;
constexpr u32 kDefaultNameLiteralAddr = 0x101eced8u;

constexpr u32 kRttiGuardPlayAddr = 0x1049153cu;
constexpr u32 kRttiDescPlayAddr = 0x10491538u;
constexpr u32 kRttiTypePlayAddr = 0x101ecba8u;

constexpr u32 kRttiGuardPlayerAddr = 0x10485cd8u;
constexpr u32 kRttiDescPlayerAddr = 0x10485cdcu;
constexpr u32 kRttiTypePlayerAddr = 0x101ecb30u;

constexpr u32 kRttiGuardWorldAddr = 0x10490e70u;
constexpr u32 kRttiDescWorldAddr = 0x104913d0u;
constexpr u32 kRttiTypeWorldAddr = 0x101ec9d8u;

constexpr u32 kGlobalEffectMgrAddr = 0x104698f8u;
constexpr u32 kCameraMgrAddr = 0x1046d3acu;
constexpr u32 kEventFlagMgrAddr = 0x1046f428u;
constexpr u32 kEndResetObjAddr = 0x104637c0u;
constexpr u32 kSceneFlagObjAddr = 0x1047bf14u;
constexpr u32 kUiFlagMgrAddr = 0x1047c210u;
constexpr u32 kTimeMgrAddr = 0x1047c258u;
constexpr u32 kWorldStateMgrAddr = 0x1047c318u;
constexpr u32 kSoundTargetMgrAddr = 0x1047c390u;
constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;

constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnOSGetCoreId = 0x04005070u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;
constexpr u32 kFnInitStringTable = 0x030ac648u;
constexpr u32 kFnGlobalLockAcquire = 0x030ac724u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnMutexLock = 0x030bb668u;
constexpr u32 kFnMutexUnlock = 0x030bb69cu;
constexpr u32 kFnNotifyWorldState = 0x030fd660u;

constexpr u32 kFnCheckEndReset = 0x02a32e00u;
constexpr u32 kFnTriggerEndReset = 0x02a33f04u;
constexpr u32 kFnMarkSceneFlag = 0x02c3455cu;
constexpr u32 kFnBeginPlaySubA = 0x02dcd124u;
constexpr u32 kFnBeginPlaySubB = 0x02dcd158u;
constexpr u32 kFnStepPreUpdate = 0x02dcd430u;
constexpr u32 kFnUpdatePlayFlags = 0x02dcd6e0u;
constexpr u32 kFnNotifyPlayStart = 0x02dcd9a4u;
constexpr u32 kFnNotifyPlayEnd = 0x02dcdbecu;
constexpr u32 kFnCheckPlaySubA = 0x02dcdd60u;
constexpr u32 kFnCheckPlayFinish = 0x02dcde60u;
constexpr u32 kFnCheckPlayFlag400 = 0x02dcde84u;
constexpr u32 kFnCheckPlaySkip = 0x02dcdea8u;
constexpr u32 kFnCheckPlaySubB = 0x02dcdf34u;
constexpr u32 kFnSetupWorldCamera = 0x02dce91cu;
constexpr u32 kFnSetOverlayModeFlag = 0x02dd02ecu;
constexpr u32 kFnStepState1 = 0x02dd0498u;
constexpr u32 kFnStepState2 = 0x02dd3f6cu;
constexpr u32 kFnUpdatePlayTimer = 0x02dd46c4u;
constexpr u32 kFnUpdatePlayTick = 0x02dd4718u;
constexpr u32 kFnStepState4 = 0x02dd75d8u;
constexpr u32 kFnStepState5 = 0x02dd7af0u;
constexpr u32 kFnDestroySafeString = 0x02ddbb38u;
constexpr u32 kFnTestBitFlag = 0x02ddbb4cu;
constexpr u32 kFnConstructSafeString = 0x02ddbb98u;
constexpr u32 kFnSafeStringIncludes = 0x02ddbbe8u;
constexpr u32 kFnSafeStringEquals = 0x02ddbda4u;
constexpr u32 kFnCopyStringBounded = 0x02ddbe8cu;
constexpr u32 kFnLockGuardCtor = 0x02ddbf98u;
constexpr u32 kFnLockGuardDtor = 0x02ddbffcu;
constexpr u32 kFnGetWorldRadiusScale = 0x02ddc058u;
constexpr u32 kFnCopyVec3 = 0x02ddc064u;
constexpr u32 kFnSetWorldFlagBit = 0x02ddc080u;
constexpr u32 kFnSetActionFlagBit = 0x02ddc098u;
constexpr u32 kFnDerefParamF32 = 0x02ddc478u;
constexpr u32 kFnDerefParamVec3 = 0x02ddc480u;
constexpr u32 kFnDerefParamStr = 0x02ddc488u;
constexpr u32 kFnSetWorldEnvParams = 0x02ddc674u;
constexpr u32 kFnApplyWorldVecParam = 0x02ddc6d4u;
constexpr u32 kFnResetWorldParam = 0x02ddc730u;
constexpr u32 kFnCheckWorldActor = 0x02ddc754u;
constexpr u32 kFnReturnSelfA = 0x02ddcadcu;
constexpr u32 kFnReturnSelfB = 0x02ddcae0u;
constexpr u32 kFnSetupEffectPos = 0x02e1ae5cu;
constexpr u32 kFnApplyEffectPos = 0x02ea24e0u;
constexpr u32 kFnBuildWorldEnv = 0x031b4298u;
constexpr u32 kFnGetSubParamFlag = 0x031b8384u;
constexpr u32 kFnGetSubOverridePos = 0x031b83c4u;
constexpr u32 kFnGetSubFilterList = 0x031b83e4u;
constexpr u32 kFnBeginActorDemo = 0x031d45d8u;
constexpr u32 kFnIsActorDemoDone = 0x031d465cu;
constexpr u32 kFnCheckDemoReady = 0x031d67e0u;
constexpr u32 kFnNotifyDemoSkip = 0x031d67e8u;
constexpr u32 kFnOnFrame30 = 0x031d9230u;
constexpr u32 kFnGetDemoStep = 0x031dee24u;
constexpr u32 kFnSetCameraName = 0x031e28e0u;
constexpr u32 kFnWakeLinkedActor = 0x031f85b4u;
constexpr u32 kFnNotifyEventStep = 0x0340afb8u;
constexpr u32 kFnSetTerrainFlag = 0x03417cc4u;
constexpr u32 kFnGetTerrainObj = 0x0341d98cu;
constexpr u32 kFnStartSoundSeq = 0x03573d70u;
constexpr u32 kFnPlaySoundSeq = 0x0357483cu;
constexpr u32 kFnIsSoundSeqReady = 0x03574fb0u;
constexpr u32 kFnStopSoundSeq = 0x0357505cu;
constexpr u32 kFnCalcSeqProgress = 0x03598118u;
constexpr u32 kFnGetGlobalByteAddr = 0x035c1eb4u;
constexpr u32 kFnCheckTerrainActive = 0x036af6b0u;
constexpr u32 kFnGetForestVisMgr = 0x036f3c04u;
constexpr u32 kFnSetForestVisArea = 0x036fefdcu;
constexpr u32 kFnResolveDemoActor = 0x0378de50u;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* guestAdd(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) {
    botw::be<s32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<s32>(val);
}

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU16(u8* ptr, u16 value) {
    const botw::be<u16> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 value) {
    const botw::be<u32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeS32(u8* ptr, s32 value) {
    const botw::be<s32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline void writePtr(u8* ptr, u8* value) { writeU32(ptr, botw::host_to_guest(value)); }

inline f32 fmadds(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(b), static_cast<f64>(c)));
}

inline f32 fnmsubs(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(b), -static_cast<f64>(c)));
}

inline void atomicOrU32(u8* ptr, u32 mask) {
    const botw::be<u32> encoded(mask);
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(ptr))
        .fetch_or(encoded.raw_be(), std::memory_order_acq_rel);
}

inline void callAssureTerm(u8* safeStr) {
    u8* vtbl = readPtr(safeStr + 0x04u);
    botw::abi::call<void>(readU32(vtbl + 0x1cu), safeStr);
}

inline u8 readGuestByteExact(u32 addr) {
    const std::uintptr_t hostAddr =
        addr == 0u ? std::uintptr_t{0}
                   : reinterpret_cast<std::uintptr_t>(botw::guest_to_host<const u8>(addr));
    return *reinterpret_cast<const volatile u8*>(hostAddr);
}

inline bool startsWithGuestString(const u8* str, u32 patternAddr, u8 nul) {
    const u8* pattern = guestPtr(patternAddr);
    u32 idx = 0u;
    while (pattern[idx] != nul) {
        if (str[idx] != pattern[idx]) {
            return false;
        }
        ++idx;
    }
    return true;
}

inline bool compareGuestStrings(u32 lhsAddr, u32 rhsAddr, u8 nul) {
    if (lhsAddr == rhsAddr) {
        return true;
    }
    for (u32 i = 0u; i < kSafeStringMaxCompareLen; ++i) {
        const u8 lhsCh = readGuestByteExact(lhsAddr + i);
        const u8 rhsCh = readGuestByteExact(rhsAddr + i);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nul) {
            return true;
        }
    }
    return false;
}

inline bool safeStringEqualsInline(u8* safeStr, u32 literalAddr, u8 nul) {
    botw::GuestLocal<std::array<u8, 8>> rhsStorage;
    u8* rhs = rhsStorage.ptr()->data();
    writeU32(rhs + 0x00u, literalAddr);
    writeU32(rhs + 0x04u, kSafeStringVtableAddr);

    callAssureTerm(safeStr);
    callAssureTerm(safeStr);
    const u32 lhsAddr = readU32(safeStr);
    callAssureTerm(rhs);

    if (lhsAddr == readU32(rhs)) {
        return true;
    }
    return compareGuestStrings(readU32(safeStr), readU32(rhs), nul);
}

inline s32 boundedStringLen(const u8* str, u8 nul) {
    if (str[0] == nul) {
        return 0;
    }
    s32 len = 0;
    while (true) {
        ++len;
        if (len > kSafeStringMaxScanLen) {
            return 0;
        }
        if (str[len] == nul) {
            return len;
        }
    }
}

inline u32 boundedStringLenOrLimit(const u8* str, u8 nul) {
    if (str[0] == nul) {
        return 0u;
    }
    u32 len = 0u;
    while (true) {
        ++len;
        if (static_cast<s32>(len) > kSafeStringMaxScanLen) {
            return len;
        }
        if (str[len] == nul) {
            return len;
        }
    }
}

inline bool safeStringIncludesStrObj(u8* hayStr, u8* needleStr, u8 nul) {
    callAssureTerm(hayStr);
    const s32 hayLen = boundedStringLen(readPtr(hayStr), nul);
    callAssureTerm(needleStr);
    const s32 needleLen = boundedStringLen(readPtr(needleStr), nul);

    const s32 maxIdx = hayLen - needleLen;
    if (maxIdx < 0) {
        return false;
    }

    const u32 defaultCheckFn = readU32(guestPtr(kSafeStringVtableAddr) + 0x1cu);
    botw::GuestLocal<std::array<u8, 8>> subStorage;
    u8* subStr = subStorage.ptr()->data();

    for (s32 idx = 0; idx <= maxIdx; ++idx) {
        writeU32(subStr + 0x00u, readU32(hayStr) + static_cast<u32>(idx));
        writeU32(subStr + 0x04u, kSafeStringVtableAddr);
        botw::abi::call<void>(defaultCheckFn, subStr);
        callAssureTerm(subStr);
        const u32 subPtr = readU32(subStr);
        callAssureTerm(needleStr);
        const u32 needlePtr = readU32(needleStr);

        if (subPtr == needlePtr || needleLen <= 0) {
            return true;
        }

        u32 pSub = readU32(subStr);
        u32 pNeedle = readU32(needleStr);
        bool matched = true;
        s32 rem = needleLen;
        while (true) {
            const u8 cSub = readGuestByteExact(pSub);
            const u8 cNeedle = readGuestByteExact(pNeedle);
            if (cSub != cNeedle) {
                matched = false;
                break;
            }
            if (cSub == nul) {
                break;
            }
            --rem;
            if (rem == 0) {
                break;
            }
            ++pSub;
            ++pNeedle;
        }
        if (matched) {
            return true;
        }
    }
    return false;
}

inline void copyToBufferedSafeString(u8* dst, u8* src, u8 nul) {
    u8* dstChars = readPtr(dst + 0x00u);
    callAssureTerm(src);
    u8* srcChars = readPtr(src + 0x00u);
    if (dstChars == srcChars) {
        return;
    }
    callAssureTerm(src);
    srcChars = readPtr(src + 0x00u);
    s32 copyLen = boundedStringLen(srcChars, nul);
    const s32 bufferSize = readS32(dst + 0x08u);
    if (copyLen >= bufferSize) {
        copyLen = bufferSize - 1;
    }
    botw::abi::call<void>(kFnOSBlockMove, dstChars, srcChars, static_cast<u32>(copyLen), 0u);
    writeU8(dstChars + copyLen, nul);
}

inline void updateStateName(u8* self, u32 state) {
    if (readGuestU32(kStaticTableInitGuardAddr) == 0u) {
        writeGuestU32(kStaticTableInitGuardAddr, 1u);
        writeGuestU32(kStaticTablePtrAddr, 0u);
    }

    u32 srcStrAddr = 0u;
    if (state < 8u) {
        if (readGuestU32(kStaticTablePtrAddr) == 0u) {
            u8* lockObj = botw::abi::call<u8*>(kFnGlobalLockAcquire);
            botw::abi::call<void>(kFnMutexLock, lockObj);
            const u8 nul = readGuestU8(kNullCharAddr);
            if (readGuestU32(kStaticTablePtrAddr) == 0u) {
                u8* staticNameBuf = guestPtr(kStaticNameBufAddr);
                if (readGuestU32(kStaticNameInitGuardAddr) == 0u) {
                    writeGuestU32(kStaticNameInitGuardAddr, 1u);
                    writePtr(staticNameBuf + 0x00u, guestPtr(kStaticNameCharsAddr));
                    writeU32(staticNameBuf + 0x04u, kBufferedSafeStringVtableAddr);
                    writeU32(staticNameBuf + 0x08u, 0x68u);
                    botw::abi::call<void>(kFnAssureTermination, staticNameBuf);
                    writeU32(staticNameBuf + 0x04u, kFixedStr68BaseVtableAddr);

                    botw::GuestLocal<std::array<u8, 8>> defaultNameStorage;
                    u8* defaultName = defaultNameStorage.ptr()->data();
                    writeU32(defaultName + 0x00u, kDefaultNameLiteralAddr);
                    writeU32(defaultName + 0x04u, kSafeStringVtableAddr);
                    copyToBufferedSafeString(staticNameBuf, defaultName, nul);
                    writeU32(staticNameBuf + 0x04u, kFixedStr68VtableAddr);
                    botw::abi::call<void>(kFnRegisterAtExit, guestPtr(kStaticNameAtExitSlotAddr));
                }
                callAssureTerm(staticNameBuf);
                if (boundedStringLenOrLimit(readPtr(staticNameBuf + 0x00u), nul) == 0x67u) {
                    callAssureTerm(staticNameBuf);
                    botw::abi::call<void>(kFnInitStringTable, guestPtr(kStaticTableDataAddr),
                                          readPtr(staticNameBuf + 0x00u), 8u);
                }
                writeGuestU32(kStaticTablePtrAddr, kStaticTableDataAddr);
            }
            botw::abi::call<void>(kFnMutexUnlock, lockObj);
        }
        srcStrAddr = readU32(guestAdd(readGuestPtr(kStaticTablePtrAddr), state * 4u));
    }

    botw::GuestLocal<std::array<u8, 8>> srcStorage;
    u8* src = srcStorage.ptr()->data();
    writeU32(src + 0x00u, srcStrAddr);
    writeU32(src + 0x04u, kSafeStringVtableAddr);

    u8* dstChars = readPtr(self + 0x5cu);
    botw::abi::call<void>(readU32(guestPtr(kSafeStringVtableAddr) + 0x1cu), src);
    u8* srcChars = readPtr(src + 0x00u);
    if (dstChars != srcChars) {
        callAssureTerm(src);
        const u8 nul = readGuestU8(kNullCharAddr);
        s32 copyLen = boundedStringLen(readPtr(src + 0x00u), nul);
        const s32 cap = readS32(self + 0x64u);
        if (copyLen >= cap) {
            copyLen = cap - 1;
        }
        botw::abi::call<void>(kFnOSBlockMove, dstChars, srcChars, static_cast<u32>(copyLen), 0u);
        writeU8(dstChars + copyLen, nul);
    }
}

inline bool isActorPlayType(u8* actor) {
    if (readGuestU32(kRttiGuardPlayAddr) == 0u) {
        writeGuestU32(kRttiGuardPlayAddr, 1u);
        writeGuestU32(kRttiDescPlayAddr, kRttiTypePlayAddr);
    }
    if (actor == nullptr) {
        return false;
    }
    const u32 fnAddr = readU32(readPtr(actor) + 0x14u);
    return botw::abi::call<u32>(fnAddr, actor, guestPtr(kRttiDescPlayAddr)) != 0u;
}

inline void writeGlobalGetterByte(u8 value) {
    if (botw::abi::call<u8*>(kFnGetGlobalByteAddr, 0u) != nullptr) {
        writeU8(botw::abi::call<u8*>(kFnGetGlobalByteAddr, 0u), value);
    }
}

} // namespace detail_02ddb044_part2
#endif

u32 updateActorStatePlaying_02dd4918(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ddb044_part2;

    u32 flags = readU32(self + 0x14u);
    u8* soundTarget = readPtr(readGuestPtr(kSoundTargetMgrAddr) + 0x4cu);

    if ((flags & 0x20u) == 0u) {
        if ((flags & 0x02u) != 0u) {
            botw::abi::call<void>(kFnSetOverlayModeFlag, self, 0u);
            flags = readU32(self + 0x14u);
        }
        writeU32(self + 0x14u, flags | 0x20u);
        botw::abi::call<void>(kFnMarkSceneFlag);
        botw::abi::call<void>(kFnBeginActorDemo, readPtr(self));

        const u8 nul = readGuestU8(kNullCharAddr);
        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed2d4u, nul)) {
            if (botw::abi::call<u32>(kFnCheckPlaySkip, self) == 0u) {
                botw::abi::call<void>(kFnCheckPlaySubA, self);
            }
            if (botw::abi::call<u32>(kFnCheckPlaySubB, self) != 0u) {
                botw::abi::call<void>(kFnBeginPlaySubB, self);
            }
        } else {
            u8* actor = readPtr(self);
            const u32 kind = readU32(actor + 0x18cu);
            if ((kind == 0u || kind == 1u) && (readU32(actor + 0x27cu) & 0x10000u) == 0u) {
                botw::abi::call<void>(kFnBeginPlaySubA, self);
            }
        }

        u8* actor = readPtr(self);
        if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed374u, nul)) {
            writeU32(actor + 0x27cu, readU32(actor + 0x27cu) | 0x10000000u);
            actor = readPtr(self);
        }

        if (readU32(actor + 0x18cu) != 3u) {
            const u32 mode = botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor);
            actor = readPtr(self);
            u8* sub = readPtr(actor + 0xe4u);
            const u32 isMode1 = (mode == 1u) ? 1u : 0u;
            const u32 subFlag = (mode == 1u && readU32(sub + 0x18u) != 1u) ? 1u : 0u;
            const u32 paramFlag = botw::abi::call<u32>(kFnGetSubParamFlag, guestAdd(sub, 0x0cu));
            botw::abi::call<void>(kFnStartSoundSeq, soundTarget, guestAdd(actor, 0x08u),
                                  guestAdd(actor, 0x54u), isMode1, subFlag, paramFlag, 0u);
            actor = readPtr(self);
        }

        if (isActorPlayType(actor)) {
            u8* terrainObj = botw::abi::call<u8*>(kFnGetTerrainObj, 0u);
            if (botw::abi::call<u32>(kFnCheckTerrainActive, terrainObj, 0u) != 0u) {
                botw::abi::call<void>(kFnSetTerrainFlag, 0u);
            }
            writeS32(self + 0x24u, -1);
        }

        botw::abi::call<void>(kFnWakeLinkedActor, readPtr(readPtr(readPtr(self) + 0xe4u) + 0xf8u));

        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed2e0u, nul)) {
            u8* worldMgr = readGuestPtr(kWorldStateMgrAddr);
            botw::abi::call<void>(kFnNotifyWorldState, readPtr(readPtr(worldMgr + 0x11cu) + 0x88u));
            atomicOrU32(readGuestPtr(kWorldStateMgrAddr) + 0x55cu, 1u);
        }

        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed2ecu, nul)) {
            botw::GuestLocal<std::array<u8, 16>> pairBuf;
            u8* strA = pairBuf.ptr()->data();
            u8* strB = strA + 0x08u;
            writeU32(strA + 0x00u, 0x101ed2d4u);
            writeU32(strA + 0x04u, kSafeStringVtableAddr);
            writeU32(strB + 0x00u, 0x101ed2d4u);
            writeU32(strB + 0x04u, kSafeStringVtableAddr);
            botw::abi::call<void>(kFnSetCameraName,
                                  readPtr(readGuestPtr(kCameraMgrAddr) + 0x175c4u), strA, strB);
        }

        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed2f8u, nul)) {
            botw::GuestLocal<std::array<u8, 16>> pairBuf;
            u8* strA = pairBuf.ptr()->data();
            u8* strB = strA + 0x08u;
            writeU32(strA + 0x00u, 0x101ed304u);
            writeU32(strA + 0x04u, kSafeStringVtableAddr);
            writeU32(strB + 0x00u, 0x101ed304u);
            writeU32(strB + 0x04u, kSafeStringVtableAddr);
            botw::abi::call<void>(kFnSetCameraName,
                                  readPtr(readGuestPtr(kCameraMgrAddr) + 0x175c4u), strA, strB);
        }

        writeU32(self + 0x40u, readGuestU32(kZeroFloatAddr));
        u8* camFlags = readGuestPtr(kCameraMgrAddr) + 0x175d0u;
        writeU32(camFlags, readU32(camFlags) & 0xffff7fffu);

        bool matchedSpecial = false;
        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed310u, nul)) {
            if (safeStringEqualsInline(guestAdd(readPtr(self), 0x54u), 0x101ed380u, nul)) {
                matchedSpecial = true;
            }
        }
        if (matchedSpecial) {
            u8* actorCur = readPtr(self);
            s32 actorCount = readS32(readPtr(actorCur + 0xe8u));
            for (u32 idx = 0u; static_cast<s32>(idx) < actorCount; ++idx) {
                u8* listPtr = readPtr(actorCur + 0xe8u);
                u8* elem = nullptr;
                if (idx < readU32(listPtr)) {
                    elem = readPtr(guestAdd(readPtr(listPtr + 0x08u), idx * 4u));
                }
                if (safeStringEqualsInline(guestAdd(elem, 0x14u), 0x101ed31cu, nul)) {
                    u8* listPtr2 = readPtr(readPtr(self) + 0xe8u);
                    u8* elem2 = nullptr;
                    if (idx < readU32(listPtr2)) {
                        elem2 = readPtr(guestAdd(readPtr(listPtr2 + 0x08u), idx * 4u));
                    }
                    u8* resolved = botw::abi::call<u8*>(kFnResolveDemoActor, elem2, 0u, 0u);
                    if (readGuestU32(kRttiGuardPlayerAddr) == 0u) {
                        writeGuestU32(kRttiGuardPlayerAddr, 1u);
                        writeGuestU32(kRttiDescPlayerAddr, kRttiTypePlayerAddr);
                    }
                    if (resolved != nullptr) {
                        const u32 fnAddr = readU32(readPtr(resolved + 0xe8u) + 0x0cu);
                        if (botw::abi::call<u32>(fnAddr, resolved, guestPtr(kRttiDescPlayerAddr)) ==
                            0u) {
                            resolved = nullptr;
                        }
                    }
                    botw::GuestLocal<std::array<u8, 12>> posBuf;
                    u8* pos = posBuf.ptr()->data();
                    writeU32(pos + 0x00u, readU32(guestAdd(resolved, 0x204u)));
                    writeU32(pos + 0x04u, readU32(guestAdd(resolved, 0x214u)));
                    writeU32(pos + 0x08u, readU32(guestAdd(resolved, 0x224u)));
                    botw::abi::call<void>(kFnSetupEffectPos, pos, 0u);
                    botw::abi::call<void>(kFnApplyEffectPos, readGuestPtr(kGlobalEffectMgrAddr),
                                          pos);
                    writeU8(readGuestPtr(kGlobalEffectMgrAddr) + 0x37eu, 1u);
                }
                actorCur = readPtr(self);
                actorCount = readS32(readPtr(actorCur + 0xe8u));
            }
        }

        u8* listPtr = readPtr(readPtr(self) + 0xe8u);
        u8* endResetObj = readGuestPtr(kEndResetObjAddr);
        if (listPtr != nullptr) {
            const u32 count = readU32(listPtr);
            u8* beginPtr = readPtr(listPtr + 0x08u);
            u8* endPtr = guestAdd(beginPtr, count * 4u);
            for (u8* it = beginPtr; it != endPtr; it = guestAdd(it, 4u)) {
                u8* elem = readPtr(it);
                if (elem != nullptr &&
                    safeStringEqualsInline(guestAdd(elem, 0x14u), 0x101ed31cu, nul)) {
                    if ((readU32(readPtr(self) + 0x278u) & 0x20000u) != 0u &&
                        endResetObj != nullptr &&
                        botw::abi::call<u32>(kFnCheckEndReset, endResetObj) != 0u) {
                        writeU8(endResetObj + 0x100u, 1u);
                        botw::abi::call<void>(kFnTriggerEndReset, endResetObj);
                    }
                    break;
                }
            }
        }
    }

    s32 frame = readS32(self + 0x1cu);
    if (frame < 0) {
        frame = 0;
    }
    if (frame == 0) {
        botw::abi::call<void>(kFnUpdatePlayTimer, self);
        frame = readS32(self + 0x1cu);
        if (frame < 0) {
            frame = 0;
        }
    }
    if (frame == 30) {
        botw::abi::call<void>(kFnOnFrame30, readPtr(readPtr(self) + 0xecu));
    }
    botw::abi::call<void>(kFnUpdatePlayTick, self);

    u8* actor = readPtr(self);
    u32 flag400 = 0u;
    if ((readU32(actor + 0x27cu) & 0x400u) != 0u) {
        const u32 res = botw::abi::call<u32>(kFnCheckPlayFlag400, self);
        actor = readPtr(self);
        if (res != 0u) {
            flag400 = 1u;
        }
    }
    const u32 mode = botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor);
    botw::abi::call<void>(kFnUpdatePlayFlags, self, flag400, mode == 0u ? 1u : 0u);

    if (readU32(self + 0x08u) == 3u && (readU32(self + 0x14u) & 0x08u) == 0u) {
        const u32 bits = readU32(readPtr(self) + 0x27cu);
        botw::abi::call<void>(kFnNotifyPlayStart, self, (bits & 0x8000u) != 0u ? 1u : 0u,
                              (bits & 0x10000000u) != 0u ? 1u : 0u);
        botw::abi::call<void>(kFnPlaySoundSeq, soundTarget);
        writeU32(self + 0x14u, readU32(self + 0x14u) | 0x08u);
    }

    actor = readPtr(self);
    if (isActorPlayType(actor)) {
        const f32 prog = botw::abi::call<f32>(kFnCalcSeqProgress, guestAdd(soundTarget, 0x4f8u));
        writeF32(actor + 0x518u, prog);
        writeU8(actor + 0x515u, 1u);
    }

    const bool demoDone = botw::abi::call<u32>(kFnIsActorDemoDone, readPtr(self)) != 0u;
    actor = readPtr(self);
    if (isActorPlayType(actor)) {
        u32 stepChanged = 0u;
        const u32 curStep = botw::abi::call<u32>(kFnGetDemoStep, actor);
        if (readU32(self + 0x24u) != curStep) {
            stepChanged = 1u;
            const u32 newStep = botw::abi::call<u32>(kFnGetDemoStep, actor);
            writeU32(self + 0x24u, newStep);
            u8* eventMgr = readGuestPtr(kEventFlagMgrAddr);
            if (eventMgr != nullptr) {
                writeU32(eventMgr + 0x160u, readU32(eventMgr + 0x160u) | 0x00800000u);
            }
            writeU32(readGuestPtr(kUiFlagMgrAddr) + 0x13600u, 2u);

            const u8 nul = readGuestU8(kNullCharAddr);
            u8* curActor = readPtr(self);
            if (startsWithGuestString(readPtr(curActor + 0x08u), 0x101ed2d4u, nul)) {
                u8* sceneObj = readGuestPtr(kSceneFlagObjAddr);
                if (sceneObj != nullptr) {
                    u8* worldMgr = readGuestPtr(kWorldStateMgrAddr);
                    if (worldMgr != nullptr && readU32(worldMgr + 0xfcu) != 0u) {
                        u8* visMgr = botw::abi::call<u8*>(kFnGetForestVisMgr, sceneObj);
                        if (readU32(self + 0x24u) == 3u) {
                            writeU32(visMgr + 0x04u, readU32(visMgr + 0x04u) & 0xfffffffeu);
                        } else {
                            writeU32(visMgr + 0x04u, readU32(visMgr + 0x04u) | 0x01u);
                        }
                        curActor = readPtr(self);
                    }
                }
            }
            if (startsWithGuestString(readPtr(curActor + 0x08u), 0x101ed32cu, nul)) {
                writeGlobalGetterByte(readU32(self + 0x24u) == 0x21u ? 1u : 0u);
            }
        }
        u8* eventMgr = readGuestPtr(kEventFlagMgrAddr);
        if (eventMgr != nullptr) {
            botw::abi::call<void>(kFnNotifyEventStep, eventMgr, guestAdd(readPtr(self), 0x08u),
                                  readU32(self + 0x24u), stepChanged);
        }
    }

    actor = readPtr(self);
    if (readU32(actor + 0x18cu) != 3u && readGuestPtr(kWorldStateMgrAddr) != nullptr) {
        const u8 nul = readGuestU8(kNullCharAddr);
        s32 interval = -1;
        if (safeStringEqualsInline(guestAdd(actor, 0x08u), 0x101ed2f8u, nul)) {
            interval = 60;
        }
        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed2d4u, nul)) {
            interval = 250;
        }
        if (readU32(readGuestPtr(kWorldStateMgrAddr) + 0x168u) != 0u) {
            interval = 250;
        }
        if (interval > 0) {
            u8* curActor = readPtr(self);
            u8* sub0 = readPtr(readPtr(curActor + 0xe4u) + 0x0cu);
            const s32 maxTime = (sub0 != nullptr) ? readS32(sub0 + 0x6c8u) : -1;
            const f32 intervalF = static_cast<f32>(static_cast<f64>(interval));
            const f32 nextThreshold = static_cast<f32>(readF32(self + 0x40u) + intervalF);
            const f32 curTime = botw::abi::call<f32>(readU32(readPtr(curActor) + 0x2cu), curActor);
            if (nextThreshold < curTime) {
                bool shouldFire = true;
                if (maxTime >= 0) {
                    u8* curActor2 = readPtr(self);
                    const f32 curTime2 =
                        botw::abi::call<f32>(readU32(readPtr(curActor2) + 0x2cu), curActor2);
                    const f32 maxTimeF = static_cast<f32>(static_cast<f64>(maxTime));
                    if (!(curTime2 < maxTimeF)) {
                        shouldFire = false;
                    }
                }
                if (shouldFire) {
                    atomicOrU32(readGuestPtr(kWorldStateMgrAddr) + 0x55cu, 1u);
                    u8* curActor3 = readPtr(self);
                    const f32 curTime3 =
                        botw::abi::call<f32>(readU32(readPtr(curActor3) + 0x2cu), curActor3);
                    writeF32(self + 0x40u, curTime3);
                }
            }
            u8* curActor4 = readPtr(self);
            u8* worldMgr = readGuestPtr(kWorldStateMgrAddr);
            const f32 curTime4 =
                botw::abi::call<f32>(readU32(readPtr(curActor4) + 0x2cu), curActor4);
            u8* lockPtr = guestAdd(worldMgr, 0x4c8u);
            botw::abi::call<void>(kFnMutexLock, lockPtr);
            writeF32(worldMgr + 0x170u, curTime4);
            botw::abi::call<void>(kFnMutexUnlock, lockPtr);
        }
    }

    bool shouldExit = demoDone || ((readU32(readPtr(self) + 0x27cu) & 0x20u) != 0u);
    if ((readU32(self + 0x14u) & 0x08u) != 0u) {
        const u8 nul = readGuestU8(kNullCharAddr);
        botw::GuestLocal<std::array<u8, 8>> str338Buf;
        botw::GuestLocal<std::array<u8, 8>> str344Buf;
        botw::GuestLocal<std::array<u8, 8>> str2ccBuf;
        botw::GuestLocal<std::array<u8, 8>> str350Buf;
        botw::GuestLocal<std::array<u8, 8>> str2e0Buf;
        botw::GuestLocal<std::array<u8, 8>> str35cBuf;
        botw::GuestLocal<std::array<u8, 8>> str368Buf;

        u8* str338 = str338Buf.ptr()->data();
        u8* str344 = str344Buf.ptr()->data();
        u8* str2cc = str2ccBuf.ptr()->data();
        u8* str350 = str350Buf.ptr()->data();
        u8* str2e0 = str2e0Buf.ptr()->data();
        u8* str35c = str35cBuf.ptr()->data();
        u8* str368 = str368Buf.ptr()->data();

        bool dtor344 = false;
        bool dtor2cc = false;
        bool dtor350 = false;
        bool dtor2e0 = false;
        bool dtor35c = false;
        bool dtor368 = false;
        bool matchedSkipName = true;

        writeU32(str338 + 0x00u, 0x101ed338u);
        writeU32(str338 + 0x04u, kSafeStringVtableAddr);
        u8* actorName = guestAdd(readPtr(self), 0x08u);
        callAssureTerm(actorName);
        callAssureTerm(actorName);
        const u32 lhs338 = readU32(actorName);
        callAssureTerm(str338);
        if (!compareGuestStrings(lhs338 == readU32(str338) ? lhs338 : readU32(actorName),
                                 readU32(str338), nul)) {
            dtor344 = true;
            writeU32(str344 + 0x00u, 0x101ed344u);
            writeU32(str344 + 0x04u, kSafeStringVtableAddr);
            actorName = guestAdd(readPtr(self), 0x08u);
            callAssureTerm(actorName);
            callAssureTerm(actorName);
            const u32 lhs344 = readU32(actorName);
            callAssureTerm(str344);
            if (!compareGuestStrings(lhs344 == readU32(str344) ? lhs344 : readU32(actorName),
                                     readU32(str344), nul)) {
                dtor2cc = true;
                writeU32(str2cc + 0x00u, 0x101ed2ccu);
                writeU32(str2cc + 0x04u, kSafeStringVtableAddr);
                bool handled2cc = false;
                if (safeStringIncludesStrObj(guestAdd(readPtr(self), 0x08u), str2cc, nul)) {
                    dtor350 = true;
                    writeU32(str350 + 0x00u, 0x101ed350u);
                    writeU32(str350 + 0x04u, kSafeStringVtableAddr);
                    actorName = guestAdd(readPtr(self), 0x08u);
                    callAssureTerm(actorName);
                    callAssureTerm(actorName);
                    const u32 lhs350 = readU32(actorName);
                    callAssureTerm(str350);
                    if (!compareGuestStrings(lhs350 == readU32(str350) ? lhs350
                                                                       : readU32(actorName),
                                             readU32(str350), nul)) {
                        handled2cc = true;
                    }
                }
                if (!handled2cc) {
                    dtor2e0 = true;
                    writeU32(str2e0 + 0x00u, 0x101ed2e0u);
                    writeU32(str2e0 + 0x04u, kSafeStringVtableAddr);
                    if (botw::abi::call<u32>(kFnSafeStringEquals, guestAdd(readPtr(self), 0x08u),
                                             str2e0) == 0u) {
                        botw::abi::call<u8*>(kFnConstructSafeString, str35c, guestPtr(0x101ed35cu));
                        dtor35c = true;
                        if (botw::abi::call<u32>(kFnSafeStringEquals,
                                                 guestAdd(readPtr(self), 0x08u), str35c) == 0u) {
                            botw::abi::call<u8*>(kFnConstructSafeString, str368,
                                                 guestPtr(0x101ed368u));
                            dtor368 = true;
                            if (botw::abi::call<u32>(kFnSafeStringEquals,
                                                     guestAdd(readPtr(self), 0x08u),
                                                     str368) == 0u) {
                                matchedSkipName = false;
                            }
                        }
                    }
                }
            }
        }

        if (dtor368) {
            botw::abi::call<void>(kFnDestroySafeString, str368, 2u);
        }
        if (dtor35c) {
            botw::abi::call<void>(kFnDestroySafeString, str35c, 2u);
        }
        if (dtor2e0) {
            botw::abi::call<void>(kFnDestroySafeString, str2e0, 2u);
        }
        if (dtor350) {
            botw::abi::call<void>(kFnDestroySafeString, str350, 2u);
        }
        if (dtor2cc) {
            botw::abi::call<void>(kFnDestroySafeString, str2cc, 2u);
        }
        if (dtor344) {
            botw::abi::call<void>(kFnDestroySafeString, str344, 2u);
        }
        botw::abi::call<void>(kFnDestroySafeString, str338, 2u);

        const bool forceFinish = matchedSkipName && shouldExit;
        if (botw::abi::call<u32>(kFnCheckPlayFinish, self) == 0u && !forceFinish) {
            return 7u;
        }
        if (botw::abi::call<u32>(kFnIsSoundSeqReady, soundTarget) == 0u) {
            return 7u;
        }
        if (botw::abi::call<u32>(kFnCheckDemoReady, readPtr(self)) == 0u) {
            return 7u;
        }

        u8* curActor = readPtr(self);
        const u32 finishMode = botw::abi::call<u32>(readU32(readPtr(curActor) + 0x34u), curActor);
        curActor = readPtr(self);
        if (finishMode == 0u) {
            if (botw::abi::call<u32>(kFnTestBitFlag, guestAdd(curActor, 0x278u), 10u) == 0u) {
                bool suppressEnd = true;
                botw::GuestLocal<std::array<u8, 8>> tmpStrBuf;
                u8* tmpStr = tmpStrBuf.ptr()->data();
                writeU32(tmpStr + 0x00u, 0x101ed2ccu);
                writeU32(tmpStr + 0x04u, kSafeStringVtableAddr);
                bool needFallbackCheck = true;
                if (botw::abi::call<u32>(kFnSafeStringIncludes, guestAdd(curActor, 0x08u),
                                         tmpStr) != 0u) {
                    writeU32(tmpStr + 0x00u, 0x101ed350u);
                    writeU32(tmpStr + 0x04u, kSafeStringVtableAddr);
                    if (botw::abi::call<u32>(kFnSafeStringEquals, guestAdd(readPtr(self), 0x08u),
                                             tmpStr) == 0u) {
                        needFallbackCheck = false;
                    }
                }
                if (needFallbackCheck) {
                    writeU32(tmpStr + 0x00u, 0x101ed2e0u);
                    writeU32(tmpStr + 0x04u, kSafeStringVtableAddr);
                    if (botw::abi::call<u32>(kFnSafeStringEquals, guestAdd(readPtr(self), 0x08u),
                                             tmpStr) == 0u) {
                        if (!safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed35cu,
                                                    nul)) {
                            writeU32(tmpStr + 0x00u, 0x101ed368u);
                            writeU32(tmpStr + 0x04u, kSafeStringVtableAddr);
                            if (botw::abi::call<u32>(kFnSafeStringEquals,
                                                     guestAdd(readPtr(self), 0x08u),
                                                     tmpStr) == 0u) {
                                suppressEnd = false;
                            }
                        }
                    }
                }
                if (!suppressEnd) {
                    botw::abi::call<void>(kFnNotifyPlayEnd, self);
                }
            } else {
                botw::abi::call<void>(kFnNotifyDemoSkip, curActor);
                if ((readU32(readPtr(self) + 0x27cu) & 0x4000u) == 0u) {
                    botw::abi::call<void>(kFnNotifyPlayEnd, self);
                }
            }
            writeU32(self + 0x14u, readU32(self + 0x14u) & 0xfffffff7u);
            botw::abi::call<void>(kFnStopSoundSeq, soundTarget);
        } else {
            if ((readU32(curActor + 0x27cu) & 0x400u) != 0u) {
                writeU32(curActor + 0x278u, readU32(curActor + 0x278u) | 0x10000u);
            }
            shouldExit = true;
            writeU32(self + 0x14u, readU32(self + 0x14u) | 0x100u);
            botw::abi::call<void>(kFnStopSoundSeq, soundTarget);
        }

        u8* uiSlot = readGuestPtr(kUiFlagMgrAddr) + 0x13604u;
        if (readU32(uiSlot) != 1u) {
            writeU32(uiSlot, 2u);
        }
    }

    if (shouldExit) {
        if (isActorPlayType(readPtr(self))) {
            u8* terrainObj = botw::abi::call<u8*>(kFnGetTerrainObj, 0u);
            if (botw::abi::call<u32>(kFnCheckTerrainActive, terrainObj, 0u) != 0u) {
                botw::abi::call<void>(kFnSetTerrainFlag, 1u);
            }
        }
        botw::abi::call<void>(kFnUpdatePlayFlags, self, 0u, 0u);
        botw::abi::call<void>(kFnUpdatePlayTimer, self);
        return 4u;
    }
    return 7u;
#else
    static_cast<void>(self);
    return 7u;
#endif
}
BOTW_EXPORT(0x02dd4918, &updateActorStatePlaying_02dd4918);

void setupActorStateWorld_02dd1954(u8* self, u8 isRestore) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ddb044_part2;

    const u8 nul = readGuestU8(kNullCharAddr);
    u8* actor = readPtr(self);
    u8* subData = readPtr(actor + 0xe4u);
    u8* subRef = guestAdd(subData, 0x0cu);

    if (readU32(actor + 0x18cu) == 3u) {
        return;
    }
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ecfd0u, nul)) {
        return;
    }
    if (readGuestPtr(kWorldStateMgrAddr) == nullptr) {
        return;
    }

    u8* worldObj = readPtr(readPtr(actor + 0xecu) + 0x198u);
    if (readGuestU32(kRttiGuardWorldAddr) == 0u) {
        writeGuestU32(kRttiGuardWorldAddr, 1u);
        writeGuestU32(kRttiDescWorldAddr, kRttiTypeWorldAddr);
    }
    if (worldObj != nullptr) {
        const u32 fnAddr = readU32(readPtr(worldObj) + 0x14u);
        if (botw::abi::call<u32>(fnAddr, worldObj, guestPtr(kRttiDescWorldAddr)) == 0u) {
            worldObj = nullptr;
        }
    }
    if (readU8(guestAdd(worldObj, 0x08u)) != 0u) {
        return;
    }

    bool shouldSkip = true;
    bool handledRestore = false;
    if (isRestore != 0u) {
        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed068u, nul)) {
            if (safeStringEqualsInline(guestAdd(readPtr(self), 0x54u), 0x101ecfdcu, nul)) {
                handledRestore = true;
            }
        }
    }
    if (!handledRestore) {
        bool matchedSkip = false;
        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed078u, nul)) {
            if (startsWithGuestString(readPtr(readPtr(self) + 0x54u), 0x101ed084u, nul)) {
                matchedSkip = true;
            }
        }
        if (!matchedSkip) {
            if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed078u, nul) &&
                safeStringEqualsInline(guestAdd(readPtr(self), 0x54u), 0x101ecfe8u, nul)) {
                matchedSkip = true;
            } else if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ecffcu, nul) ||
                       safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed008u, nul) ||
                       safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed014u, nul)) {
                matchedSkip = true;
            }
        }
        shouldSkip = matchedSkip;
    }
    if (shouldSkip) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* pos = posBuf.ptr()->data();

    if (isRestore == 0u) {
        u8* curActor = readPtr(self);
        const u32 kind = readU32(curActor + 0x18cu);
        if (kind == 0u || kind == 1u ||
            botw::abi::call<u32>(readU32(readPtr(curActor) + 0x34u), curActor) == 1u) {
            curActor = readPtr(self);
            writeU32(pos + 0x00u, readU32(curActor + 0x168u));
            writeU32(pos + 0x04u, readU32(curActor + 0x178u));
            writeU32(pos + 0x08u, readU32(curActor + 0x188u));
        } else {
            u8* worldMgr = readGuestPtr(kWorldStateMgrAddr);
            writeU32(pos + 0x00u, readU32(worldMgr + 0xc0u));
            writeU32(pos + 0x04u, readU32(worldMgr + 0xc4u));
            writeU32(pos + 0x08u, readU32(worldMgr + 0xc8u));
        }

        constexpr std::array<u32, 5> kClearBit4Names = {
            0x101ed020u, 0x101ed02cu, 0x101ed038u, 0x101ed044u, 0x101ed050u,
        };
        bool matchedClear = false;
        for (u32 lit : kClearBit4Names) {
            if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), lit, nul)) {
                matchedClear = true;
                break;
            }
        }
        if (matchedClear) {
            u8* flagSlot = readPtr(readPtr(readGuestPtr(kWorldStateMgrAddr) + 0x11cu) + 0x88u);
            writeU16(flagSlot, static_cast<u16>(readU16(flagSlot) & 0xffefu));
        }

        writeU32(self + 0x1f0u, readU32(pos + 0x08u));
        writeU32(self + 0x1ecu, readU32(pos + 0x04u));
        writeU32(self + 0x14u, readU32(self + 0x14u) | 0x2000u);
        writeU32(self + 0x1e8u, readU32(pos + 0x00u));
    } else if ((readU32(self + 0x14u) & 0x2000u) != 0u) {
        writeU32(pos + 0x00u, readU32(self + 0x1e8u));
        writeU32(pos + 0x04u, readU32(self + 0x1ecu));
        writeU32(pos + 0x08u, readU32(self + 0x1f0u));
    } else {
        u8* curActor = readPtr(self);
        writeU32(pos + 0x00u, readU32(curActor + 0x168u));
        writeU32(pos + 0x04u, readU32(curActor + 0x178u));
        writeU32(pos + 0x08u, readU32(curActor + 0x188u));
    }

    if (readU32(subRef + 0x44u) == 1u) {
        const u8* overridePos = botw::abi::call<u8*>(kFnGetSubOverridePos, subRef);
        writeU32(pos + 0x00u, readU32(overridePos + 0x00u));
        writeU32(pos + 0x04u, readU32(overridePos + 0x04u));
        writeU32(pos + 0x08u, readU32(overridePos + 0x08u));
        writeU8(worldObj + 0x08u, 1u);
    }

    if (isRestore == 0u) {
        botw::GuestLocal<std::array<u8, 8>> filterStrBuf;
        u8* filterStr = filterStrBuf.ptr()->data();
        if (safeStringEqualsInline(guestAdd(readPtr(self), 0x08u), 0x101ed05cu, nul)) {
            writeU32(filterStr + 0x00u, 0x101ed094u);
            writeU32(filterStr + 0x04u, kSafeStringVtableAddr);
        } else {
            const u8* listObj = botw::abi::call<u8*>(kFnGetSubFilterList, subRef);
            writeU32(filterStr + 0x00u, readU32(listObj));
            writeU32(filterStr + 0x04u, kSafeStringVtableAddr);
        }

        if (readU8(readPtr(filterStr)) != nul) {
            botw::GuestLocal<std::array<u8, 8>> delimBuf;
            botw::GuestLocal<std::array<u8, 8>> delimCopyBuf;
            botw::GuestLocal<std::array<u8, 8>> subSliceBuf;
            botw::GuestLocal<std::array<u8, 12>> tokenObjBuf;
            botw::GuestLocal<std::array<u8, 256>> tokenCharsBuf;
            u8* delim = delimBuf.ptr()->data();
            u8* delimCopy = delimCopyBuf.ptr()->data();
            u8* subSlice = subSliceBuf.ptr()->data();
            u8* tokenObj = tokenObjBuf.ptr()->data();
            u8* tokenChars = tokenCharsBuf.ptr()->data();

            writeU32(delim + 0x00u, 0x101ecfd8u);
            writeU32(delim + 0x04u, kSafeStringVtableAddr);

            const u32 defaultCheckFn = readU32(guestPtr(kSafeStringVtableAddr) + 0x1cu);
            botw::abi::call<void>(defaultCheckFn, filterStr);
            const s32 totalLen = boundedStringLen(readPtr(filterStr), nul);
            const s32 endPos = totalLen + 1;
            s32 iterPos = 0;

            while (iterPos != endPos) {
                writePtr(tokenObj + 0x00u, tokenChars);
                writeU32(tokenObj + 0x04u, kBufferedSafeStringVtableAddr);
                writeU32(tokenObj + 0x08u, 256u);
                botw::abi::call<void>(kFnAssureTermination, tokenObj);
                writeU8(readPtr(tokenObj), nul);
                writeU32(tokenObj + 0x04u, kFixedStr256VtableAddr);

                writeU32(delimCopy + 0x00u, readU32(delim));
                writeU32(delimCopy + 0x04u, kSafeStringVtableAddr);

                callAssureTerm(filterStr);
                const s32 curLen1 = boundedStringLen(readPtr(filterStr), nul);
                s32 nextPos = iterPos;
                if (iterPos >= 0 && iterPos <= curLen1) {
                    s32 scan = iterPos;
                    while (true) {
                        const u8 ch = readU8(guestAdd(readPtr(filterStr), static_cast<u32>(scan)));
                        if (ch == nul) {
                            break;
                        }
                        callAssureTerm(delimCopy);
                        const u8* dp = readPtr(delimCopy);
                        bool hit = false;
                        for (u32 k = 0u; k < kSafeStringMaxCompareLen; ++k) {
                            if (dp[k] == nul) {
                                break;
                            }
                            if (dp[k] == ch) {
                                hit = true;
                                break;
                            }
                        }
                        if (hit) {
                            break;
                        }
                        ++scan;
                    }
                    nextPos = scan + 1;
                }
                s32 tokLen = (nextPos - iterPos) - 1;

                callAssureTerm(filterStr);
                const s32 curLen2 = boundedStringLen(readPtr(filterStr), nul);
                if (iterPos < 0 || iterPos > curLen2) {
                    writeU32(subSlice + 0x00u, readGuestU32(kEmptySafeStringPtrAddr));
                } else {
                    writeU32(subSlice + 0x00u, readU32(filterStr) + static_cast<u32>(iterPos));
                }
                writeU32(subSlice + 0x04u, kSafeStringVtableAddr);
                u8* dstChars = readPtr(tokenObj);
                botw::abi::call<void>(defaultCheckFn, subSlice);
                u8* srcChars = readPtr(subSlice);
                if (dstChars != srcChars) {
                    if (tokLen < 0) {
                        callAssureTerm(subSlice);
                        tokLen = boundedStringLen(readPtr(subSlice), nul);
                    }
                    const s32 cap = readS32(tokenObj + 0x08u);
                    if (tokLen >= cap) {
                        tokLen = cap - 1;
                    }
                    botw::abi::call<void>(kFnOSBlockMove, dstChars, srcChars,
                                          static_cast<u32>(tokLen), 0u);
                    writeU8(dstChars + tokLen, nul);
                }

                u8* worldSub = readPtr(readGuestPtr(kWorldStateMgrAddr) + 0x11cu);
                s32 objCount = readS32(worldSub + 0x1d4ee4u);
                for (u32 idx = 0u; static_cast<s32>(idx) < objCount; ++idx) {
                    u8* entry = guestAdd(worldSub, 0x2d0u);
                    if (idx < 6000u) {
                        entry = guestAdd(entry, idx * 0x124u);
                    }
                    if (safeStringIncludesStrObj(guestAdd(entry, 0xd8u), tokenObj, nul)) {
                        atomicOrU32(entry + 0x04u, 0x100u);
                    }
                    worldSub = readPtr(readGuestPtr(kWorldStateMgrAddr) + 0x11cu);
                    objCount = readS32(worldSub + 0x1d4ee4u);
                }

                atomicOrU32(readGuestPtr(kWorldStateMgrAddr) + 0x55cu, 0x01000000u);

                callAssureTerm(filterStr);
                const s32 curLen3 = boundedStringLen(readPtr(filterStr), nul);
                if (iterPos >= 0 && iterPos <= curLen3) {
                    s32 adv = iterPos;
                    while (true) {
                        const u8 ch = readU8(guestAdd(readPtr(filterStr), static_cast<u32>(adv)));
                        if (ch == nul) {
                            iterPos = adv + 1;
                            break;
                        }
                        callAssureTerm(delim);
                        const u8* dp = readPtr(delim);
                        bool hit = false;
                        for (u32 k = 0u; k < kSafeStringMaxCompareLen; ++k) {
                            if (dp[k] == nul) {
                                break;
                            }
                            if (dp[k] == ch) {
                                hit = true;
                                break;
                            }
                        }
                        if (hit) {
                            iterPos = adv + 1;
                            break;
                        }
                        ++adv;
                    }
                }
            }
        }
    }

    u8* worldMgr = readGuestPtr(kWorldStateMgrAddr);
    const f32 dz = static_cast<f32>(readF32(worldMgr + 0xc8u) - readF32(pos + 0x08u));
    const f32 dx = static_cast<f32>(readF32(worldMgr + 0xc0u) - readF32(pos + 0x00u));
    const f32 distSq = fmadds(dx, dx, static_cast<f32>(dz * dz));
    const f32 zero = readGuestF32(kZeroFloatAddr);

    f32 dist;
    if (distSq > zero) {
        const f32 threeVal = readGuestF32(kThreeFloatAddr);
        const f32 halfVal = readGuestF32(kHalfFloatAddr);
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

    const u8 isFar = (dist > readGuestF32(kHundredFloatAddr)) ? 1u : 0u;
    writeU8(self + 0x38u, isFar);
    u8* curActor = readPtr(self);
    if ((readU32(curActor + 0x278u) & 0x800u) != 0u ||
        botw::abi::call<u32>(kFnTestBitFlag, guestAdd(curActor, 0x278u), 45u) != 0u) {
        writeU8(self + 0x38u, 1u);
        botw::abi::call<void>(kFnSetWorldFlagBit,
                              readPtr(readPtr(readGuestPtr(kWorldStateMgrAddr) + 0x11cu) + 0x88u),
                              4u);
    }

    worldMgr = readGuestPtr(kWorldStateMgrAddr);
    writeU32(worldMgr + 0x188u, 1u);
    botw::abi::call<void>(kFnCopyVec3, guestAdd(worldMgr, 0x17cu), pos);
    botw::abi::call<void>(kFnSetActionFlagBit, guestAdd(self, 0x14u), 12u);

    u8* sub0 = readPtr(subRef);
    bool doEnv = false;
    if (sub0 != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> lockGuardBuf;
        botw::GuestLocal<std::array<u8, 8>> sortStrBuf;
        u8* lockGuard = lockGuardBuf.ptr()->data();
        u8* sortStr = sortStrBuf.ptr()->data();

        worldMgr = readGuestPtr(kWorldStateMgrAddr);
        u8* str1 = botw::abi::call<u8*>(kFnDerefParamStr, guestAdd(sub0, 0x5f4u));
        botw::abi::call<void>(kFnLockGuardCtor, lockGuard, guestAdd(worldMgr, 0x4c8u));
        botw::abi::call<void>(kFnCopyStringBounded, guestAdd(worldMgr, 0x1a4u), str1, 0xffffffffu);
        botw::abi::call<void>(kFnLockGuardDtor, lockGuard, 2u);

        u8* str2 = botw::abi::call<u8*>(kFnDerefParamStr, guestAdd(sub0, 0x608u));
        botw::abi::call<void>(kFnLockGuardCtor, lockGuard, guestAdd(worldMgr, 0x4c8u));
        botw::abi::call<void>(kFnCopyStringBounded, guestAdd(worldMgr, 0x2b0u), str2, 0xffffffffu);
        botw::abi::call<void>(kFnLockGuardDtor, lockGuard, 2u);

        u8* str3 = botw::abi::call<u8*>(kFnDerefParamStr, guestAdd(sub0, 0x630u));
        botw::abi::call<void>(kFnLockGuardCtor, lockGuard, guestAdd(worldMgr, 0x4c8u));
        botw::abi::call<void>(kFnCopyStringBounded, guestAdd(worldMgr, 0x3bcu), str3, 0xffffffffu);
        botw::abi::call<void>(kFnLockGuardDtor, lockGuard, 2u);

        const u8* fValPtr = botw::abi::call<u8*>(kFnDerefParamF32, guestAdd(sub0, 0x65cu));
        const u32 fValBits = readU32(fValPtr);
        u8* vecPtr = botw::abi::call<u8*>(kFnDerefParamVec3, guestAdd(sub0, 0x644u));
        writeU32(worldMgr + 0x514u, fValBits);
        botw::abi::call<void>(kFnCopyVec3, guestAdd(worldMgr, 0x508u), vecPtr);
        writeU32(worldMgr + 0x518u, 0u);

        const u8* fVal2Ptr = botw::abi::call<u8*>(kFnDerefParamF32, guestAdd(sub0, 0x684u));
        if (readF32(fVal2Ptr) > zero) {
            u8* vec2Ptr = botw::abi::call<u8*>(kFnDerefParamVec3, guestAdd(sub0, 0x66cu));
            botw::abi::call<void>(kFnApplyWorldVecParam, worldMgr, vec2Ptr, readF32(fVal2Ptr));
        }
        const u8* fVal3Ptr = botw::abi::call<u8*>(kFnDerefParamF32, guestAdd(sub0, 0x6acu));
        if (readF32(fVal3Ptr) > zero) {
            u8* vec3Ptr = botw::abi::call<u8*>(kFnDerefParamVec3, guestAdd(sub0, 0x694u));
            botw::abi::call<void>(kFnApplyWorldVecParam, worldMgr, vec3Ptr, readF32(fVal3Ptr));
        }

        botw::abi::call<void>(kFnSetActionFlagBit, guestAdd(self, 0x14u), 15u);

        worldMgr = readGuestPtr(kWorldStateMgrAddr);
        u8* sortKey = botw::abi::call<u8*>(kFnDerefParamStr, guestAdd(sub0, 0x61cu));
        u8* litObj = botw::abi::call<u8*>(kFnConstructSafeString, sortStr, guestPtr(0x101ed0d0u));
        const u32 eqRes = botw::abi::call<u32>(kFnSafeStringEquals, sortKey, litObj);
        botw::abi::call<void>(kFnLockGuardCtor, lockGuard, guestAdd(worldMgr, 0x4c8u));
        writeU32(worldMgr + 0x504u, eqRes ^ 1u);
        botw::abi::call<void>(kFnLockGuardDtor, lockGuard, 2u);
        botw::abi::call<void>(kFnDestroySafeString, sortStr, 2u);

        const u8* fVal4Ptr = botw::abi::call<u8*>(kFnDerefParamF32, guestAdd(sub0, 0x4fcu));
        if (readF32(fVal4Ptr) > zero) {
            if (botw::abi::call<u32>(kFnCheckWorldActor, readPtr(self)) != 0u) {
                doEnv = true;
            }
        } else {
            curActor = readPtr(self);
            if (botw::abi::call<u32>(kFnTestBitFlag, guestAdd(curActor, 0x278u), 43u) != 0u &&
                botw::abi::call<u32>(kFnCheckWorldActor, curActor) != 0u) {
                doEnv = true;
            }
        }
    } else {
        curActor = readPtr(self);
        if (botw::abi::call<u32>(kFnTestBitFlag, guestAdd(curActor, 0x278u), 43u) != 0u &&
            botw::abi::call<u32>(kFnCheckWorldActor, curActor) != 0u) {
            doEnv = true;
        }
    }

    if (isRestore != 0u) {
        return;
    }

    if (doEnv) {
        curActor = readPtr(self);
        u8* envObj = readPtr(readPtr(curActor + 0xe4u) + 0xb8u);
        if (envObj != nullptr) {
            botw::abi::call<void>(kFnBuildWorldEnv, envObj, guestAdd(curActor, 0x15cu),
                                  readU32(readPtr(curActor + 0xe4u) + 0x04u));
            u8* envA = botw::abi::call<u8*>(kFnReturnSelfA, guestAdd(envObj, 0x18u));
            u8* envB = botw::abi::call<u8*>(kFnReturnSelfB, guestAdd(envObj, 0x198u));
            botw::abi::call<void>(kFnSetWorldEnvParams, readGuestPtr(kWorldStateMgrAddr), envA,
                                  envB, readU32(envObj + 0x218u));
        }
        if (sub0 != nullptr) {
            u8* slot = readPtr(readPtr(readGuestPtr(kWorldStateMgrAddr) + 0x11cu) + 0x88u);
            const u8* fPtr = botw::abi::call<u8*>(kFnDerefParamF32, guestAdd(sub0, 0x4fcu));
            writeU32(slot + 0x2caf4u, readU32(fPtr));
        }
    }
    botw::abi::call<void>(kFnResetWorldParam, readGuestPtr(kWorldStateMgrAddr), 0u);

    curActor = readPtr(self);
    if (botw::abi::call<u32>(kFnCheckWorldActor, curActor) != 0u &&
        readU8(curActor + 0x230u) != 0u) {
        u8* camParam = guestAdd(curActor, 0x1c4u);
        botw::abi::call<void>(kFnSetupWorldCamera, self, camParam);
        botw::abi::call<void>(kFnSetActionFlagBit, guestAdd(self, 0x14u), 9u);
        u8* sceneObj = readGuestPtr(kSceneFlagObjAddr);
        if (sceneObj != nullptr) {
            worldMgr = readGuestPtr(kWorldStateMgrAddr);
            if (worldMgr != nullptr && readU32(worldMgr + 0xfcu) != 0u) {
                const f32 ratio = static_cast<f32>(readF32(camParam + 0x18u) /
                                                   readGuestF32(kThreeSixtyFloatAddr));
                const f32 scale = botw::abi::call<f32>(kFnGetWorldRadiusScale, 0u);
                const f32 radius = static_cast<f32>(ratio * scale);
                u8* visMgr = botw::abi::call<u8*>(kFnGetForestVisMgr, sceneObj);
                botw::abi::call<void>(kFnSetForestVisArea, visMgr, camParam,
                                      guestAdd(camParam, 0x0cu), radius);
                botw::abi::call<void>(kFnSetActionFlagBit, guestAdd(self, 0x14u), 10u);
            }
        }
    }
#else
    static_cast<void>(self);
    static_cast<void>(isRestore);
#endif
}
BOTW_EXPORT(0x02dd1954, &setupActorStateWorld_02dd1954);

bool stepActorStateAction_02dd7e78(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ddb044_part2;

    botw::abi::call<void>(kFnStepPreUpdate, self);
    writeU32(self + 0x28u, readU32(self + 0x28u) + 1u);
    updateStateName(self, readU32(self + 0x18u));

    u8* timeMgr = readGuestPtr(kTimeMgrAddr);
    const u32 coreId = botw::abi::call<u32>(kFnOSGetCoreId);
    const u32 slotIdx = readGuestU32(kCoreSlotTableAddr + coreId * 4u);
    u8* dtPtrSlot = guestAdd(timeMgr, 0xc0u);
    if (slotIdx < 3u) {
        dtPtrSlot = guestAdd(dtPtrSlot, slotIdx * 4u);
    }
    const f32 dt = readF32(readPtr(dtPtrSlot));
    const u32 zeroBits = readGuestU32(kZeroFloatAddr);

    u32 nextState = 7u;
    u32 curState = readU32(self + 0x18u);

    auto applyTransition = [&](u32 targetState) -> bool {
        if (targetState == 7u) {
            writeU32(self + 0x1cu, readU32(self + 0x1cu) + 1u);
            writeF32(self + 0x20u, static_cast<f32>(readF32(self + 0x20u) + dt));
            return false;
        }
        writeU32(self + 0x20u, zeroBits);
        writeU32(self + 0x1cu, 0u);
        writeU32(self + 0x18u, targetState);
        updateStateName(self, targetState);
        return true;
    };

    if (curState == 1u) {
        nextState = botw::abi::call<u32>(kFnStepState1, self);
        if (!applyTransition(nextState)) {
            return false;
        }
        curState = readU32(self + 0x18u);
    }
    if (curState == 2u) {
        nextState = botw::abi::call<u32>(kFnStepState2, self);
        if (!applyTransition(nextState)) {
            return false;
        }
        curState = readU32(self + 0x18u);
    }
    if (curState == 3u) {
        nextState = updateActorStatePlaying_02dd4918(self);
        if (!applyTransition(nextState)) {
            return false;
        }
        curState = readU32(self + 0x18u);
    }
    if (curState == 4u) {
        nextState = botw::abi::call<u32>(kFnStepState4, self);
        if (!applyTransition(nextState)) {
            return false;
        }
        curState = readU32(self + 0x18u);
    }
    if (curState == 5u) {
        nextState = botw::abi::call<u32>(kFnStepState5, self);
        if (!applyTransition(nextState)) {
            return false;
        }
    }
    return nextState == 6u;
#else
    static_cast<void>(self);
    return false;
#endif
}
BOTW_EXPORT(0x02dd7e78, &stepActorStateAction_02dd7e78);

} // namespace uking
