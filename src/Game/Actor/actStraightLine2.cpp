#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

constexpr u32 kSafeStringVtable = 0x10263910u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<be<s32>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline s32 ppcFloatToS32(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <std::size_t N>
[[maybe_unused]] inline void fillGuestU32(const std::array<u32, N>& addrs, u32 val) {
    for (u32 addr : addrs) {
        writeGuestU32(addr, val);
    }
}

[[maybe_unused]] inline u8* readActorEntryPtr(const u8* actor) {
    u8* paramGroup = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entryArray = readPtr(paramGroup + 0x244u);
    if (readU32(paramGroup + 0x240u) > 8u) {
        entryArray += 0x20u;
    }
    return readPtr(entryArray);
}

} // namespace

namespace uking {

void initActorStatic_02814f44() {
    const u32 val1de0 = readGuestU32(0x1013d1e0u);
    const u32 val1df0 = readGuestU32(0x1013d1f0u);
    const u32 val1df8 = readGuestU32(0x1013d1f8u);
    const u32 val1dfc = readGuestU32(0x1013d1fcu);
    const u32 val1e24 = readGuestU32(0x1013d224u);
    const u32 val1e28 = readGuestU32(0x1013d228u);
    const u32 val1e2c = readGuestU32(0x1013d22cu);
    const u32 val1e30 = readGuestU32(0x1013d230u);

    writeGuestU32(0x104e7810u, 0u);
    writeGuestU32(0x104e7814u, val1e2c);
    writeGuestU32(0x104e7818u, val1e30);
    writeGuestU32(0x104e781cu, val1e24);
    writeGuestU32(0x104e7820u, val1e28);
    writeGuestU32(0x104e7824u, 0x008004efu);
    writeGuestU8(0x104e7828u, 0u);
    writeGuestU8(0x104e7829u, 0xfeu);

    static constexpr std::array<u32, 40> kAddrs1de0 = {
        0x104e782cu, 0x104e7830u, 0x104e7834u, 0x104e783cu, 0x104e7840u, 0x104e7844u, 0x104e7890u,
        0x104e7894u, 0x104e78a0u, 0x104e78a4u, 0x104e78acu, 0x104e78b4u, 0x104e78bcu, 0x104e78c4u,
        0x104e78ccu, 0x104e78d0u, 0x104e78dcu, 0x104e78e0u, 0x104e78f4u, 0x104e7904u, 0x104e7910u,
        0x104e7920u, 0x104e792cu, 0x104e793cu, 0x104e794cu, 0x104e7950u, 0x104e7954u, 0x104e7958u,
        0x104e796cu, 0x104e7970u, 0x104e7974u, 0x104e797cu, 0x104e7980u, 0x104e7984u, 0x104e7990u,
        0x104e7994u, 0x104e7998u, 0x104e79a0u, 0x104e79a4u, 0x104e79a8u,
    };
    static constexpr std::array<u32, 36> kAddrs1df0 = {
        0x104e7838u, 0x104e7858u, 0x104e786cu, 0x104e7870u, 0x104e7874u, 0x104e7878u,
        0x104e787cu, 0x104e7880u, 0x104e7884u, 0x104e788cu, 0x104e7898u, 0x104e789cu,
        0x104e78b0u, 0x104e78b8u, 0x104e78c0u, 0x104e78d4u, 0x104e78d8u, 0x104e78e4u,
        0x104e78ecu, 0x104e78f0u, 0x104e78f8u, 0x104e78fcu, 0x104e7900u, 0x104e790cu,
        0x104e7914u, 0x104e7918u, 0x104e791cu, 0x104e7924u, 0x104e7930u, 0x104e7934u,
        0x104e7938u, 0x104e7940u, 0x104e7944u, 0x104e7968u, 0x104e7978u, 0x104e7988u,
    };
    static constexpr std::array<u32, 3> kAddrs1df8 = {
        0x104e798cu,
        0x104e799cu,
        0x104e79acu,
    };
    static constexpr std::array<u32, 15> kAddrs1dfc = {
        0x104e7848u, 0x104e784cu, 0x104e7850u, 0x104e7854u, 0x104e785cu,
        0x104e7860u, 0x104e7864u, 0x104e7868u, 0x104e7888u, 0x104e78a8u,
        0x104e78c8u, 0x104e78e8u, 0x104e7908u, 0x104e7928u, 0x104e7948u,
    };
    static constexpr std::array<u32, 3> kAddrs1e28 = {
        0x104e795cu,
        0x104e7960u,
        0x104e7964u,
    };

    fillGuestU32(kAddrs1de0, val1de0);
    fillGuestU32(kAddrs1df0, val1df0);
    fillGuestU32(kAddrs1df8, val1df8);
    fillGuestU32(kAddrs1dfc, val1dfc);
    fillGuestU32(kAddrs1e28, val1e28);
}

void initActorStatic_029c3718() {
    const u32 val224 = readGuestU32(0x1017d224u);
    const u32 val228 = readGuestU32(0x1017d228u);
    const u32 val24c = readGuestU32(0x1017d24cu);
    const u32 val250 = readGuestU32(0x1017d250u);
    const u32 val254 = readGuestU32(0x1017d254u);
    const u32 val258 = readGuestU32(0x1017d258u);
    const u32 val25c = readGuestU32(0x1017d25cu);
    const u32 val260 = readGuestU32(0x1017d260u);

    writeGuestU32(0x104f7cbcu, 0u);
    writeGuestU32(0x104f7cc0u, val254);
    writeGuestU32(0x104f7cc4u, val25c);
    writeGuestU32(0x104f7cc8u, val24c);
    writeGuestU32(0x104f7cccu, val250);
    writeGuestU32(0x104f7cd0u, 0x008004efu);
    writeGuestU8(0x104f7cd4u, 0u);
    writeGuestU8(0x104f7cd5u, 0xfeu);

    static constexpr std::array<u32, 40> kAddrs224 = {
        0x104f7cd8u, 0x104f7cdcu, 0x104f7ce0u, 0x104f7ce8u, 0x104f7cecu, 0x104f7cf0u, 0x104f7d3cu,
        0x104f7d40u, 0x104f7d4cu, 0x104f7d50u, 0x104f7d58u, 0x104f7d60u, 0x104f7d68u, 0x104f7d70u,
        0x104f7d78u, 0x104f7d7cu, 0x104f7d88u, 0x104f7d8cu, 0x104f7da0u, 0x104f7db0u, 0x104f7dbcu,
        0x104f7dccu, 0x104f7dd8u, 0x104f7de8u, 0x104f7df8u, 0x104f7dfcu, 0x104f7e00u, 0x104f7e04u,
        0x104f7e18u, 0x104f7e1cu, 0x104f7e20u, 0x104f7e28u, 0x104f7e2cu, 0x104f7e30u, 0x104f7e3cu,
        0x104f7e40u, 0x104f7e44u, 0x104f7e4cu, 0x104f7e50u, 0x104f7e54u,
    };
    static constexpr std::array<u32, 36> kAddrs258 = {
        0x104f7ce4u, 0x104f7d04u, 0x104f7d18u, 0x104f7d1cu, 0x104f7d20u, 0x104f7d24u,
        0x104f7d28u, 0x104f7d2cu, 0x104f7d30u, 0x104f7d38u, 0x104f7d44u, 0x104f7d48u,
        0x104f7d5cu, 0x104f7d64u, 0x104f7d6cu, 0x104f7d80u, 0x104f7d84u, 0x104f7d90u,
        0x104f7d98u, 0x104f7d9cu, 0x104f7da4u, 0x104f7da8u, 0x104f7dacu, 0x104f7db8u,
        0x104f7dc0u, 0x104f7dc4u, 0x104f7dc8u, 0x104f7dd0u, 0x104f7ddcu, 0x104f7de0u,
        0x104f7de4u, 0x104f7decu, 0x104f7df0u, 0x104f7e14u, 0x104f7e24u, 0x104f7e34u,
    };
    static constexpr std::array<u32, 3> kAddrs228 = {
        0x104f7e38u,
        0x104f7e48u,
        0x104f7e58u,
    };
    static constexpr std::array<u32, 15> kAddrs260 = {
        0x104f7cf4u, 0x104f7cf8u, 0x104f7cfcu, 0x104f7d00u, 0x104f7d08u,
        0x104f7d0cu, 0x104f7d10u, 0x104f7d14u, 0x104f7d34u, 0x104f7d54u,
        0x104f7d74u, 0x104f7d94u, 0x104f7db4u, 0x104f7dd4u, 0x104f7df4u,
    };
    static constexpr std::array<u32, 3> kAddrs250 = {
        0x104f7e08u,
        0x104f7e0cu,
        0x104f7e10u,
    };

    fillGuestU32(kAddrs224, val224);
    fillGuestU32(kAddrs258, val258);
    fillGuestU32(kAddrs228, val228);
    fillGuestU32(kAddrs260, val260);
    fillGuestU32(kAddrs250, val250);
}

void initActorStatic_0273842c() {
    const u32 val884 = readGuestU32(0x10120884u);
    const u32 val88c = readGuestU32(0x1012088cu);
    const u32 val894 = readGuestU32(0x10120894u);
    const u32 val89c = readGuestU32(0x1012089cu);
    const u32 val9dc = readGuestU32(0x101209dcu);

    writeGuestU32(0x104e1b70u, 0u);
    writeGuestU32(0x104e1b74u, val9dc);
    writeGuestU32(0x104e1b78u, val894);
    writeGuestU32(0x104e1b7cu, 0x008004efu);
    writeGuestU8(0x104e1b80u, 0u);
    writeGuestU8(0x104e1b81u, 0xfeu);

    static constexpr std::array<u32, 28> kAddrs884 = {
        0x104e1b84u, 0x104e1b88u, 0x104e1b8cu, 0x104e1b94u, 0x104e1b98u, 0x104e1b9cu, 0x104e1be8u,
        0x104e1becu, 0x104e1bf8u, 0x104e1bfcu, 0x104e1c04u, 0x104e1c0cu, 0x104e1c14u, 0x104e1c1cu,
        0x104e1c24u, 0x104e1c28u, 0x104e1c34u, 0x104e1c38u, 0x104e1c4cu, 0x104e1c5cu, 0x104e1c68u,
        0x104e1c78u, 0x104e1c84u, 0x104e1c94u, 0x104e1ca4u, 0x104e1ca8u, 0x104e1cacu, 0x104e1cb0u,
    };
    static constexpr std::array<u32, 33> kAddrs88c = {
        0x104e1b90u, 0x104e1bb0u, 0x104e1bc4u, 0x104e1bc8u, 0x104e1bccu, 0x104e1bd0u, 0x104e1bd4u,
        0x104e1bd8u, 0x104e1bdcu, 0x104e1be4u, 0x104e1bf0u, 0x104e1bf4u, 0x104e1c08u, 0x104e1c10u,
        0x104e1c18u, 0x104e1c2cu, 0x104e1c30u, 0x104e1c3cu, 0x104e1c44u, 0x104e1c48u, 0x104e1c50u,
        0x104e1c54u, 0x104e1c58u, 0x104e1c64u, 0x104e1c6cu, 0x104e1c70u, 0x104e1c74u, 0x104e1c7cu,
        0x104e1c88u, 0x104e1c8cu, 0x104e1c90u, 0x104e1c98u, 0x104e1c9cu,
    };
    static constexpr std::array<u32, 15> kAddrs89c = {
        0x104e1ba0u, 0x104e1ba4u, 0x104e1ba8u, 0x104e1bacu, 0x104e1bb4u,
        0x104e1bb8u, 0x104e1bbcu, 0x104e1bc0u, 0x104e1be0u, 0x104e1c00u,
        0x104e1c20u, 0x104e1c40u, 0x104e1c60u, 0x104e1c80u, 0x104e1ca0u,
    };
    static constexpr std::array<u32, 3> kAddrs894 = {
        0x104e1cb4u,
        0x104e1cb8u,
        0x104e1cbcu,
    };

    fillGuestU32(kAddrs884, val884);
    fillGuestU32(kAddrs88c, val88c);
    fillGuestU32(kAddrs89c, val89c);
    fillGuestU32(kAddrs894, val894);

    const u64 timeVal = callU64(0x040050a8u);
    writeGuestU32(0x104e1b60u, static_cast<u32>(timeVal >> 32));
    writeGuestU32(0x104e1b64u, static_cast<u32>(timeVal & 0xffffffffu));
    writeGuestU32(0x104e1b68u, 0u);
    writeGuestU32(0x104e1b6cu, 0u);
    writeGuestU32(0x104e1b54u, kSafeStringVtable);
    writeGuestU32(0x104e1b5cu, kSafeStringVtable);
    writeGuestU32(0x104e1b50u, 0x101209e0u);
    writeGuestU32(0x104e1b58u, 0x101209e8u);
}

void initActorStatic_02058db8() {
    const u32 vale48 = readGuestU32(0x10009e48u);
    const u32 vale4c = readGuestU32(0x10009e4cu);
    const u32 vale54 = readGuestU32(0x10009e54u);
    const u32 vale6c = readGuestU32(0x10009e6cu);
    const u32 vale70 = readGuestU32(0x10009e70u);
    const u32 valf04 = readGuestU32(0x10009f04u);
    const u32 valf08 = readGuestU32(0x10009f08u);
    const u32 valf0c = readGuestU32(0x10009f0cu);
    const u32 valf10 = readGuestU32(0x10009f10u);

    writeGuestU32(0x1049a6a4u, 0u);
    writeGuestU32(0x1049a6a8u, valf04);
    writeGuestU32(0x1049a6acu, valf08);
    writeGuestU32(0x1049a6b0u, 0x008004efu);
    writeGuestU8(0x1049a6b4u, 0u);
    writeGuestU8(0x1049a6b5u, 0xfeu);

    static constexpr std::array<u32, 32> kAddrse48 = {
        0x1049a6b8u, 0x1049a6bcu, 0x1049a6c0u, 0x1049a6c8u, 0x1049a6ccu, 0x1049a6d0u, 0x1049a71cu,
        0x1049a720u, 0x1049a72cu, 0x1049a730u, 0x1049a738u, 0x1049a740u, 0x1049a748u, 0x1049a750u,
        0x1049a758u, 0x1049a75cu, 0x1049a768u, 0x1049a76cu, 0x1049a780u, 0x1049a790u, 0x1049a79cu,
        0x1049a7acu, 0x1049a7b8u, 0x1049a7c8u, 0x1049a7d8u, 0x1049a7dcu, 0x1049a7e0u, 0x1049a7e4u,
        0x1049a7fcu, 0x1049a804u, 0x1049a808u, 0x1049a814u,
    };
    static constexpr std::array<u32, 33> kAddrse4c = {
        0x1049a6c4u, 0x1049a6e4u, 0x1049a6f8u, 0x1049a6fcu, 0x1049a700u, 0x1049a704u, 0x1049a708u,
        0x1049a70cu, 0x1049a710u, 0x1049a718u, 0x1049a724u, 0x1049a728u, 0x1049a73cu, 0x1049a744u,
        0x1049a74cu, 0x1049a760u, 0x1049a764u, 0x1049a770u, 0x1049a778u, 0x1049a77cu, 0x1049a784u,
        0x1049a788u, 0x1049a78cu, 0x1049a798u, 0x1049a7a0u, 0x1049a7a4u, 0x1049a7a8u, 0x1049a7b0u,
        0x1049a7bcu, 0x1049a7c0u, 0x1049a7c4u, 0x1049a7ccu, 0x1049a7d0u,
    };
    static constexpr std::array<u32, 16> kAddrse54 = {
        0x1049a6d4u, 0x1049a6d8u, 0x1049a6dcu, 0x1049a6e0u, 0x1049a6e8u, 0x1049a6ecu,
        0x1049a6f0u, 0x1049a6f4u, 0x1049a714u, 0x1049a734u, 0x1049a754u, 0x1049a774u,
        0x1049a794u, 0x1049a7b4u, 0x1049a7d4u, 0x1049a7f4u,
    };
    static constexpr std::array<u32, 3> kAddrsf08 = {
        0x1049a7e8u,
        0x1049a7ecu,
        0x1049a7f0u,
    };

    fillGuestU32(kAddrse48, vale48);
    fillGuestU32(kAddrse4c, vale4c);
    fillGuestU32(kAddrse54, vale54);
    fillGuestU32(kAddrsf08, valf08);
    writeGuestU32(0x1049a7f8u, vale6c);
    writeGuestU32(0x1049a800u, valf0c);
    writeGuestU32(0x1049a80cu, valf10);
    writeGuestU32(0x1049a810u, vale70);
}

void initActorStatic_0257e3b8() {
    const u32 val010 = readGuestU32(0x100e4010u);
    const u32 val014 = readGuestU32(0x100e4014u);
    const u32 val024 = readGuestU32(0x100e4024u);
    const u32 val384 = readGuestU32(0x100e4384u);
    const u32 val388 = readGuestU32(0x100e4388u);

    writeGuestU32(0x104d1ed0u, 0u);
    writeGuestU32(0x104d1ee4u, val384);
    writeGuestU32(0x104d1ee8u, val388);
    writeGuestU32(0x104d1eecu, 0x008004efu);
    writeGuestU8(0x104d1ef0u, 0u);
    writeGuestU8(0x104d1ef1u, 0xfeu);

    static constexpr std::array<u32, 28> kAddrs010 = {
        0x104d1ef4u, 0x104d1ef8u, 0x104d1efcu, 0x104d1f04u, 0x104d1f08u, 0x104d1f0cu, 0x104d1f58u,
        0x104d1f5cu, 0x104d1f68u, 0x104d1f6cu, 0x104d1f74u, 0x104d1f7cu, 0x104d1f84u, 0x104d1f8cu,
        0x104d1f94u, 0x104d1f98u, 0x104d1fa4u, 0x104d1fa8u, 0x104d1fbcu, 0x104d1fccu, 0x104d1fd8u,
        0x104d1fe8u, 0x104d1ff4u, 0x104d2004u, 0x104d2014u, 0x104d2018u, 0x104d201cu, 0x104d2020u,
    };
    static constexpr std::array<u32, 33> kAddrs014 = {
        0x104d1f00u, 0x104d1f20u, 0x104d1f34u, 0x104d1f38u, 0x104d1f3cu, 0x104d1f40u, 0x104d1f44u,
        0x104d1f48u, 0x104d1f4cu, 0x104d1f54u, 0x104d1f60u, 0x104d1f64u, 0x104d1f78u, 0x104d1f80u,
        0x104d1f88u, 0x104d1f9cu, 0x104d1fa0u, 0x104d1facu, 0x104d1fb4u, 0x104d1fb8u, 0x104d1fc0u,
        0x104d1fc4u, 0x104d1fc8u, 0x104d1fd4u, 0x104d1fdcu, 0x104d1fe0u, 0x104d1fe4u, 0x104d1fecu,
        0x104d1ff8u, 0x104d1ffcu, 0x104d2000u, 0x104d2008u, 0x104d200cu,
    };
    static constexpr std::array<u32, 15> kAddrs024 = {
        0x104d1f10u, 0x104d1f14u, 0x104d1f18u, 0x104d1f1cu, 0x104d1f24u,
        0x104d1f28u, 0x104d1f2cu, 0x104d1f30u, 0x104d1f50u, 0x104d1f70u,
        0x104d1f90u, 0x104d1fb0u, 0x104d1fd0u, 0x104d1ff0u, 0x104d2010u,
    };
    static constexpr std::array<u32, 3> kAddrs388 = {
        0x104d2024u,
        0x104d2028u,
        0x104d202cu,
    };

    fillGuestU32(kAddrs010, val010);
    fillGuestU32(kAddrs014, val014);
    fillGuestU32(kAddrs024, val024);
    fillGuestU32(kAddrs388, val388);

    const u64 timeVal = callU64(0x040050a8u);
    writeGuestU32(0x104d1ec0u, static_cast<u32>(timeVal >> 32));
    writeGuestU32(0x104d1ec4u, static_cast<u32>(timeVal & 0xffffffffu));
    writeGuestU32(0x104d1ec8u, 0u);
    writeGuestU32(0x104d1eccu, 0u);
    writeGuestU32(0x104d1ed4u, 0u);
    writeGuestU32(0x104d1ed8u, 0u);
    writeGuestU32(0x104d1edcu, 0u);
    writeGuestU32(0x104d1ee0u, 0u);
}

void initActorStatic_02612754() {
    const u32 val6dc = readGuestU32(0x100f66dcu);
    const u32 val81c = readGuestU32(0x100f681cu);
    const u32 val820 = readGuestU32(0x100f6820u);
    const u32 valb8c = readGuestU32(0x100f6b8cu);
    const u32 valb90 = readGuestU32(0x100f6b90u);

    writeGuestU32(0x104d674cu, 0u);
    writeGuestU32(0x104d6750u, valb8c);
    writeGuestU32(0x104d6754u, valb90);
    writeGuestU32(0x104d6758u, 0x008004efu);
    writeGuestU8(0x104d675cu, 0u);
    writeGuestU8(0x104d675du, 0xfeu);

    static constexpr std::array<u32, 28> kAddrs81c = {
        0x104d6760u, 0x104d6764u, 0x104d6768u, 0x104d6770u, 0x104d6774u, 0x104d6778u, 0x104d67c4u,
        0x104d67c8u, 0x104d67d4u, 0x104d67d8u, 0x104d67e0u, 0x104d67e8u, 0x104d67f0u, 0x104d67f8u,
        0x104d6800u, 0x104d6804u, 0x104d6810u, 0x104d6814u, 0x104d6828u, 0x104d6838u, 0x104d6844u,
        0x104d6854u, 0x104d6860u, 0x104d6870u, 0x104d6880u, 0x104d6884u, 0x104d6888u, 0x104d688cu,
    };
    static constexpr std::array<u32, 33> kAddrs6dc = {
        0x104d676cu, 0x104d678cu, 0x104d67a0u, 0x104d67a4u, 0x104d67a8u, 0x104d67acu, 0x104d67b0u,
        0x104d67b4u, 0x104d67b8u, 0x104d67c0u, 0x104d67ccu, 0x104d67d0u, 0x104d67e4u, 0x104d67ecu,
        0x104d67f4u, 0x104d6808u, 0x104d680cu, 0x104d6818u, 0x104d6820u, 0x104d6824u, 0x104d682cu,
        0x104d6830u, 0x104d6834u, 0x104d6840u, 0x104d6848u, 0x104d684cu, 0x104d6850u, 0x104d6858u,
        0x104d6864u, 0x104d6868u, 0x104d686cu, 0x104d6874u, 0x104d6878u,
    };
    static constexpr std::array<u32, 15> kAddrs820 = {
        0x104d677cu, 0x104d6780u, 0x104d6784u, 0x104d6788u, 0x104d6790u,
        0x104d6794u, 0x104d6798u, 0x104d679cu, 0x104d67bcu, 0x104d67dcu,
        0x104d67fcu, 0x104d681cu, 0x104d683cu, 0x104d685cu, 0x104d687cu,
    };
    static constexpr std::array<u32, 3> kAddrsb90 = {
        0x104d6890u,
        0x104d6894u,
        0x104d6898u,
    };

    fillGuestU32(kAddrs81c, val81c);
    fillGuestU32(kAddrs6dc, val6dc);
    fillGuestU32(kAddrs820, val820);
    fillGuestU32(kAddrsb90, valb90);

    const u64 timeVal = callU64(0x040050a8u);
    const u32 val87c = readGuestU32(0x100f687cu);
    writeGuestU32(0x104d6738u, static_cast<u32>(timeVal >> 32));
    writeGuestU32(0x104d673cu, static_cast<u32>(timeVal & 0xffffffffu));
    writeGuestU32(0x104d6740u, 0u);
    writeGuestU32(0x104d6744u, 0u);
    writeGuestU32(0x104d6748u, val87c);
}

void initActorStatic_02a300cc() {
    const u32 val418 = readGuestU32(0x10188418u);
    const u32 val41c = readGuestU32(0x1018841cu);
    const u32 val420 = readGuestU32(0x10188420u);
    const u32 val424 = readGuestU32(0x10188424u);
    const u32 val428 = readGuestU32(0x10188428u);

    writeGuestU32(0x10502c80u, 0u);
    writeGuestU32(0x10502c84u, val418);
    writeGuestU32(0x10502c88u, val41c);
    writeGuestU32(0x10502c8cu, 0x008004efu);
    writeGuestU8(0x10502c90u, 0u);
    writeGuestU8(0x10502c91u, 0xfeu);

    static constexpr std::array<u32, 28> kAddrs420 = {
        0x10502c94u, 0x10502c98u, 0x10502c9cu, 0x10502ca4u, 0x10502ca8u, 0x10502cacu, 0x10502cf8u,
        0x10502cfcu, 0x10502d08u, 0x10502d0cu, 0x10502d14u, 0x10502d1cu, 0x10502d24u, 0x10502d2cu,
        0x10502d34u, 0x10502d38u, 0x10502d44u, 0x10502d48u, 0x10502d5cu, 0x10502d6cu, 0x10502d78u,
        0x10502d88u, 0x10502d94u, 0x10502da4u, 0x10502db4u, 0x10502db8u, 0x10502dbcu, 0x10502dc0u,
    };
    static constexpr std::array<u32, 33> kAddrs424 = {
        0x10502ca0u, 0x10502cc0u, 0x10502cd4u, 0x10502cd8u, 0x10502cdcu, 0x10502ce0u, 0x10502ce4u,
        0x10502ce8u, 0x10502cecu, 0x10502cf4u, 0x10502d00u, 0x10502d04u, 0x10502d18u, 0x10502d20u,
        0x10502d28u, 0x10502d3cu, 0x10502d40u, 0x10502d4cu, 0x10502d54u, 0x10502d58u, 0x10502d60u,
        0x10502d64u, 0x10502d68u, 0x10502d74u, 0x10502d7cu, 0x10502d80u, 0x10502d84u, 0x10502d8cu,
        0x10502d98u, 0x10502d9cu, 0x10502da0u, 0x10502da8u, 0x10502dacu,
    };
    static constexpr std::array<u32, 15> kAddrs428 = {
        0x10502cb0u, 0x10502cb4u, 0x10502cb8u, 0x10502cbcu, 0x10502cc4u,
        0x10502cc8u, 0x10502cccu, 0x10502cd0u, 0x10502cf0u, 0x10502d10u,
        0x10502d30u, 0x10502d50u, 0x10502d70u, 0x10502d90u, 0x10502db0u,
    };
    static constexpr std::array<u32, 3> kAddrs41c = {
        0x10502dc4u,
        0x10502dc8u,
        0x10502dccu,
    };

    fillGuestU32(kAddrs420, val420);
    fillGuestU32(kAddrs424, val424);
    fillGuestU32(kAddrs428, val428);
    fillGuestU32(kAddrs41c, val41c);

    writeGuestU32(0x10502dd0u, 0xffffffffu);
    writeGuestU32(0x10502dd4u, 0xffffffffu);
    writeGuestU32(0x10502dd8u, 0u);
    writeGuestU32(0x10502ddcu, 0u);

    callVoid(0x0420ce6cu, guestPtr(0x104637a0u));
}

void emitActorHitEffect_0252ee14(u8* self) {
    u8* actor = readPtr(self);
    botw::GuestLocal<std::array<u8, 0x108>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x3cu, 0u);
    writeU32(buf + 0x104u, 0x100d71b8u);
    callVoid(0x031f9818u, buf + 0x40u);

    writeU32(buf + 0x30u, readU32(actor + 0x204u));
    writeU32(buf + 0x34u, readU32(actor + 0x214u));
    writeU32(buf + 0x38u, readU32(actor + 0x224u));
    writeSafeString(buf + 0x28u, 0x100d7334u);
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x30u, buf + 0x28u, 0xcu, 4u);

    u8* entry0 = readActorEntryPtr(actor);
    const f32 baseValue = static_cast<f32>(readS32(entry0 + 0x2cu));
    const f32 scale = readF32(readPtr(self + 0x28u));
    writeS32(buf + 0x24u, ppcFloatToS32(baseValue * scale));
    writeSafeString(buf + 0x00u, 0x100d7338u);
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x24u, buf + 0x00u, 4u, 0u);

    writeF32(buf + 0x1cu, static_cast<f32>(readS32(readPtr(self + 0x20u))));
    writeSafeString(buf + 0x00u, 0x100d7344u);
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x1cu, buf + 0x00u, 4u, 2u);

    u8* entry1 = readActorEntryPtr(actor);
    writeU32(buf + 0x20u, readU32(entry1 + 0x5cu));
    writeSafeString(buf + 0x00u, 0x100d732cu);
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x20u, buf + 0x00u, 4u, 2u);

    callVoid(0x037b55a4u, buf + 0x3cu, readF32(readPtr(self + 0x2cu)));
    callVoid(0x037b55fcu, buf + 0x3cu, readPtr(self));

    const u32 selfVtbl = readU32(self + 0x0cu);
    u8* effectObj = callPtr(readGuestU32(selfVtbl + 0x124u), self);
    const u32 effectVtbl = readU32(effectObj + 0x04u);
    callVoid(readGuestU32(effectVtbl + 0x1cu), effectObj);

    u8* mgrArg0 = readGuestPtr(0x1047c2b8u);
    u8* effectArg1 = readPtr(effectObj);
    u8* globalArg2 = readPtr(readGuestPtr(0x10463f6cu) + 0x10u);
    callVoid(0x037b5e8cu, mgrArg0, effectArg1, globalArg2, self + 0x4cu, buf + 0x3cu, 0u, 1u);
}

void initActorStatic_02484998() {
    const u32 valae0 = readGuestU32(0x100c1ae0u);
    const u32 valaf4 = readGuestU32(0x100c1af4u);
    const u32 valaf8 = readGuestU32(0x100c1af8u);
    const u32 valafc = readGuestU32(0x100c1afcu);
    const u32 valb00 = readGuestU32(0x100c1b00u);

    static constexpr std::array<u32, 5> kZeroAddrs = {
        0x104c9bb8u, 0x104c9bbcu, 0x104c9bc0u, 0x104c9bc4u, 0x104c9bc8u,
    };
    fillGuestU32(kZeroAddrs, 0u);
    writeGuestU32(0x104c9bccu, valaf8);
    writeGuestU32(0x104c9bd0u, valafc);
    writeGuestU32(0x104c9bd4u, 0x008004efu);
    writeGuestU8(0x104c9bd8u, 0u);
    writeGuestU8(0x104c9bd9u, 0xfeu);

    static constexpr std::array<u32, 28> kAddrsae0 = {
        0x104c9bdcu, 0x104c9be0u, 0x104c9be4u, 0x104c9becu, 0x104c9bf0u, 0x104c9bf4u, 0x104c9c40u,
        0x104c9c44u, 0x104c9c50u, 0x104c9c54u, 0x104c9c5cu, 0x104c9c64u, 0x104c9c6cu, 0x104c9c74u,
        0x104c9c7cu, 0x104c9c80u, 0x104c9c8cu, 0x104c9c90u, 0x104c9ca4u, 0x104c9cb4u, 0x104c9cc0u,
        0x104c9cd0u, 0x104c9cdcu, 0x104c9cecu, 0x104c9cfcu, 0x104c9d00u, 0x104c9d04u, 0x104c9d08u,
    };
    static constexpr std::array<u32, 33> kAddrsaf4 = {
        0x104c9be8u, 0x104c9c08u, 0x104c9c1cu, 0x104c9c20u, 0x104c9c24u, 0x104c9c28u, 0x104c9c2cu,
        0x104c9c30u, 0x104c9c34u, 0x104c9c3cu, 0x104c9c48u, 0x104c9c4cu, 0x104c9c60u, 0x104c9c68u,
        0x104c9c70u, 0x104c9c84u, 0x104c9c88u, 0x104c9c94u, 0x104c9c9cu, 0x104c9ca0u, 0x104c9ca8u,
        0x104c9cacu, 0x104c9cb0u, 0x104c9cbcu, 0x104c9cc4u, 0x104c9cc8u, 0x104c9cccu, 0x104c9cd4u,
        0x104c9ce0u, 0x104c9ce4u, 0x104c9ce8u, 0x104c9cf0u, 0x104c9cf4u,
    };
    static constexpr std::array<u32, 15> kAddrsb00 = {
        0x104c9bf8u, 0x104c9bfcu, 0x104c9c00u, 0x104c9c04u, 0x104c9c0cu,
        0x104c9c10u, 0x104c9c14u, 0x104c9c18u, 0x104c9c38u, 0x104c9c58u,
        0x104c9c78u, 0x104c9c98u, 0x104c9cb8u, 0x104c9cd8u, 0x104c9cf8u,
    };
    static constexpr std::array<u32, 3> kAddrsafc = {
        0x104c9d0cu,
        0x104c9d10u,
        0x104c9d14u,
    };

    fillGuestU32(kAddrsae0, valae0);
    fillGuestU32(kAddrsaf4, valaf4);
    fillGuestU32(kAddrsb00, valb00);
    fillGuestU32(kAddrsafc, valafc);
}

void initActorActionState_028b70c4(u8* self, u8* targetPos) {
    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x028b8680u);
    writeU32(buf + 0x690u, 0u);

    writeSafeString(buf + 0x00u, 0x10156278u);
    writeSafeString(buf + 0x08u, 0x10156224u);
    callVoid(readGuestU32(0x1026392cu), buf + 0x08u);
    callVoid(0x030ec604u, buf + 0x10u, readPtr(buf + 0x08u), buf + 0x00u, 0u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x1015623cu);
    callVoid(0x030ec7dcu, buf + 0x10u, targetPos, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156248u);
    callVoid(0x030ec67cu, buf + 0x10u, 0u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156288u);
    callVoid(0x030ec860u, buf + 0x10u, 0u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x1015620cu);
    callVoid(0x030ec860u, buf + 0x10u, 0u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156254u);
    writeSafeString(buf + 0x08u, 0x10156298u);
    const u32 hasFlag = callU32(0x02488de4u, readPtr(self), buf + 0x00u);
    callVoid(0x030ec860u, buf + 0x10u, (hasFlag ^ 1u) & 0xffu, buf + 0x08u, 0xffffffffu);

    u8* node = callPtr(0x0294e3b8u, readPtr(self));
    if (node == nullptr) {
        callVoid(0x030ea2e0u, self);
        callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x028b871cu, 0u, 0u);
        return;
    }

    writeSafeString(buf + 0x00u, 0x10156218u);
    callVoid(0x030ec8d0u, buf + 0x10u, node, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10156260u);
    callVoid(0x030ec860u, buf + 0x10u, 0u, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x101561fcu), buf + 0x10u);
    callVoid(0x028b67c8u, self);

    const u32 speedVal = readU32(readPtr(self + 0x44u));
    writeU32(self + 0xa0u, readGuestU32(0x101561f8u));
    writeU32(self + 0x98u, speedVal);
    writeU32(self + 0x9cu, speedVal);

    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x028b871cu, 0u, 0u);
}

void enterActorActionState_027b9530(u8* self) {
    *(self + 0x178u) = 1u;
    u8* vecPtr = callPtr(0x02b62a40u);
    writeU32(self + 0x15cu, readU32(vecPtr + 0x00u));
    writeU32(self + 0x160u, readU32(vecPtr + 0x04u));
    writeU32(self + 0x164u, readU32(vecPtr + 0x08u));
    writeU32(self + 0x168u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x16cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x174u, 1u);
    writeU32(self + 0x170u, readGuestU32(0x10549dd8u));

    u8* actor = readPtr(self + 0x38u);
    u8* vtblObj = readPtr(actor + 0xe8u);
    u8* stateObj = callPtr(readU32(vtblObj + 0x314u), actor);
    *(self + 0x17au) = *(stateObj + 0x0cu);

    u8* strVal = callPtr(0x02b62ba8u);
    callVoid(0x0378dc60u, self + 0x3cu, strVal);

    writeU32(self + 0x18cu, 1u);
    writeU32(readPtr(self + 0x38u) + 0x8e8u, readU32(self + 0x174u));

    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x027bf8d8u);
    writeU32(buf + 0x690u, 0u);

    writeSafeString(buf + 0x00u, 0x101310ecu);
    callVoid(0x030ec7dcu, buf + 0x10u, self + 0x15cu, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x101310f8u);
    callVoid(0x030ec7dcu, buf + 0x10u, self + 0x168u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x101310c0u);
    callVoid(0x030ec75cu, buf + 0x10u, buf + 0x00u, 0xffffffffu,
             static_cast<f32>(readS32(self + 0x174u)));

    writeSafeString(buf + 0x00u, 0x10131114u);
    callVoid(0x030ec860u, buf + 0x10u, 1u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10131128u);
    callVoid(0x030ec860u, buf + 0x10u, 0u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x101310ccu);
    callVoid(0x030ec860u, buf + 0x10u, static_cast<u32>(*(self + 0x17au)), buf + 0x00u,
             0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10131104u);
    callVoid(0x030ec8d0u, buf + 0x10u, self + 0x3cu, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x101310e0u);
    callVoid(0x030ec67cu, buf + 0x10u, readU32(self + 0x18cu), buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x101310b8u), buf + 0x10u);
    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x027bf974u, 0u, 0u);
}

void initActorStatic_020574c0() {
    const u32 valb70 = readGuestU32(0x10009b70u);
    const u32 valb74 = readGuestU32(0x10009b74u);
    const u32 valcc0 = readGuestU32(0x10009cc0u);
    const u32 vald00 = readGuestU32(0x10009d00u);
    const u32 vald04 = readGuestU32(0x10009d04u);
    const u32 vald08 = readGuestU32(0x10009d08u);

    writeGuestU32(0x1049a544u, 0u);
    writeGuestU32(0x1049a548u, vald00);
    writeGuestU32(0x1049a54cu, vald04);
    writeGuestU32(0x1049a550u, 0x008004efu);
    writeGuestU8(0x1049a554u, 0u);
    writeGuestU8(0x1049a555u, 0xfeu);

    static constexpr std::array<u32, 30> kAddrsb70 = {
        0x1049a558u, 0x1049a55cu, 0x1049a560u, 0x1049a568u, 0x1049a56cu, 0x1049a570u,
        0x1049a5bcu, 0x1049a5c0u, 0x1049a5ccu, 0x1049a5d0u, 0x1049a5d8u, 0x1049a5e0u,
        0x1049a5e8u, 0x1049a5f0u, 0x1049a5f8u, 0x1049a5fcu, 0x1049a608u, 0x1049a60cu,
        0x1049a620u, 0x1049a630u, 0x1049a63cu, 0x1049a64cu, 0x1049a658u, 0x1049a668u,
        0x1049a678u, 0x1049a67cu, 0x1049a680u, 0x1049a684u, 0x1049a69cu, 0x1049a6a0u,
    };
    static constexpr std::array<u32, 15> kAddrsb74 = {
        0x1049a574u, 0x1049a578u, 0x1049a57cu, 0x1049a580u, 0x1049a588u,
        0x1049a58cu, 0x1049a590u, 0x1049a594u, 0x1049a5b4u, 0x1049a5d4u,
        0x1049a5f4u, 0x1049a614u, 0x1049a634u, 0x1049a654u, 0x1049a674u,
    };
    static constexpr std::array<u32, 33> kAddrscc0 = {
        0x1049a564u, 0x1049a584u, 0x1049a598u, 0x1049a59cu, 0x1049a5a0u, 0x1049a5a4u, 0x1049a5a8u,
        0x1049a5acu, 0x1049a5b0u, 0x1049a5b8u, 0x1049a5c4u, 0x1049a5c8u, 0x1049a5dcu, 0x1049a5e4u,
        0x1049a5ecu, 0x1049a600u, 0x1049a604u, 0x1049a610u, 0x1049a618u, 0x1049a61cu, 0x1049a624u,
        0x1049a628u, 0x1049a62cu, 0x1049a638u, 0x1049a640u, 0x1049a644u, 0x1049a648u, 0x1049a650u,
        0x1049a65cu, 0x1049a660u, 0x1049a664u, 0x1049a66cu, 0x1049a670u,
    };
    static constexpr std::array<u32, 3> kAddrsd04 = {
        0x1049a688u,
        0x1049a68cu,
        0x1049a690u,
    };

    fillGuestU32(kAddrsb70, valb70);
    fillGuestU32(kAddrsb74, valb74);
    fillGuestU32(kAddrscc0, valcc0);
    fillGuestU32(kAddrsd04, vald04);
    writeGuestU32(0x1049a694u, 0u);
    writeGuestU32(0x1049a698u, vald08);
}

void initActorStatic_0200ab1c() {
    const u32 val22c = readGuestU32(0x1000222cu);
    const u32 val230 = readGuestU32(0x10002230u);
    const u32 val264 = readGuestU32(0x10002264u);
    const u32 val268 = readGuestU32(0x10002268u);
    const u32 val26c = readGuestU32(0x1000226cu);

    writeGuestU32(0x10499390u, 0u);
    writeGuestU32(0x10499394u, val264);
    writeGuestU32(0x10499398u, val268);
    writeGuestU32(0x1049939cu, 0x008004efu);
    writeGuestU32(0x104993a0u, 0u);
    writeGuestU32(0x104993a4u, 0u);
    writeGuestU32(0x104993a8u, 0u);
    writeGuestU32(0x104993acu, 0u);
    writeGuestU8(0x104993b0u, 0u);
    writeGuestU8(0x104993b1u, 0xfeu);

    static constexpr std::array<u32, 28> kAddrs22c = {
        0x104993b4u, 0x104993b8u, 0x104993bcu, 0x104993c4u, 0x104993c8u, 0x104993ccu, 0x10499418u,
        0x1049941cu, 0x10499428u, 0x1049942cu, 0x10499434u, 0x1049943cu, 0x10499444u, 0x1049944cu,
        0x10499454u, 0x10499458u, 0x10499464u, 0x10499468u, 0x1049947cu, 0x1049948cu, 0x10499498u,
        0x104994a8u, 0x104994b4u, 0x104994c4u, 0x104994d4u, 0x104994d8u, 0x104994dcu, 0x104994e0u,
    };
    static constexpr std::array<u32, 33> kAddrs230 = {
        0x104993c0u, 0x104993e0u, 0x104993f4u, 0x104993f8u, 0x104993fcu, 0x10499400u, 0x10499404u,
        0x10499408u, 0x1049940cu, 0x10499414u, 0x10499420u, 0x10499424u, 0x10499438u, 0x10499440u,
        0x10499448u, 0x1049945cu, 0x10499460u, 0x1049946cu, 0x10499474u, 0x10499478u, 0x10499480u,
        0x10499484u, 0x10499488u, 0x10499494u, 0x1049949cu, 0x104994a0u, 0x104994a4u, 0x104994acu,
        0x104994b8u, 0x104994bcu, 0x104994c0u, 0x104994c8u, 0x104994ccu,
    };
    static constexpr std::array<u32, 15> kAddrs26c = {
        0x104993d0u, 0x104993d4u, 0x104993d8u, 0x104993dcu, 0x104993e4u,
        0x104993e8u, 0x104993ecu, 0x104993f0u, 0x10499410u, 0x10499430u,
        0x10499450u, 0x10499470u, 0x10499490u, 0x104994b0u, 0x104994d0u,
    };
    static constexpr std::array<u32, 3> kAddrs268 = {
        0x104994e4u,
        0x104994e8u,
        0x104994ecu,
    };

    fillGuestU32(kAddrs22c, val22c);
    fillGuestU32(kAddrs230, val230);
    fillGuestU32(kAddrs26c, val26c);
    fillGuestU32(kAddrs268, val268);
}

void initActorStatic_020339f8() {
    const u32 val480 = readGuestU32(0x10006480u);
    const u32 val484 = readGuestU32(0x10006484u);
    const u32 val488 = readGuestU32(0x10006488u);
    const u32 val4ec = readGuestU32(0x100064ecu);
    const u32 val4f0 = readGuestU32(0x100064f0u);

    writeGuestU32(0x10499d50u, 0u);
    writeGuestU32(0x10499d54u, val4ec);
    writeGuestU32(0x10499d58u, val4f0);
    writeGuestU32(0x10499d5cu, 0x008004efu);
    writeGuestU32(0x10499d60u, 0u);
    writeGuestU32(0x10499d64u, 0u);
    writeGuestU32(0x10499d68u, 0u);
    writeGuestU32(0x10499d6cu, 0u);
    writeGuestU8(0x10499d70u, 0u);
    writeGuestU8(0x10499d71u, 0xfeu);

    static constexpr std::array<u32, 28> kAddrs480 = {
        0x10499d74u, 0x10499d78u, 0x10499d7cu, 0x10499d84u, 0x10499d88u, 0x10499d8cu, 0x10499dd8u,
        0x10499ddcu, 0x10499de8u, 0x10499decu, 0x10499df4u, 0x10499dfcu, 0x10499e04u, 0x10499e0cu,
        0x10499e14u, 0x10499e18u, 0x10499e24u, 0x10499e28u, 0x10499e3cu, 0x10499e4cu, 0x10499e58u,
        0x10499e68u, 0x10499e74u, 0x10499e84u, 0x10499e94u, 0x10499e98u, 0x10499e9cu, 0x10499ea0u,
    };
    static constexpr std::array<u32, 33> kAddrs484 = {
        0x10499d80u, 0x10499da0u, 0x10499db4u, 0x10499db8u, 0x10499dbcu, 0x10499dc0u, 0x10499dc4u,
        0x10499dc8u, 0x10499dccu, 0x10499dd4u, 0x10499de0u, 0x10499de4u, 0x10499df8u, 0x10499e00u,
        0x10499e08u, 0x10499e1cu, 0x10499e20u, 0x10499e2cu, 0x10499e34u, 0x10499e38u, 0x10499e40u,
        0x10499e44u, 0x10499e48u, 0x10499e54u, 0x10499e5cu, 0x10499e60u, 0x10499e64u, 0x10499e6cu,
        0x10499e78u, 0x10499e7cu, 0x10499e80u, 0x10499e88u, 0x10499e8cu,
    };
    static constexpr std::array<u32, 15> kAddrs488 = {
        0x10499d90u, 0x10499d94u, 0x10499d98u, 0x10499d9cu, 0x10499da4u,
        0x10499da8u, 0x10499dacu, 0x10499db0u, 0x10499dd0u, 0x10499df0u,
        0x10499e10u, 0x10499e30u, 0x10499e50u, 0x10499e70u, 0x10499e90u,
    };
    static constexpr std::array<u32, 3> kAddrs4f0 = {
        0x10499ea4u,
        0x10499ea8u,
        0x10499eacu,
    };

    fillGuestU32(kAddrs480, val480);
    fillGuestU32(kAddrs484, val484);
    fillGuestU32(kAddrs488, val488);
    fillGuestU32(kAddrs4f0, val4f0);
}

} // namespace uking

BOTW_EXPORT(0x02814f44, &uking::initActorStatic_02814f44);
BOTW_EXPORT(0x029c3718, &uking::initActorStatic_029c3718);
BOTW_EXPORT(0x0273842c, &uking::initActorStatic_0273842c);
BOTW_EXPORT(0x02058db8, &uking::initActorStatic_02058db8);
BOTW_EXPORT(0x0257e3b8, &uking::initActorStatic_0257e3b8);
BOTW_EXPORT(0x02612754, &uking::initActorStatic_02612754);
BOTW_EXPORT(0x02a300cc, &uking::initActorStatic_02a300cc);
BOTW_EXPORT(0x0252ee14, &uking::emitActorHitEffect_0252ee14);
BOTW_EXPORT(0x02484998, &uking::initActorStatic_02484998);
BOTW_EXPORT(0x028b70c4, &uking::initActorActionState_028b70c4);
BOTW_EXPORT(0x027b9530, &uking::enterActorActionState_027b9530);
BOTW_EXPORT(0x020574c0, &uking::initActorStatic_020574c0);
BOTW_EXPORT(0x0200ab1c, &uking::initActorStatic_0200ab1c);
BOTW_EXPORT(0x020339f8, &uking::initActorStatic_020339f8);
