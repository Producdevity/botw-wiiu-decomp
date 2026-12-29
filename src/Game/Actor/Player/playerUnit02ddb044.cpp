// Dual-mode Wii U / native layout. Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>

namespace uking {

namespace detail_02ddb044 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kZeroFloatAddr = 0x101ec8b0u;
constexpr u32 kSafeStringMaxCompareLen = 0x80001u;
constexpr s32 kSafeStringMaxScanLen = 0x80000;

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kRegisterAtExitAddr = 0x0420ce6cu;
constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kBufferedSafeStringAssureTermAddr = 0x030b0fbcu;
constexpr u32 kGlobalLockAcquireAddr = 0x030ac724u;
constexpr u32 kGlobalMutexLockAddr = 0x030bb668u;
constexpr u32 kGlobalMutexUnlockAddr = 0x030bb69cu;
constexpr u32 kInitStringTableAddr = 0x030ac648u;

constexpr u32 kActionBaseCtorAddr = 0x02dccff4u;
constexpr u32 kActionInitPostAddr = 0x02dcf740u;
constexpr u32 kActionAllocSubCtorAddr = 0x035d3e2cu;
constexpr u32 kActionAllocSubInitAddr = 0x035d3ee8u;

constexpr u32 kStaticTableInitGuardAddr = 0x10490e74u;
constexpr u32 kStaticTablePtrAddr = 0x104914bcu;
constexpr u32 kStaticTableDataAddr = 0x104913d8u;
constexpr u32 kStaticNameInitGuardAddr = 0x10490e78u;
constexpr u32 kStaticNameBufAddr = 0x104914c0u;
constexpr u32 kStaticNameCharsAddr = 0x104914ccu;
constexpr u32 kStaticNameAtExitSlotAddr = 0x1046409cu;

constexpr u32 kFixedStr180BaseVtableAddr = 0x101eca60u;
constexpr u32 kFixedStr180VtableAddr = 0x101eca90u;
constexpr u32 kFixedStr80BaseVtableAddr = 0x101ec960u;
constexpr u32 kFixedStr80VtableAddr = 0x101ec990u;
constexpr u32 kFixedStr68BaseVtableAddr = 0x101ec9f8u;
constexpr u32 kFixedStr68VtableAddr = 0x101eca28u;
constexpr u32 kActionBaseVtableAddr = 0x101ed734u;
constexpr u32 kDefaultNameLiteralAddr = 0x101eced8u;

constexpr u32 kPlayerMgrAddr = 0x1047be88u;
constexpr u32 kGlobalEffectMgrAddr = 0x104698f8u;
constexpr u32 kWorldStateMgrAddr = 0x1047c318u;
constexpr u32 kCameraMgrAddr = 0x1046d3acu;
constexpr u32 kUiFlagMgrAddr = 0x1047c210u;
constexpr u32 kGameModeMgrAddr = 0x1046dd70u;
constexpr u32 kSceneFlagObjAddr = 0x1047bf14u;
constexpr u32 kGlobalStateHolderAddr = 0x1046e110u;
constexpr u32 kVecResetMgrAddr = 0x1047c3d8u;
constexpr u32 kEventFlagMgrAddr = 0x1046f428u;
constexpr u32 kActorHintMgrAddr = 0x1047b054u;
constexpr u32 kSoundTargetMgrAddr = 0x1047c390u;
constexpr u32 kPlayerActorMgrAddr = 0x10463f38u;
constexpr u32 kInputFlagObjAddr = 0x1046407cu;
constexpr u32 kEndResetObjAddr = 0x104637c0u;

constexpr u32 kGlobalFlagByteAAddr = 0x1047c524u;
constexpr u32 kGlobalFlagByteBAddr = 0x1047c525u;
constexpr u32 kUiStateOffset = 0x13534u;
constexpr u32 kCameraSubOffset = 0x13534u;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* guestAdd(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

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

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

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

inline void writeF32(u8* ptr, f32 value) {
    const botw::be<f32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, u8* value) {
    const botw::gptr<u8> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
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

inline u8 readGuestByteExact(u32 addr) {
    const std::uintptr_t hostAddr =
        addr == 0u ? std::uintptr_t{0}
                   : reinterpret_cast<std::uintptr_t>(botw::guest_to_host<const u8>(addr));
    return *reinterpret_cast<const volatile u8*>(hostAddr);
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

inline bool safeStringEquals(u8* safeStr, u32 literalAddr, u8 nul) {
    callAssureTerm(safeStr);
    callAssureTerm(safeStr);
    const u32 lhsAddr = readU32(safeStr);

    botw::GuestLocal<std::array<u8, 8>> rhsStorage;
    u8* rhs = rhsStorage.ptr()->data();
    writeU32(rhs + 0x00u, literalAddr);
    writeU32(rhs + 0x04u, kSafeStringVtableAddr);
    callAssureTerm(rhs);

    if (lhsAddr == readU32(rhs)) {
        return true;
    }
    return compareGuestStrings(readU32(safeStr), readU32(rhs), nul);
}

inline bool safeStringCopyEquals(u8* safeStr, u32 literalAddr, u8 nul) {
    callAssureTerm(safeStr);
    const u32 lhsRaw = readU32(safeStr);

    botw::GuestLocal<std::array<u8, 16>> pairStorage;
    u8* lhs = pairStorage.ptr()->data();
    u8* rhs = lhs + 0x08u;

    writeU32(lhs + 0x00u, lhsRaw);
    writeU32(lhs + 0x04u, kSafeStringVtableAddr);
    writeU32(rhs + 0x00u, literalAddr);
    writeU32(rhs + 0x04u, kSafeStringVtableAddr);

    botw::abi::call<void>(readU32(guestPtr(kSafeStringVtableAddr) + 0x1cu), lhs);
    callAssureTerm(lhs);
    const u32 lhsChecked = readU32(lhs);
    callAssureTerm(rhs);

    if (lhsChecked == readU32(rhs)) {
        return true;
    }
    return compareGuestStrings(readU32(lhs), readU32(rhs), nul);
}

inline void writeGlobalGetterByte(u32 getterAddr, u8 value) {
    if (botw::abi::call<u8*>(getterAddr, 0u) != nullptr) {
        writeU8(botw::abi::call<u8*>(getterAddr, 0u), value);
    }
}

inline u32 boundedStringLen(const u8* str, u8 nul) {
    if (str[0] == nul) {
        return 0u;
    }
    u32 len = 0u;
    while (true) {
        ++len;
        if (static_cast<s32>(len) > kSafeStringMaxScanLen) {
            return 0u;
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

inline void initFixedSafeString(u8* field, u32 capacity, u32 baseVtableAddr, u32 finalVtableAddr,
                                u8 nul) {
    writePtr(field + 0x00u, guestAdd(field, 0x0cu));
    writeU32(field + 0x04u, kBufferedSafeStringVtableAddr);
    writeU32(field + 0x08u, capacity);
    botw::abi::call<void>(kBufferedSafeStringAssureTermAddr, field);
    writeU32(field + 0x04u, baseVtableAddr);
    writeU8(readPtr(field + 0x00u), nul);
    writeU32(field + 0x04u, finalVtableAddr);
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
    u32 copyLen = boundedStringLen(srcChars, nul);
    const s32 bufferSize = readS32(dst + 0x08u);
    if (static_cast<s32>(copyLen) >= bufferSize) {
        copyLen = static_cast<u32>(bufferSize - 1);
    }
    botw::abi::call<void>(kOSBlockMoveAddr, dstChars, srcChars, copyLen, 0u);
    writeU8(dstChars + copyLen, nul);
}

inline void setVec3FromZeroBits(u8* base, u32 zeroBits) {
    writeU32(base + 0x2d4u, zeroBits);
    writeU32(base + 0x2dcu, zeroBits);
    writeU32(base + 0x2d8u, zeroBits);
}

inline void setEventFlagBitZero(u8 value) {
    u8* holder = readPtr(readGuestPtr(kGlobalStateHolderAddr) + 0x24u);
    if (holder == nullptr) {
        return;
    }
    const u32 bits = readU32(holder + 0x44u);
    writeU32(holder + 0x44u, value != 0u ? (bits | 1u) : (bits & 0xfffffffeu));
}

#endif

} // namespace detail_02ddb044

void beginActorStateAction_02dd3468(u8* actionState) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ddb044;

    u8* actor = readPtr(actionState + 0x00u);
    const u32 initialState = readU32(actor + 0x18cu);
    u8* subRef = guestAdd(readPtr(actor + 0xe4u), 0x0cu);
    if (initialState == 3u) {
        return;
    }

    if (readU32(actor + 0x18cu) != 3u) {
        u8* playerObj = botw::abi::call<u8*>(0x0367a1a0u, readGuestPtr(kPlayerMgrAddr));
        if (botw::abi::call<s32>(0x031b7fd0u, subRef) == 0) {
            u8* dispatchObj = readPtr(readGuestPtr(kGameModeMgrAddr) + 0x1cu);
            if (dispatchObj != nullptr) {
                botw::abi::call<void>(0x0379760cu, dispatchObj, readPtr(actionState + 0x00u), 0u);
            }
            if (playerObj != nullptr) {
                writeU32(playerObj + 0xb8u, readU32(playerObj + 0xb8u) & 0xfffbffffu);
                writeU32(actionState + 0x14u, readU32(actionState + 0x14u) & 0xfffffffeu);
            }
        } else if (playerObj != nullptr) {
            writeU32(playerObj + 0xb8u, readU32(playerObj + 0xb8u) | 0x00040000u);
            writeU32(actionState + 0x14u, readU32(actionState + 0x14u) | 1u);
        }
        actor = readPtr(actionState + 0x00u);
    }

    const u32 stateKind = readU32(actor + 0x18cu);
    if (stateKind == 0u || stateKind == 1u || botw::abi::call<s32>(0x031b7ff0u, subRef) != 0) {
        u8* eventMgr = readGuestPtr(kEventFlagMgrAddr);
        if (eventMgr != nullptr) {
            writeU32(eventMgr + 0x160u, readU32(eventMgr + 0x160u) | 0x00800000u);
        }
        writeU32(readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0xccu, 2u);
    }

    actor = readPtr(actionState + 0x00u);
    if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 1u &&
        botw::abi::call<s32>(0x031b8364u, subRef) == 0) {
        botw::abi::call<void>(0x0333b1e0u, 0u);
        writeU32(actionState + 0x14u, readU32(actionState + 0x14u) | 0x800u);
    }

    actor = readPtr(actionState + 0x00u);
    if (readU32(actor + 0x18cu) != 3u) {
        u8* uiMgr = readGuestPtr(kUiFlagMgrAddr);
        callAssureTerm(guestAdd(actor, 0x08u));
        writeU32(uiMgr + kUiStateOffset, readU32(actor + 0x08u));
        u8* flagsPtr = readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x08u;
        writeU32(flagsPtr, readU32(flagsPtr) | 0x2000u);
        flagsPtr = readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x08u;
        writeU32(flagsPtr, readU32(flagsPtr) & 0xffffff7fu);
        flagsPtr = readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x08u;
        writeU32(flagsPtr, readU32(flagsPtr) & 0xfffffeffu);
    }

    actor = readPtr(actionState + 0x00u);
    if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 1u) {
        u8* modeMgr = readGuestPtr(kGameModeMgrAddr);
        writeU32(modeMgr + 0x60u, readU32(modeMgr + 0x60u) & 0xfffffeffu);
        u8* modeSub = readPtr(readGuestPtr(kGameModeMgrAddr) + 0x54u);
        if (modeSub != nullptr) {
            writeU8(modeSub + 0xb6u, 1u);
        }
        writeGuestU8(kGlobalFlagByteAAddr, 1u);
    }

    actor = readPtr(actionState + 0x00u);
    if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 0u) {
        writeGuestU8(kGlobalFlagByteBAddr, 1u);
    }

    actor = readPtr(actionState + 0x00u);
    if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 1u) {
        botw::abi::call<void>(0x02dcdfc0u, actionState, 0u);
    }

    actor = readPtr(actionState + 0x00u);
    const u32 postKind = readU32(actor + 0x18cu);
    if (postKind == 0u || postKind == 1u) {
        u8* sceneObj = readGuestPtr(kSceneFlagObjAddr);
        if (sceneObj != nullptr) {
            u8* worldMgr = readGuestPtr(kWorldStateMgrAddr);
            if (worldMgr != nullptr && readPtr(worldMgr + 0xfcu) != nullptr) {
                u8* flagEntry = botw::abi::call<u8*>(0x036f3c04u, sceneObj);
                botw::abi::call<void>(0x036ff48cu, flagEntry);
            }
        }
    }

    const u8 nul = readGuestU8(kNullCharAddr);
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed118u, nul)) {
        writeGlobalGetterByte(0x033d36d8u, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed124u, nul)) {
        writeGlobalGetterByte(0x033d36e4u, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed130u, nul)) {
        writeGlobalGetterByte(0x033d36e4u, 1u);
        writeGlobalGetterByte(0x033d36f0u, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    const u8* nameChars = readPtr(actor + 0x08u);
    if (startsWithGuestString(nameChars, 0x101ed13cu, nul) ||
        startsWithGuestString(nameChars, 0x101ed148u, nul) ||
        startsWithGuestString(nameChars, 0x101ed154u, nul)) {
        writeGlobalGetterByte(0x035adb24u, 1u);
        writeGlobalGetterByte(0x035c1eb4u, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed160u, nul)) {
        writeGlobalGetterByte(0x037025f8u, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed16cu, nul)) {
        writeGlobalGetterByte(0x036648d4u, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    nameChars = readPtr(actor + 0x08u);
    if (startsWithGuestString(nameChars, 0x101ed178u, nul) ||
        startsWithGuestString(nameChars, 0x101ed184u, nul)) {
        writeGlobalGetterByte(0x0366473cu, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed190u, nul)) {
        writeGlobalGetterByte(0x03702610u, 1u);
        writeGlobalGetterByte(0x033d3708u, 1u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed19cu, nul)) {
        writeGlobalGetterByte(0x033d36fcu, 1u);
    }

    actor = readPtr(actionState + 0x00u);
    if (safeStringEquals(guestAdd(actor, 0x08u), 0x101ed1a8u, nul)) {
        setEventFlagBitZero(1u);
    }

    actor = readPtr(actionState + 0x00u);
    u8* vecMgr = readGuestPtr(kVecResetMgrAddr);
    if ((readU32(actor + 0x278u) & 0x00040000u) != 0u) {
        writeU32(vecMgr + 0x2d8u, readU32(actor + 0x178u));
        writeU32(vecMgr + 0x2dcu, readU32(actor + 0x188u));
        writeU32(vecMgr + 0x2d4u, readU32(actor + 0x168u));
    } else {
        setVec3FromZeroBits(vecMgr, readGuestU32(kZeroFloatAddr));
    }
#else
    (void)actionState;
#endif
}

void finishActorStateAction_02dd6a64(u8* actionState, u32 isActive) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ddb044;

    u8* actor = readPtr(actionState + 0x00u);
    if (readU32(actor + 0x18cu) == 3u) {
        return;
    }

    if (readU32(actor + 0x18cu) != 3u && (readU32(actionState + 0x14u) & 1u) != 0u) {
        u8* playerObj = botw::abi::call<u8*>(0x0367a1a0u, readGuestPtr(kPlayerMgrAddr));
        if (playerObj != nullptr) {
            writeU32(playerObj + 0xb8u, readU32(playerObj + 0xb8u) & 0xfffbffffu);
        }
    }

    const u32 zeroBits = readGuestU32(kZeroFloatAddr);
    const f32 zeroVal = readGuestF32(kZeroFloatAddr);
    u32 flags = readU32(actionState + 0x14u);
    if ((flags & 0x80u) != 0u) {
        botw::abi::call<void>(0x031d64c8u, readPtr(actionState + 0x00u));
        flags = readU32(actionState + 0x14u);
        if ((flags & 0x10000u) != 0u) {
            botw::GuestLocal<std::array<u8, 12>> vecStorage;
            u8* vecPtr = vecStorage.ptr()->data();
            writeU32(vecPtr + 0x00u, zeroBits);
            writeU32(vecPtr + 0x04u, zeroBits);
            writeU32(vecPtr + 0x08u, zeroBits);
            botw::abi::call<void>(0x02e1ae4cu, vecPtr, 0u);
            botw::abi::call<void>(0x02ea24e0u, readGuestPtr(kGlobalEffectMgrAddr), vecPtr);
            writeU8(readGuestPtr(kGlobalEffectMgrAddr) + 0x37cu, 0u);
            flags = readU32(actionState + 0x14u) & 0xfffeffffu;
            writeU32(actionState + 0x14u, flags);
        }
    }

    if ((flags & 0x1000u) != 0u && readGuestPtr(kWorldStateMgrAddr) != nullptr) {
        writeS32(readGuestPtr(kWorldStateMgrAddr) + 0x188u, isActive != 0u ? 0 : -8);
        flags = readU32(actionState + 0x14u) & 0xffffefffu;
        writeU32(actionState + 0x14u, flags);
        if (isActive != 0u) {
            writeU32(readGuestPtr(kWorldStateMgrAddr) + 0x18u, 1u);
        }
    }

    if ((readU32(actionState + 0x14u) & 0x200u) != 0u) {
        botw::abi::call<void>(0x02dce9acu, actionState);
    }

    if ((readU32(actionState + 0x14u) & 0x800u) != 0u) {
        botw::abi::call<void>(0x0333b1e0u, 1u);
    }

    if (isActive != 0u) {
        actor = readPtr(actionState + 0x00u);
        u8* sub = guestAdd(actor, 0x1c4u);
        if ((readU32(actionState + 0x14u) & 0x100u) != 0u && (readU32(actor + 0x278u) & 4u) != 0u) {
            if (readU8(sub + 0x6cu) != 0u) {
                const f32 duration = readF32(sub + 0x4cu);
                u8* camMgr = readGuestPtr(kCameraMgrAddr);
                const u8 useNull = readU8(camMgr + kCameraSubOffset + 0x3f78u);
                u8* camTarget =
                    useNull == 0u ? readPtr(camMgr + kCameraSubOffset + 0x3f6cu) : nullptr;
                u8* camVtbl = readPtr(camTarget);
                if (duration > zeroVal) {
                    const f32 scaledDuration = duration * readGuestF32(0x101ed408u);
                    botw::abi::call<void>(readU32(camVtbl + 0x1cu), scaledDuration, zeroVal,
                                          camTarget, guestAdd(sub, 0x1cu), guestAdd(sub, 0x28u),
                                          0u);
                } else {
                    botw::abi::call<void>(readU32(camVtbl + 0x24u), camTarget, guestAdd(sub, 0x1cu),
                                          guestAdd(sub, 0x28u), 0u);
                }
            }
        } else {
            u8* camHolder = readPtr(readGuestPtr(kCameraMgrAddr) + kCameraSubOffset + 0x3f70u);
            u8* mat = botw::abi::call<u8*>(readU32(readPtr(camHolder) + 0x29cu), camHolder);
            const u32 posXBits = readU32(mat + 0x204u);
            const f32 posY = readF32(mat + 0x214u) + readGuestF32(0x101ed40cu);
            const u32 posZBits = readU32(mat + 0x224u);

            botw::GuestLocal<std::array<u8, 12>> targetPosStorage;
            u8* targetPos = targetPosStorage.ptr()->data();
            writeU32(targetPos + 0x00u, posXBits);
            writeF32(targetPos + 0x04u, posY);
            writeU32(targetPos + 0x08u, posZBits);

            u8* camMgr = readGuestPtr(kCameraMgrAddr);
            const u8 useNull = readU8(camMgr + kCameraSubOffset + 0x3f78u);
            u8* camTarget = useNull == 0u ? readPtr(camMgr + kCameraSubOffset + 0x3f6cu) : nullptr;
            botw::abi::call<void>(readU32(readPtr(camTarget) + 0x34u), camTarget, targetPos, 0u);
        }
    }

    actor = readPtr(actionState + 0x00u);
    if (readU32(actor + 0x18cu) != 3u) {
        writeU32(readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset, 0u);
        actor = readPtr(actionState + 0x00u);
        if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 1u) {
            writeU32(readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x04u, 1u);
        }
        u8* flagsPtr = readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x08u;
        writeU32(flagsPtr, readU32(flagsPtr) & 0xffffdfffu);
        flagsPtr = readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x08u;
        writeU32(flagsPtr, readU32(flagsPtr) & 0xffffbfffu);
        flagsPtr = readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x08u;
        writeU32(flagsPtr, readU32(flagsPtr) | 0x80u);
        flagsPtr = readGuestPtr(kUiFlagMgrAddr) + kUiStateOffset + 0x08u;
        writeU32(flagsPtr, readU32(flagsPtr) | 0x100u);
    }

    actor = readPtr(actionState + 0x00u);
    if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 1u) {
        u8* modeMgr = readGuestPtr(kGameModeMgrAddr);
        writeU32(modeMgr + 0x60u, readU32(modeMgr + 0x60u) | 0x100u);
        u8* modeSub = readPtr(readGuestPtr(kGameModeMgrAddr) + 0x54u);
        if (modeSub != nullptr) {
            writeU8(modeSub + 0xb6u, 0u);
        }
        writeGuestU8(kGlobalFlagByteAAddr, 0u);
    }

    actor = readPtr(actionState + 0x00u);
    if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 0u) {
        writeGuestU8(kGlobalFlagByteBAddr, 0u);
    }

    actor = readPtr(actionState + 0x00u);
    if (botw::abi::call<u32>(readU32(readPtr(actor) + 0x34u), actor) == 1u) {
        botw::abi::call<void>(0x02dcdfc0u, actionState, 1u);
    }

    const u8 nul = readGuestU8(kNullCharAddr);
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed410u, nul)) {
        writeGlobalGetterByte(0x033d36d8u, 0u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed41cu, nul)) {
        writeGlobalGetterByte(0x033d36e4u, 0u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed428u, nul)) {
        writeGlobalGetterByte(0x033d36e4u, 0u);
        writeGlobalGetterByte(0x033d36f0u, 0u);
        u8* sceneObj = readGuestPtr(kSceneFlagObjAddr);
        if (sceneObj != nullptr) {
            u8* worldMgr = readGuestPtr(kWorldStateMgrAddr);
            if (worldMgr != nullptr && readPtr(worldMgr + 0xfcu) != nullptr) {
                u8* flagEntry = botw::abi::call<u8*>(0x036f3c04u, sceneObj);
                writeU32(flagEntry + 0x04u, readU32(flagEntry + 0x04u) | 1u);
            }
        }
    }
    actor = readPtr(actionState + 0x00u);
    const u8* nameChars = readPtr(actor + 0x08u);
    if (startsWithGuestString(nameChars, 0x101ed434u, nul) ||
        startsWithGuestString(nameChars, 0x101ed440u, nul) ||
        startsWithGuestString(nameChars, 0x101ed44cu, nul)) {
        writeGlobalGetterByte(0x035adb24u, 0u);
        writeGlobalGetterByte(0x035c1eb4u, 0u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed458u, nul)) {
        writeGlobalGetterByte(0x037025f8u, 0u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed464u, nul)) {
        writeGlobalGetterByte(0x036648d4u, 0u);
    }
    actor = readPtr(actionState + 0x00u);
    nameChars = readPtr(actor + 0x08u);
    if (startsWithGuestString(nameChars, 0x101ed470u, nul) ||
        startsWithGuestString(nameChars, 0x101ed47cu, nul)) {
        writeGlobalGetterByte(0x0366473cu, 0u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed488u, nul)) {
        writeGlobalGetterByte(0x03702610u, 0u);
        writeGlobalGetterByte(0x033d3708u, 0u);
    }
    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed494u, nul)) {
        writeGlobalGetterByte(0x033d36fcu, 0u);
    }

    actor = readPtr(actionState + 0x00u);
    if (safeStringEquals(guestAdd(actor, 0x08u), 0x101ed4a0u, nul)) {
        setEventFlagBitZero(0u);
    }

    actor = readPtr(actionState + 0x00u);
    if (startsWithGuestString(readPtr(actor + 0x08u), 0x101ed4acu, nul)) {
        writeGlobalGetterByte(0x035c1eb4u, 0u);
    }

    actor = readPtr(actionState + 0x00u);
    if ((readU32(actor + 0x278u) & 0x00040000u) != 0u) {
        setVec3FromZeroBits(readGuestPtr(kVecResetMgrAddr), zeroBits);
    }

    u8* eventMgr = readGuestPtr(kEventFlagMgrAddr);
    if (eventMgr != nullptr) {
        botw::abi::call<void>(0x0340b104u, eventMgr, guestAdd(readPtr(actionState + 0x00u), 0x08u));
    }
#else
    (void)actionState;
    (void)isActive;
#endif
}

void endActorStateAction_02dd6244(u8* actionState) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ddb044;

    const u32 targetHandle = botw::abi::call<u32>(0x031d20b4u, readPtr(actionState + 0x00u));
    botw::abi::call<void>(0x02dcd1e0u, actionState);

    u8* actor = readPtr(actionState + 0x00u);
    if (readU32(actor + 0x18cu) != 3u) {
        u8* hintMgr = readGuestPtr(kActorHintMgrAddr);
        if (hintMgr != nullptr) {
            if (botw::abi::call<s32>(0x035fd78cu, hintMgr) != 0) {
                botw::abi::call<void>(0x035feca4u, readGuestPtr(kActorHintMgrAddr), 0u);
            }
            actor = readPtr(actionState + 0x00u);
        }
        const u32 soundArg = botw::abi::call<u32>(0x02dcdea8u, actionState);
        u8* soundTarget = readPtr(readGuestPtr(kSoundTargetMgrAddr) + 0x4cu);
        botw::abi::call<void>(0x035744ccu, soundTarget, guestAdd(actor, 0x08u),
                              guestAdd(actor, 0x54u), soundArg);
        if ((readU32(actionState + 0x14u) & 0x100u) != 0u) {
            u8* playerObj = readGuestPtr(kPlayerMgrAddr);
            if (playerObj != nullptr) {
                botw::abi::call<void>(0x0367a140u, playerObj);
            }
        }
        actor = readPtr(actionState + 0x00u);
    }

    if ((readU32(actor + 0x278u) & 0x800u) != 0u) {
        u8* flagSlot = readPtr(readPtr(readGuestPtr(kWorldStateMgrAddr) + 0x11cu) + 0x88u);
        writeU16(flagSlot, static_cast<u16>(readU16(flagSlot) | 0x10u));
    }

    const u8 nul = readGuestU8(kNullCharAddr);
    constexpr std::array<u32, 5> kFlagNameLiterals = {
        0x101ed38cu, 0x101ed398u, 0x101ed3a4u, 0x101ed3b0u, 0x101ed3bcu,
    };
    bool matchedFlagName = false;
    for (u32 literalAddr : kFlagNameLiterals) {
        if (safeStringEquals(guestAdd(readPtr(actionState + 0x00u), 0x08u), literalAddr, nul)) {
            matchedFlagName = true;
            break;
        }
    }
    if (matchedFlagName) {
        u8* flagSlot = readPtr(readPtr(readGuestPtr(kWorldStateMgrAddr) + 0x11cu) + 0x88u);
        writeU16(flagSlot, static_cast<u16>(readU16(flagSlot) | 0x10u));
    }

    constexpr std::array<u32, 4> kNotifyNameLiterals = {
        0x101ed3c8u,
        0x101ed3d4u,
        0x101ed3e0u,
        0x101ed3ecu,
    };
    bool matchedNotifyName = false;
    for (u32 literalAddr : kNotifyNameLiterals) {
        if (safeStringEquals(guestAdd(readPtr(actionState + 0x00u), 0x08u), literalAddr, nul)) {
            matchedNotifyName = true;
            break;
        }
    }
    if (matchedNotifyName) {
        u8* targetInfo = botw::abi::call<u8*>(0x031d20b4u, readPtr(actionState + 0x00u));
        if (safeStringCopyEquals(guestAdd(targetInfo, 0x24u), 0x101ed3f8u, nul)) {
            u8* playerMgr = readGuestPtr(kPlayerActorMgrAddr);
            if (playerMgr != nullptr) {
                u8* playerActor = botw::abi::call<u8*>(0x02d497c4u, playerMgr);
                if (playerActor != nullptr) {
                    botw::abi::call<void>(readU32(readPtr(playerActor + 0xe8u) + 0x9bcu),
                                          playerActor, 1u);
                }
            }
        }
    }

    if (readU32(readPtr(actionState + 0x00u) + 0x18cu) != 3u) {
        botw::abi::call<void>(0x02dc882cu, readGuestPtr(kInputFlagObjAddr));
    }
    u8* inputFlagObj = readGuestPtr(kInputFlagObjAddr);
    writeU16(inputFlagObj + 0xe8u, static_cast<u16>(readU16(inputFlagObj + 0xe8u) & 0xfffdu));

    botw::abi::call<void>(0x0339227cu);
    u8* resolvedActor = botw::abi::call<u8*>(0x031e0740u, targetHandle);
    const bool hasTag = resolvedActor != nullptr &&
                        botw::abi::call<s32>(0x03394870u, resolvedActor, 0xf9c66decu) != 0;
    if (!hasTag && botw::abi::call<s32>(0x02ddf3b8u, targetHandle) != 0) {
        u8* playerActor = botw::abi::call<u8*>(0x02d497c4u, readGuestPtr(kPlayerActorMgrAddr));
        botw::abi::call<void>(0x02ddf718u, readPtr(playerActor + 0x3d8u), 0x08000079u);
    }

    u8* endResetObj = readGuestPtr(kEndResetObjAddr);
    if (endResetObj != nullptr) {
        writeU8(endResetObj + 0xffu, 0u);
        writeU8(endResetObj + 0x100u, 0u);
    }
#else
    (void)actionState;
#endif
}

u8* constructActorStateAction_02dcf780(u8* self, u32 heap, u32 actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ddb044;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kOperatorNewAddr, 0x398u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::abi::call<void>(kActionBaseCtorAddr, self, heap, actor);
    writeU32(self + 0x04u, kActionBaseVtableAddr);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x3cu, 0u);

    const u8 nul = readGuestU8(kNullCharAddr);
    if (guestAdd(self, 0x48u) == nullptr) {
        botw::abi::call<void>(kOperatorNewAddr, 0x0cu);
    }
    initFixedSafeString(guestAdd(self, 0x5cu), 0x180u, kFixedStr180BaseVtableAddr,
                        kFixedStr180VtableAddr, nul);

    if (guestAdd(self, 0x1e8u) == nullptr) {
        botw::abi::call<void>(kOperatorNewAddr, 0x0cu);
    }
    initFixedSafeString(guestAdd(self, 0x1f4u), 0x80u, kFixedStr80BaseVtableAddr,
                        kFixedStr80VtableAddr, nul);
    initFixedSafeString(guestAdd(self, 0x280u), 0x80u, kFixedStr80BaseVtableAddr,
                        kFixedStr80VtableAddr, nul);
    initFixedSafeString(guestAdd(self, 0x30cu), 0x80u, kFixedStr80BaseVtableAddr,
                        kFixedStr80VtableAddr, nul);

    u8* rawSub = botw::abi::call<u8*>(kOperatorNewHeapAddr, 0x18u, heap, 4u);
    u8* subObj =
        rawSub != nullptr ? botw::abi::call<u8*>(kActionAllocSubCtorAddr, rawSub) : nullptr;
    writePtr(self + 0x44u, subObj);

    botw::GuestLocal<std::array<u8, 8>> initParamStorage;
    u8* initParam = initParamStorage.ptr()->data();
    writeU32(initParam + 0x00u, heap);
    writeU32(initParam + 0x04u, 0x400u);
    botw::abi::call<void>(kActionAllocSubInitAddr, readPtr(self + 0x44u), initParam);

    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x20u, readGuestU32(kZeroFloatAddr));
    writeU32(self + 0x1cu, 0u);

    if (readGuestU32(kStaticTableInitGuardAddr) == 0u) {
        writeGuestU32(kStaticTableInitGuardAddr, 1u);
        writeGuestU32(kStaticTablePtrAddr, 0u);
    }
    if (readGuestU32(kStaticTablePtrAddr) == 0u) {
        u8* lockObj = botw::abi::call<u8*>(kGlobalLockAcquireAddr);
        botw::abi::call<void>(kGlobalMutexLockAddr, lockObj);
        if (readGuestU32(kStaticTablePtrAddr) == 0u) {
            u8* staticNameBuf = guestPtr(kStaticNameBufAddr);
            if (readGuestU32(kStaticNameInitGuardAddr) == 0u) {
                writeGuestU32(kStaticNameInitGuardAddr, 1u);
                writePtr(staticNameBuf + 0x00u, guestPtr(kStaticNameCharsAddr));
                writeU32(staticNameBuf + 0x04u, kBufferedSafeStringVtableAddr);
                writeU32(staticNameBuf + 0x08u, 0x68u);
                botw::abi::call<void>(kBufferedSafeStringAssureTermAddr, staticNameBuf);
                writeU32(staticNameBuf + 0x04u, kFixedStr68BaseVtableAddr);

                botw::GuestLocal<std::array<u8, 8>> defaultNameStorage;
                u8* defaultName = defaultNameStorage.ptr()->data();
                writeU32(defaultName + 0x00u, kDefaultNameLiteralAddr);
                writeU32(defaultName + 0x04u, kSafeStringVtableAddr);
                copyToBufferedSafeString(staticNameBuf, defaultName, nul);
                writeU32(staticNameBuf + 0x04u, kFixedStr68VtableAddr);
                botw::abi::call<void>(kRegisterAtExitAddr, guestPtr(kStaticNameAtExitSlotAddr));
            }
            callAssureTerm(staticNameBuf);
            if (boundedStringLenOrLimit(readPtr(staticNameBuf + 0x00u), nul) == 0x67u) {
                callAssureTerm(staticNameBuf);
                botw::abi::call<void>(kInitStringTableAddr, guestPtr(kStaticTableDataAddr),
                                      readPtr(staticNameBuf + 0x00u), 8u);
            }
            writeGuestU32(kStaticTablePtrAddr, kStaticTableDataAddr);
        }
        botw::abi::call<void>(kGlobalMutexUnlockAddr, lockObj);
    }

    botw::GuestLocal<std::array<u8, 8>> entryNameStorage;
    u8* entryName = entryNameStorage.ptr()->data();
    writeU32(entryName + 0x00u, readU32(readGuestPtr(kStaticTablePtrAddr)));
    writeU32(entryName + 0x04u, kSafeStringVtableAddr);
    copyToBufferedSafeString(guestAdd(self, 0x5cu), entryName, nul);

    botw::abi::call<void>(kActionInitPostAddr, self);
    return self;
#else
    (void)self;
    (void)heap;
    (void)actor;
    return nullptr;
#endif
}

BOTW_EXPORT(0x02dd6a64, &finishActorStateAction_02dd6a64);
BOTW_EXPORT(0x02dd3468, &beginActorStateAction_02dd3468);
BOTW_EXPORT(0x02dd6244, &endActorStateAction_02dd6244);
BOTW_EXPORT(0x02dcf780, &constructActorStateAction_02dcf780);

} // namespace uking
