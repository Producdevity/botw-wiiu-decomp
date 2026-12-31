#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit0354bc18 {

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kVtableBufferedSafeString = 0x10263950u;
constexpr u32 kVtableFixedSafeString23 = 0x102dfe50u;
constexpr u32 kVtableFixedSafeString26 = 0x102dfec8u;
constexpr u32 kVtableFixedSafeString32 = 0x102dff30u;
constexpr u32 kVtableParamIOBase = 0x102dffd0u;
constexpr u32 kVtableParamBool = 0x102e02c8u;
constexpr u32 kVtableParamF32 = 0x102e0358u;
constexpr u32 kVtableParamStr32 = 0x102e03e8u;
constexpr u32 kVtableParamList = 0x102e0478u;
constexpr u32 kVtableParamObjB = 0x102e04c0u;
constexpr u32 kVtableParamObjA = 0x102e0508u;
constexpr u32 kVtableParamIODerivedA = 0x102e0640u;
constexpr u32 kVtableParamIODerivedB = 0x102e0650u;

constexpr u32 kAddrNullChar = 0x10263a00u;
constexpr u32 kAddrEmptySafeString = 0x10549fecu;

constexpr u32 kAddrStrParamAFloat1Name = 0x102dfe0cu;
constexpr u32 kAddrStrParamBBoolMeta = 0x102dfe15u;
constexpr u32 kAddrStrEmptyMeta = 0x102dfe16u;
constexpr u32 kAddrStrParamBStr3Name = 0x102dfe18u;
constexpr u32 kAddrStrParamAStr2Name = 0x102e00f0u;
constexpr u32 kAddrStrParamBStr2Name = 0x102e0100u;
constexpr u32 kAddrStrParamAFloat2Label = 0x102e010cu;
constexpr u32 kAddrStrEnum2Text = 0x102e0128u;
constexpr u32 kAddrStrParamBStr3Label = 0x102e0144u;
constexpr u32 kAddrStrParamBBoolLabel = 0x102e015cu;
constexpr u32 kAddrStrParamAFloat2Name = 0x102e0180u;
constexpr u32 kAddrStrEnum1Text = 0x102e018cu;
constexpr u32 kAddrStrParamBStr1Name = 0x102e01a4u;
constexpr u32 kAddrStrParamBStr1Label = 0x102e01b0u;
constexpr u32 kAddrStrParamBStr2Label = 0x102e01c4u;
constexpr u32 kAddrStrParamBStr4Name = 0x102e01d8u;
constexpr u32 kAddrStrParamBStr4Label = 0x102e01e4u;
constexpr u32 kAddrStrParamBFloat1Name = 0x102e0200u;
constexpr u32 kAddrStrParamBFloat1Label = 0x102e020cu;
constexpr u32 kAddrStrParamBFloat1Meta = 0x102e0228u;
constexpr u32 kAddrStrParamBBoolName = 0x102e023cu;
constexpr u32 kAddrStrParamAStr1Name = 0x102e0250u;
constexpr u32 kAddrStrParamAStr1Label = 0x102e025cu;
constexpr u32 kAddrStrParamAStr2Label = 0x102e0270u;
constexpr u32 kAddrStrParamAFloat1Label = 0x102e0298u;
constexpr u32 kAddrStrParamAFloatMeta = 0x102e02b4u;
constexpr u32 kAddrParamAFloatDefault = 0x102e0550u;
constexpr u32 kAddrStrParamIOType = 0x102e0554u;
constexpr u32 kAddrParamBFloatDefault = 0x102e055cu;

constexpr u32 kAddrEnum1Atexit = 0x104701a8u;
constexpr u32 kAddrEnum2Atexit = 0x104701b4u;
constexpr u32 kAddrEnum1PtrGuard = 0x10486c68u;
constexpr u32 kAddrEnum1BufGuard = 0x10486c6cu;
constexpr u32 kAddrEnum2PtrGuard = 0x10486c70u;
constexpr u32 kAddrEnum2BufGuard = 0x10486c74u;
constexpr u32 kAddrEnum1Buf = 0x10494a64u;
constexpr u32 kAddrEnum2Buf = 0x10494a88u;
constexpr u32 kAddrEnum1Table = 0x10494ab0u;
constexpr u32 kAddrEnum1Ptr = 0x10494ab8u;
constexpr u32 kAddrEnum2Ptr = 0x10494abcu;
constexpr u32 kAddrEnum2Table = 0x10494ac0u;

constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnListNodeInsertFront = 0x0308e7e8u;
constexpr u32 kFnParseEnumList = 0x030ac648u;
constexpr u32 kFnGetStaticInitMutex = 0x030ac724u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnLockMutex = 0x030bb668u;
constexpr u32 kFnUnlockMutex = 0x030bb69cu;
constexpr u32 kFnParamInitListNode = 0x03acfdfcu;
constexpr u32 kFnParameterBaseCtor = 0x03acfe58u;
constexpr u32 kFnConstructIParameterIO = 0x03ad3140u;
constexpr u32 kFnInitParamList = 0x03ad417cu;
constexpr u32 kFnIParameterObjCtor = 0x03ad4ed0u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnRegisterAtexit = 0x0420ce6cu;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* base, u32 offset) { return *offsetGuestConst(base, offset); }

inline u32 readGuestU32(const u8* base, u32 offset) {
    return static_cast<u32>(
        *reinterpret_cast<const botw::be<u32>*>(offsetGuestConst(base, offset)));
}

inline s32 readGuestS32(const u8* base, u32 offset) {
    return static_cast<s32>(readGuestU32(base, offset));
}

inline u8* readGuestPtr(const u8* base, u32 offset) { return guestPtr(readGuestU32(base, offset)); }

inline void writeGuestU8(u8* base, u32 offset, u8 val) { *offsetGuest(base, offset) = val; }

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = val;
}

inline void writeGuestS32(u8* base, u32 offset, s32 val) {
    writeGuestU32(base, offset, static_cast<u32>(val));
}

inline void writeGuestPtr(u8* base, u32 offset, u8* val) {
    writeGuestU32(base, offset, botw::host_to_guest(val));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline u8* readGlobalPtr(u32 addr) { return guestPtr(readGlobalU32(addr)); }

inline void writeGlobalU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline void callSafeStringAssure(u8* strObj) {
    const u32 vtbl = readGuestU32(strObj, 0x04u);
    const u32 fnAddr = readGlobalU32(vtbl + 0x1cu);
    botw::abi::call<void>(fnAddr, strObj);
}

inline s32 calcSafeStringLen(const u8* cstr, u8 nulChar) {
    if (readGuestU8(cstr, 0x00u) == nulChar) {
        return 0;
    }
    s32 len = 0;
    for (;;) {
        ++len;
        if (len > 0x80000) {
            return 0;
        }
        if (readGuestU8(cstr, static_cast<u32>(len)) == nulChar) {
            return len;
        }
    }
}

inline void copyFromSafeString(u8* dstObj, u8* srcObj) {
    u8* dstBuf = readGuestPtr(dstObj, 0x00u);
    callSafeStringAssure(srcObj);
    u8* srcBuf = readGuestPtr(srcObj, 0x00u);
    if (dstBuf == srcBuf) {
        return;
    }
    callSafeStringAssure(srcObj);
    const u8* srcLenBuf = readGuestPtr(srcObj, 0x00u);
    const u8 nul = readGlobalU8(kAddrNullChar);
    s32 len = calcSafeStringLen(srcLenBuf, nul);
    const s32 cap = readGuestS32(dstObj, 0x08u);
    if (len >= cap) {
        len = cap - 1;
    }
    botw::abi::call<void>(kFnOSBlockMove, dstBuf, srcBuf, static_cast<u32>(len), 0u);
    writeGuestU8(dstBuf, static_cast<u32>(len), nul);
}

inline void initSafeStringLocal(u8* dst, u32 cstrAddr) {
    writeGuestU32(dst, 0x00u, cstrAddr);
    writeGuestU32(dst, 0x04u, kVtableSafeString);
}

inline void initFixedString32FromEmpty(u8* dstObj, u8* emptyStr, u32 emptyVtbl, u8* emptyCStr) {
    writeGuestPtr(dstObj, 0x00u, offsetGuest(dstObj, 0x0cu));
    writeGuestU32(dstObj, 0x04u, kVtableBufferedSafeString);
    writeGuestS32(dstObj, 0x08u, 32);
    botw::abi::call<void>(kFnAssureTermination, dstObj);
    writeGuestU32(dstObj, 0x04u, kVtableFixedSafeString32);

    u8* dstBuf = readGuestPtr(dstObj, 0x00u);
    botw::abi::call<void>(readGlobalU32(emptyVtbl + 0x1cu), emptyStr);
    if (dstBuf != emptyCStr) {
        botw::abi::call<void>(readGlobalU32(emptyVtbl + 0x1cu), emptyStr);
        const u8 nul = readGlobalU8(kAddrNullChar);
        s32 len = calcSafeStringLen(emptyCStr, nul);
        const s32 cap = readGuestS32(dstObj, 0x08u);
        if (len >= cap) {
            len = cap - 1;
        }
        botw::abi::call<void>(kFnOSBlockMove, dstBuf, emptyCStr, static_cast<u32>(len), 0u);
        writeGuestU8(dstBuf, static_cast<u32>(len), nul);
    }
}

inline void initString32Param(u8* ownerObj, u32 paramOff, u32 nameAddr, u32 labelAddr, u32 metaAddr,
                              u8* emptyStr, u32 emptyVtbl, u8* emptyCStr) {
    botw::GuestLocal<std::array<u8, 44u>> defaultStrBuf{};
    u8* defaultStr = defaultStrBuf->data();
    initFixedString32FromEmpty(defaultStr, emptyStr, emptyVtbl, emptyCStr);

    u8* param = offsetGuest(ownerObj, paramOff);
    botw::abi::call<void>(kFnParameterBaseCtor, param);
    writeGuestU32(param, 0x08u, kVtableParamStr32);

    u8* memberStr = offsetGuest(param, 0x0cu);
    writeGuestPtr(memberStr, 0x00u, offsetGuest(memberStr, 0x0cu));
    writeGuestU32(memberStr, 0x04u, kVtableBufferedSafeString);
    writeGuestS32(memberStr, 0x08u, 32);
    botw::abi::call<void>(kFnAssureTermination, memberStr);
    writeGuestU8(readGuestPtr(memberStr, 0x00u), 0x00u, readGlobalU8(kAddrNullChar));
    writeGuestU32(memberStr, 0x04u, kVtableFixedSafeString32);

    botw::GuestLocal<std::array<u8, 8u>> nameStr{};
    botw::GuestLocal<std::array<u8, 8u>> labelStr{};
    botw::GuestLocal<std::array<u8, 8u>> metaStr{};
    initSafeStringLocal(nameStr->data(), nameAddr);
    initSafeStringLocal(labelStr->data(), labelAddr);
    initSafeStringLocal(metaStr->data(), metaAddr);

    botw::abi::call<void>(kFnParamInitListNode, param, nameStr->data(), labelStr->data(),
                          metaStr->data(), ownerObj);
    copyFromSafeString(memberStr, defaultStr);
}

inline void initF32Param(u8* ownerObj, u32 paramOff, u32 nameAddr, u32 labelAddr, u32 metaAddr,
                         u32 defaultValBits) {
    u8* param = offsetGuest(ownerObj, paramOff);
    botw::abi::call<void>(kFnParameterBaseCtor, param);
    writeGuestU32(param, 0x08u, kVtableParamF32);

    botw::GuestLocal<std::array<u8, 8u>> nameStr{};
    botw::GuestLocal<std::array<u8, 8u>> labelStr{};
    botw::GuestLocal<std::array<u8, 8u>> metaStr{};
    initSafeStringLocal(nameStr->data(), nameAddr);
    initSafeStringLocal(labelStr->data(), labelAddr);
    initSafeStringLocal(metaStr->data(), metaAddr);

    botw::abi::call<void>(kFnParamInitListNode, param, nameStr->data(), labelStr->data(),
                          metaStr->data(), ownerObj);
    writeGuestU32(param, 0x0cu, defaultValBits);
}

inline void initBoolParam(u8* ownerObj, u32 paramOff, u32 nameAddr, u32 labelAddr, u32 metaAddr,
                          u8 defaultVal) {
    u8* param = offsetGuest(ownerObj, paramOff);
    botw::abi::call<void>(kFnParameterBaseCtor, param);
    writeGuestU32(param, 0x08u, kVtableParamBool);

    botw::GuestLocal<std::array<u8, 8u>> nameStr{};
    botw::GuestLocal<std::array<u8, 8u>> labelStr{};
    botw::GuestLocal<std::array<u8, 8u>> metaStr{};
    initSafeStringLocal(nameStr->data(), nameAddr);
    initSafeStringLocal(labelStr->data(), labelAddr);
    initSafeStringLocal(metaStr->data(), metaAddr);

    botw::abi::call<void>(kFnParamInitListNode, param, nameStr->data(), labelStr->data(),
                          metaStr->data(), ownerObj);
    writeGuestU8(param, 0x0cu, defaultVal);
}

inline void initPoolListHeader(u8* header) {
    writeGuestPtr(header, 0x00u, header);
    writeGuestPtr(header, 0x04u, header);
    writeGuestU32(header, 0x08u, 0u);
    writeGuestU32(header, 0x0cu, 0u);
    writeGuestU32(header, 0x10u, 0u);
    writeGuestU32(header, 0x14u, 0u);
}

inline void initParamObjA(u8* obj) {
    botw::abi::call<void>(kFnIParameterObjCtor, obj);
    writeGuestU32(obj, 0x18u, kVtableParamObjA);

    botw::GuestLocal<std::array<u8, 44u>> defaultStr1Buf{};
    u8* defaultStr1 = defaultStr1Buf->data();
    writeGuestPtr(defaultStr1, 0x00u, offsetGuest(defaultStr1, 0x0cu));
    writeGuestU32(defaultStr1, 0x04u, kVtableBufferedSafeString);
    writeGuestS32(defaultStr1, 0x08u, 32);
    botw::abi::call<void>(kFnAssureTermination, defaultStr1);
    writeGuestU32(defaultStr1, 0x04u, kVtableFixedSafeString32);

    u8* emptyStr = guestPtr(kAddrEmptySafeString);
    const u32 emptyVtbl = readGuestU32(emptyStr, 0x04u);
    u8* dstBuf1 = readGuestPtr(defaultStr1, 0x00u);
    botw::abi::call<void>(readGlobalU32(emptyVtbl + 0x1cu), emptyStr);
    u8* emptyCStr = readGuestPtr(emptyStr, 0x00u);
    if (dstBuf1 != emptyCStr) {
        botw::abi::call<void>(readGlobalU32(emptyVtbl + 0x1cu), emptyStr);
        const u8 nul = readGlobalU8(kAddrNullChar);
        s32 len = calcSafeStringLen(emptyCStr, nul);
        const s32 cap = readGuestS32(defaultStr1, 0x08u);
        if (len >= cap) {
            len = cap - 1;
        }
        botw::abi::call<void>(kFnOSBlockMove, dstBuf1, emptyCStr, static_cast<u32>(len), 0u);
        writeGuestU8(dstBuf1, static_cast<u32>(len), nul);
    }

    u8* param1 = offsetGuest(obj, 0x1cu);
    botw::abi::call<void>(kFnParameterBaseCtor, param1);
    writeGuestU32(param1, 0x08u, kVtableParamStr32);
    u8* memberStr1 = offsetGuest(param1, 0x0cu);
    writeGuestPtr(memberStr1, 0x00u, offsetGuest(memberStr1, 0x0cu));
    writeGuestU32(memberStr1, 0x04u, kVtableBufferedSafeString);
    writeGuestS32(memberStr1, 0x08u, 32);
    botw::abi::call<void>(kFnAssureTermination, memberStr1);
    writeGuestU8(readGuestPtr(memberStr1, 0x00u), 0x00u, readGlobalU8(kAddrNullChar));
    writeGuestU32(memberStr1, 0x04u, kVtableFixedSafeString32);

    botw::GuestLocal<std::array<u8, 8u>> name1{};
    botw::GuestLocal<std::array<u8, 8u>> label1{};
    botw::GuestLocal<std::array<u8, 8u>> meta1{};
    initSafeStringLocal(name1->data(), kAddrStrParamAStr1Name);
    initSafeStringLocal(label1->data(), kAddrStrParamAStr1Label);
    initSafeStringLocal(meta1->data(), kAddrStrEmptyMeta);
    botw::abi::call<void>(kFnParamInitListNode, param1, name1->data(), label1->data(),
                          meta1->data(), obj);
    copyFromSafeString(memberStr1, defaultStr1);

    initString32Param(obj, 0x54u, kAddrStrParamAStr2Name, kAddrStrParamAStr2Label,
                      kAddrStrEmptyMeta, emptyStr, emptyVtbl, emptyCStr);

    const u32 defaultFloatBits = readGlobalU32(kAddrParamAFloatDefault);
    initF32Param(obj, 0x8cu, kAddrStrParamAFloat1Name, kAddrStrParamAFloat1Label,
                 kAddrStrParamAFloatMeta, defaultFloatBits);
    initF32Param(obj, 0x9cu, kAddrStrParamAFloat2Name, kAddrStrParamAFloat2Label,
                 kAddrStrParamAFloatMeta, defaultFloatBits);
    writeGuestU8(obj, 0xacu, 0u);
}

inline bool safeStringEqualsEntry(u8* lhsObj, u32 rhsCStrAddr, u8 nulChar) {
    botw::GuestLocal<std::array<u8, 8u>> rhsBuf{};
    u8* rhsObj = rhsBuf->data();
    initSafeStringLocal(rhsObj, rhsCStrAddr);

    callSafeStringAssure(lhsObj);
    callSafeStringAssure(lhsObj);
    const u8* lhs = readGuestPtr(lhsObj, 0x00u);
    callSafeStringAssure(rhsObj);
    const u8* rhs = readGuestPtr(rhsObj, 0x00u);
    if (lhs == rhs) {
        return true;
    }
    for (u32 i = 0u; i <= 0x80000u; ++i) {
        const u8 a = readGuestU8(lhs, i);
        const u8 b = readGuestU8(rhs, i);
        if (a != b) {
            return false;
        }
        if (a == nulChar) {
            return true;
        }
    }
    return false;
}

struct EnumTableSpec {
    u32 ptrGuardAddr;
    u32 ptrAddr;
    u32 bufGuardAddr;
    u32 bufAddr;
    s32 bufSize;
    u32 finalVtbl;
    u32 textLiteralAddr;
    u32 atexitAddr;
    u32 tableAddr;
    s32 expectedLen;
    u32 count;
};

inline void resolveEnumField(u8* self, u32 strOff, u32 dstOff, u8 nulChar,
                             const EnumTableSpec& spec) {
    u8* lhsObj = offsetGuest(self, strOff);
    for (u32 i = 0u; i < spec.count; ++i) {
        if (readGlobalU32(spec.ptrGuardAddr) == 0u) {
            writeGlobalU32(spec.ptrAddr, 0u);
            writeGlobalU32(spec.ptrGuardAddr, 1u);
        }
        if (readGlobalU32(spec.ptrAddr) == 0u) {
            u8* cs = botw::abi::call<u8*>(kFnGetStaticInitMutex);
            botw::abi::call<void>(kFnLockMutex, cs);
            if (readGlobalU32(spec.ptrAddr) == 0u) {
                u8* bufObj = guestPtr(spec.bufAddr);
                if (readGlobalU32(spec.bufGuardAddr) == 0u) {
                    writeGlobalU32(spec.bufGuardAddr, 1u);
                    writeGuestPtr(bufObj, 0x00u, offsetGuest(bufObj, 0x0cu));
                    writeGuestU32(bufObj, 0x04u, kVtableBufferedSafeString);
                    writeGuestS32(bufObj, 0x08u, spec.bufSize);
                    botw::abi::call<void>(kFnAssureTermination, bufObj);
                    writeGuestU32(bufObj, 0x04u, spec.finalVtbl);

                    botw::GuestLocal<std::array<u8, 8u>> litBuf{};
                    initSafeStringLocal(litBuf->data(), spec.textLiteralAddr);
                    u8* dstPtr = readGuestPtr(bufObj, 0x00u);
                    callSafeStringAssure(litBuf->data());
                    u8* srcPtr = readGuestPtr(litBuf->data(), 0x00u);
                    if (dstPtr != srcPtr) {
                        callSafeStringAssure(litBuf->data());
                        const u8* srcLenPtr = readGuestPtr(litBuf->data(), 0x00u);
                        s32 len = calcSafeStringLen(srcLenPtr, nulChar);
                        const s32 cap = readGuestS32(bufObj, 0x08u);
                        if (len >= cap) {
                            len = cap - 1;
                        }
                        botw::abi::call<void>(kFnOSBlockMove, dstPtr, srcPtr, static_cast<u32>(len),
                                              0u);
                        writeGuestU8(dstPtr, static_cast<u32>(len), nulChar);
                    }
                    botw::abi::call<void>(kFnRegisterAtexit, guestPtr(spec.atexitAddr));
                }

                callSafeStringAssure(bufObj);
                const u8* bufCStr = readGuestPtr(bufObj, 0x00u);
                s32 len = 0;
                bool overflowed = false;
                if (readGuestU8(bufCStr, 0x00u) != nulChar) {
                    for (;;) {
                        ++len;
                        if (len > 0x80000) {
                            overflowed = true;
                            break;
                        }
                        if (readGuestU8(bufCStr, static_cast<u32>(len)) == nulChar) {
                            break;
                        }
                    }
                }
                if (!overflowed && len == spec.expectedLen) {
                    callSafeStringAssure(bufObj);
                    botw::abi::call<void>(kFnParseEnumList, guestPtr(spec.tableAddr),
                                          readGuestPtr(bufObj, 0x00u), spec.count);
                }
                writeGlobalU32(spec.ptrAddr, spec.tableAddr);
            }
            botw::abi::call<void>(kFnUnlockMutex, cs);
        }

        u8* table = readGlobalPtr(spec.ptrAddr);
        const u32 entryCStr = readGuestU32(table, i * 4u);
        if (safeStringEqualsEntry(lhsObj, entryCStr, nulChar)) {
            writeGuestU32(self, dstOff, i);
            return;
        }
    }
}

} // namespace detail_ksysUnit0354bc18
#endif

u8* constructParamContainer03549518(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0354bc18;
    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnOperatorNew, 0x2b8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeGuestU32(self, 0x00u, kVtableParamIOBase);
    botw::GuestLocal<std::array<u8, 8u>> typeStr{};
    initSafeStringLocal(typeStr->data(), kAddrStrParamIOType);
    botw::abi::call<void>(kFnConstructIParameterIO, offsetGuest(self, 0x04u), typeStr->data(), 0u);

    writeGuestU32(self, 0x00u, kVtableParamIODerivedA);
    writeGuestU32(self, 0x24u, kVtableParamIODerivedB);

    initPoolListHeader(offsetGuest(self, 0x190u));
    botw::abi::call<void>(kFnInitParamList, offsetGuest(self, 0x1a8u));
    writeGuestU32(self, 0x1c8u, kVtableParamList);

    initPoolListHeader(offsetGuest(self, 0x1ccu));
    botw::abi::call<void>(kFnInitParamList, offsetGuest(self, 0x1e4u));
    writeGuestU32(self, 0x204u, kVtableParamList);

    initParamObjA(offsetGuest(self, 0x208u));
    return self;
#else
    return self;
#endif
}
BOTW_EXPORT(0x03549518, &constructParamContainer03549518);

void resolveParamObjBEnums0354ca8c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0354bc18;
    const u8 nulChar = readGlobalU8(kAddrNullChar);

    constexpr EnumTableSpec kEnum1Spec = {
        kAddrEnum1PtrGuard,
        kAddrEnum1Ptr,
        kAddrEnum1BufGuard,
        kAddrEnum1Buf,
        23,
        kVtableFixedSafeString23,
        kAddrStrEnum1Text,
        kAddrEnum1Atexit,
        kAddrEnum1Table,
        22,
        2u,
    };
    constexpr EnumTableSpec kEnum2Spec = {
        kAddrEnum2PtrGuard,
        kAddrEnum2Ptr,
        kAddrEnum2BufGuard,
        kAddrEnum2Buf,
        26,
        kVtableFixedSafeString26,
        kAddrStrEnum2Text,
        kAddrEnum2Atexit,
        kAddrEnum2Table,
        25,
        3u,
    };

    resolveEnumField(self, 0x98u, 0xc4u, nulChar, kEnum1Spec);
    resolveEnumField(self, 0xd4u, 0x100u, nulChar, kEnum2Spec);
#else
    (void)self;
#endif
}
BOTW_EXPORT(0x0354ca8c, &resolveParamObjBEnums0354ca8c);

u8* allocParamObjB0354d130(u8* pool) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0354bc18;
    if (readGuestS32(pool, 0x08u) >= readGuestS32(pool, 0x14u)) {
        return nullptr;
    }

    u8* node = readGuestPtr(pool, 0x0cu);
    if (node == nullptr) {
        botw::abi::call<void>(kFnListNodeInsertFront, pool, guestPtr(0x128u));
        writeGuestU32(pool, 0x08u, readGuestU32(pool, 0x08u) + 1u);
        return nullptr;
    }
    writeGuestU32(pool, 0x0cu, readGuestU32(node, 0x00u));

    botw::abi::call<void>(kFnIParameterObjCtor, node);
    writeGuestU32(node, 0x18u, kVtableParamObjB);

    botw::GuestLocal<std::array<u8, 44u>> defaultStr1Buf{};
    u8* defaultStr1 = defaultStr1Buf->data();
    writeGuestPtr(defaultStr1, 0x00u, offsetGuest(defaultStr1, 0x0cu));
    writeGuestU32(defaultStr1, 0x04u, kVtableBufferedSafeString);
    writeGuestS32(defaultStr1, 0x08u, 32);
    botw::abi::call<void>(kFnAssureTermination, defaultStr1);
    writeGuestU32(defaultStr1, 0x04u, kVtableFixedSafeString32);

    u8* emptyStr = guestPtr(kAddrEmptySafeString);
    const u32 emptyVtbl = readGuestU32(emptyStr, 0x04u);
    u8* dstBuf1 = readGuestPtr(defaultStr1, 0x00u);
    botw::abi::call<void>(readGlobalU32(emptyVtbl + 0x1cu), emptyStr);
    u8* emptyCStr = readGuestPtr(emptyStr, 0x00u);
    if (dstBuf1 != emptyCStr) {
        botw::abi::call<void>(readGlobalU32(emptyVtbl + 0x1cu), emptyStr);
        const u8 nul = readGlobalU8(kAddrNullChar);
        s32 len = calcSafeStringLen(emptyCStr, nul);
        const s32 cap = readGuestS32(defaultStr1, 0x08u);
        if (len >= cap) {
            len = cap - 1;
        }
        botw::abi::call<void>(kFnOSBlockMove, dstBuf1, emptyCStr, static_cast<u32>(len), 0u);
        writeGuestU8(dstBuf1, static_cast<u32>(len), nul);
    }

    u8* param1 = offsetGuest(node, 0x1cu);
    botw::abi::call<void>(kFnParameterBaseCtor, param1);
    writeGuestU32(param1, 0x08u, kVtableParamStr32);
    u8* memberStr1 = offsetGuest(param1, 0x0cu);
    writeGuestPtr(memberStr1, 0x00u, offsetGuest(memberStr1, 0x0cu));
    writeGuestU32(memberStr1, 0x04u, kVtableBufferedSafeString);
    writeGuestS32(memberStr1, 0x08u, 32);
    botw::abi::call<void>(kFnAssureTermination, memberStr1);
    writeGuestU8(readGuestPtr(memberStr1, 0x00u), 0x00u, readGlobalU8(kAddrNullChar));
    writeGuestU32(memberStr1, 0x04u, kVtableFixedSafeString32);

    botw::GuestLocal<std::array<u8, 8u>> name1{};
    botw::GuestLocal<std::array<u8, 8u>> label1{};
    botw::GuestLocal<std::array<u8, 8u>> meta1{};
    initSafeStringLocal(name1->data(), kAddrStrParamBStr1Name);
    initSafeStringLocal(label1->data(), kAddrStrParamBStr1Label);
    initSafeStringLocal(meta1->data(), kAddrStrEmptyMeta);
    botw::abi::call<void>(kFnParamInitListNode, param1, name1->data(), label1->data(),
                          meta1->data(), node);
    copyFromSafeString(memberStr1, defaultStr1);

    initString32Param(node, 0x54u, kAddrStrParamBStr2Name, kAddrStrParamBStr2Label,
                      kAddrStrEmptyMeta, emptyStr, emptyVtbl, emptyCStr);
    initString32Param(node, 0x8cu, kAddrStrParamBStr3Name, kAddrStrParamBStr3Label,
                      kAddrStrEmptyMeta, emptyStr, emptyVtbl, emptyCStr);
    writeGuestU32(node, 0xc4u, 0u);
    initString32Param(node, 0xc8u, kAddrStrParamBStr4Name, kAddrStrParamBStr4Label,
                      kAddrStrEmptyMeta, emptyStr, emptyVtbl, emptyCStr);
    writeGuestU32(node, 0x100u, 2u);

    initF32Param(node, 0x104u, kAddrStrParamBFloat1Name, kAddrStrParamBFloat1Label,
                 kAddrStrParamBFloat1Meta, readGlobalU32(kAddrParamBFloatDefault));
    initBoolParam(node, 0x114u, kAddrStrParamBBoolName, kAddrStrParamBBoolLabel,
                  kAddrStrParamBBoolMeta, 1u);
    writeGuestU8(node, 0x124u, 0u);

    writeGuestU32(node, 0x128u, 0u);
    writeGuestU32(node, 0x12cu, 0u);
    botw::abi::call<void>(kFnListNodeInsertFront, pool, offsetGuest(node, 0x128u));
    writeGuestU32(pool, 0x08u, readGuestU32(pool, 0x08u) + 1u);
    return node;
#else
    (void)pool;
    return nullptr;
#endif
}
BOTW_EXPORT(0x0354d130, &allocParamObjB0354d130);

u8* allocParamObjA0354dc88(u8* pool) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0354bc18;
    if (readGuestS32(pool, 0x08u) >= readGuestS32(pool, 0x14u)) {
        return nullptr;
    }

    u8* node = readGuestPtr(pool, 0x0cu);
    if (node == nullptr) {
        botw::abi::call<void>(kFnListNodeInsertFront, pool, guestPtr(0xb0u));
        writeGuestU32(pool, 0x08u, readGuestU32(pool, 0x08u) + 1u);
        return nullptr;
    }
    writeGuestU32(pool, 0x0cu, readGuestU32(node, 0x00u));

    initParamObjA(node);

    writeGuestU32(node, 0xb0u, 0u);
    writeGuestU32(node, 0xb4u, 0u);
    botw::abi::call<void>(kFnListNodeInsertFront, pool, offsetGuest(node, 0xb0u));
    writeGuestU32(pool, 0x08u, readGuestU32(pool, 0x08u) + 1u);
    return node;
#else
    (void)pool;
    return nullptr;
#endif
}
BOTW_EXPORT(0x0354dc88, &allocParamObjA0354dc88);

} // namespace ksys
