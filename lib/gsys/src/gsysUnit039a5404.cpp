#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>

namespace gsys {

#if BOTW_GUEST_LAYOUT
namespace detail_039a5404 {

constexpr u32 kFnAlloc = 0x0308e578u;
constexpr u32 kFnAssureFixedStringTerm = 0x030b0fbcu;
constexpr u32 kFnConstructParamObjBase = 0x03a90cccu;
constexpr u32 kFnInitParamListNode = 0x03acfdfcu;
constexpr u32 kFnConstructParamBase = 0x03acfe58u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kVtblFixed64Init = 0x1034b8ccu;
constexpr u32 kVtblFixed64Param = 0x1034b8fcu;
constexpr u32 kVtblStringParam = 0x1034b964u;
constexpr u32 kVtblParamObjA = 0x1034baa8u;
constexpr u32 kVtblParamObjB = 0x1034bb80u;

constexpr u32 kStrParamMeta = 0x1034b8c8u;
constexpr u32 kStrParamKey0A = 0x1034b9f4u;
constexpr u32 kStrParamDefault = 0x1034ba00u;
constexpr u32 kStrParamKey0B = 0x1034ba0cu;
constexpr u32 kStrParamKey1A = 0x1034ba1cu;
constexpr u32 kStrParamKey1B = 0x1034ba28u;
constexpr u32 kStrParamKey2A = 0x1034ba48u;
constexpr u32 kStrParamKey2B = 0x1034ba58u;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, botw::host_to_guest(val)); }

inline u8 readGuestU8(u32 addr) { return readU8(guestPtr(addr)); }

inline void assureSafeStringTerm(u8* safeStr) {
    const u32 vtbl = readU32(offsetGuestPtr(safeStr, 4u));
    botw::abi::call<void>(readU32(guestPtr(vtbl + 0x1cu)), safeStr);
}

inline s32 boundedStrlen(const u8* cstr, u8 nulChar) {
    s32 len = 0;
    const u8* cursor = cstr;
    while (readU8(cursor) != nulChar) {
        ++len;
        cursor = offsetGuestPtr(cursor, 1u);
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline void copySafeStringIntoFixed(u8* fixedStr, u8* srcStr) {
    u8* dstCstr = readPtr(fixedStr);
    assureSafeStringTerm(srcStr);
    u8* srcCstr = readPtr(srcStr);
    if (dstCstr == srcCstr) {
        return;
    }
    assureSafeStringTerm(srcStr);
    const u8 nulChar = readGuestU8(kEmptyCharAddr);
    s32 copyLen = boundedStrlen(readPtr(srcStr), nulChar);
    const s32 cap = readS32(offsetGuestPtr(fixedStr, 8u));
    if (copyLen >= cap) {
        copyLen = cap - 1;
    }
    botw::abi::call<void>(kFnOSBlockMove, dstCstr, srcCstr, static_cast<u32>(copyLen), 0u);
    writeU8(offsetGuestPtr(dstCstr, static_cast<u32>(copyLen)), nulChar);
}

inline void initStringParamMember(u8* self, u32 memberOffset, u32 keyAAddr, u32 keyBAddr) {
    botw::GuestLocal<std::array<u8, 0x74u>> scratch;
    u8* base = scratch.ptr()->data();
    u8* defaultStr = base;
    u8* keyAStr = offsetGuestPtr(base, 0x08u);
    u8* keyBStr = offsetGuestPtr(base, 0x10u);
    u8* metaStr = offsetGuestPtr(base, 0x18u);
    u8* tempFixed = offsetGuestPtr(base, 0x20u);

    writePtr(tempFixed, offsetGuestPtr(tempFixed, 0x0cu));
    writeU32(offsetGuestPtr(tempFixed, 4u), kFixedSafeStringVtblAddr);
    writeU32(offsetGuestPtr(tempFixed, 8u), 0x40u);
    writeU32(defaultStr, kStrParamDefault);
    writeU32(offsetGuestPtr(defaultStr, 4u), kSafeStringVtblAddr);
    botw::abi::call<void>(kFnAssureFixedStringTerm, tempFixed);
    writeU32(offsetGuestPtr(tempFixed, 4u), kVtblFixed64Init);
    copySafeStringIntoFixed(tempFixed, defaultStr);
    writeU32(offsetGuestPtr(tempFixed, 4u), kVtblFixed64Param);

    writeU32(keyAStr, keyAAddr);
    writeU32(offsetGuestPtr(keyAStr, 4u), kSafeStringVtblAddr);
    writeU32(keyBStr, keyBAddr);
    writeU32(offsetGuestPtr(keyBStr, 4u), kSafeStringVtblAddr);

    u8* member = offsetGuestPtr(self, memberOffset);
    if (member == nullptr) {
        member = botw::abi::call<u8*>(kFnAlloc, 0x58u);
        if (member == nullptr) {
            return;
        }
    }
    botw::abi::call<void>(kFnConstructParamBase, member);
    writeU32(offsetGuestPtr(member, 8u), kVtblStringParam);

    u8* inner = offsetGuestPtr(member, 0x0cu);
    if (inner == nullptr) {
        inner = botw::abi::call<u8*>(kFnAlloc, 0x4cu);
    }
    if (inner != nullptr) {
        writePtr(inner, offsetGuestPtr(inner, 0x0cu));
        writeU32(offsetGuestPtr(inner, 4u), kFixedSafeStringVtblAddr);
        writeU32(offsetGuestPtr(inner, 8u), 0x40u);
        botw::abi::call<void>(kFnAssureFixedStringTerm, inner);
        writeU32(offsetGuestPtr(inner, 4u), kVtblFixed64Init);
        writeU8(readPtr(inner), readGuestU8(kEmptyCharAddr));
    }

    writeU32(offsetGuestPtr(member, 0x10u), kVtblFixed64Param);
    writeU32(metaStr, kStrParamMeta);
    writeU32(offsetGuestPtr(metaStr, 4u), kSafeStringVtblAddr);
    botw::abi::call<void>(kFnInitParamListNode, member, keyAStr, keyBStr, metaStr, self);
    copySafeStringIntoFixed(offsetGuestPtr(member, 0x0cu), tempFixed);
}

} // namespace detail_039a5404
#endif

u8* constructModelParamObj_039a4430(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_039a5404;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnAlloc, 0x1b4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::abi::call<void>(kFnConstructParamObjBase, self);
    writeU32(offsetGuestPtr(self, 0x18u), kVtblParamObjA);
    writeU32(offsetGuestPtr(self, 0x1cu), kVtblParamObjB);

    initStringParamMember(self, 0xacu, kStrParamKey0A, kStrParamKey0B);
    initStringParamMember(self, 0x104u, kStrParamKey1A, kStrParamKey1B);
    initStringParamMember(self, 0x15cu, kStrParamKey2A, kStrParamKey2B);
    return self;
#else
    return self;
#endif
}

} // namespace gsys

BOTW_EXPORT(0x039a4430, &gsys::constructModelParamObj_039a4430);
