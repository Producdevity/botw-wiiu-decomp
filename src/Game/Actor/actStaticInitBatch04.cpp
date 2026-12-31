#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

namespace detail_actStaticInitBatch04 {

constexpr u32 kOSGetTimeAddr = 0x040050a8u;
constexpr u32 kVecCtorAddr = 0x0420cbd8u;
constexpr u32 kRegisterDtorAddr = 0x0420ce6cu;
constexpr u32 kParseEnumStringsAddr = 0x03c6d9acu;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kDefaultTickSpanMagic = 0x008004efu;

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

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
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u32 guestStrLen(u32 strAddr) {
#if BOTW_GUEST_LAYOUT
    const u8* p = botw::guest_to_host<u8>(strAddr);
    u32 len = 0u;
    while (p[len] != 0u) {
        ++len;
    }
    return len;
#else
    (void)strAddr;
    return 0u;
#endif
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

inline void writeSafeString(u32 dstAddr, u32 literalAddr) {
    writeGuestU32(dstAddr + 0x00u, literalAddr);
    writeGuestU32(dstAddr + 0x04u, kSafeStringVtblAddr);
}

inline void initColorPalette(u32 baseAddr, u32 zeroAddr, u32 oneAddr, u32 halfAddr) {
    const u32 z = readGuestU32(zeroAddr);
    const u32 o = readGuestU32(oneAddr);
    const u32 h = readGuestU32(halfAddr);

    const std::array<u32, 76> colors = {
        z, z, z, o, z, z, z, h, h, h, h, o, h, h, h, h, o, o, o, o, o, o, o, h, o, z,
        z, o, o, z, z, h, z, o, z, o, z, o, z, h, z, z, o, o, z, z, o, h, o, o, z, o,
        o, o, z, h, o, z, o, o, o, z, o, h, z, o, o, o, z, o, o, h, z, z, z, z,
    };
    for (u32 i = 0u; i < 76u; ++i) {
        writeGuestU32(baseAddr + i * 4u, colors[i]);
    }
}

inline void initSimpleEnumDesc(u32 guardOuter, u32 guardInner, u32 bufAddr, u32 count, u32 ctorAddr,
                               u32 descAddr, u32 valuesStrAddr, u32 nameStrAddr) {
    if (readGuestU32(guardOuter) != 0u) {
        return;
    }
    writeGuestU32(guardOuter, 1u);
    writeGuestU32(descAddr + 0x00u, 0u);
    writeGuestU32(descAddr + 0x04u, 0u);
    writeGuestU32(descAddr + 0x08u, 0u);
    writeGuestU32(descAddr + 0x0cu, 0u);

    if (readGuestU32(guardInner) == 0u) {
        writeGuestU32(guardInner, 1u);
        callVoid(kVecCtorAddr, bufAddr, count, 8u, ctorAddr);
    }

    const u32 bufEnd = bufAddr + count * 8u;
    botw::GuestLocal<std::array<be<u32>, 2>> rangeBuf;
    (*rangeBuf.ptr())[0] = bufAddr;
    (*rangeBuf.ptr())[1] = bufEnd;

    botw::GuestLocal<std::array<be<u32>, 2>> strView;
    (*strView.ptr())[0] = valuesStrAddr;
    (*strView.ptr())[1] = guestStrLen(valuesStrAddr);

    callVoid(kParseEnumStringsAddr, rangeBuf.ptr(), strView.ptr());

    const u32 nameLen = guestStrLen(nameStrAddr);
    writeGuestU32(descAddr + 0x00u, nameStrAddr);
    writeGuestU32(descAddr + 0x04u, nameLen);
    writeGuestU32(descAddr + 0x08u, bufAddr);
    writeGuestU32(descAddr + 0x0cu, bufEnd);
}

inline void initIndexedEnumDesc(u32 ctorAddr, u32 valuesStrAddr, u32 nameStrAddr) {
    if (readGuestU32(0x104869ccu) != 0u) {
        return;
    }
    writeGuestU32(0x104869ccu, 1u);
    writeGuestU32(0x10499d24u, 0u);
    writeGuestU32(0x10499d28u, 0u);
    writeGuestU32(0x10499d2cu, 0u);
    writeGuestU32(0x10499d30u, 0u);
    writeGuestU32(0x10499d34u, 0u);
    writeGuestU32(0x10499d38u, 0u);

    if (readGuestU32(0x104869d0u) == 0u) {
        writeGuestU32(0x104869d0u, 1u);
        writeGuestU32(0x104869d4u, 0u);
        writeGuestU32(0x104869d8u, 1u);
        writeGuestU32(0x104869dcu, 2u);
        writeGuestU32(0x104869e0u, 3u);
        writeGuestU32(0x104869e4u, 0u);
        writeGuestU32(0x104869e8u, 1u);
        writeGuestU32(0x104869ecu, 2u);
    }

    if (readGuestU32(0x104869f0u) == 0u) {
        writeGuestU32(0x104869f0u, 1u);
        callVoid(kVecCtorAddr, 0x104869f4u, 7u, 8u, ctorAddr);
    }

    botw::GuestLocal<std::array<be<u32>, 2>> rangeBuf;
    (*rangeBuf.ptr())[0] = 0x104869f4u;
    (*rangeBuf.ptr())[1] = 0x10486a2cu;

    botw::GuestLocal<std::array<be<u32>, 2>> strView;
    (*strView.ptr())[0] = valuesStrAddr;
    (*strView.ptr())[1] = guestStrLen(valuesStrAddr);

    callVoid(kParseEnumStringsAddr, rangeBuf.ptr(), strView.ptr());

    const u32 nameLen = guestStrLen(nameStrAddr);
    writeGuestU32(0x10499d24u, nameStrAddr);
    writeGuestU32(0x10499d28u, nameLen);
    writeGuestU32(0x10499d2cu, 0x104869f4u);
    writeGuestU32(0x10499d30u, 0x10486a2cu);
    writeGuestU32(0x10499d34u, 0x104869d4u);
    writeGuestU32(0x10499d38u, 0x104869f0u);
}

inline void initCommonEnums(u32 ctorAddr, u32 s0v, u32 s0n, u32 s1v, u32 s1n, u32 s2v, u32 s2n,
                            u32 s3v, u32 s3n, u32 s4v, u32 s4n, u32 s5v, u32 s5n) {
    initSimpleEnumDesc(0x104868fcu, 0x10486900u, 0x10486904u, 5u, ctorAddr, 0x10499cf4u, s0v, s0n);
    initSimpleEnumDesc(0x1048692cu, 0x10486930u, 0x10486934u, 13u, ctorAddr, 0x10499d04u, s1v, s1n);
    initSimpleEnumDesc(0x1048699cu, 0x104869a0u, 0x104869a4u, 5u, ctorAddr, 0x10499d14u, s2v, s2n);
    initIndexedEnumDesc(ctorAddr, s3v, s3n);
    initSimpleEnumDesc(0x10486a2cu, 0x10486a30u, 0x10486a34u, 5u, ctorAddr, 0x10499cd4u, s4v, s4n);
    initSimpleEnumDesc(0x10486a5cu, 0x10486a60u, 0x10486a64u, 5u, ctorAddr, 0x10499ce4u, s5v, s5n);
}

} // namespace detail_actStaticInitBatch04

} // namespace

namespace uking::act {

void initActorStatics_025742ec() {
    using namespace detail_actStaticInitBatch04;

    const u32 fVal = readGuestU32(0x100e3484u);
    writeGuestU32(0x104d1960u, 0u);
    writeGuestU32(0x104d1964u, readGuestU32(0x100e3480u));
    writeGuestU32(0x104d1968u, fVal);
    writeGuestU32(0x104d196cu, kDefaultTickSpanMagic);
    writeGuestU8(0x104d1970u, 0u);
    writeGuestU8(0x104d1971u, 0xfeu);
    initColorPalette(0x104d1974u, 0x100e2e8cu, 0x100e33dcu, 0x100e3488u);
    writeGuestU32(0x104d1ab0u, fVal);
    writeGuestU32(0x104d1ab4u, fVal);
    writeGuestU32(0x104d1ab8u, fVal);

    const u64 now = callU64(kOSGetTimeAddr);
    writeGuestU64(0x104d1950u, now);
    writeGuestU32(0x104d1958u, 0u);
    writeGuestU32(0x104d195cu, 0u);
    writeGuestU32(0x104d1aa4u, readGuestU32(0x100e348cu));
    writeGuestU32(0x104d1aa8u, readGuestU32(0x100e3490u));
    writeGuestU32(0x104d1aacu, readGuestU32(0x100e3494u));

    initCommonEnums(0x02574ebcu, 0x100e2d50u, 0x100e2d7cu, 0x100e2df8u, 0x100e2d88u, 0x100e2cb8u,
                    0x100e2ce0u, 0x100e2d94u, 0x100e2ca0u, 0x100e2cf0u, 0x100e2d18u, 0x100e2d24u,
                    0x100e2cacu);
}

void initActorStatics_026ec5b8() {
    using namespace detail_actStaticInitBatch04;

    const u32 fVal = readGuestU32(0x1011858cu);
    writeGuestU32(0x104df408u, readGuestU32(0x10118590u));
    writeGuestU32(0x104df40cu, readGuestU32(0x10118594u));
    writeGuestU32(0x104df410u, readGuestU32(0x10118598u));
    writeGuestU32(0x104df414u, 0u);
    writeGuestU32(0x104df418u, readGuestU32(0x10118588u));
    writeGuestU32(0x104df41cu, fVal);
    writeGuestU32(0x104df420u, kDefaultTickSpanMagic);
    writeGuestU8(0x104df424u, 0u);
    writeGuestU8(0x104df425u, 0xfeu);
    initColorPalette(0x104df428u, 0x101181bcu, 0x101181ccu, 0x101181d0u);
    writeGuestU32(0x104df558u, fVal);
    writeGuestU32(0x104df55cu, fVal);
    writeGuestU32(0x104df560u, fVal);

    initCommonEnums(0x026ed148u, 0x10118314u, 0x10118340u, 0x101183bcu, 0x1011834cu, 0x1011827cu,
                    0x101182a4u, 0x10118358u, 0x10118264u, 0x101182b4u, 0x101182dcu, 0x101182e8u,
                    0x10118270u);
}

void initActorStatics_02771f80() {
    using namespace detail_actStaticInitBatch04;

    const u32 fVal = readGuestU32(0x10129e8cu);
    writeSafeString(0x104e39b0u, 0x10129e94u);
    writeSafeString(0x104e39b8u, 0x10129eacu);
    writeSafeString(0x104e39c0u, 0x10129ec8u);
    writeGuestU32(0x104e39c8u, 0u);
    writeGuestU32(0x104e39ccu, readGuestU32(0x10129e88u));
    writeGuestU32(0x104e39d0u, fVal);
    writeGuestU32(0x104e39d4u, kDefaultTickSpanMagic);
    writeGuestU8(0x104e39d8u, 0u);
    writeGuestU8(0x104e39d9u, 0xfeu);
    initColorPalette(0x104e39dcu, 0x10129cbcu, 0x10129cccu, 0x10129e90u);
    writeGuestU32(0x104e3b0cu, fVal);
    writeGuestU32(0x104e3b10u, fVal);
    writeGuestU32(0x104e3b14u, fVal);

    initCommonEnums(0x02772cacu, 0x10129b80u, 0x10129bacu, 0x10129c28u, 0x10129bb8u, 0x10129ae8u,
                    0x10129b10u, 0x10129bc4u, 0x10129ad0u, 0x10129b20u, 0x10129b48u, 0x10129b54u,
                    0x10129adcu);
}

void initActorStatics_02778df8() {
    using namespace detail_actStaticInitBatch04;

    const u32 fVal = readGuestU32(0x1012aa5cu);
    writeSafeString(0x104e3ddcu, 0x1012aa70u);
    writeSafeString(0x104e3de4u, 0x1012aa88u);
    writeSafeString(0x104e3decu, 0x1012aaa4u);
    writeSafeString(0x104e3df4u, 0x1012aab0u);
    writeGuestU32(0x104e3dfcu, 0u);
    writeGuestU32(0x104e3e00u, 0u);
    writeGuestU32(0x104e3e04u, 0u);
    writeGuestU32(0x104e3e08u, 0u);
    writeGuestU32(0x104e3e0cu, 0u);
    writeGuestU32(0x104e3e10u, readGuestU32(0x1012aa58u));
    writeGuestU32(0x104e3e14u, fVal);
    writeGuestU32(0x104e3e18u, kDefaultTickSpanMagic);
    writeGuestU8(0x104e3e1cu, 0u);
    writeGuestU8(0x104e3e1du, 0xfeu);
    writeSafeString(0x104e3e20u, 0x1012aa64u);
    writeSafeString(0x104e3e28u, 0x1012aa67u);
    writeSafeString(0x104e3e30u, 0x1012aa6au);
    writeSafeString(0x104e3e38u, 0x1012aa6du);
    initColorPalette(0x104e3e60u, 0x1012a94cu, 0x1012a9c4u, 0x1012aa60u);
    writeGuestU32(0x104e3f90u, fVal);
    writeGuestU32(0x104e3f94u, fVal);
    writeGuestU32(0x104e3f98u, fVal);

    callVoid(kRegisterDtorAddr, 0x10463290u);

    writeSafeString(0x104e3e40u, 0x1012aabcu);
    writeSafeString(0x104e3e48u, 0x1012aac8u);
    writeSafeString(0x104e3e50u, 0x1012aad4u);
    writeSafeString(0x104e3e58u, 0x1012aae0u);

    callVoid(kRegisterDtorAddr, 0x1046329cu);

    initCommonEnums(0x0277a06cu, 0x1012a778u, 0x1012a7a4u, 0x1012a854u, 0x1012a7b0u, 0x1012a7bcu,
                    0x1012a7e4u, 0x1012a8e8u, 0x1012a760u, 0x1012a7f4u, 0x1012a81cu, 0x1012a828u,
                    0x1012a76cu);
}

} // namespace uking::act

BOTW_EXPORT(0x025742ec, &uking::act::initActorStatics_025742ec);
BOTW_EXPORT(0x026ec5b8, &uking::act::initActorStatics_026ec5b8);
BOTW_EXPORT(0x02771f80, &uking::act::initActorStatics_02771f80);
BOTW_EXPORT(0x02778df8, &uking::act::initActorStatics_02778df8);
