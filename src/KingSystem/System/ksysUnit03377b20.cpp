#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_unit03377b20 {

constexpr u32 kSplitEnumStringAddr = 0x030ac648u;
constexpr u32 kAcquireEnumMutexAddr = 0x030ac724u;
constexpr u32 kFormatAppendStrAddr = 0x030b0f34u;
constexpr u32 kAssureTerminationAddr = 0x030b0fbcu;
constexpr u32 kLockMutexAddr = 0x030bb668u;
constexpr u32 kUnlockMutexAddr = 0x030bb69cu;
constexpr u32 kGetLinkedActorXLinkAddr = 0x03369d7cu;
constexpr u32 kGetLinkedActorNameAddr = 0x0336a09cu;
constexpr u32 kDispatchEffectCallbackAddr = 0x0336f6dcu;
constexpr u32 kPrepareContactEffectAddr = 0x0336f800u;
constexpr u32 kCalcContactLevelAddr = 0x03375178u;
constexpr u32 kGetMaterialNameAddr = 0x033751acu;
constexpr u32 kGetSpecialContactNameAddr = 0x033751d4u;
constexpr u32 kBuildContactNameAddr = 0x033751fcu;
constexpr u32 kApplyEffectHandleAddr = 0x0359c0e8u;
constexpr u32 kMapSubMaterialPropAddr = 0x0383a3a0u;
constexpr u32 kEmitXLinkActionAddr = 0x03b91130u;
constexpr u32 kSearchXLinkActionAddr = 0x03b91178u;
constexpr u32 kTriggerXLinkHandleAddr = 0x03b9117cu;
constexpr u32 kFindXLinkEventAddr = 0x03b9f900u;
constexpr u32 kSetPropertyIntAddr = 0x03b9fc80u;
constexpr u32 kSetPropertyFloatAddr = 0x03b9fe0cu;
constexpr u32 kCalcVec3LengthAddr = 0x03c6fcf0u;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kRegisterAtExitAddr = 0x0420ce6cu;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kFixedStr32VtblAddr = 0x102b6094u;
constexpr u32 kFixedStr259BaseVtblAddr = 0x102b6144u;
constexpr u32 kFixedStr259VtblAddr = 0x102b6174u;
constexpr u32 kFixedStr46BaseVtblAddr = 0x102b6214u;
constexpr u32 kFixedStr46VtblAddr = 0x102b6244u;
constexpr u32 kXLinkSearchArgVtblAddr = 0x102b627cu;
constexpr u32 kFixedStr19BaseVtblAddr = 0x102b62dcu;
constexpr u32 kFixedStr19VtblAddr = 0x102b630cu;
constexpr u32 kFixedStr7VtblAddr = 0x102b6344u;

constexpr u32 kEnumList8StrAddr = 0x102b656cu;
constexpr u32 kEnumList36StrAddr = 0x102b6768u;
constexpr u32 kFloatZeroAddr = 0x102b69dcu;
constexpr u32 kInvSqrtHalfAddr = 0x102b69f0u;
constexpr u32 kInvSqrtThreeAddr = 0x102b69f4u;
constexpr u32 kProp7FloorMat8Addr = 0x102b69f8u;
constexpr u32 kProp17TableAAddr = 0x102b69fcu;
constexpr u32 kProp16TableAAddr = 0x102b6a00u;
constexpr u32 kProp16TableBAddr = 0x102b6a06u;

constexpr u32 kEffectPrefixAAddr = 0x102b6a20u;
constexpr u32 kEffectFmtMatAddr = 0x102b6a24u;
constexpr u32 kEffectFmtPrefixAddr = 0x102b6a28u;
constexpr u32 kEffectPrepareKeyAddr = 0x102b6a30u;
constexpr u32 kEffectPrefixBAddr = 0x102b6a38u;
constexpr u32 kEffectSuffixDefAddr = 0x102b6a40u;
constexpr u32 kEffectSkipLinkedNameAddr = 0x102b6a48u;
constexpr u32 kEffectSkipActorNameAddr = 0x102b6a5cu;

constexpr u32 kActionLinkedKeyAddr = 0x102b6b44u;
constexpr u32 kActionSuffixMat4Addr = 0x102b6b4cu;
constexpr u32 kActionDefaultKeyAddr = 0x102b6b54u;
constexpr u32 kActionBasePrefixAddr = 0x102b6b5cu;
constexpr u32 kActionSuffixMat7Addr = 0x102b6b64u;
constexpr u32 kActionSuffixMat16Addr = 0x102b6b6cu;
constexpr u32 kActionEventKeyAddr = 0x102b6b74u;

constexpr u32 kContactPrefixAAddr = 0x102b6e0cu;
constexpr u32 kContactMode0AAddr = 0x102b6e14u;
constexpr u32 kContactMode1AAddr = 0x102b6e1cu;
constexpr u32 kContactMode2AAddr = 0x102b6e24u;
constexpr u32 kContactSepAAddr = 0x102b6e2cu;
constexpr u32 kContactPrefixBAddr = 0x102b6e34u;
constexpr u32 kContactMode0BAddr = 0x102b6e3cu;
constexpr u32 kContactMode1BAddr = 0x102b6e44u;
constexpr u32 kContactMode2BAddr = 0x102b6e4cu;

constexpr u32 kAtExitEnum36Addr = 0x1046dd78u;
constexpr u32 kAtExitEnum8Addr = 0x1046dd90u;
constexpr u32 kSkipEffectFlagGlobalAddr = 0x1046e10au;
constexpr u32 kSpatialMgrGlobalAddr = 0x1047be88u;
constexpr u32 kSoundMatMgrGlobalAddr = 0x1047c6e0u;
constexpr u32 kEnum36GuardAddr = 0x10485e34u;
constexpr u32 kEnum36StrGuardAddr = 0x10485e38u;
constexpr u32 kEnum8GuardAddr = 0x10487224u;
constexpr u32 kEnum8StrGuardAddr = 0x10487228u;
constexpr u32 kEnum36StrObjAddr = 0x10492e50u;
constexpr u32 kEnum36TablePtrAddr = 0x10493104u;
constexpr u32 kEnum36TableBufAddr = 0x10493108u;
constexpr u32 kEnum8TableBufAddr = 0x104937fcu;
constexpr u32 kEnum8TablePtrAddr = 0x1049381cu;
constexpr u32 kEnum8StrObjAddr = 0x10493820u;

constexpr s32 kMaxSafeStringLen = 0x80000;

struct SafeStringRaw {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);
BOTW_CHECK_OFFSET(SafeStringRaw, vtbl, 0x04);

template <std::size_t N> struct FixedSafeStringRaw {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, N> buf;
};

struct XLinkSearchArgRaw {
    botw::be<u32> field0;
    u8 field4;
    std::array<u8, 3> pad;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(XLinkSearchArgRaw, 0x0c);
BOTW_CHECK_OFFSET(XLinkSearchArgRaw, field4, 0x04);
BOTW_CHECK_OFFSET(XLinkSearchArgRaw, vtbl, 0x08);

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline u8* guestAddrToPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 target = readU32(ptr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallGuest(u8* obj, u32 vtblOff, u32 slotOff, Args&&... args) {
    u8* vtbl = readPtr(addOffset(obj, vtblOff));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOff));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline s32 calcSafeStringLength(const u8* str, u8 nullChar) {
    s32 len = 0;
    while (str[len] != nullChar) {
        ++len;
        if (len > kMaxSafeStringLen) {
            return 0;
        }
    }
    return len;
}

inline bool safeStringEqualsLiteral(u8* lhsObj, u32 rhsStrAddr) {
    botw::GuestLocal<SafeStringRaw> rhs;
    rhs->cstr = guestAddrToPtr(rhsStrAddr);
    rhs->vtbl = kSafeStringVtblAddr;

    vcallGuest<void>(lhsObj, 0x04u, 0x1cu);
    vcallGuest<void>(lhsObj, 0x04u, 0x1cu);
    u8* lhsPtr = readPtr(lhsObj);
    vcallGuest<void>(reinterpret_cast<u8*>(rhs.ptr()), 0x04u, 0x1cu);
    u8* rhsPtr = static_cast<u8*>(rhs->cstr);
    if (lhsPtr == rhsPtr) {
        return true;
    }

    const u8 nullChar = readGuestU8(kNullCharAddr);
    const u8* curLhs = readPtr(lhsObj);
    const u8* curRhs = rhsPtr;
    for (s32 i = 0; i <= kMaxSafeStringLen; ++i) {
        const u8 chL = curLhs[i];
        const u8 chR = curRhs[i];
        if (chL != chR) {
            return false;
        }
        if (chL == nullChar) {
            return true;
        }
    }
    return false;
}

inline void appendSafeString(u8* dstBufStr, u8* srcSafeStr, u8 nullChar) {
    u8* dstPtr = readPtr(dstBufStr);
    vcallGuest<void>(dstBufStr, 0x04u, 0x1cu);
    const s32 curLen = calcSafeStringLength(readPtr(dstBufStr), nullChar);
    const s32 writePos = curLen < 0 ? 0 : curLen;

    vcallGuest<void>(srcSafeStr, 0x04u, 0x1cu);
    s32 copyLen = calcSafeStringLength(readPtr(srcSafeStr), nullChar);
    const s32 avail = readS32(addOffset(dstBufStr, 0x08u)) - writePos;
    if (copyLen >= avail) {
        copyLen = avail - 1;
    }
    if (copyLen > 0) {
        vcallGuest<void>(srcSafeStr, 0x04u, 0x1cu);
        callGuest<void>(kOSBlockMoveAddr, addOffset(dstPtr, static_cast<u32>(writePos)),
                        readPtr(srcSafeStr), static_cast<u32>(copyLen), 0u);
        if (writePos + copyLen > curLen) {
            writeU8(addOffset(dstPtr, static_cast<u32>(writePos + copyLen)), nullChar);
        }
    }
}

inline void appendLiteral(u8* dstBufStr, u32 literalAddr, u8 nullChar) {
    botw::GuestLocal<SafeStringRaw> src;
    src->cstr = guestAddrToPtr(literalAddr);
    src->vtbl = kSafeStringVtblAddr;
    appendSafeString(dstBufStr, reinterpret_cast<u8*>(src.ptr()), nullChar);
}

inline void copyLiteralToFixedStr(u8* dstBufStr, u32 literalAddr, u8 nullChar) {
    botw::GuestLocal<SafeStringRaw> src;
    src->cstr = guestAddrToPtr(literalAddr);
    src->vtbl = kSafeStringVtblAddr;

    u8* dstPtr = readPtr(dstBufStr);
    const u32 safeAssureFn = readGuestU32(kSafeStringVtblAddr + 0x1cu);
    callGuest<void>(safeAssureFn, reinterpret_cast<u8*>(src.ptr()));
    u8* srcPtr = static_cast<u8*>(src->cstr);
    if (dstPtr == srcPtr) {
        return;
    }
    vcallGuest<void>(reinterpret_cast<u8*>(src.ptr()), 0x04u, 0x1cu);
    s32 len = calcSafeStringLength(static_cast<u8*>(src->cstr), nullChar);
    const s32 cap = readS32(addOffset(dstBufStr, 0x08u));
    if (len >= cap) {
        len = cap - 1;
    }
    callGuest<void>(kOSBlockMoveAddr, dstPtr, srcPtr, static_cast<u32>(len), 0u);
    writeU8(addOffset(dstPtr, static_cast<u32>(len)), nullChar);
}

inline void initStaticEnumTable(u32 tablePtrAddr, u32 tableBufAddr, u32 strGuardAddr,
                                u32 strObjAddr, u32 strCap, u32 strBaseVtbl, u32 strFinalVtbl,
                                u32 litAddr, u32 atExitAddr, s32 expectedLen, u32 entryCount,
                                u8 nullChar) {
    if (readGuestU32(tablePtrAddr) != 0u) {
        return;
    }
    const u32 lockTok = callGuest<u32>(kAcquireEnumMutexAddr);
    callGuest<void>(kLockMutexAddr, lockTok);
    if (readGuestU32(tablePtrAddr) == 0u) {
        if (readGuestU32(strGuardAddr) == 0u) {
            botw::GuestLocal<SafeStringRaw> litStr;
            litStr->cstr = guestAddrToPtr(litAddr);
            litStr->vtbl = kSafeStringVtblAddr;

            writeGuestU32(strObjAddr + 0x00u, strObjAddr + 0x0cu);
            writeGuestU32(strObjAddr + 0x04u, kBufferedSafeStringVtblAddr);
            writeGuestU32(strObjAddr + 0x08u, strCap);
            writeGuestU32(strGuardAddr, 1u);
            callGuest<void>(kAssureTerminationAddr, guestAddrToPtr(strObjAddr));

            writeGuestU32(strObjAddr + 0x04u, strBaseVtbl);
            u8* dstPtr = readGuestPtr(strObjAddr);
            vcallGuest<void>(reinterpret_cast<u8*>(litStr.ptr()), 0x04u, 0x1cu);
            u8* srcPtr = static_cast<u8*>(litStr->cstr);
            if (dstPtr != srcPtr) {
                vcallGuest<void>(reinterpret_cast<u8*>(litStr.ptr()), 0x04u, 0x1cu);
                s32 len = calcSafeStringLength(static_cast<u8*>(litStr->cstr), nullChar);
                const s32 cap = static_cast<s32>(readGuestU32(strObjAddr + 0x08u));
                if (len >= cap) {
                    len = cap - 1;
                }
                callGuest<void>(kOSBlockMoveAddr, dstPtr, srcPtr, static_cast<u32>(len), 0u);
                writeU8(addOffset(dstPtr, static_cast<u32>(len)), nullChar);
            }
            writeGuestU32(strObjAddr + 0x04u, strFinalVtbl);
            callGuest<void>(kRegisterAtExitAddr, guestAddrToPtr(atExitAddr));
        }

        vcallGuest<void>(guestAddrToPtr(strObjAddr), 0x04u, 0x1cu);
        const u8* strData = readGuestPtr(strObjAddr);
        s32 len = 0;
        bool overflowed = false;
        while (strData[len] != nullChar) {
            ++len;
            if (len > kMaxSafeStringLen) {
                overflowed = true;
                break;
            }
        }
        if (!overflowed && len == expectedLen) {
            vcallGuest<void>(guestAddrToPtr(strObjAddr), 0x04u, 0x1cu);
            callGuest<void>(kSplitEnumStringAddr, guestAddrToPtr(tableBufAddr),
                            readGuestPtr(strObjAddr), entryCount);
        }
        writeGuestU32(tablePtrAddr, tableBufAddr);
    }
    callGuest<void>(kUnlockMutexAddr, lockTok);
}

inline f32 invSqrtNewton(f32 x) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 three = readGuestF32(kInvSqrtThreeAddr);
    const f32 half = readGuestF32(kInvSqrtHalfAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 refine = -std::fmaf(estSq, x, -three);
    return refine * halfEst;
}

} // namespace detail_unit03377b20
#endif

namespace ksys {

void buildContactName033751fc(u8* mgr, u8* outBufStr, const u8* modePtr, const u8* typePtr,
                              u8* suffixStr) {
#if !BOTW_GUEST_LAYOUT
    (void)mgr;
    (void)outBufStr;
    (void)modePtr;
    (void)typePtr;
    (void)suffixStr;
#else
    using namespace detail_unit03377b20;
    (void)mgr;

    const u32 mode = readU32(modePtr);
    const u32 typeVal = readU32(typePtr);
    if (outBufStr == nullptr) {
        return;
    }

    const u8 nullChar = readGuestU8(kNullCharAddr);
    writeU8(readPtr(outBufStr), nullChar);
    if (typeVal == 0u) {
        return;
    }

    appendLiteral(outBufStr, kContactPrefixAAddr, nullChar);
    if (mode == 0u) {
        appendLiteral(outBufStr, kContactMode0AAddr, nullChar);
    } else if (mode == 1u) {
        appendLiteral(outBufStr, kContactMode1AAddr, nullChar);
    } else if (mode == 2u) {
        appendLiteral(outBufStr, kContactMode2AAddr, nullChar);
    }

    if (readGuestU32(kEnum8GuardAddr) == 0u) {
        writeGuestU32(kEnum8GuardAddr, 1u);
        writeGuestU32(kEnum8TablePtrAddr, 0u);
    }

    u32 typeNameAddr = 0u;
    if (typeVal < 8u) {
        initStaticEnumTable(kEnum8TablePtrAddr, kEnum8TableBufAddr, kEnum8StrGuardAddr,
                            kEnum8StrObjAddr, 46u, kFixedStr46BaseVtblAddr, kFixedStr46VtblAddr,
                            kEnumList8StrAddr, kAtExitEnum8Addr, 45, 8u, nullChar);
        typeNameAddr = readGuestU32(readGuestU32(kEnum8TablePtrAddr) + typeVal * 4u);
    }
    appendLiteral(outBufStr, typeNameAddr, nullChar);
    appendLiteral(outBufStr, kContactSepAAddr, nullChar);
    appendSafeString(outBufStr, suffixStr, nullChar);
#endif
}

void emitContactEffect0336f988(u8* mgr, u8* ctx) {
#if !BOTW_GUEST_LAYOUT
    (void)mgr;
    (void)ctx;
#else
    using namespace detail_unit03377b20;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> prepHandle;
    (*prepHandle)[0] = 0u;
    (*prepHandle)[1] = 0u;
    callGuest<void>(kPrepareContactEffectAddr, mgr, ctx, prepHandle.ptr(),
                    guestAddrToPtr(kEffectPrepareKeyAddr));

    if ((readU8(addOffset(ctx, 0x9cu)) & 1u) != 0u) {
        return;
    }
    const u32 kind = readU32(addOffset(ctx, 0x78u));
    if (kind == 10u || kind == 11u) {
        return;
    }

    if (readGuestU8(kSkipEffectFlagGlobalAddr) != 0u) {
        u8* actor = readPtr(addOffset(ctx, 0x94u));
        if (actor != nullptr &&
            safeStringEqualsLiteral(addOffset(actor, 0x04u), kEffectSkipActorNameAddr)) {
            u8* linkedName = callGuest<u8*>(kGetLinkedActorNameAddr, addOffset(ctx, 0x8cu));
            if (safeStringEqualsLiteral(linkedName, kEffectSkipLinkedNameAddr)) {
                return;
            }
        }
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> effectHandle;
    (*effectHandle)[0] = 0u;
    (*effectHandle)[1] = 0u;
    const bool isNotKind3 = readU32(addOffset(ctx, 0x78u)) != 3u;

    botw::GuestLocal<FixedSafeStringRaw<32>> nameBuf;
    nameBuf->cstr = nameBuf->buf.data();
    nameBuf->vtbl = kBufferedSafeStringVtblAddr;
    nameBuf->bufSize = 32;
    callGuest<void>(kAssureTerminationAddr, reinterpret_cast<u8*>(nameBuf.ptr()));

    const u8 nullChar = readGuestU8(kNullCharAddr);
    writeU8(static_cast<u8*>(nameBuf->cstr), nullChar);
    nameBuf->vtbl = kFixedStr32VtblAddr;
    const u32 prefixAddr = isNotKind3 ? kEffectPrefixBAddr : kEffectPrefixAAddr;
    callGuest<void>(kFormatAppendStrAddr, reinterpret_cast<u8*>(nameBuf.ptr()),
                    guestAddrToPtr(kEffectFmtPrefixAddr), guestAddrToPtr(prefixAddr));

    const u32 matId = readU32(addOffset(ctx, 0x5cu)) & 0x3fu;
    if (matId == 4u || matId == 7u || matId == 16u) {
        if (readGuestU32(kEnum36GuardAddr) == 0u) {
            writeGuestU32(kEnum36TablePtrAddr, 0u);
            writeGuestU32(kEnum36GuardAddr, 1u);
        }
        u8* matStr = nullptr;
        if (matId < 36u) {
            initStaticEnumTable(kEnum36TablePtrAddr, kEnum36TableBufAddr, kEnum36StrGuardAddr,
                                kEnum36StrObjAddr, 259u, kFixedStr259BaseVtblAddr,
                                kFixedStr259VtblAddr, kEnumList36StrAddr, kAtExitEnum36Addr, 258,
                                36u, nullChar);
            matStr = readGuestPtr(readGuestU32(kEnum36TablePtrAddr) + matId * 4u);
        }
        callGuest<void>(kFormatAppendStrAddr, reinterpret_cast<u8*>(nameBuf.ptr()),
                        guestAddrToPtr(kEffectFmtMatAddr), matStr);
    } else {
        appendLiteral(reinterpret_cast<u8*>(nameBuf.ptr()), kEffectSuffixDefAddr, nullChar);
    }

    const u8 flags = readU8(addOffset(mgr, 0xb8u));
    if (!isNotKind3) {
        if ((flags & 1u) == 0u) {
            vcallGuest<void>(reinterpret_cast<u8*>(nameBuf.ptr()), 0x04u, 0x1cu);
            callGuest<void>(kDispatchEffectCallbackAddr, mgr, readPtr(addOffset(mgr, 0x08u)), ctx,
                            effectHandle.ptr(), static_cast<u8*>(nameBuf->cstr));
            writeU8(addOffset(mgr, 0xb8u), static_cast<u8>(readU8(addOffset(mgr, 0xb8u)) | 1u));
        }
    } else if (((flags >> 1) & 1u) == 0u) {
        u8* actor = readPtr(addOffset(ctx, 0x94u));
        if (actor != nullptr) {
            u8* xlinkComp = readPtr(addOffset(actor, 0x398u));
            if (xlinkComp != nullptr) {
                u8* userInst = readPtr(addOffset(xlinkComp, 0x44u));
                if (userInst != nullptr) {
                    const u32 raw68 = readU32(addOffset(ctx, 0x68u));
                    const u32 prop0 = raw68 & 0x3fu;
                    const u32 prop1 = callGuest<u32>(kMapSubMaterialPropAddr,
                                                     readGuestPtr(kSoundMatMgrGlobalAddr), prop0,
                                                     (raw68 >> 6) & 0xfu);
                    callGuest<void>(kSetPropertyIntAddr, userInst, 0u, prop0);
                    callGuest<void>(kSetPropertyIntAddr, userInst, 1u, prop1);
                    vcallGuest<void>(reinterpret_cast<u8*>(nameBuf.ptr()), 0x04u, 0x1cu);
                    const u64 handleVal = callGuest<u64>(kEmitXLinkActionAddr, userInst,
                                                         static_cast<u8*>(nameBuf->cstr));
                    (*effectHandle)[0] = static_cast<u32>(handleVal >> 32);
                    (*effectHandle)[1] = static_cast<u32>(handleVal);
                    callGuest<void>(kApplyEffectHandleAddr, effectHandle.ptr(), ctx);
                    writeU8(addOffset(mgr, 0xb8u),
                            static_cast<u8>(readU8(addOffset(mgr, 0xb8u)) | 2u));
                }
            }
        }
    }
#endif
}

u32 formatContactKey03375c94(u8* mgr, u8* outBufStr, const u8* info) {
#if !BOTW_GUEST_LAYOUT
    (void)mgr;
    (void)outBufStr;
    (void)info;
    return 0u;
#else
    using namespace detail_unit03377b20;

    if (readU32(addOffset(const_cast<u8*>(info), 0x04u)) == 0u) {
        const u32 matId = readU32(addOffset(const_cast<u8*>(info), 0x28u)) & 0x3fu;
        if (matId == 18u && readU32(info) == 0u) {
            return 0u;
        }
        const u32 level = callGuest<u32>(kCalcContactLevelAddr, mgr,
                                         readF32(addOffset(const_cast<u8*>(info), 0x18u)));
        botw::GuestLocal<botw::be<u32>> matIdLocal;
        *matIdLocal = matId;
        u8* matName = callGuest<u8*>(kGetMaterialNameAddr, matIdLocal.ptr());
        if (matName == nullptr) {
            return 0u;
        }
        const u8 nullChar = readGuestU8(kNullCharAddr);
        if (readU8(matName) == nullChar) {
            return 0u;
        }

        botw::GuestLocal<SafeStringRaw> nameStr;
        nameStr->cstr = matName;
        nameStr->vtbl = kSafeStringVtblAddr;
        botw::GuestLocal<botw::be<u32>> modeLocal;
        *modeLocal = readU32(info);
        botw::GuestLocal<botw::be<u32>> levelLocal;
        *levelLocal = level;
        callGuest<void>(kBuildContactNameAddr, mgr, outBufStr, modeLocal.ptr(), levelLocal.ptr(),
                        nameStr.ptr());
        return readU8(readPtr(outBufStr)) != nullChar ? 1u : 0u;
    }

    botw::GuestLocal<botw::be<u32>> keyLocal;
    const u8 nullChar = readGuestU8(kNullCharAddr);
    writeU8(readPtr(outBufStr), nullChar);
    appendLiteral(outBufStr, kContactPrefixBAddr, nullChar);

    const u32 mode = readU32(info);
    if (mode == 0u) {
        appendLiteral(outBufStr, kContactMode0BAddr, nullChar);
    } else if (mode == 1u) {
        appendLiteral(outBufStr, kContactMode1BAddr, nullChar);
    } else if (mode == 2u) {
        appendLiteral(outBufStr, kContactMode2BAddr, nullChar);
    }

    *keyLocal = readU32(addOffset(const_cast<u8*>(info), 0x04u));
    u8* suffixPtr = callGuest<u8*>(kGetSpecialContactNameAddr, keyLocal.ptr());
    if (suffixPtr != nullptr) {
        appendLiteral(outBufStr, toGuestAddr(suffixPtr), nullChar);
        if (readU8(readPtr(outBufStr)) != nullChar) {
            return 1u;
        }
    }
    return 0u;
#endif
}

void searchContactAction03370644(u8* mgr, u8* outHandle, u8* ctx) {
#if !BOTW_GUEST_LAYOUT
    (void)mgr;
    (void)outHandle;
    (void)ctx;
#else
    using namespace detail_unit03377b20;
    (void)mgr;

    if (readU32(addOffset(ctx, 0x8cu)) != 0u || readU32(addOffset(ctx, 0x90u)) != 0u) {
        u8* linkedXLink = callGuest<u8*>(kGetLinkedActorXLinkAddr, addOffset(ctx, 0x8cu));
        if (linkedXLink != nullptr) {
            u8* userInst = readPtr(addOffset(linkedXLink, 0x44u));
            if (userInst != nullptr) {
                callGuest<void>(kSearchXLinkActionAddr, userInst,
                                guestAddrToPtr(kActionLinkedKeyAddr), outHandle);
                botw::GuestLocal<XLinkSearchArgRaw> searchArg;
                searchArg->field0 = 0u;
                searchArg->field4 = 0u;
                searchArg->vtbl = kXLinkSearchArgVtblAddr;
                if (callGuest<u32>(kFindXLinkEventAddr, userInst, searchArg.ptr(),
                                   guestAddrToPtr(kActionEventKeyAddr)) != 0u) {
                    callGuest<void>(kSetPropertyIntAddr, userInst, 0x19u, 3u);
                    callGuest<void>(kTriggerXLinkHandleAddr, userInst, searchArg.ptr());
                }
            }
        }
        u8* handleObj = readPtr(outHandle);
        if (handleObj != nullptr &&
            readU32(addOffset(handleObj, 0x0cu)) == readU32(addOffset(outHandle, 0x04u))) {
            return;
        }
    }

    if (readPtr(addOffset(ctx, 0x94u)) == nullptr) {
        return;
    }

    botw::GuestLocal<FixedSafeStringRaw<19>> actionName;
    actionName->cstr = actionName->buf.data();
    actionName->vtbl = kBufferedSafeStringVtblAddr;
    actionName->bufSize = 19;
    callGuest<void>(kAssureTerminationAddr, reinterpret_cast<u8*>(actionName.ptr()));
    actionName->vtbl = kFixedStr19BaseVtblAddr;

    const u8 nullChar = readGuestU8(kNullCharAddr);
    copyLiteralToFixedStr(reinterpret_cast<u8*>(actionName.ptr()), kActionBasePrefixAddr, nullChar);
    actionName->vtbl = kFixedStr19VtblAddr;

    botw::GuestLocal<FixedSafeStringRaw<7>> suffixName;
    suffixName->cstr = suffixName->buf.data();
    suffixName->vtbl = kBufferedSafeStringVtblAddr;
    suffixName->bufSize = 7;
    callGuest<void>(kAssureTerminationAddr, reinterpret_cast<u8*>(suffixName.ptr()));
    writeU8(static_cast<u8*>(suffixName->cstr), nullChar);
    suffixName->vtbl = kFixedStr7VtblAddr;

    const u32 matId = readU32(addOffset(ctx, 0x5cu)) & 0x3fu;
    if (matId == 7u) {
        copyLiteralToFixedStr(reinterpret_cast<u8*>(suffixName.ptr()), kActionSuffixMat7Addr,
                              nullChar);
    } else if (matId == 4u) {
        copyLiteralToFixedStr(reinterpret_cast<u8*>(suffixName.ptr()), kActionSuffixMat4Addr,
                              nullChar);
    } else if (matId == 16u) {
        copyLiteralToFixedStr(reinterpret_cast<u8*>(suffixName.ptr()), kActionSuffixMat16Addr,
                              nullChar);
    } else {
        u8* xlinkComp = readPtr(addOffset(readPtr(addOffset(ctx, 0x94u)), 0x398u));
        if (xlinkComp != nullptr) {
            u8* userInst = readPtr(addOffset(xlinkComp, 0x44u));
            if (userInst != nullptr) {
                callGuest<void>(kSearchXLinkActionAddr, userInst,
                                guestAddrToPtr(kActionDefaultKeyAddr), outHandle);
            }
        }
        return;
    }

    appendSafeString(reinterpret_cast<u8*>(actionName.ptr()),
                     reinterpret_cast<u8*>(suffixName.ptr()), nullChar);

    u8* xlinkComp = readPtr(addOffset(readPtr(addOffset(ctx, 0x94u)), 0x398u));
    if (xlinkComp != nullptr) {
        u8* userInst = readPtr(addOffset(xlinkComp, 0x44u));
        if (userInst != nullptr) {
            vcallGuest<void>(reinterpret_cast<u8*>(actionName.ptr()), 0x04u, 0x1cu);
            callGuest<void>(kSearchXLinkActionAddr, userInst, static_cast<u8*>(actionName->cstr),
                            outHandle);
        }
    }
#endif
}

void updateContactXLinkProps0336f008(u8* mgr, u8* xlinkComp, u8* ctx) {
#if !BOTW_GUEST_LAYOUT
    (void)mgr;
    (void)xlinkComp;
    (void)ctx;
#else
    using namespace detail_unit03377b20;
    (void)mgr;

    u8* userInst = readPtr(addOffset(xlinkComp, 0x44u));
    if (userInst == nullptr) {
        return;
    }

    const u32 category = readU32(addOffset(ctx, 0x74u));
    const f32 floatZero = readGuestF32(kFloatZeroAddr);
    if (category == 12u || category == 13u) {
        u8* actor = readPtr(addOffset(ctx, 0x94u));
        if (actor != nullptr) {
            u8* sub = vcallGuest<u8*>(actor, 0xe8u, 0x424u);
            if (sub != nullptr) {
                const u8 b0e = readU8(addOffset(sub, 0x0eu));
                const u32 val17 = b0e <= 3u ? readGuestU8(kProp17TableAAddr + b0e) : 1u;
                callGuest<void>(kSetPropertyIntAddr, userInst, 17u, val17);

                const u8 b0f = readU8(addOffset(sub, 0x0fu));
                const u32 key16 = b0f != 0u ? b0f : readU8(addOffset(sub, 0x0du));
                const u32 val16 = key16 <= 4u ? readGuestU8(kProp16TableAAddr + key16) : 1u;
                callGuest<void>(kSetPropertyIntAddr, userInst, 16u, val16);
            }
        }
    } else if (category == 15u) {
        callGuest<void>(kSetPropertyFloatAddr, userInst, 10u, readF32(addOffset(ctx, 0x58u)));
        u8* actor = readPtr(addOffset(ctx, 0x94u));
        const f32 dirX = readF32(addOffset(actor, 0x200u));
        const f32 dirY = readF32(addOffset(actor, 0x210u));
        const f32 dirZ = readF32(addOffset(actor, 0x220u));
        const f32 velX = readF32(addOffset(actor, 0x25cu));
        const f32 velY = readF32(addOffset(actor, 0x260u));
        const f32 velZ = readF32(addOffset(actor, 0x264u));
        const f32 lenSq = std::fmaf(velZ, velZ, std::fmaf(velX, velX, velY * velY));

        f32 dot = 0.0f;
        if (lenSq > floatZero) {
            const f32 invLen = invSqrtNewton(lenSq);
            const f32 nx = velX * invLen;
            const f32 ny = velY * invLen;
            const f32 nz = velZ * invLen;
            dot = std::fmaf(dirZ, nz, dirX * nx + dirY * ny);
        } else {
            dot = std::fmaf(dirZ, velZ, dirX * velX + dirY * velY);
        }
        callGuest<void>(kSetPropertyFloatAddr, userInst, 15u, dot);
    } else if (category == 17u) {
        u8* actor = readPtr(addOffset(ctx, 0x94u));
        if (actor != nullptr) {
            u8* sub = vcallGuest<u8*>(actor, 0xe8u, 0x424u);
            if (sub != nullptr) {
                const u8 b0f = readU8(addOffset(sub, 0x0fu));
                const u32 key16 = b0f != 0u ? b0f : readU8(addOffset(sub, 0x0du));
                const u32 val16 =
                    (key16 >= 2u && key16 <= 4u) ? readGuestU8(kProp16TableBAddr + key16) : 1u;
                callGuest<void>(kSetPropertyIntAddr, userInst, 16u, val16);

                const u8 b0e = readU8(addOffset(sub, 0x0eu));
                u32 val17 = 1u;
                if (b0e == 0u) {
                    val17 = 0u;
                } else if (b0e == 2u) {
                    val17 = 2u;
                } else if (b0e == 3u) {
                    val17 = 3u;
                }
                callGuest<void>(kSetPropertyIntAddr, userInst, 17u, val17);
            }
        }
    } else if (category == 24u) {
        return;
    }

    u8* soundMatMgr = readGuestPtr(kSoundMatMgrGlobalAddr);
    u8* idTable = readPtr(addOffset(soundMatMgr, 0x110u));
    const u32 compId = readU32(addOffset(xlinkComp, 0x50u));
    if (compId == readU32(addOffset(idTable, 0x40u))) {
        callGuest<void>(kSetPropertyIntAddr, userInst, 25u, readU32(addOffset(ctx, 0x78u)));
    } else if (compId == readU32(addOffset(idTable, 0x68u))) {
        callGuest<void>(kSetPropertyIntAddr, userInst, 8u, readU32(addOffset(ctx, 0x78u)));
    }

    const f32 speed = callGuest<f32>(kCalcVec3LengthAddr, addOffset(ctx, 0x48u));
    callGuest<void>(kSetPropertyFloatAddr, userInst, 3u, speed);
    callGuest<void>(kSetPropertyFloatAddr, userInst, 4u, readF32(addOffset(ctx, 0x54u)));
    callGuest<void>(kSetPropertyIntAddr, userInst, 6u, readU32(addOffset(ctx, 0x98u)));

    u8* actor = readPtr(addOffset(ctx, 0x94u));
    if (actor != nullptr) {
        if (readU8(addOffset(actor, 0x437u)) == 0u) {
            callGuest<void>(kSetPropertyFloatAddr, userInst, 5u, floatZero);
        } else {
            const f32 diffY = readF32(addOffset(actor, 0x474u)) - readF32(addOffset(actor, 0x214u));
            callGuest<void>(kSetPropertyFloatAddr, userInst, 5u, diffY);
        }
    }

    const u32 raw68 = readU32(addOffset(ctx, 0x68u));
    const u32 prop0 = raw68 & 0x3fu;
    callGuest<void>(kSetPropertyIntAddr, userInst, 0u, prop0);
    const u32 prop1 = callGuest<u32>(kMapSubMaterialPropAddr, readGuestPtr(kSoundMatMgrGlobalAddr),
                                     prop0, (readU32(addOffset(ctx, 0x68u)) >> 6) & 0xfu);
    callGuest<void>(kSetPropertyIntAddr, userInst, 1u, prop1);

    if (prop0 == 8u) {
        const f32 val80 = readF32(addOffset(ctx, 0x80u));
        const f32 floorVal = readGuestF32(kProp7FloorMat8Addr);
        const f32 diff = val80 - floorVal;
        const f32 clamped = diff >= 0.0f ? val80 : floorVal;
        callGuest<void>(kSetPropertyFloatAddr, userInst, 7u, clamped);
    } else {
        f32 floorVal = floatZero;
        u8* actor2 = readPtr(addOffset(ctx, 0x94u));
        const bool hasFlag3 =
            actor2 != nullptr &&
            ((readU32(addOffset(readPtr(addOffset(actor2, 0x444u)), 0x0cu)) >> 3) & 1u) != 0u;
        if (!hasFlag3) {
            u8* spatialMgr = readGuestPtr(kSpatialMgrGlobalAddr);
            u8* spatialSub = nullptr;
            if (readU32(addOffset(spatialMgr, 0x45cu)) > 3u) {
                spatialSub = readPtr(addOffset(readPtr(addOffset(spatialMgr, 0x464u)), 0x0cu));
            }
            floorVal = readF32(addOffset(spatialSub, 0x2c0u));
        }
        const f32 val80 = readF32(addOffset(ctx, 0x80u));
        const f32 diff = val80 - floorVal;
        const f32 clamped = diff >= 0.0f ? val80 : floorVal;
        callGuest<void>(kSetPropertyFloatAddr, userInst, 7u, clamped);
    }
#endif
}

} // namespace ksys

BOTW_EXPORT(0x033751fc, &ksys::buildContactName033751fc);
BOTW_EXPORT(0x0336f988, &ksys::emitContactEffect0336f988);
BOTW_EXPORT(0x03375c94, &ksys::formatContactKey03375c94);
BOTW_EXPORT(0x03370644, &ksys::searchContactAction03370644);
BOTW_EXPORT(0x0336f008, &ksys::updateContactXLinkProps0336f008);
