// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/mem.h"

namespace al {

struct ByamlHeader {
    be<u16> mMagic;
    be<u16> mVersion;
    be<u32> mHashKeyTableOffset;
    be<u32> mStringTableOffset;
    be<u32> mRootOffset;
};
BOTW_CHECK_SIZE(ByamlHeader, 0x10);

// Container nodes start with a big-endian word holding the node type and a 24-bit entry count.
inline s32 getByamlContainerSize(const u8* node) {
    return static_cast<s32>(*reinterpret_cast<const be<u32>*>(node) & 0xffffffu);
}

// Offsets and indices read from a BYML file are applied with wrapping 32-bit address arithmetic.
template <typename T> inline const T* offsetByamlPtr(const void* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const T>(botw::host_to_guest(base) + offset);
#else
    return reinterpret_cast<const T*>(static_cast<const u8*>(base) + offset);
#endif
}

inline s32 compareByamlString(const char* lhs, const char* rhs) {
    const u8* a = reinterpret_cast<const u8*>(lhs);
    const u8* b = reinterpret_cast<const u8*>(rhs);
    while (*a == *b && *a != 0) {
        ++a;
        ++b;
    }
    return static_cast<s32>(*a) - static_cast<s32>(*b);
}

// Constructors allocate the object if they are called without one.
template <typename T> inline T* allocateIfNull(T* self) {
    constexpr u32 cOperatorNewAddr = 0x0308e578u;
    if (self)
        return self;
    return botw::abi::call<T*>(cOperatorNewAddr, static_cast<u32>(sizeof(T)));
}

bool verifiByamlHeader(const ByamlHeader* header);
bool verifiByamlStringTable(const u8* node);
bool verifiByaml(const u8* data);

} // namespace al
