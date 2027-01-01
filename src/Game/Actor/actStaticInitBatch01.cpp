#include "Game/Actor/actStaticInit.h"

namespace uking {
#if BOTW_GUEST_LAYOUT
namespace {
using namespace actor_init;
constexpr u32 kFnInitActorExtraA = 0x0247bed4u;
constexpr u32 kFnInitActorExtraB = 0x037e5ec0u;
constexpr u32 kFnInitActorExtraC = 0x0201764cu;

constexpr u32 kFnSafeStringElemCtorA = 0x0202e938u;
constexpr u32 kFnSafeStringElemCtorB = 0x0204e8c8u;
constexpr u32 kFnSafeStringElemCtorC = 0x0206a7b8u;
constexpr u32 kFnSafeStringElemCtorD = 0x022ba8ecu;

constexpr std::array<EnumDescStrings, 6> kEnumStringsA = {{
    {0x1000548cu, 0x100054b8u},
    {0x10005534u, 0x100054c4u},
    {0x100053f4u, 0x1000541cu},
    {0x100054d0u, 0x100053dcu},
    {0x1000542cu, 0x10005454u},
    {0x10005460u, 0x100053e8u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsB = {{
    {0x10008484u, 0x100084b0u},
    {0x1000852cu, 0x100084bcu},
    {0x100083ecu, 0x10008414u},
    {0x100084c8u, 0x100083bcu},
    {0x10008424u, 0x1000844cu},
    {0x10008458u, 0x100083c8u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsC = {{
    {0x1000aaa0u, 0x1000aaccu},
    {0x1000ab48u, 0x1000aad8u},
    {0x1000aa08u, 0x1000aa30u},
    {0x1000aae4u, 0x1000a9f0u},
    {0x1000aa40u, 0x1000aa68u},
    {0x1000aa74u, 0x1000a9fcu},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsD = {{
    {0x10073968u, 0x10073994u},
    {0x10073a10u, 0x100739a0u},
    {0x100738d0u, 0x100738f8u},
    {0x100739acu, 0x100738b8u},
    {0x10073908u, 0x10073930u},
    {0x1007393cu, 0x100738c4u},
}};

} // namespace
#endif

void initStaticActorUnitA() {
#if BOTW_GUEST_LAYOUT
    using namespace actor_init;

    const u32 zeroBits = readGlobalU32(0x100055c8u);
    const u32 oneBits = readGlobalU32(0x100055d4u);
    const u32 halfBits = readGlobalU32(0x10005888u);
    const u32 matDiagBits = readGlobalU32(0x100055ccu);
    const u32 aux0Bits = readGlobalU32(0x10005880u);
    const u32 aux1Bits = readGlobalU32(0x10005884u);
    const u32 aux2Bits = readGlobalU32(0x10005878u);
    const u32 aux3Bits = readGlobalU32(0x1000587cu);

    writeGlobalU32(0x10499b00u, 0u);
    writeGlobalU32(0x10499b04u, aux0Bits);
    writeGlobalU32(0x10499b08u, aux1Bits);
    writeGlobalU32(0x10499b0cu, aux2Bits);
    writeGlobalU32(0x10499b10u, aux3Bits);
    writeGlobalU32(0x10499b14u, kDefaultFlagWord);
    writeGlobalU8(0x10499b18u, 0u);
    writeGlobalU8(0x10499b19u, kDefaultTagByte);

    writeColorTable(0x10499b1cu, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x10499c4cu, aux3Bits);
    writeGlobalU32(0x10499c50u, aux3Bits);
    writeGlobalU32(0x10499c54u, aux3Bits);

    constexpr u32 kMatrixBlockAddr = 0x10499c58u;
    for (u32 i = 0u; i < 18u; ++i)
        writeGlobalU32(kMatrixBlockAddr + i * 4u, zeroBits);
    writeGlobalU32(kMatrixBlockAddr + 0u, oneBits);
    writeGlobalU32(kMatrixBlockAddr + 16u, oneBits);
    writeGlobalU32(kMatrixBlockAddr + 32u, oneBits);
    writeGlobalU32(kMatrixBlockAddr + 36u, matDiagBits);
    writeGlobalU32(kMatrixBlockAddr + 52u, matDiagBits);
    writeGlobalU32(kMatrixBlockAddr + 68u, matDiagBits);

    callVoid(kFnInitActorExtraA, 0x10499cd0u);
    callVoid(kFnInitActorExtraB, 0x10499ca0u);
    callVoid(kFnInitActorExtraC, 0x10462c44u);

    initSharedEnumDescs(kEnumStringsA, kFnInitSafeStringArrayCommon, kFnSafeStringElemCtorA);
#endif
}

void initStaticActorUnitB() {
#if BOTW_GUEST_LAYOUT
    using namespace actor_init;

    const u32 zeroBits = readGlobalU32(0x100085c0u);
    const u32 oneBits = readGlobalU32(0x100085c4u);
    const u32 halfBits = readGlobalU32(0x100085f0u);
    const u32 aux0Bits = readGlobalU32(0x100089f4u);
    const u32 aux1Bits = readGlobalU32(0x100089f8u);
    const u32 aux2Bits = readGlobalU32(0x100089fcu);
    const u32 aux3Bits = readGlobalU32(0x100087a0u);

    writeGlobalU32(0x1049a234u, 0u);
    writeGlobalU32(0x1049a238u, aux0Bits);
    writeGlobalU32(0x1049a23cu, aux1Bits);
    writeGlobalU32(0x1049a240u, kDefaultFlagWord);
    writeGlobalU8(0x1049a244u, 0u);
    writeGlobalU8(0x1049a245u, kDefaultTagByte);

    writeColorTable(0x1049a248u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x1049a378u, aux1Bits);
    writeGlobalU32(0x1049a37cu, aux1Bits);
    writeGlobalU32(0x1049a380u, aux1Bits);
    writeGlobalU32(0x1049a384u, aux2Bits);
    writeGlobalU32(0x1049a388u, aux3Bits);
    writeGlobalU32(0x1049a38cu, 0u);

    initSharedEnumDescs(kEnumStringsB, kFnInitSafeStringArrayCommon, kFnSafeStringElemCtorB);
#endif
}

void initStaticActorUnitC() {
#if BOTW_GUEST_LAYOUT
    using namespace actor_init;

    const u32 zeroBits = readGlobalU32(0x1000a8f4u);
    const u32 oneBits = readGlobalU32(0x1000a904u);
    const u32 halfBits = readGlobalU32(0x1000a910u);
    const u32 aux0Bits = readGlobalU32(0x1000adacu);
    const u32 aux1Bits = readGlobalU32(0x1000adb0u);
    const u32 aux2Bits = readGlobalU32(0x1000adb4u);

    writeGlobalU32(0x1049ab68u, 0u);
    writeGlobalU32(0x1049ab6cu, aux0Bits);
    writeGlobalU32(0x1049ab70u, aux1Bits);
    writeGlobalU32(0x1049ab74u, kDefaultFlagWord);
    writeGlobalU8(0x1049ab78u, 0u);
    writeGlobalU8(0x1049ab79u, kDefaultTagByte);

    writeColorTable(0x1049ab7cu, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x1049acacu, aux1Bits);
    writeGlobalU32(0x1049acb0u, aux1Bits);
    writeGlobalU32(0x1049acb4u, aux1Bits);
    writeGlobalU32(0x1049acb8u, zeroBits);
    writeGlobalU32(0x1049acbcu, aux2Bits);
    writeGlobalU32(0x1049acc0u, zeroBits);

    initSharedEnumDescs(kEnumStringsC, kFnInitSafeStringArrayCommon, kFnSafeStringElemCtorC);
#endif
}

void initStaticActorUnitD() {
#if BOTW_GUEST_LAYOUT
    using namespace actor_init;

    const u32 zeroBits = readGlobalU32(0x10073b28u);
    const u32 oneBits = readGlobalU32(0x10073b2cu);
    const u32 halfBits = readGlobalU32(0x10073b30u);
    const u32 aux0Bits = readGlobalU32(0x10073b20u);
    const u32 aux1Bits = readGlobalU32(0x10073b24u);

    writeGlobalU32(0x104b39ecu, 0u);
    writeGlobalU32(0x104b39f0u, aux0Bits);
    writeGlobalU32(0x104b39f4u, aux1Bits);
    writeGlobalU32(0x104b39f8u, kDefaultFlagWord);
    writeGlobalU8(0x104b39fcu, 0u);
    writeGlobalU8(0x104b39fdu, kDefaultTagByte);

    writeColorTable(0x104b3a00u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x104b3b30u, aux1Bits);
    writeGlobalU32(0x104b3b34u, aux1Bits);
    writeGlobalU32(0x104b3b38u, aux1Bits);

    initSharedEnumDescs(kEnumStringsD, kFnInitSafeStringArrayAlt, kFnSafeStringElemCtorD);
#endif
}

BOTW_EXPORT(0x0202d830, &initStaticActorUnitA);
BOTW_EXPORT(0x0204d3b8, &initStaticActorUnitB);
BOTW_EXPORT(0x02069a94, &initStaticActorUnitC);
BOTW_EXPORT(0x022b9a58, &initStaticActorUnitD);

} // namespace uking
