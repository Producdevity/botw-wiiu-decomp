// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_big_named_ctors {

constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kVec3ZeroAddr = 0x10549dd0u;

constexpr u32 kFnAllocArray = 0x0308e60cu;
constexpr u32 kFnPtrArraySetBuffer = 0x0308ea24u;
constexpr u32 kFnBufferedFormat = 0x030b0e10u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnIndicatorEntryCtor = 0x034de7bcu;
constexpr u32 kFnIndicatorPostInit = 0x034de8dcu;
constexpr u32 kFnByamlIterCtor = 0x0396bd98u;
constexpr u32 kFnByamlIsValid = 0x0396bf60u;
constexpr u32 kFnByamlTryGetIterByKey = 0x0396c2bcu;
constexpr u32 kFnByamlTryGetStringByKey = 0x0396c384u;
constexpr u32 kFnByamlTryGetBoolByKey = 0x0396c6c8u;
constexpr u32 kFnByamlTryGetIterByIndex = 0x0396c904u;
constexpr u32 kFnByamlGetSize = 0x0396ce3cu;
constexpr u32 kFnByamlTryGetVec3ByKey = 0x0396d888u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u; // relocated 0x0434bff8

constexpr u32 kVtblFixedSafeString32 = 0x102ce15cu;
constexpr u32 kAddrIndicatorAllocTag = 0x102ce118u;
constexpr u32 kAddrKeyLocations = 0x102ce23cu;
constexpr u32 kAddrKeyEntryFlag = 0x102ce22cu;
constexpr u32 kAddrKeyEntryName = 0x102ce288u;
constexpr u32 kAddrKeyEntryPos = 0x102ce298u;
constexpr u32 kAddrKeyEntryFlagName = 0x102ce234u;
constexpr u32 kAddrKeyEntryStepName = 0x102ce224u;
constexpr u32 kAddrKeyEntrySubFlag = 0x102ce24cu;
constexpr u32 kAddrKeyActors = 0x102ce2a4u;

constexpr u32 kAddrFmtInvalidRoot = 0x102ce258u;
constexpr u32 kAddrFmtInvalidSection = 0x102ce2b8u;
constexpr u32 kAddrFmtAllocSection1 = 0x102ce300u;
constexpr u32 kAddrFmtGetElem1 = 0x102ce374u;
constexpr u32 kAddrFmtInvalidElem1 = 0x102ce3c0u;
constexpr u32 kAddrFmtEmplace1 = 0x102ce408u;
constexpr u32 kAddrFmtMissingField1 = 0x102ce45cu;
constexpr u32 kAddrFmtAllocSection2 = 0x102ce4c0u;
constexpr u32 kAddrFmtGetElem2 = 0x102ce52cu;
constexpr u32 kAddrFmtInvalidElem2 = 0x102ce574u;
constexpr u32 kAddrFmtEmplace2 = 0x102ce5b8u;
constexpr u32 kAddrFmtMissingField2 = 0x102ce604u;

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline u32 readU32(const u8* base, u32 off) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(guestConstOffset(base, off)));
}

inline s32 readS32(const u8* base, u32 off) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(guestConstOffset(base, off)));
}

inline u8* readPtr(const u8* base, u32 off) {
    return *reinterpret_cast<const botw::gptr<u8>*>(guestConstOffset(base, off));
}

inline void writeU8(u8* base, u32 off, u8 val) { *guestOffset(base, off) = val; }

inline void writeU32(u8* base, u32 off, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(guestOffset(base, off)) = val;
}

inline void writeS32(u8* base, u32 off, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(guestOffset(base, off)) = val;
}

inline void writePtr(u8* base, u32 off, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(guestOffset(base, off)) = val;
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
    const u32 vtbl = readU32(obj, vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline s32 safeStrLen(const u8* str, u8 nullChar) {
    s32 len = 0;
    while (*str != nullChar) {
        ++len;
        ++str;
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline u32 indicatorCstr(u8* strObj) {
    vcallAt<void>(strObj, 0x04u, 0x1cu);
    return readU32(strObj, 0x00u);
}

inline u32 indicatorCopyLiteralAndCstr(u8* dstStr, u32 literalAddr, u8 nullChar) {
    const u32 dstAddr = readU32(dstStr, 0x00u);
    botw::GuestLocal<std::array<u8, 8>> tmpStr{};
    u8* const tmpBuf = tmpStr.ptr()->data();
    writeU32(tmpBuf, 0x00u, literalAddr);
    writeU32(tmpBuf, 0x04u, kVtblSafeString);
    vcallAt<void>(tmpBuf, 0x04u, 0x1cu);
    const u32 srcAddr = readU32(tmpBuf, 0x00u);
    if (dstAddr != srcAddr) {
        vcallAt<void>(tmpBuf, 0x04u, 0x1cu);
        s32 len = safeStrLen(readPtr(tmpBuf, 0x00u), nullChar);
        const s32 bufSize = readS32(dstStr, 0x08u);
        if (len >= bufSize) {
            len = bufSize - 1;
        }
        callVoid(kFnOSBlockMove, dstAddr, srcAddr, static_cast<u32>(len), 0u);
        writeU8(guestPtr(dstAddr + static_cast<u32>(len)), 0u, nullChar);
    }
    vcallAt<void>(dstStr, 0x04u, 0x1cu);
    return readU32(dstStr, 0x00u);
}

inline void indicatorInitObjArrayPool(u8* objArray, s32 count, u8* buf) {
    constexpr u32 kEntrySize = 0x3cu;
    writePtr(objArray, 0x0cu, buf);
    const s32 linkCount = count - 1;
    for (s32 idx = 0; idx < linkCount; ++idx) {
        const u32 off = static_cast<u32>(idx) * kEntrySize;
        writePtr(buf, off, guestOffset(buf, off + kEntrySize));
    }
    const u32 ptrArrayOffset = static_cast<u32>(count) * kEntrySize;
    writeU32(buf, ptrArrayOffset - kEntrySize, 0u);
    writePtr(objArray, 0x10u, buf);
    callVoid(kFnPtrArraySetBuffer, objArray, count, guestOffset(buf, ptrArrayOffset));
}

inline void indicatorInitEntryParam(u8* param, u32 mode) {
    writeU8(param, 0x00u, 0u);
    writeU32(param, 0x04u, kNullCharAddr);
    writeU32(param, 0x08u, readGuestU32(kVec3ZeroAddr + 0x00u));
    writeU32(param, 0x0cu, readGuestU32(kVec3ZeroAddr + 0x04u));
    writeU32(param, 0x10u, readGuestU32(kVec3ZeroAddr + 0x08u));
    writeU32(param, 0x14u, kNullCharAddr);
    writeU32(param, 0x18u, kNullCharAddr);
    writeU32(param, 0x1cu, mode);
    writeU8(param, 0x20u, 0u);
}

inline bool indicatorEmplaceEntry(u8* objArray, u8* param) {
    if (readS32(objArray, 0x00u) >= readS32(objArray, 0x04u)) {
        return false;
    }
    u8* node = readPtr(objArray, 0x0cu);
    if (node != nullptr) {
        writeU32(objArray, 0x0cu, readU32(node, 0x00u));
        node = callPtr(kFnIndicatorEntryCtor, node, param);
    }
    const s32 curCount = readS32(objArray, 0x00u);
    if (curCount < readS32(objArray, 0x04u)) {
        const u32 ptrsAddr = readU32(objArray, 0x08u);
        writePtr(guestPtr(ptrsAddr + (static_cast<u32>(curCount) << 2u)), 0u, node);
        writeS32(objArray, 0x00u, readS32(objArray, 0x00u) + 1);
    }
    return node != nullptr;
}

} // namespace detail_big_named_ctors
#endif

bool indicatorInit(u8* self, u8* iter, u8* errorMsg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_big_named_ctors;

    u8* const quest = readPtr(self, 0x2cu);
    const u32 questNameCstr = readU32(quest, 0x30u);

    botw::GuestLocal<std::array<u8, 8>> questNameLocal{};
    u8* const questName = questNameLocal.ptr()->data();
    writeU32(questName, 0x00u, questNameCstr);
    writeU32(questName, 0x04u, kVtblSafeString);

    if (callS32(kFnByamlIsValid, iter) == 0) {
        callVoid(kFnBufferedFormat, errorMsg, kAddrFmtInvalidRoot, indicatorCstr(questName));
        return false;
    }

    botw::GuestLocal<std::array<u8, 44>> sectionKeyLocal{};
    u8* const sectionKey = sectionKeyLocal.ptr()->data();
    writePtr(sectionKey, 0x00u, guestOffset(sectionKey, 0x0cu));
    writeU32(sectionKey, 0x04u, kVtblBufferedSafeString);
    writeU32(sectionKey, 0x08u, 32u);
    callVoid(kFnAssureTermination, sectionKey);
    const u8 nullChar = readGuestU8(kNullCharAddr);
    writeU8(readPtr(sectionKey, 0x00u), 0u, nullChar);
    writeU32(sectionKey, 0x04u, kVtblFixedSafeString32);

    botw::GuestLocal<std::array<u8, 44>> fieldKeyLocal{};
    u8* const fieldKey = fieldKeyLocal.ptr()->data();
    writePtr(fieldKey, 0x00u, guestOffset(fieldKey, 0x0cu));
    writeU32(fieldKey, 0x04u, kVtblBufferedSafeString);
    writeU32(fieldKey, 0x08u, 32u);
    callVoid(kFnAssureTermination, fieldKey);
    writeU8(readPtr(fieldKey, 0x00u), 0u, nullChar);
    writeU32(fieldKey, 0x04u, kVtblFixedSafeString32);

    botw::GuestLocal<std::array<u8, 8>> section1IterLocal{};
    u8* const section1Iter = section1IterLocal.ptr()->data();
    callVoid(kFnByamlIterCtor, section1Iter);

    const u32 section1Key = indicatorCopyLiteralAndCstr(sectionKey, kAddrKeyLocations, nullChar);
    if (callS32(kFnByamlTryGetIterByKey, iter, section1Iter, section1Key) != 0) {
        if (callS32(kFnByamlIsValid, section1Iter) == 0) {
            const u32 nameAddr = indicatorCstr(questName);
            const u32 keyAddr = indicatorCstr(sectionKey);
            callVoid(kFnBufferedFormat, errorMsg, kAddrFmtInvalidSection, nameAddr, keyAddr);
            return false;
        }

        const s32 count = callS32(kFnByamlGetSize, section1Iter);
        if (count > 0) {
            u8* const buf = callPtr(kFnAllocArray, static_cast<u32>(count) << 6u,
                                    readU32(self, 0x28u), 4u, kAddrIndicatorAllocTag);
            if (buf == nullptr) {
                callVoid(kFnBufferedFormat, errorMsg, kAddrFmtAllocSection1,
                         indicatorCstr(questName));
                return false;
            }

            indicatorInitObjArrayPool(self, count, buf);

            botw::GuestLocal<std::array<u8, 8>> elemIterLocal{};
            u8* const elemIter = elemIterLocal.ptr()->data();
            callVoid(kFnByamlIterCtor, elemIter);

            botw::GuestLocal<std::array<u8, 0x24>> paramLocal{};
            u8* const param = paramLocal.ptr()->data();

            for (s32 i = 0; i < count; ++i) {
                if (callS32(kFnByamlTryGetIterByIndex, section1Iter, elemIter, i) == 0) {
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtGetElem1,
                             indicatorCstr(questName), i);
                    return false;
                }
                if (callS32(kFnByamlIsValid, elemIter) == 0) {
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtInvalidElem1,
                             indicatorCstr(questName), i);
                    return false;
                }

                indicatorInitEntryParam(param, 1u);

                const u32 flagKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntryFlag, nullChar);
                if (callS32(kFnByamlTryGetBoolByKey, elemIter, param, flagKey) == 0) {
                    continue;
                }

                const u32 nameKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntryName, nullChar);
                if (callS32(kFnByamlTryGetStringByKey, elemIter, guestOffset(param, 0x04u),
                            nameKey) == 0) {
                    const u32 nameAddr = indicatorCstr(questName);
                    const u32 keyAddr = indicatorCstr(fieldKey);
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtMissingField1, nameAddr, i,
                             keyAddr);
                    return false;
                }

                const u32 posKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntryPos, nullChar);
                if (callS32(kFnByamlTryGetVec3ByKey, guestOffset(param, 0x08u), elemIter, posKey) ==
                    0) {
                    const u32 nameAddr = indicatorCstr(questName);
                    const u32 keyAddr = indicatorCstr(fieldKey);
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtMissingField1, nameAddr, i,
                             keyAddr);
                    return false;
                }

                const u32 flagNameKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntryFlagName, nullChar);
                if (callS32(kFnByamlTryGetStringByKey, elemIter, guestOffset(param, 0x14u),
                            flagNameKey) == 0) {
                    const u32 nameAddr = indicatorCstr(questName);
                    const u32 keyAddr = indicatorCstr(fieldKey);
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtMissingField1, nameAddr, i,
                             keyAddr);
                    return false;
                }

                const u32 stepNameKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntryStepName, nullChar);
                if (callS32(kFnByamlTryGetStringByKey, elemIter, guestOffset(param, 0x18u),
                            stepNameKey) == 0) {
                    const u32 nameAddr = indicatorCstr(questName);
                    const u32 keyAddr = indicatorCstr(fieldKey);
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtMissingField1, nameAddr, i,
                             keyAddr);
                    return false;
                }

                const u32 subFlagKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntrySubFlag, nullChar);
                callS32(kFnByamlTryGetBoolByKey, elemIter, guestOffset(param, 0x20u), subFlagKey);

                if (!indicatorEmplaceEntry(self, param)) {
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtEmplace1,
                             indicatorCstr(questName), i);
                    return false;
                }
            }
        }
    }

    botw::GuestLocal<std::array<u8, 8>> section2IterLocal{};
    u8* const section2Iter = section2IterLocal.ptr()->data();
    callVoid(kFnByamlIterCtor, section2Iter);

    const u32 section2Key = indicatorCopyLiteralAndCstr(sectionKey, kAddrKeyActors, nullChar);
    if (callS32(kFnByamlTryGetIterByKey, iter, section2Iter, section2Key) != 0) {
        if (callS32(kFnByamlIsValid, section2Iter) == 0) {
            const u32 nameAddr = indicatorCstr(questName);
            const u32 keyAddr = indicatorCstr(sectionKey);
            callVoid(kFnBufferedFormat, errorMsg, kAddrFmtInvalidSection, nameAddr, keyAddr);
            return false;
        }

        const s32 count = callS32(kFnByamlGetSize, section2Iter);
        if (count > 0) {
            u8* const buf = callPtr(kFnAllocArray, static_cast<u32>(count) << 6u,
                                    readU32(self, 0x28u), 4u, kAddrIndicatorAllocTag);
            if (buf == nullptr) {
                callVoid(kFnBufferedFormat, errorMsg, kAddrFmtAllocSection2,
                         indicatorCstr(questName));
                return false;
            }

            indicatorInitObjArrayPool(guestOffset(self, 0x14u), count, buf);

            botw::GuestLocal<std::array<u8, 8>> elemIterLocal{};
            u8* const elemIter = elemIterLocal.ptr()->data();
            callVoid(kFnByamlIterCtor, elemIter);

            botw::GuestLocal<std::array<u8, 0x24>> paramLocal{};
            u8* const param = paramLocal.ptr()->data();

            for (s32 i = 0; i < count; ++i) {
                if (callS32(kFnByamlTryGetIterByIndex, section2Iter, elemIter, i) == 0) {
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtGetElem2,
                             indicatorCstr(questName), i);
                    return false;
                }
                if (callS32(kFnByamlIsValid, elemIter) == 0) {
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtInvalidElem2,
                             indicatorCstr(questName), i);
                    return false;
                }

                indicatorInitEntryParam(param, 0u);

                const u32 posKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntryPos, nullChar);
                if (callS32(kFnByamlTryGetVec3ByKey, guestOffset(param, 0x08u), elemIter, posKey) ==
                    0) {
                    const u32 nameAddr = indicatorCstr(questName);
                    const u32 keyAddr = indicatorCstr(fieldKey);
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtMissingField2, nameAddr, i,
                             keyAddr);
                    return false;
                }

                const u32 stepNameKey =
                    indicatorCopyLiteralAndCstr(fieldKey, kAddrKeyEntryStepName, nullChar);
                if (callS32(kFnByamlTryGetStringByKey, elemIter, guestOffset(param, 0x18u),
                            stepNameKey) == 0) {
                    const u32 nameAddr = indicatorCstr(questName);
                    const u32 keyAddr = indicatorCstr(fieldKey);
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtMissingField2, nameAddr, i,
                             keyAddr);
                    return false;
                }

                if (!indicatorEmplaceEntry(guestOffset(self, 0x14u), param)) {
                    callVoid(kFnBufferedFormat, errorMsg, kAddrFmtEmplace2,
                             indicatorCstr(questName), i);
                    return false;
                }
            }
        }
    }

    callVoid(kFnIndicatorPostInit, self);
    return true;
#else
    (void)self;
    (void)iter;
    (void)errorMsg;
    return false;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x034debb0, &ksys::indicatorInit);
