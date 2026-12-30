#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <cstdint>
#include <utility>

namespace {

constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;

constexpr u32 kFixedStr32BaseVtbl = 0x101c3808u;
constexpr u32 kFixedStr32DerivedVtbl = 0x101c3838u;
constexpr u32 kFixedStr64BaseVtbl = 0x101c3738u;
constexpr u32 kFixedStr64DerivedVtbl = 0x101c3768u;
constexpr u32 kFixedStr256BaseVtbl = 0x101c3870u;
constexpr u32 kFixedStr256DerivedVtbl = 0x101c38a0u;

constexpr u32 kTaskRttiVtblAddr = 0x101c38e8u;
constexpr u32 kTaskTailVtblA = 0x101c38f8u;
constexpr u32 kTaskTailVtblB = 0x101c3918u;

constexpr u32 kTaskClassAOuterVtbl = 0x101c3c44u;
constexpr u32 kTaskClassAInnerVtbl = 0x101c3b0cu;
constexpr u32 kTaskClassBOuterVtbl = 0x101c3cacu;
constexpr u32 kTaskClassBInnerVtbl = 0x101c3a3cu;
constexpr u32 kTaskClassCOuterVtbl = 0x101c3d14u;
constexpr u32 kTaskClassCInnerVtbl = 0x101c3aa4u;

constexpr u32 kGlobalFlag3e6a = 0x10463e6au;
constexpr u32 kGlobalFlag3e6c = 0x10463e6cu;
constexpr u32 kGlobalSceneMgrAddr = 0x10463ea0u;
constexpr u32 kGlobalSceneLogAddr = 0x10463f64u;
constexpr u32 kGlobalStageTableAddr = 0x10463f74u;
constexpr u32 kGlobalUiStateAddr = 0x104640c0u;
constexpr u32 kGlobalSceneFlagMgrAddr = 0x1046419cu;

constexpr u32 kRttiGuardAAddr = 0x10490c4cu;
constexpr u32 kRttiObjAAddr = 0x10490c50u;
constexpr u32 kRttiGuardBAddr = 0x10490c54u;
constexpr u32 kRttiObjBAddr = 0x10490c58u;
constexpr u32 kRttiGuardCAddr = 0x10490c5cu;
constexpr u32 kRttiObjCAddr = 0x10490c60u;

constexpr u32 kSaveOverlaySceneNameAddr = 0x10513550u;
constexpr u32 kDefaultPosVecAddr = 0x10549dd0u;
constexpr u32 kDefaultFloatConstAddr = 0x101c3fe0u;

constexpr u32 kFnIsTransitionActive = 0x02c340ccu;
constexpr u32 kFnSubmitTransitionTask = 0x02c340d8u;
constexpr u32 kFnStartSaveOverlayTask = 0x02c3630cu;
constexpr u32 kFnStartUiDialogTask = 0x02c36454u;
constexpr u32 kFnSetOverlayBusy = 0x02c2289cu;
constexpr u32 kFnGetSceneMgrToken = 0x02c28a88u;
constexpr u32 kFnInitTaskBase = 0x02c4f964u;
constexpr u32 kFnConstructSafeString = 0x02c3ef18u;
constexpr u32 kFnSafeStringEquals = 0x02c3ef68u;
constexpr u32 kFnDestroyTrivialObject = 0x02c3eec8u;
constexpr u32 kFnResetFixedSafeString = 0x02c3f050u;
constexpr u32 kFnCopyVec3 = 0x02c3f064u;
constexpr u32 kFnCopyBufSafeStr32 = 0x02c3f168u;
constexpr u32 kFnCopyBufSafeStr256 = 0x02c3f360u;
constexpr u32 kFnCopyBufSafeStr64 = 0x02c3f51cu;
constexpr u32 kFnAllocFallbackTask = 0x02c3f880u;
constexpr u32 kFnGetTaskInnerA = 0x02c3fc0cu;
constexpr u32 kFnGetTaskInnerB = 0x02c3fc1cu;
constexpr u32 kFnAllocUiNodeObj = 0x02c3ffb4u;
constexpr u32 kFnRecordSceneTarget = 0x02da7db4u;
constexpr u32 kFnFindStageEntry = 0x02da9c70u;
constexpr u32 kFnResolveStageName = 0x02da9c78u;
constexpr u32 kFnNotifySceneFlag = 0x02de6534u;
constexpr u32 kFnNotifyUiTransition = 0x02e19454u;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnOperatorNewHeap = 0x0308e5a0u;
constexpr u32 kFnBufferedAssureTerm = 0x030b0fbcu;
constexpr u32 kFnOsBlockMove = 0x04004fd0u;

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

inline u8* addGuestOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return guestPtr(guestAddrOf(base) + offset);
#else
    return base ? (base + offset) : nullptr;
#endif
}

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

inline s32 readS32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *ptr = val;
#else
    (void)ptr;
    (void)val;
#endif
}

inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, botw::host_to_guest(val));
#else
    (void)ptr;
    (void)val;
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

struct ActUnit02c3e71cSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

inline void callSafeStringAssureTerm(u8* safeStr) {
    const u32 vtable = readU32(addGuestOffset(safeStr, 4u));
    callVoid(readGuestU32(vtable + 0x1cu), safeStr);
}

inline bool safeStringEqualsLiteral(u8* lhsSafeStr, u32 literalAddr) {
    botw::GuestLocal<ActUnit02c3e71cSafeString> rhs;
    rhs->cstr = literalAddr;
    rhs->vtable = kSafeStringVtblAddr;
    callSafeStringAssureTerm(lhsSafeStr);
    callSafeStringAssureTerm(lhsSafeStr);
    const u32 lhsRaw = readU32(lhsSafeStr);
    callSafeStringAssureTerm(reinterpret_cast<u8*>(rhs.ptr()));
    const u32 rhsRaw = static_cast<u32>(rhs->cstr);
    if (lhsRaw == rhsRaw) {
        return true;
    }
    const u8 nul = readGuestU8(kNullCharAddr);
    const u8* lhsBytes = readPtr(lhsSafeStr);
    const u8* rhsBytes = guestPtr(static_cast<u32>(rhs->cstr));
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 c1 = readU8(addGuestOffset(const_cast<u8*>(lhsBytes), i));
        const u8 c2 = readU8(addGuestOffset(const_cast<u8*>(rhsBytes), i));
        if (c1 != c2) {
            return false;
        }
        if (c1 == nul) {
            return true;
        }
    }
    return false;
}

inline bool cstrStartsWith(const u8* str, u32 prefixAddr, u8 nul) {
    u32 idx = 0u;
    const u8 first = readGuestU8(prefixAddr);
    if (first == nul) {
        return true;
    }
    u8 ch = first;
    while (true) {
        if (readU8(addGuestOffset(const_cast<u8*>(str), idx)) != ch) {
            return false;
        }
        ++idx;
        ch = readGuestU8(prefixAddr + idx);
        if (ch == nul) {
            return true;
        }
    }
}

inline void copyToBufferedSafeString(u8* dstBufStr, u8* srcSafeStr) {
    const u32 dstRaw = readU32(dstBufStr);
    callSafeStringAssureTerm(srcSafeStr);
    const u32 srcRaw = readU32(srcSafeStr);
    if (dstRaw == srcRaw) {
        return;
    }
    callSafeStringAssureTerm(srcSafeStr);
    const u8 nul = readGuestU8(kNullCharAddr);
    const u8* scan = readPtr(srcSafeStr);
    s32 length = 0;
    if (readU8(scan) != nul) {
        while (true) {
            ++length;
            if (length > 0x80000) {
                length = 0;
                break;
            }
            scan = addGuestOffset(const_cast<u8*>(scan), 1u);
            if (readU8(scan) == nul) {
                break;
            }
        }
    }
    const s32 bufSize = readS32(addGuestOffset(dstBufStr, 8u));
    if (length >= bufSize) {
        length = bufSize - 1;
    }
    callVoid(kFnOsBlockMove, guestPtr(dstRaw), guestPtr(srcRaw), static_cast<u32>(length), 0u);
    writeU8(guestPtr(dstRaw + static_cast<u32>(length)), nul);
}

inline void copyLiteralToBufferedSafeString(u8* dstBufStr, u32 literalAddr) {
    botw::GuestLocal<ActUnit02c3e71cSafeString> tmp;
    tmp->cstr = literalAddr;
    tmp->vtable = kSafeStringVtblAddr;
    copyToBufferedSafeString(dstBufStr, reinterpret_cast<u8*>(tmp.ptr()));
}

inline void initFixedSafeString(u8* str, u32 totalSize, u32 cap, u32 baseVtbl, u32 derivedVtbl) {
    if (str == nullptr) {
        str = callPtr(kFnOperatorNew, totalSize);
        if (str == nullptr) {
            return;
        }
    }
    writeU32(addGuestOffset(str, 4u), kSafeStringVtblAddr);
    writeU32(str, guestAddrOf(str) + 12u);
    writeU32(addGuestOffset(str, 4u), kBufferedSafeStringVtblAddr);
    writeU32(addGuestOffset(str, 8u), cap);
    callVoid(kFnBufferedAssureTerm, str);
    writeU32(addGuestOffset(str, 4u), baseVtbl);
    writeU8(readPtr(str), readGuestU8(kNullCharAddr));
    writeU32(addGuestOffset(str, 4u), derivedVtbl);
}

inline u8* constructTaskClassA() {
    u8* mgr = readGuestPtr(kGlobalSceneMgrAddr);
    u8* heap = readPtr(addGuestOffset(mgr, 500u));
    if (heap == nullptr) {
        writeU32(guestPtr(8u), callU32(kFnGetSceneMgrToken, mgr));
        return nullptr;
    }
    u8* obj = callPtr(kFnOperatorNewHeap, 0x1d8u, heap, 4u);
    if (obj == nullptr) {
        writeU32(guestPtr(8u), callU32(kFnGetSceneMgrToken, readGuestPtr(kGlobalSceneMgrAddr)));
        return nullptr;
    }
    callVoid(kFnInitTaskBase, obj);
    writeU32(addGuestOffset(obj, 4u), kTaskClassAOuterVtbl);
    u8* inner = addGuestOffset(obj, 8u);
    if (inner == nullptr) {
        inner = callPtr(kFnOperatorNew, 0x1c4u);
    }
    if (inner != nullptr) {
        writeU32(addGuestOffset(inner, 8u), 0u);
        writeU32(inner, 0u);
        writeU32(addGuestOffset(inner, 4u), kTaskClassAInnerVtbl);
        initFixedSafeString(addGuestOffset(inner, 12u), 0x10cu, 0x100u, kFixedStr256BaseVtbl,
                            kFixedStr256DerivedVtbl);
        initFixedSafeString(addGuestOffset(inner, 280u), 0x2cu, 0x20u, kFixedStr32BaseVtbl,
                            kFixedStr32DerivedVtbl);
        initFixedSafeString(addGuestOffset(inner, 324u), 0x2cu, 0x20u, kFixedStr32BaseVtbl,
                            kFixedStr32DerivedVtbl);
        initFixedSafeString(addGuestOffset(inner, 368u), 0x2cu, 0x20u, kFixedStr32BaseVtbl,
                            kFixedStr32DerivedVtbl);
        writeU8(addGuestOffset(inner, 412u), 0u);
        if (addGuestOffset(inner, 416u) == nullptr) {
            callPtr(kFnOperatorNew, 12u);
        }
        if (addGuestOffset(inner, 428u) == nullptr) {
            callPtr(kFnOperatorNew, 12u);
        }
        writeU8(addGuestOffset(inner, 448u), 0u);
        writeU32(addGuestOffset(inner, 444u), 0xffffffffu);
        writeU32(addGuestOffset(inner, 440u), 0xffffff9du);
    }
    writeU8(addGuestOffset(obj, 464u), 0u);
    writeU32(addGuestOffset(obj, 460u), kTaskTailVtblA);
    writeU32(addGuestOffset(obj, 468u), kTaskTailVtblB);
    writeU32(addGuestOffset(obj, 8u),
             callU32(kFnGetSceneMgrToken, readGuestPtr(kGlobalSceneMgrAddr)));
    return obj;
}

inline u8* constructTaskClassBC(u32 outerVtbl, u32 innerVtbl, bool clearExtraByte) {
    u8* mgr = readGuestPtr(kGlobalSceneMgrAddr);
    u8* heap = readPtr(addGuestOffset(mgr, 500u));
    if (heap == nullptr) {
        writeU32(guestPtr(8u), callU32(kFnGetSceneMgrToken, mgr));
        return nullptr;
    }
    u8* obj = callPtr(kFnOperatorNewHeap, 500u, heap, 4u);
    if (obj == nullptr) {
        writeU32(guestPtr(8u), callU32(kFnGetSceneMgrToken, readGuestPtr(kGlobalSceneMgrAddr)));
        return nullptr;
    }
    callVoid(kFnInitTaskBase, obj);
    writeU32(addGuestOffset(obj, 4u), outerVtbl);
    u8* inner = addGuestOffset(obj, 8u);
    if (inner == nullptr) {
        inner = callPtr(kFnOperatorNew, 0x1e0u);
    }
    if (inner != nullptr) {
        writeU32(addGuestOffset(inner, 8u), 0u);
        writeU32(inner, 0u);
        writeU32(addGuestOffset(inner, 4u), innerVtbl);
        initFixedSafeString(addGuestOffset(inner, 12u), 0x2cu, 0x20u, kFixedStr32BaseVtbl,
                            kFixedStr32DerivedVtbl);
        initFixedSafeString(addGuestOffset(inner, 56u), 0x2cu, 0x20u, kFixedStr32BaseVtbl,
                            kFixedStr32DerivedVtbl);
        initFixedSafeString(addGuestOffset(inner, 100u), 0x10cu, 0x100u, kFixedStr256BaseVtbl,
                            kFixedStr256DerivedVtbl);
        initFixedSafeString(addGuestOffset(inner, 368u), 0x4cu, 0x40u, kFixedStr64BaseVtbl,
                            kFixedStr64DerivedVtbl);
        if (addGuestOffset(inner, 444u) == nullptr) {
            callPtr(kFnOperatorNew, 12u);
        }
        if (addGuestOffset(inner, 456u) == nullptr) {
            callPtr(kFnOperatorNew, 12u);
        }
        writeU8(addGuestOffset(inner, 476u), 0u);
        if (clearExtraByte) {
            writeU8(addGuestOffset(inner, 477u), 0u);
        }
        writeU32(addGuestOffset(inner, 472u), 0xffffffffu);
        writeU32(addGuestOffset(inner, 468u), 0xffffff9du);
    }
    writeU8(addGuestOffset(obj, 492u), 0u);
    writeU32(addGuestOffset(obj, 488u), kTaskTailVtblA);
    writeU32(addGuestOffset(obj, 496u), kTaskTailVtblB);
    writeU32(addGuestOffset(obj, 8u),
             callU32(kFnGetSceneMgrToken, readGuestPtr(kGlobalSceneMgrAddr)));
    return obj;
}

inline u32 checkDerivedRtti(u8* entry, u32 guardAddr, u32 rttiObjAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(rttiObjAddr, kTaskRttiVtblAddr);
    }
    const u32 vtbl = readU32(entry);
    return callU32(readGuestU32(vtbl + 0x0cu), entry, guestPtr(rttiObjAddr));
}

inline bool compareWithConstructedSafeString(u8* lhsSafeStr, u32 literalAddr) {
    botw::GuestLocal<ActUnit02c3e71cSafeString> tmp;
    u8* s = callPtr(kFnConstructSafeString, tmp.ptr(), guestPtr(literalAddr));
    const u32 eq = callU32(kFnSafeStringEquals, lhsSafeStr, s);
    callVoid(kFnDestroyTrivialObject, tmp.ptr(), 2u);
    return eq != 0u;
}

inline void copyLiteralViaFn(u32 copyFnAddr, u8* dstBufStr, u32 literalAddr) {
    botw::GuestLocal<ActUnit02c3e71cSafeString> tmp;
    u8* s = callPtr(kFnConstructSafeString, tmp.ptr(), guestPtr(literalAddr));
    callVoid(copyFnAddr, dstBufStr, s);
    callVoid(kFnDestroyTrivialObject, tmp.ptr(), 2u);
}

} // namespace

namespace uking {

void dispatchSceneTransitionByName_02c36948(u8* sceneName) {
    if (callU32(kFnIsTransitionActive) != 0u) {
        return;
    }

    bool isSpecial = safeStringEqualsLiteral(sceneName, 0x101c3f78u);
    if (!isSpecial) {
        const u8 nul = readGuestU8(kNullCharAddr);
        const u8* cstr = readPtr(sceneName);
        isSpecial =
            cstrStartsWith(cstr, 0x101c3f10u, nul) || cstrStartsWith(cstr, 0x101c3f14u, nul);
    }
    callVoid(kFnNotifySceneFlag, readGuestPtr(kGlobalSceneFlagMgrAddr), isSpecial ? 1u : 0u, 0u);

    u8* entry = callPtr(kFnFindStageEntry, readGuestPtr(kGlobalStageTableAddr), sceneName, 0u);
    if (entry == nullptr) {
        entry = callPtr(kFnFindStageEntry, readGuestPtr(kGlobalStageTableAddr), sceneName, 1u);
        if (entry == nullptr) {
            return;
        }
    }

    botw::GuestLocal<ActUnit02c3e71cSafeString> typeName;
    const u32 entryVtbl = readU32(entry);
    callVoid(readGuestU32(entryVtbl + 0x4cu), entry, typeName.ptr());
    callVoid(kFnSetOverlayBusy, 1u);
    writeGuestU8(kGlobalFlag3e6a, 1u);

    u8* const typeNamePtr = reinterpret_cast<u8*>(typeName.ptr());

    if (safeStringEqualsLiteral(typeNamePtr, 0x101c3f90u)) {
        if (checkDerivedRtti(entry, kRttiGuardAAddr, kRttiObjAAddr) == 0u) {
            entry = nullptr;
        }
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr),
                 addGuestOffset(entry, 12u));
        if (!safeStringEqualsLiteral(sceneName, 0x101c3f30u)) {
            u8* obj = constructTaskClassA();
            u8* inner = addGuestOffset(obj, 8u);
            copyToBufferedSafeString(addGuestOffset(inner, 280u), addGuestOffset(entry, 12u));
            copyToBufferedSafeString(addGuestOffset(inner, 324u), addGuestOffset(entry, 56u));
            copyToBufferedSafeString(addGuestOffset(inner, 12u), sceneName);
            copyToBufferedSafeString(addGuestOffset(inner, 368u), addGuestOffset(entry, 48u));
            writeU8(addGuestOffset(inner, 412u), readU8(addGuestOffset(entry, 44u)));
            writeU32(addGuestOffset(inner, 416u), readU32(addGuestOffset(entry, 20u)));
            writeU32(addGuestOffset(inner, 420u), readU32(addGuestOffset(entry, 24u)));
            writeU32(addGuestOffset(inner, 424u), readU32(addGuestOffset(entry, 28u)));
            writeU32(addGuestOffset(inner, 428u), readU32(addGuestOffset(entry, 32u)));
            writeU32(addGuestOffset(inner, 432u), readU32(addGuestOffset(entry, 36u)));
            writeU32(addGuestOffset(inner, 436u), readU32(addGuestOffset(entry, 40u)));
            writeU8(addGuestOffset(inner, 448u), 1u);
            callVoid(kFnSubmitTransitionTask, obj);
        }
        writeGuestU8(kGlobalFlag3e6c, 0u);
        callVoid(kFnDestroyTrivialObject, typeName.ptr(), 2u);
        return;
    }

    if (safeStringEqualsLiteral(typeNamePtr, 0x101c3f18u)) {
        if (checkDerivedRtti(entry, kRttiGuardBAddr, kRttiObjBAddr) == 0u) {
            entry = nullptr;
        }
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr),
                 addGuestOffset(entry, 16u));
        u8* obj = constructTaskClassBC(kTaskClassBOuterVtbl, kTaskClassBInnerVtbl, true);
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 12u), addGuestOffset(entry, 16u));
        copyToBufferedSafeString(addGuestOffset(inner, 56u), addGuestOffset(entry, 24u));
        copyToBufferedSafeString(addGuestOffset(inner, 100u), sceneName);
        copyToBufferedSafeString(addGuestOffset(inner, 368u), addGuestOffset(entry, 56u));
        writeU32(addGuestOffset(inner, 444u), readU32(addGuestOffset(entry, 32u)));
        writeU32(addGuestOffset(inner, 448u), readU32(addGuestOffset(entry, 36u)));
        writeU32(addGuestOffset(inner, 452u), readU32(addGuestOffset(entry, 40u)));
        writeU32(addGuestOffset(inner, 456u), readU32(addGuestOffset(entry, 44u)));
        writeU32(addGuestOffset(inner, 460u), readU32(addGuestOffset(entry, 48u)));
        writeU32(addGuestOffset(inner, 464u), readU32(addGuestOffset(entry, 52u)));
        writeU8(addGuestOffset(inner, 476u), 1u);
        writeU8(addGuestOffset(inner, 477u), readU8(addGuestOffset(entry, 12u)));
        const u8 uiFlag = readU8(addGuestOffset(readGuestPtr(kGlobalUiStateAddr), 0x6eeu));
        callVoid(kFnNotifyUiTransition, uiFlag == 0u ? 1u : 0u, 0u);
        callVoid(kFnSubmitTransitionTask, obj);
        writeGuestU8(kGlobalFlag3e6c, 0u);
        callVoid(kFnDestroyTrivialObject, typeName.ptr(), 2u);
        return;
    }

    if (safeStringEqualsLiteral(typeNamePtr, 0x101c3f48u)) {
        if (checkDerivedRtti(entry, kRttiGuardCAddr, kRttiObjCAddr) == 0u) {
            entry = nullptr;
        }
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr),
                 addGuestOffset(entry, 12u));
        u8* obj = constructTaskClassBC(kTaskClassCOuterVtbl, kTaskClassCInnerVtbl, false);
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 12u), addGuestOffset(entry, 12u));
        callVoid(kFnCopyBufSafeStr32, addGuestOffset(inner, 56u), addGuestOffset(entry, 20u));
        callVoid(kFnCopyBufSafeStr256, addGuestOffset(inner, 100u), sceneName);
        callVoid(kFnCopyBufSafeStr64, addGuestOffset(inner, 368u), addGuestOffset(entry, 52u));
        callVoid(kFnCopyVec3, addGuestOffset(inner, 444u), addGuestOffset(entry, 28u));
        callVoid(kFnCopyVec3, addGuestOffset(inner, 456u), addGuestOffset(entry, 40u));
        writeU8(addGuestOffset(inner, 476u), 1u);
        callVoid(kFnSubmitTransitionTask, obj);
        writeGuestU8(kGlobalFlag3e6c, 0u);
        callVoid(kFnDestroyTrivialObject, typeName.ptr(), 2u);
        return;
    }

    if (compareWithConstructedSafeString(typeNamePtr, 0x101c3fa0u)) {
        callVoid(kFnCopyBufSafeStr256, guestPtr(kSaveOverlaySceneNameAddr), sceneName);
        callVoid(kFnStartSaveOverlayTask, 1u, 1u);
        callVoid(kFnDestroyTrivialObject, typeName.ptr(), 2u);
        return;
    }

    if (compareWithConstructedSafeString(typeNamePtr, 0x101c3f60u)) {
        u8* node = callPtr(kFnAllocUiNodeObj, readGuestPtr(kGlobalSceneMgrAddr));
        u8* member = callPtr(kFnGetTaskInnerB, node);
        writeU32(member, callU32(kFnGetSceneMgrToken, readGuestPtr(kGlobalSceneMgrAddr)));
        callVoid(kFnSetOverlayBusy, 0u);
        writeGuestU8(kGlobalFlag3e6a, 0u);
        callVoid(kFnSubmitTransitionTask, node);
        callVoid(kFnDestroyTrivialObject, typeName.ptr(), 2u);
        return;
    }

    if (compareWithConstructedSafeString(typeNamePtr, 0x101c3f24u)) {
        callVoid(kFnStartUiDialogTask);
    }
    callVoid(kFnDestroyTrivialObject, typeName.ptr(), 2u);
}

void dispatchSceneTransitionByParam_02c3867c(u8* param) {
    if (callU32(kFnIsTransitionActive) != 0u) {
        return;
    }

    const bool isGroup1 = safeStringEqualsLiteral(param, 0x101c3ff8u) ||
                          safeStringEqualsLiteral(param, 0x101c4004u) ||
                          safeStringEqualsLiteral(param, 0x101c403cu);
    const u32 defaultFloatBits = readGuestU32(kDefaultFloatConstAddr);

    if (isGroup1) {
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
        u8* obj = constructTaskClassA();
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 280u), param);
        copyToBufferedSafeString(addGuestOffset(inner, 324u), addGuestOffset(param, 8u));
        u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable == nullptr ||
            callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                    addGuestOffset(inner, 12u)) == 0u) {
            copyLiteralToBufferedSafeString(addGuestOffset(inner, 12u), 0x101c4014u);
        }
        writeU8(readPtr(addGuestOffset(inner, 368u)), readGuestU8(kNullCharAddr));
        writeU8(addGuestOffset(inner, 412u), 0u);
        writeU32(addGuestOffset(inner, 416u), readU32(addGuestOffset(param, 16u)));
        writeU32(addGuestOffset(inner, 420u), readU32(addGuestOffset(param, 20u)));
        writeU32(addGuestOffset(inner, 424u), readU32(addGuestOffset(param, 24u)));
        writeU32(addGuestOffset(inner, 428u), defaultFloatBits);
        writeU32(addGuestOffset(inner, 432u), readU32(addGuestOffset(param, 28u)));
        writeU32(addGuestOffset(inner, 436u), defaultFloatBits);
        writeU8(addGuestOffset(inner, 448u), readU8(addGuestOffset(param, 32u)));
        callVoid(kFnSubmitTransitionTask, obj);
        return;
    }

    const bool isGroup2 = safeStringEqualsLiteral(param, 0x101c4048u) ||
                          safeStringEqualsLiteral(param, 0x101c402cu) ||
                          safeStringEqualsLiteral(param, 0x101c3fe8u);
    if (isGroup2) {
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
        u8* obj = constructTaskClassBC(kTaskClassBOuterVtbl, kTaskClassBInnerVtbl, true);
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 12u), param);
        copyToBufferedSafeString(addGuestOffset(inner, 56u), addGuestOffset(param, 8u));
        u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable == nullptr ||
            callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                    addGuestOffset(inner, 100u)) == 0u) {
            copyLiteralToBufferedSafeString(addGuestOffset(inner, 100u), 0x101c4054u);
        }
        writeU32(addGuestOffset(inner, 444u), readU32(addGuestOffset(param, 16u)));
        writeU32(addGuestOffset(inner, 448u), readU32(addGuestOffset(param, 20u)));
        writeU32(addGuestOffset(inner, 452u), readU32(addGuestOffset(param, 24u)));
        writeU32(addGuestOffset(inner, 456u), defaultFloatBits);
        writeU32(addGuestOffset(inner, 460u), readU32(addGuestOffset(param, 28u)));
        writeU32(addGuestOffset(inner, 464u), defaultFloatBits);
        writeU8(addGuestOffset(inner, 476u), readU8(addGuestOffset(param, 32u)));
        u8* stageTable2 = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable2 != nullptr) {
            u8* entry = callPtr(kFnFindStageEntry, stageTable2, addGuestOffset(inner, 100u), 0u);
            if (entry != nullptr) {
                if (checkDerivedRtti(entry, kRttiGuardBAddr, kRttiObjBAddr) != 0u) {
                    writeU8(addGuestOffset(inner, 477u), readU8(addGuestOffset(entry, 12u)));
                }
            }
        }
        callVoid(kFnSubmitTransitionTask, obj);
        return;
    }

    if (safeStringEqualsLiteral(param, 0x101c4068u)) {
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
        u8* obj = constructTaskClassBC(kTaskClassCOuterVtbl, kTaskClassCInnerVtbl, false);
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 12u), param);
        copyToBufferedSafeString(addGuestOffset(inner, 56u), addGuestOffset(param, 8u));
        u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable == nullptr ||
            callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                    addGuestOffset(inner, 100u)) == 0u) {
            copyLiteralViaFn(kFnCopyBufSafeStr256, addGuestOffset(inner, 100u), 0x101c407cu);
        }
        callVoid(kFnResetFixedSafeString, addGuestOffset(inner, 368u));
        callVoid(kFnCopyVec3, addGuestOffset(inner, 444u), addGuestOffset(param, 16u));
        writeU32(addGuestOffset(inner, 456u), defaultFloatBits);
        writeU32(addGuestOffset(inner, 460u), readU32(addGuestOffset(param, 28u)));
        writeU32(addGuestOffset(inner, 464u), defaultFloatBits);
        writeU8(addGuestOffset(inner, 476u), readU8(addGuestOffset(param, 32u)));
        callVoid(kFnSubmitTransitionTask, obj);
        return;
    }

    callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
    u8* obj = callPtr(kFnAllocFallbackTask, readGuestPtr(kGlobalSceneMgrAddr));
    u8* inner = callPtr(kFnGetTaskInnerA, obj);
    writeU32(inner, callU32(kFnGetSceneMgrToken, readGuestPtr(kGlobalSceneMgrAddr)));
    copyLiteralViaFn(kFnCopyBufSafeStr32, addGuestOffset(inner, 280u), 0x101c3ff8u);
    copyLiteralViaFn(kFnCopyBufSafeStr32, addGuestOffset(inner, 324u), 0x101c3fe4u);
    u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
    if (stageTable == nullptr ||
        callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                addGuestOffset(inner, 12u)) == 0u) {
        copyLiteralViaFn(kFnCopyBufSafeStr256, addGuestOffset(inner, 12u), 0x101c4014u);
    }
    callVoid(kFnResetFixedSafeString, addGuestOffset(inner, 368u));
    writeU8(addGuestOffset(inner, 412u), 0u);
    callVoid(kFnCopyVec3, addGuestOffset(inner, 416u), guestPtr(kDefaultPosVecAddr));
    writeU32(addGuestOffset(inner, 428u), defaultFloatBits);
    writeU32(addGuestOffset(inner, 432u), defaultFloatBits);
    writeU32(addGuestOffset(inner, 436u), defaultFloatBits);
    writeU8(addGuestOffset(inner, 448u), 1u);
    callVoid(kFnSubmitTransitionTask, obj);
}

void createSceneTransitionTask_02c3c2f0(u8* param, u8* outTaskPtr) {
    const bool isGroup1 = safeStringEqualsLiteral(param, 0x101c41e4u) ||
                          safeStringEqualsLiteral(param, 0x101c41f0u) ||
                          safeStringEqualsLiteral(param, 0x101c4228u);
    const u32 defaultFloatBits = readGuestU32(kDefaultFloatConstAddr);

    if (isGroup1) {
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
        u8* obj = constructTaskClassA();
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 280u), param);
        copyToBufferedSafeString(addGuestOffset(inner, 324u), addGuestOffset(param, 8u));
        u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable == nullptr ||
            callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                    addGuestOffset(inner, 12u)) == 0u) {
            copyLiteralToBufferedSafeString(addGuestOffset(inner, 12u), 0x101c4200u);
        }
        writeU8(readPtr(addGuestOffset(inner, 368u)), readGuestU8(kNullCharAddr));
        writeU8(addGuestOffset(inner, 412u), 0u);
        writeU32(addGuestOffset(inner, 416u), readU32(addGuestOffset(param, 16u)));
        writeU32(addGuestOffset(inner, 420u), readU32(addGuestOffset(param, 20u)));
        writeU32(addGuestOffset(inner, 424u), readU32(addGuestOffset(param, 24u)));
        writeU32(addGuestOffset(inner, 428u), defaultFloatBits);
        writeU32(addGuestOffset(inner, 432u), readU32(addGuestOffset(param, 28u)));
        writeU32(addGuestOffset(inner, 436u), defaultFloatBits);
        writePtr(outTaskPtr, obj);
        return;
    }

    const bool isGroup2 = safeStringEqualsLiteral(param, 0x101c4234u) ||
                          safeStringEqualsLiteral(param, 0x101c4218u) ||
                          safeStringEqualsLiteral(param, 0x101c41d4u);
    if (isGroup2) {
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
        u8* obj = constructTaskClassBC(kTaskClassBOuterVtbl, kTaskClassBInnerVtbl, true);
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 12u), param);
        copyToBufferedSafeString(addGuestOffset(inner, 56u), addGuestOffset(param, 8u));
        u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable == nullptr ||
            callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                    addGuestOffset(inner, 100u)) == 0u) {
            copyLiteralToBufferedSafeString(addGuestOffset(inner, 100u), 0x101c4240u);
        }
        writeU8(readPtr(addGuestOffset(inner, 368u)), readGuestU8(kNullCharAddr));
        writeU32(addGuestOffset(inner, 444u), readU32(addGuestOffset(param, 16u)));
        writeU32(addGuestOffset(inner, 448u), readU32(addGuestOffset(param, 20u)));
        writeU32(addGuestOffset(inner, 452u), readU32(addGuestOffset(param, 24u)));
        writeU32(addGuestOffset(inner, 456u), defaultFloatBits);
        writeU32(addGuestOffset(inner, 460u), readU32(addGuestOffset(param, 28u)));
        writeU32(addGuestOffset(inner, 464u), defaultFloatBits);
        u8* stageTable2 = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable2 != nullptr) {
            u8* entry = callPtr(kFnFindStageEntry, stageTable2, addGuestOffset(inner, 100u), 0u);
            if (entry != nullptr) {
                if (checkDerivedRtti(entry, kRttiGuardBAddr, kRttiObjBAddr) != 0u) {
                    writeU8(addGuestOffset(inner, 477u), readU8(addGuestOffset(entry, 12u)));
                }
            }
        }
        writePtr(outTaskPtr, obj);
        return;
    }

    if (safeStringEqualsLiteral(param, 0x101c4254u)) {
        callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
        u8* obj = constructTaskClassBC(kTaskClassCOuterVtbl, kTaskClassCInnerVtbl, false);
        u8* inner = addGuestOffset(obj, 8u);
        copyToBufferedSafeString(addGuestOffset(inner, 12u), param);
        copyToBufferedSafeString(addGuestOffset(inner, 56u), addGuestOffset(param, 8u));
        u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
        if (stageTable == nullptr ||
            callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                    addGuestOffset(inner, 100u)) == 0u) {
            copyLiteralViaFn(kFnCopyBufSafeStr256, addGuestOffset(inner, 100u), 0x101c4268u);
        }
        callVoid(kFnResetFixedSafeString, addGuestOffset(inner, 368u));
        callVoid(kFnCopyVec3, addGuestOffset(inner, 444u), addGuestOffset(param, 16u));
        writeU32(addGuestOffset(inner, 456u), defaultFloatBits);
        writeU32(addGuestOffset(inner, 460u), readU32(addGuestOffset(param, 28u)));
        writeU32(addGuestOffset(inner, 464u), defaultFloatBits);
        writePtr(outTaskPtr, obj);
        return;
    }

    callVoid(kFnRecordSceneTarget, readGuestPtr(kGlobalSceneLogAddr), param);
    u8* obj = callPtr(kFnAllocFallbackTask, readGuestPtr(kGlobalSceneMgrAddr));
    u8* inner = callPtr(kFnGetTaskInnerA, obj);
    writeU32(inner, callU32(kFnGetSceneMgrToken, readGuestPtr(kGlobalSceneMgrAddr)));
    copyLiteralViaFn(kFnCopyBufSafeStr32, addGuestOffset(inner, 280u), 0x101c41e4u);
    copyLiteralViaFn(kFnCopyBufSafeStr32, addGuestOffset(inner, 324u), 0x101c41d0u);
    u8* stageTable = readGuestPtr(kGlobalStageTableAddr);
    if (stageTable == nullptr ||
        callU32(kFnResolveStageName, stageTable, param, addGuestOffset(param, 8u),
                addGuestOffset(inner, 12u)) == 0u) {
        copyLiteralViaFn(kFnCopyBufSafeStr256, addGuestOffset(inner, 12u), 0x101c4200u);
    }
    callVoid(kFnResetFixedSafeString, addGuestOffset(inner, 368u));
    writeU8(addGuestOffset(inner, 412u), 0u);
    callVoid(kFnCopyVec3, addGuestOffset(inner, 416u), guestPtr(kDefaultPosVecAddr));
    writeU32(addGuestOffset(inner, 428u), defaultFloatBits);
    writeU32(addGuestOffset(inner, 432u), defaultFloatBits);
    writeU32(addGuestOffset(inner, 436u), defaultFloatBits);
    writePtr(outTaskPtr, obj);
}

BOTW_EXPORT(0x02c36948, &uking::dispatchSceneTransitionByName_02c36948);
BOTW_EXPORT(0x02c3867c, &uking::dispatchSceneTransitionByParam_02c3867c);
BOTW_EXPORT(0x02c3c2f0, &uking::createSceneTransitionTask_02c3c2f0);

} // namespace uking
