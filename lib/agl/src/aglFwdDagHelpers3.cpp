// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include <array>

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline u64 readU64(const u8* p) { return *reinterpret_cast<const be<u64>*>(p); }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }
[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<be<u64>*>(p) = v; }
[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u64>>(addr);
#else
    (void)addr;
    return 0ull;
#endif
}
[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] u32 fwdHelper3_03a53614(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb668u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a1 + 4u));
    [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a5351cu, a0, v2, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m8 = c4;
    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = readU32(stackBuf.ptr()->data() + 8u);
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 80u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308eb18u, v6, v5, 0x00000001u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030bb69cu, v0);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    return c9;
}

[[maybe_unused]] u32 fwdHelper3_03a5bed8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035f214u);
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x1035f060u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03acfdfcu, a0, a2, a3, v1, a4);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU8(a1);
        writeGuestU8((a0 + 12u), static_cast<u8>(v3));
        m10 = c2;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03acfe58u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 8u), 0x1035f214u);
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x1035f060u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03acfdfcu, c4, a2, a3, v6, a4);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU8(a1);
            writeGuestU8((c4 + 12u), static_cast<u8>(v8));
            m9 = c7;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper3_03a5bfd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035f334u);
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x1035f062u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03acfdfcu, a0, a2, a3, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32(a1);
        writeGuestU32((a0 + 12u), v3);
        m10 = c2;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03acfe58u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 8u), 0x1035f334u);
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x1035f062u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03acfdfcu, c4, a2, a3, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU32(a1);
            writeGuestU32((c4 + 12u), v8);
            m9 = c7;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper3_03a72798(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x10361158u);
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x10360f21u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03acfdfcu, a0, a2, a3, v1, a4);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU8(a1);
        writeGuestU8((a0 + 12u), static_cast<u8>(v3));
        m10 = c2;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03acfe58u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 8u), 0x10361158u);
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x10360f21u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03acfdfcu, c4, a2, a3, v6, a4);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU8(a1);
            writeGuestU8((c4 + 12u), static_cast<u8>(v8));
            m9 = c7;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper3_03a72878(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103611e8u);
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x10360f23u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03acfdfcu, a0, a2, a3, v1, a4);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32(a1);
        writeGuestU32((a0 + 12u), v3);
        m10 = c2;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03acfe58u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 8u), 0x103611e8u);
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x10360f23u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03acfdfcu, c4, a2, a3, v6, a4);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU32(a1);
            writeGuestU32((c4 + 12u), v8);
            m9 = c7;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper3_03a729ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x10361278u);
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x10360f24u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03acfdfcu, a0, a2, a3, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32(a1);
        writeGuestU32((a0 + 12u), v3);
        m10 = c2;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03acfe58u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 8u), 0x10361278u);
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x10360f24u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03acfdfcu, c4, a2, a3, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU32(a1);
            writeGuestU32((c4 + 12u), v8);
            m9 = c7;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper3_03a74d7c() {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a74d04u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readU32(stackBuf.ptr()->data() + 8u);
    [[maybe_unused]] u32 m4 = c1;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a74d6cu, v2, c1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper3_03a7e894(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 56u));
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(0x03a4d73cu, v4, v3, a2, a3, a4, a5, a6, v2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    [[maybe_unused]] u32 v7 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 v8 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v9 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 m13 = m6;
    if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
        writeU32(stackBuf.ptr()->data() + 28u, v9);
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 64u));
        writeU32(stackBuf.ptr()->data() + 24u, v8);
        [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 20u;
        writeU32(stackBuf.ptr()->data() + 20u, v7);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a4d73cu, v11, v10);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m13 = c12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper3_03a7e914(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 56u));
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(0x03a4d724u, v4, v3, a2, a3, a4, a5, a6, v2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    [[maybe_unused]] u32 v7 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 v8 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v9 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 m13 = m6;
    if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
        writeU32(stackBuf.ptr()->data() + 28u, v9);
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 64u));
        writeU32(stackBuf.ptr()->data() + 24u, v8);
        [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 20u;
        writeU32(stackBuf.ptr()->data() + 20u, v7);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a4d724u, v11, v10);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m13 = c12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper3_03a85dc4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    botw::GuestLocal<std::array<u8, 592>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1688u));
    [[maybe_unused]] u32 v1 = (((v0 << 27) | (v0 >> 5)) & 0x00000001u);
    [[maybe_unused]] u32 v2 = (v1 ^ 0x0001u);
    [[maybe_unused]] u32 m42 = a0;
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 564u));
        [[maybe_unused]] u32 m41 = a0;
        if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 984u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 =
                botw::abi::call<u32>(0x03a775ecu, v4, a1, a2, a3, a4, a5, v3, v1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 20u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030c0928u, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 196u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a82f34u, v8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u8* v10 = stackBuf.ptr()->data() + 196u;
            [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 568u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a82dc8u, v10, v11);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            [[maybe_unused]] u32 v13 = readGuestU32((a0 + 904u));
            [[maybe_unused]] u32 v14 = static_cast<u32>(a0 + 380u);
            [[maybe_unused]] u8* v15 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
            [[maybe_unused]] u32 v16 = readGuestU32((a0 + 912u));
            [[maybe_unused]] u32 v17 = static_cast<u32>(static_cast<s32>(v13) * 6);
            [[maybe_unused]] u32 v18 = readGuestU32((a0 + 908u));
            writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
            [[maybe_unused]] u32 v19 = (v17 + v18);
            writeU32(stackBuf.ptr()->data() + 12u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(
                0x03a858ecu, a0, a1, v14, v16, v19, 0x00000000u, v15, 0x00000001u);
#else
            [[maybe_unused]] const u32 c20 = 0u;
#endif
            [[maybe_unused]] u32 v21 = readU32(stackBuf.ptr()->data() + 24u);
            [[maybe_unused]] u32 v22 = readU32(stackBuf.ptr()->data() + 44u);
            [[maybe_unused]] u32 v23 = (v21 & 0xfffffff9u);
            writeU32(stackBuf.ptr()->data() + 24u, v23);
            [[maybe_unused]] u32 v24 = (v22 & 0x0000fe00u);
            [[maybe_unused]] u32 v25 = readU32(stackBuf.ptr()->data() + 20u);
            [[maybe_unused]] u32 v26 = ((v22 & ~0x0000ff00u) | (v24 & 0x0000ff00u));
            writeU32(stackBuf.ptr()->data() + 44u, v26);
            [[maybe_unused]] u32 v27 = (v25 & 0xfffffffcu);
            [[maybe_unused]] u8* v28 = stackBuf.ptr()->data() + 20u;
            writeU32(stackBuf.ptr()->data() + 20u, v27);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x030c0a80u, v28, a1);
#else
            [[maybe_unused]] const u32 c29 = 0u;
#endif
            [[maybe_unused]] u32 v30 = static_cast<u32>(a0 + 920u);
            [[maybe_unused]] u8* v31 = stackBuf.ptr()->data() + 172u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c32 = botw::abi::call<u32>(0x030c4190u, v31, v30);
#else
            [[maybe_unused]] const u32 c32 = 0u;
#endif
            [[maybe_unused]] u32 v33 = static_cast<u32>(a0 + 920u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c34 = botw::abi::call<u32>(0x030c44ccu, c32, a1, v33);
#else
            [[maybe_unused]] const u32 c34 = 0u;
#endif
            [[maybe_unused]] u32 v35 = static_cast<u32>(static_cast<s32>(a2) * 48);
            [[maybe_unused]] u8* v36 = stackBuf.ptr()->data() + 196u;
            [[maybe_unused]] u32 v37 = (0x10596848u + v35);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c38 =
                botw::abi::call<u32>(0x03abfb5cu, a1, v36, v37, 0x105498d4u, 0x1054a51cu);
#else
            [[maybe_unused]] const u32 c38 = 0u;
#endif
            [[maybe_unused]] u32 v39 = static_cast<u32>(a0 + 984u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c40 = botw::abi::call<u32>(0x03a775ecu, v39);
#else
            [[maybe_unused]] const u32 c40 = 0u;
#endif
            m41 = c40;
        }
        writeGuestU32((a0 + 904u), 0xffffffffu);
        writeGuestU32((a0 + 912u), 0xffffffffu);
        writeGuestU32((a0 + 908u), 0xffffffffu);
        m42 = m41;
    }
    return m42;
}

[[maybe_unused]] u32 fwdHelper3_03aa2dd4(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a90cccu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 172u);
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 8u, 0x10366b1cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ad3140u, v1, v2, 0x00000001u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 24u), 0x10366b48u);
        writeGuestU32((a0 + 204u), 0x10366c38u);
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 568u);
        writeGuestU32((a0 + 28u), 0x10366c00u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a9d88cu, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 1312u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03ad4ed0u, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m18 = c7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000053cu);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a90cccu, c8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 v10 = static_cast<u32>(c8 + 172u);
            [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x10366b1cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 =
                botw::abi::call<u32>(0x03ad3140u, v10, v11, 0x00000001u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            writeGuestU32((c8 + 24u), 0x10366b48u);
            writeGuestU32((c8 + 204u), 0x10366c38u);
            [[maybe_unused]] u32 v13 = static_cast<u32>(c8 + 568u);
            writeGuestU32((c8 + 28u), 0x10366c00u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a9d88cu, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            [[maybe_unused]] u32 v15 = static_cast<u32>(c8 + 1312u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03ad4ed0u, v15);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            m17 = c16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper3_03aac3d0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a90cccu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 172u);
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 8u, 0x10367f10u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ad3140u, v1, v2, 0x00000000u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 24u), 0x10367f40u);
        writeGuestU32((a0 + 204u), 0x10368030u);
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 568u);
        writeGuestU32((a0 + 28u), 0x10367ff8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03aa5f64u, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 1360u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03ad4ed0u, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m18 = c7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000056cu);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a90cccu, c8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 v10 = static_cast<u32>(c8 + 172u);
            [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x10367f10u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 =
                botw::abi::call<u32>(0x03ad3140u, v10, v11, 0x00000000u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            writeGuestU32((c8 + 24u), 0x10367f40u);
            writeGuestU32((c8 + 204u), 0x10368030u);
            [[maybe_unused]] u32 v13 = static_cast<u32>(c8 + 568u);
            writeGuestU32((c8 + 28u), 0x10367ff8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03aa5f64u, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            [[maybe_unused]] u32 v15 = static_cast<u32>(c8 + 1360u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03ad4ed0u, v15);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            m17 = c16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper3_03ab55d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047eb9cu);
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a6) == static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 28u;
        writeU32(stackBuf.ptr()->data() + 28u, a5);
        writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x03ac47c0u, v0, a1, v1, a2, a3, a4, 0x00000001u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ab52f8u, a0, a1, c2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU8((a0 + 1186u), static_cast<u8>(a6));
        writeGuestU8((a0 + 1184u), static_cast<u8>(0x00000001u));
        m7 = c3;
    } else {
        writeU32(stackBuf.ptr()->data() + 24u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
        writeU32(stackBuf.ptr()->data() + 12u, 0x00000001u);
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 20u;
        writeU32(stackBuf.ptr()->data() + 20u, a5);
        writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(0x03ac4ac0u, v0, a1, v4, a2, a3, a4, 0x00000001u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ab52f8u, a0, a1, c5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        writeGuestU8((a0 + 1186u), static_cast<u8>(a6));
        writeGuestU8((a0 + 1184u), static_cast<u8>(0x00000001u));
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper3_03ac4c4c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readU8(stackBuf.ptr()->data() + 75u);
    [[maybe_unused]] u32 v1 = readU8(stackBuf.ptr()->data() + 71u);
    [[maybe_unused]] u32 v2 = readU32(stackBuf.ptr()->data() + 64u);
    [[maybe_unused]] u32 m3 = 0x00000006u;
    if (static_cast<s32>(a6) == static_cast<s32>(0x00000000u)) {
        m3 = 0x00000001u;
    }
    writeU32(stackBuf.ptr()->data() + 32u, v1);
    writeU32(stackBuf.ptr()->data() + 12u, a6);
    writeU32(stackBuf.ptr()->data() + 20u, a7);
    [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 192u);
    writeU32(stackBuf.ptr()->data() + 24u, 0x00000000u);
    writeU32(stackBuf.ptr()->data() + 28u, v2);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 =
        botw::abi::call<u32>(0x03ac42d8u, a0, a1, v4, a2, a3, m3, a4, a5);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 fwdHelper3_03ac58bc(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readU32(stackBuf.ptr()->data() + 40u);
    [[maybe_unused]] u32 v1 = readU8(stackBuf.ptr()->data() + 47u);
    [[maybe_unused]] u32 v2 = readGuestU8(a0);
    [[maybe_unused]] u32 v3 = (v2 & 0x00000001u);
    [[maybe_unused]] u32 v4 = (v3 ^ 0x0001u);
    if (static_cast<s32>(v4) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03ac584cu, a0);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        return c5;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(0x1047eb9cu);
    writeU32(stackBuf.ptr()->data() + 8u, v0);
    writeU32(stackBuf.ptr()->data() + 12u, v1);
    writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03ac47c0u, v6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03ac574cu, a0, c7);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 fwdHelper3_03b0141c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    botw::GuestLocal<std::array<u8, 72>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047eb9cu);
    [[maybe_unused]] u32 m16 = 0u;
    if (a2 < 0x0003u) {
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a6) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 28u;
            writeU32(stackBuf.ptr()->data() + 28u, a5);
            writeU32(stackBuf.ptr()->data() + 12u, 0x00000001u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(
                0x03ac47c0u, v0, a1, v1, 0x0000001au, a3, a4, 0x00000001u, 0x00000000u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b0129cu, a0, a1, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m7 = c3;
        } else {
            writeU32(stackBuf.ptr()->data() + 24u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
            writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
            [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 20u;
            writeU32(stackBuf.ptr()->data() + 20u, a5);
            writeU32(stackBuf.ptr()->data() + 12u, 0x00000001u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(
                0x03ac4ac0u, v0, a1, v4, 0x0000001au, a3, a4, 0x00000001u, 0x00000000u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b0129cu, a0, a1, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        writeGuestU8((a0 + 825u), static_cast<u8>(a6));
        writeGuestU8((a0 + 824u), static_cast<u8>(0x00000001u));
        m16 = m7;
    } else {
        [[maybe_unused]] u32 m15 = 0u;
        if (a2 == 0x0003u) {
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(a6) == static_cast<s32>(0x00000000u)) {
                writeU32(stackBuf.ptr()->data() + 48u, 0x10263910u);
                writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
                writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
                [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 44u;
                writeU32(stackBuf.ptr()->data() + 44u, a5);
                writeU32(stackBuf.ptr()->data() + 12u, 0x00000001u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(
                    0x03ac47c0u, v0, a1, v8, 0x00000014u, a3, a4, 0x00000001u, 0x00000000u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03b0129cu, a0, a1, c9);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                m14 = c10;
            } else {
                writeU32(stackBuf.ptr()->data() + 40u, 0x10263910u);
                writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
                writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
                [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 36u;
                writeU32(stackBuf.ptr()->data() + 36u, a5);
                writeU32(stackBuf.ptr()->data() + 12u, 0x00000001u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(
                    0x03ac4ac0u, v0, a1, v11, 0x00000014u, a3, a4, 0x00000001u, 0x00000000u);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03b0129cu, a0, a1, c12);
#else
                [[maybe_unused]] const u32 c13 = 0u;
#endif
                m14 = c13;
            }
            writeGuestU8((a0 + 825u), static_cast<u8>(a6));
            writeGuestU8((a0 + 824u), static_cast<u8>(0x00000001u));
            m15 = m14;
        } else {
            writeGuestU8((a0 + 825u), static_cast<u8>(a6));
            writeGuestU8((a0 + 824u), static_cast<u8>(0x00000001u));
            m15 = v0;
        }
        m16 = m15;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper3_03b0736c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047eb9cu);
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a6) == static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 28u;
        writeU32(stackBuf.ptr()->data() + 28u, a5);
        writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x03ac47c0u, v0, a1, v1, a2, a3, a4, 0x00000001u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b0715cu, a0, a1, c2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU8((a0 + 1189u), static_cast<u8>(a6));
        writeGuestU8((a0 + 1188u), static_cast<u8>(0x00000001u));
        m7 = c3;
    } else {
        writeU32(stackBuf.ptr()->data() + 24u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
        writeU32(stackBuf.ptr()->data() + 12u, 0x00000001u);
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 20u;
        writeU32(stackBuf.ptr()->data() + 20u, a5);
        writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(0x03ac4ac0u, v0, a1, v4, a2, a3, a4, 0x00000001u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b0715cu, a0, a1, c5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        writeGuestU8((a0 + 1189u), static_cast<u8>(a6));
        writeGuestU8((a0 + 1188u), static_cast<u8>(0x00000001u));
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper3_03b1d7cc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103715e4u);
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x10371511u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03acfdfcu, a0, a2, a3, v1, a4);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32(a1);
        writeGuestU32((a0 + 12u), v3);
        m10 = c2;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03acfe58u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 8u), 0x103715e4u);
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x10371511u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03acfdfcu, c4, a2, a3, v6, a4);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU32(a1);
            writeGuestU32((c4 + 12u), v8);
            m9 = c7;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

} // namespace

BOTW_EXPORT(0x03a53614, &fwdHelper3_03a53614);
BOTW_EXPORT(0x03a5bed8, &fwdHelper3_03a5bed8);
BOTW_EXPORT(0x03a5bfd4, &fwdHelper3_03a5bfd4);
BOTW_EXPORT(0x03a72798, &fwdHelper3_03a72798);
BOTW_EXPORT(0x03a72878, &fwdHelper3_03a72878);
BOTW_EXPORT(0x03a729ac, &fwdHelper3_03a729ac);
BOTW_EXPORT(0x03a74d7c, &fwdHelper3_03a74d7c);
BOTW_EXPORT(0x03a7e894, &fwdHelper3_03a7e894);
BOTW_EXPORT(0x03a7e914, &fwdHelper3_03a7e914);
BOTW_EXPORT(0x03a85dc4, &fwdHelper3_03a85dc4);
BOTW_EXPORT(0x03aa2dd4, &fwdHelper3_03aa2dd4);
BOTW_EXPORT(0x03aac3d0, &fwdHelper3_03aac3d0);
BOTW_EXPORT(0x03ab55d0, &fwdHelper3_03ab55d0);
BOTW_EXPORT(0x03ac4c4c, &fwdHelper3_03ac4c4c);
BOTW_EXPORT(0x03ac58bc, &fwdHelper3_03ac58bc);
BOTW_EXPORT(0x03b0141c, &fwdHelper3_03b0141c);
BOTW_EXPORT(0x03b0736c, &fwdHelper3_03b0736c);
BOTW_EXPORT(0x03b1d7cc, &fwdHelper3_03b1d7cc);
