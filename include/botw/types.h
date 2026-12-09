#pragma once

#include <cstddef>
#include <cstdint>

using s8 = int8_t;
using s16 = int16_t;
using s32 = int32_t;
using s64 = int64_t;
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using f32 = float;
using f64 = double;

#if !defined(BOTW_NATIVE_LAYOUT)
#define BOTW_NATIVE_LAYOUT 0
#endif

#if !BOTW_NATIVE_LAYOUT
#define BOTW_GUEST_LAYOUT 1
#else
#define BOTW_GUEST_LAYOUT 0
#endif

#if BOTW_GUEST_LAYOUT
#define BOTW_CHECK_SIZE(Type, GuestSize)                                                           \
    static_assert(sizeof(Type) == (GuestSize), "Wii U layout size mismatch for " #Type)
#define BOTW_CHECK_OFFSET(Type, Field, GuestOffset)                                                \
    static_assert(offsetof(Type, Field) == (GuestOffset),                                          \
                  "Wii U offset mismatch for " #Type "::" #Field)
#define BOTW_PAD(OffsetHex, Bytes) u8 unknown_##OffsetHex[Bytes]
#else
#define BOTW_CHECK_SIZE(Type, GuestSize) static_assert(sizeof(Type) > 0, #Type)
#define BOTW_CHECK_OFFSET(Type, Field, GuestOffset) static_assert(sizeof(Type) > 0, #Type)
#define BOTW_PAD(OffsetHex, Bytes)
#endif

#define BOTW_INLINE inline
