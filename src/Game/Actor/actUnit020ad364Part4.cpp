// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstring>

namespace detail_020ad364p4 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kFnInitEntryArray = 0x0200c00cu;
constexpr u32 kFnParseEnumEntries = 0x03c6d9acu;
constexpr u32 kEntryCtor020ad364 = 0x020aeaf8u;

struct StaticCopy020ad364 {
    u32 dst;
    u32 src;
};

struct StaticWord020ad364 {
    u32 dst;
    u32 value;
};

struct StaticByte020ad364 {
    u32 dst;
    u32 value;
};

struct StaticEnumTable020ad364 {
    u32 outerGuard;
    u32 table;
    u32 innerGuard;
    u32 entries;
    u32 entryCount;
    u32 valuesStr;
    u32 typeName;
    u32 valueGuard;
    u32 valueArray;
    u32 valueCount;
};

struct GuestSpan020ad364 {
    be<u32> begin;
    be<u32> end;
};
BOTW_CHECK_SIZE(GuestSpan020ad364, 0x08);

struct GuestStringView020ad364 {
    be<u32> data;
    be<u32> length;
};
BOTW_CHECK_SIZE(GuestStringView020ad364, 0x08);

constexpr std::array<StaticCopy020ad364, 109> kStaticCopies020ad364 = {{
    {0x1049cd84u, 0x1001344cu}, {0x1049cd5cu, 0x100138a8u}, {0x1049cd58u, 0x100138a4u},
    {0x1049cdb8u, 0x1001344cu}, {0x1049cda4u, 0x1001344cu}, {0x1049cd94u, 0x100134b8u},
    {0x1049cdbcu, 0x1001344cu}, {0x1049cd78u, 0x10012ad8u}, {0x1049cd98u, 0x100134b8u},
    {0x1049cd7cu, 0x10012ad8u}, {0x1049cd9cu, 0x100134b8u}, {0x1049cdf8u, 0x10012ad8u},
    {0x1049cdf4u, 0x100134b8u}, {0x1049cdb0u, 0x100134b8u}, {0x1049cdb4u, 0x100134b8u},
    {0x1049cdfcu, 0x1001344cu}, {0x1049cdf0u, 0x10012ad8u}, {0x1049cd90u, 0x10012ad8u},
    {0x1049cdc0u, 0x1001344cu}, {0x1049ce00u, 0x10012ad8u}, {0x1049cdecu, 0x10012ad8u},
    {0x1049cdacu, 0x100134b8u}, {0x1049cdc4u, 0x1001344cu}, {0x1049ce04u, 0x1001344cu},
    {0x1049cde8u, 0x1001344cu}, {0x1049cd8cu, 0x10012ad8u}, {0x1049cdc8u, 0x1001344cu},
    {0x1049ce08u, 0x10012ad8u}, {0x1049cde4u, 0x1001344cu}, {0x1049cda8u, 0x100134b8u},
    {0x1049cdccu, 0x1001344cu}, {0x1049ce0cu, 0x1001344cu}, {0x1049cde0u, 0x10012ad8u},
    {0x1049cd88u, 0x10012ad8u}, {0x1049cdd0u, 0x1001344cu}, {0x1049ce10u, 0x10012ad8u},
    {0x1049cddcu, 0x10012ad8u}, {0x1049cda0u, 0x100134b8u}, {0x1049cdd4u, 0x100134b8u},
    {0x1049ce14u, 0x100134b8u}, {0x1049cdd8u, 0x1001344cu}, {0x1049cd80u, 0x10012ad8u},
    {0x1049ce18u, 0x10012ad8u}, {0x1049ce1cu, 0x10012ad8u}, {0x1049ce20u, 0x1001344cu},
    {0x1049ce24u, 0x1001344cu}, {0x1049ce28u, 0x10012ad8u}, {0x1049ce2cu, 0x10012ad8u},
    {0x1049ce30u, 0x1001344cu}, {0x1049ce34u, 0x100134b8u}, {0x1049ce38u, 0x1001344cu},
    {0x1049ce3cu, 0x1001344cu}, {0x1049ce40u, 0x10012ad8u}, {0x1049ce44u, 0x1001344cu},
    {0x1049ce48u, 0x1001344cu}, {0x1049ce4cu, 0x1001344cu}, {0x1049ce50u, 0x10012ad8u},
    {0x1049ce54u, 0x100134b8u}, {0x1049cf1cu, 0x100138a8u}, {0x1049ce7cu, 0x1001344cu},
    {0x1049ce98u, 0x10012ad8u}, {0x1049ce88u, 0x10012ad8u}, {0x1049ce8cu, 0x1001344cu},
    {0x1049cea4u, 0x10012ad8u}, {0x1049ce84u, 0x1001344cu}, {0x1049ce80u, 0x1001344cu},
    {0x1049cea0u, 0x10012ad8u}, {0x1049ce74u, 0x100134b8u}, {0x1049ce5cu, 0x10012ad8u},
    {0x1049ce6cu, 0x10012ad8u}, {0x1049ceb4u, 0x10012ad8u}, {0x1049ceb8u, 0x100138acu},
    {0x1049ceccu, 0x10012ad8u}, {0x1049ced0u, 0x100138b8u}, {0x1049ce70u, 0x1001344cu},
    {0x1049ced4u, 0x100138bcu}, {0x1049ce60u, 0x1001344cu}, {0x1049ced8u, 0x10012ad8u},
    {0x1049cedcu, 0x10013808u}, {0x1049cf18u, 0x100138a8u}, {0x1049ce58u, 0x1001344cu},
    {0x1049cec0u, 0x10012ad8u}, {0x1049cec4u, 0x10013808u}, {0x1049cf14u, 0x100138a8u},
    {0x1049ce68u, 0x1001344cu}, {0x1049cec8u, 0x100134b8u}, {0x1049ce9cu, 0x10012ad8u},
    {0x1049ce94u, 0x100134b8u}, {0x1049ce90u, 0x1001344cu}, {0x1049cea8u, 0x10012ad8u},
    {0x1049cebcu, 0x100138b4u}, {0x1049ce64u, 0x1001344cu}, {0x1049ceacu, 0x100138acu},
    {0x1049ceb0u, 0x100138b0u}, {0x1049ce78u, 0x10012ad8u}, {0x1049cee0u, 0x100138c0u},
    {0x1049cee4u, 0x10012ad8u}, {0x1049cee8u, 0x100138c4u}, {0x1049ceecu, 0x100138c8u},
    {0x1049cef0u, 0x100138ccu}, {0x1049cef4u, 0x100138d0u}, {0x1049cef8u, 0x100138d4u},
    {0x1049cf10u, 0x100138ecu}, {0x1049cf08u, 0x100138e4u}, {0x1049cd70u, 0x100138f0u},
    {0x1049cf0cu, 0x100138e8u}, {0x1049cf00u, 0x100138dcu}, {0x1049cf04u, 0x100138e0u},
    {0x1049cefcu, 0x100138d8u},
}};

constexpr std::array<StaticWord020ad364, 17> kStaticWords020ad364 = {{
    {0x1049cd60u, 0x008004efu},
    {0x1049cd54u, 0x00000000u},
    {0x1049cd64u, 0x00000003u},
    {0x1049cd6cu, 0x00000003u},
    {0x1049cf20u, 0x10012ddcu},
    {0x1049cf24u, 0x10462f08u},
    {0x1049cd68u, 0x00000003u},
    {0x1049cf2cu, 0x10012ddcu},
    {0x1049cf30u, 0x10462f40u},
    {0x1049cf38u, 0x10012ddcu},
    {0x1049cf44u, 0x10012ddcu},
    {0x1049cf5cu, 0x10012ddcu},
    {0x1049cf50u, 0x10012ddcu},
    {0x1049cf48u, 0x10462fd0u},
    {0x1049cf3cu, 0x10462fbcu},
    {0x1049cf60u, 0x10462f98u},
    {0x1049cf54u, 0x10462f78u},
}};

constexpr std::array<StaticByte020ad364, 26> kStaticBytes020ad364 = {{
    {0x1049cd74u, 0x00u}, {0x1049cd75u, 0xfeu}, {0x1049cf28u, 0x01u}, {0x1049cf34u, 0x01u},
    {0x1049cf36u, 0x0eu}, {0x1049cf2au, 0x0eu}, {0x1049cf2bu, 0x0eu}, {0x1049cf29u, 0x04u},
    {0x1049cf37u, 0x0eu}, {0x1049cf35u, 0x04u}, {0x1049cf4cu, 0x00u}, {0x1049cf58u, 0x00u},
    {0x1049cf64u, 0x00u}, {0x1049cf66u, 0x06u}, {0x1049cf40u, 0x00u}, {0x1049cf67u, 0x06u},
    {0x1049cf42u, 0x05u}, {0x1049cf5au, 0x08u}, {0x1049cf65u, 0x04u}, {0x1049cf43u, 0x05u},
    {0x1049cf5bu, 0x06u}, {0x1049cf59u, 0x04u}, {0x1049cf4eu, 0x07u}, {0x1049cf4fu, 0x02u},
    {0x1049cf41u, 0x04u}, {0x1049cf4du, 0x04u},
}};

constexpr std::array<u32, 7> kStaticModeValues020ad364 = {0u, 1u, 2u, 3u, 0u, 1u, 2u};

constexpr std::array<StaticEnumTable020ad364, 6> kStaticEnumTables020ad364 = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x10013310u, 0x1001333cu, 0u, 0u, 0u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x100133b8u, 0x10013348u, 0u, 0u, 0u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x10013278u, 0x100132a0u, 0u, 0u, 0u},
    {0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x10013354u, 0x100130f8u, 0x104869d0u,
     0x104869d4u, 7u},
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x100132b0u, 0x100132d8u, 0u, 0u, 0u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x100132e4u, 0x10013184u, 0u, 0u, 0u},
}};

inline void initEnumTable020ad364(const StaticEnumTable020ad364& spec) {
    auto* outer = botw::guest_to_host<be<u32>>(spec.outerGuard);
    if (static_cast<u32>(*outer) != 0u)
        return;
    *outer = 1u;

    auto* table = botw::guest_to_host<be<u32>>(spec.table);
    table[0] = 0u;
    table[1] = 0u;
    table[2] = 0u;
    table[3] = 0u;

    if (spec.valueGuard != 0u) {
        table[4] = 0u;
        table[5] = 0u;
        auto* valueGuard = botw::guest_to_host<be<u32>>(spec.valueGuard);
        if (static_cast<u32>(*valueGuard) == 0u) {
            *valueGuard = 1u;
            auto* values = botw::guest_to_host<be<u32>>(spec.valueArray);
            for (u32 i = 0u; i < spec.valueCount; ++i)
                values[i] = kStaticModeValues020ad364[i];
        }
    }

    auto* inner = botw::guest_to_host<be<u32>>(spec.innerGuard);
    if (static_cast<u32>(*inner) == 0u) {
        *inner = 1u;
        botw::abi::call<void>(kFnInitEntryArray, botw::guest_to_host<void>(spec.entries),
                              spec.entryCount, 8u, kEntryCtor020ad364);
    }

    const u32 entriesEnd = spec.entries + spec.entryCount * 8u;
    botw::GuestLocal<GuestSpan020ad364> range;
    range->begin = spec.entries;
    range->end = entriesEnd;
    botw::GuestLocal<GuestStringView020ad364> values;
    values->data = spec.valuesStr;
    values->length = static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.valuesStr)));
    botw::abi::call<void>(kFnParseEnumEntries, range.ptr(), values.ptr());

    table[0] = spec.typeName;
    table[1] = static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.typeName)));
    table[2] = spec.entries;
    table[3] = entriesEnd;
    if (spec.valueGuard != 0u) {
        table[4] = spec.valueArray;
        table[5] = spec.valueArray + spec.valueCount * 4u;
    }
}
#endif

} // namespace detail_020ad364p4

namespace uking {

void initBikeStaticData020ad364() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_020ad364p4;
    for (const StaticCopy020ad364& copy : kStaticCopies020ad364) {
        *botw::guest_to_host<be<u32>>(copy.dst) = *botw::guest_to_host<be<u32>>(copy.src);
    }
    for (const StaticWord020ad364& word : kStaticWords020ad364) {
        *botw::guest_to_host<be<u32>>(word.dst) = word.value;
    }
    for (const StaticByte020ad364& byte : kStaticBytes020ad364) {
        *botw::guest_to_host<u8>(byte.dst) = static_cast<u8>(byte.value);
    }
    for (const StaticEnumTable020ad364& table : kStaticEnumTables020ad364) {
        initEnumTable020ad364(table);
    }
#endif
}

} // namespace uking

BOTW_EXPORT(0x020ad364, &uking::initBikeStaticData020ad364);
