#include <array>
#include <cstdint>
#include <cstring>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actStaticInitBatch05 {

constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;
constexpr u32 kFnParseEnumEntries = 0x03c6d9acu;
constexpr u32 kFnOSGetTime = 0x040050a8u;

struct StaticCopy {
    u32 dst;
    u32 src;
};

struct StaticEnumTable {
    u32 outerGuard;
    u32 table;
    u32 innerGuard;
    u32 entries;
    u32 entryCount;
    u32 entryCtor;
    u32 valuesStr;
    u32 typeName;
    u32 valueGuard;
    u32 valueArray;
    u32 valueCount;
};

struct GuestSpan {
    botw::be<u32> begin;
    botw::be<u32> end;
};
BOTW_CHECK_SIZE(GuestSpan, 0x08);

struct GuestStringView {
    botw::be<u32> data;
    botw::be<u32> length;
};
BOTW_CHECK_SIZE(GuestStringView, 0x08);

constexpr std::array<u32, 7> kStaticModeValues = {0u, 1u, 2u, 3u, 0u, 1u, 2u};

inline u32 readGuestU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void writeGuestU32(u32 addr, u32 val) { botw::guest_to_host<botw::be<u32>>(addr)->set(val); }

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline void initEnumTable(const StaticEnumTable& spec) {
    auto* outer = botw::guest_to_host<botw::be<u32>>(spec.outerGuard);
    if (outer->get() != 0u)
        return;
    outer->set(1u);

    auto* table = botw::guest_to_host<botw::be<u32>>(spec.table);
    table[0].set(0u);
    table[1].set(0u);
    table[2].set(0u);
    table[3].set(0u);

    if (spec.valueGuard != 0u) {
        table[4].set(0u);
        table[5].set(0u);
        auto* valueGuard = botw::guest_to_host<botw::be<u32>>(spec.valueGuard);
        if (valueGuard->get() == 0u) {
            valueGuard->set(1u);
            auto* values = botw::guest_to_host<botw::be<u32>>(spec.valueArray);
            for (u32 i = 0u; i < spec.valueCount; ++i)
                values[i].set(kStaticModeValues[i]);
        }
    }

    auto* inner = botw::guest_to_host<botw::be<u32>>(spec.innerGuard);
    if (inner->get() == 0u) {
        inner->set(1u);
        botw::abi::call<void>(kFnConstructArray, botw::guest_to_host<void>(spec.entries),
                              spec.entryCount, 8u, spec.entryCtor);
    }

    const u32 entriesEnd = spec.entries + spec.entryCount * 8u;
    botw::GuestLocal<GuestSpan> range;
    range.ptr()->begin.set(spec.entries);
    range.ptr()->end.set(entriesEnd);
    botw::GuestLocal<GuestStringView> values;
    values.ptr()->data.set(spec.valuesStr);
    values.ptr()->length.set(
        static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.valuesStr))));
    botw::abi::call<void>(kFnParseEnumEntries, range.ptr(), values.ptr());

    table[0].set(spec.typeName);
    table[1].set(static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.typeName))));
    table[2].set(spec.entries);
    table[3].set(entriesEnd);
    if (spec.valueGuard != 0u) {
        table[4].set(spec.valueArray);
        table[5].set(spec.valueArray + spec.valueCount * 4u);
    }
}

constexpr std::array<StaticEnumTable, 9> kEnums_029f3e48 = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x029f4fe0u, 0x10184f4cu, 0x10184f78u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x029f4fe0u, 0x1018503cu, 0x10184f84u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x029f4fe0u, 0x10184e8cu, 0x10184eb4u,
     0x00000000u, 0x00000000u, 0u},
    {0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x029f4fe0u, 0x10184f90u, 0x10184e64u,
     0x104869d0u, 0x104869d4u, 7u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x029f4fe0u, 0x10184ec4u, 0x10184e70u,
     0x00000000u, 0x00000000u, 0u},
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x029f4fe0u, 0x10184ef0u, 0x10184f18u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x029f4fe0u, 0x10184f24u, 0x10184e7cu,
     0x00000000u, 0x00000000u, 0u},
    {0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u, 0x029f4fe0u, 0x10184e1cu, 0x10184d34u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u, 0x029f4fe0u, 0x10184ff4u, 0x10184e54u,
     0x00000000u, 0x00000000u, 0u},
}};

constexpr std::array<StaticEnumTable, 6> kEnums_02a049f4 = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x02a05508u, 0x10186704u, 0x10186730u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x02a05508u, 0x101867acu, 0x1018673cu,
     0x00000000u, 0x00000000u, 0u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x02a05508u, 0x1018666cu, 0x10186694u,
     0x00000000u, 0x00000000u, 0u},
    {0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x02a05508u, 0x10186748u, 0x1018635cu,
     0x104869d0u, 0x104869d4u, 7u},
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x02a05508u, 0x101866a4u, 0x101866ccu,
     0x00000000u, 0x00000000u, 0u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x02a05508u, 0x101866d8u, 0x10186388u,
     0x00000000u, 0x00000000u, 0u},
}};

constexpr std::array<StaticCopy, 79> kCopies_02a049f4_2 = {{
    {0x10501a74u, 0x10186840u}, {0x10501a78u, 0x10186840u}, {0x10501a7cu, 0x10186840u},
    {0x10501a80u, 0x10186844u}, {0x10501a84u, 0x10186840u}, {0x10501a88u, 0x10186840u},
    {0x10501a8cu, 0x10186840u}, {0x10501a90u, 0x10186878u}, {0x10501a94u, 0x10186878u},
    {0x10501a98u, 0x10186878u}, {0x10501a9cu, 0x10186878u}, {0x10501aa0u, 0x10186844u},
    {0x10501aa4u, 0x10186878u}, {0x10501aa8u, 0x10186878u}, {0x10501aacu, 0x10186878u},
    {0x10501ab0u, 0x10186878u}, {0x10501ab4u, 0x10186844u}, {0x10501ab8u, 0x10186844u},
    {0x10501abcu, 0x10186844u}, {0x10501ac0u, 0x10186844u}, {0x10501ac4u, 0x10186844u},
    {0x10501ac8u, 0x10186844u}, {0x10501accu, 0x10186844u}, {0x10501ad0u, 0x10186878u},
    {0x10501ad4u, 0x10186844u}, {0x10501ad8u, 0x10186840u}, {0x10501adcu, 0x10186840u},
    {0x10501ae0u, 0x10186844u}, {0x10501ae4u, 0x10186844u}, {0x10501ae8u, 0x10186840u},
    {0x10501aecu, 0x10186840u}, {0x10501af0u, 0x10186878u}, {0x10501af4u, 0x10186840u},
    {0x10501af8u, 0x10186844u}, {0x10501afcu, 0x10186840u}, {0x10501b00u, 0x10186844u},
    {0x10501b04u, 0x10186840u}, {0x10501b08u, 0x10186844u}, {0x10501b0cu, 0x10186840u},
    {0x10501b10u, 0x10186878u}, {0x10501b14u, 0x10186840u}, {0x10501b18u, 0x10186840u},
    {0x10501b1cu, 0x10186844u}, {0x10501b20u, 0x10186844u}, {0x10501b24u, 0x10186840u},
    {0x10501b28u, 0x10186840u}, {0x10501b2cu, 0x10186844u}, {0x10501b30u, 0x10186878u},
    {0x10501b34u, 0x10186844u}, {0x10501b38u, 0x10186844u}, {0x10501b3cu, 0x10186840u},
    {0x10501b40u, 0x10186844u}, {0x10501b44u, 0x10186844u}, {0x10501b48u, 0x10186844u},
    {0x10501b4cu, 0x10186840u}, {0x10501b50u, 0x10186878u}, {0x10501b54u, 0x10186844u},
    {0x10501b58u, 0x10186840u}, {0x10501b5cu, 0x10186844u}, {0x10501b60u, 0x10186844u},
    {0x10501b64u, 0x10186844u}, {0x10501b68u, 0x10186840u}, {0x10501b6cu, 0x10186844u},
    {0x10501b70u, 0x10186878u}, {0x10501b74u, 0x10186840u}, {0x10501b78u, 0x10186844u},
    {0x10501b7cu, 0x10186844u}, {0x10501b80u, 0x10186844u}, {0x10501b84u, 0x10186840u},
    {0x10501b88u, 0x10186844u}, {0x10501b8cu, 0x10186844u}, {0x10501b90u, 0x10186878u},
    {0x10501b94u, 0x10186840u}, {0x10501b98u, 0x10186840u}, {0x10501b9cu, 0x10186840u},
    {0x10501ba0u, 0x10186840u}, {0x10501ba4u, 0x101868b8u}, {0x10501ba8u, 0x101868b8u},
    {0x10501bacu, 0x101868b8u},
}};

constexpr std::array<StaticEnumTable, 6> kEnums_02a0b664 = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x02a0c068u, 0x10186a60u, 0x10186a8cu,
     0x00000000u, 0x00000000u, 0u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x02a0c068u, 0x10186b08u, 0x10186a98u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x02a0c068u, 0x101869c8u, 0x101869f0u,
     0x00000000u, 0x00000000u, 0u},
    {0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x02a0c068u, 0x10186aa4u, 0x101869b0u,
     0x104869d0u, 0x104869d4u, 7u},
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x02a0c068u, 0x10186a00u, 0x10186a28u,
     0x00000000u, 0x00000000u, 0u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x02a0c068u, 0x10186a34u, 0x101869bcu,
     0x00000000u, 0x00000000u, 0u},
}};

constexpr std::array<StaticCopy, 81> kCopies_02a0b664_0 = {{
    {0x10501d34u, 0x10186bf8u}, {0x10501d38u, 0x10186bfcu}, {0x10501d44u, 0x10186b9cu},
    {0x10501d48u, 0x10186b9cu}, {0x10501d4cu, 0x10186b9cu}, {0x10501d50u, 0x10186ba4u},
    {0x10501d54u, 0x10186b9cu}, {0x10501d58u, 0x10186b9cu}, {0x10501d5cu, 0x10186b9cu},
    {0x10501d60u, 0x10186bc8u}, {0x10501d64u, 0x10186bc8u}, {0x10501d68u, 0x10186bc8u},
    {0x10501d6cu, 0x10186bc8u}, {0x10501d70u, 0x10186ba4u}, {0x10501d74u, 0x10186bc8u},
    {0x10501d78u, 0x10186bc8u}, {0x10501d7cu, 0x10186bc8u}, {0x10501d80u, 0x10186bc8u},
    {0x10501d84u, 0x10186ba4u}, {0x10501d88u, 0x10186ba4u}, {0x10501d8cu, 0x10186ba4u},
    {0x10501d90u, 0x10186ba4u}, {0x10501d94u, 0x10186ba4u}, {0x10501d98u, 0x10186ba4u},
    {0x10501d9cu, 0x10186ba4u}, {0x10501da0u, 0x10186bc8u}, {0x10501da4u, 0x10186ba4u},
    {0x10501da8u, 0x10186b9cu}, {0x10501dacu, 0x10186b9cu}, {0x10501db0u, 0x10186ba4u},
    {0x10501db4u, 0x10186ba4u}, {0x10501db8u, 0x10186b9cu}, {0x10501dbcu, 0x10186b9cu},
    {0x10501dc0u, 0x10186bc8u}, {0x10501dc4u, 0x10186b9cu}, {0x10501dc8u, 0x10186ba4u},
    {0x10501dccu, 0x10186b9cu}, {0x10501dd0u, 0x10186ba4u}, {0x10501dd4u, 0x10186b9cu},
    {0x10501dd8u, 0x10186ba4u}, {0x10501ddcu, 0x10186b9cu}, {0x10501de0u, 0x10186bc8u},
    {0x10501de4u, 0x10186b9cu}, {0x10501de8u, 0x10186b9cu}, {0x10501decu, 0x10186ba4u},
    {0x10501df0u, 0x10186ba4u}, {0x10501df4u, 0x10186b9cu}, {0x10501df8u, 0x10186b9cu},
    {0x10501dfcu, 0x10186ba4u}, {0x10501e00u, 0x10186bc8u}, {0x10501e04u, 0x10186ba4u},
    {0x10501e08u, 0x10186ba4u}, {0x10501e0cu, 0x10186b9cu}, {0x10501e10u, 0x10186ba4u},
    {0x10501e14u, 0x10186ba4u}, {0x10501e18u, 0x10186ba4u}, {0x10501e1cu, 0x10186b9cu},
    {0x10501e20u, 0x10186bc8u}, {0x10501e24u, 0x10186ba4u}, {0x10501e28u, 0x10186b9cu},
    {0x10501e2cu, 0x10186ba4u}, {0x10501e30u, 0x10186ba4u}, {0x10501e34u, 0x10186ba4u},
    {0x10501e38u, 0x10186b9cu}, {0x10501e3cu, 0x10186ba4u}, {0x10501e40u, 0x10186bc8u},
    {0x10501e44u, 0x10186b9cu}, {0x10501e48u, 0x10186ba4u}, {0x10501e4cu, 0x10186ba4u},
    {0x10501e50u, 0x10186ba4u}, {0x10501e54u, 0x10186b9cu}, {0x10501e58u, 0x10186ba4u},
    {0x10501e5cu, 0x10186ba4u}, {0x10501e60u, 0x10186bc8u}, {0x10501e64u, 0x10186b9cu},
    {0x10501e68u, 0x10186b9cu}, {0x10501e6cu, 0x10186b9cu}, {0x10501e70u, 0x10186b9cu},
    {0x10501e74u, 0x10186bfcu}, {0x10501e78u, 0x10186bfcu}, {0x10501e7cu, 0x10186bfcu},
}};

constexpr std::array<StaticEnumTable, 6> kEnums_02a2a9e0 = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x02a2bbd8u, 0x10187decu, 0x10187e18u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x02a2bbd8u, 0x10187e94u, 0x10187e24u,
     0x00000000u, 0x00000000u, 0u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x02a2bbd8u, 0x10187d54u, 0x10187d7cu,
     0x00000000u, 0x00000000u, 0u},
    {0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x02a2bbd8u, 0x10187e30u, 0x10187d3cu,
     0x104869d0u, 0x104869d4u, 7u},
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x02a2bbd8u, 0x10187d8cu, 0x10187db4u,
     0x00000000u, 0x00000000u, 0u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x02a2bbd8u, 0x10187dc0u, 0x10187d48u,
     0x00000000u, 0x00000000u, 0u},
}};

constexpr std::array<StaticCopy, 81> kCopies_02a2a9e0_0 = {{
    {0x105029e4u, 0x10187f58u}, {0x105029e8u, 0x10187becu}, {0x105029f4u, 0x10187be8u},
    {0x105029f8u, 0x10187be8u}, {0x105029fcu, 0x10187be8u}, {0x10502a00u, 0x10187f5cu},
    {0x10502a04u, 0x10187be8u}, {0x10502a08u, 0x10187be8u}, {0x10502a0cu, 0x10187be8u},
    {0x10502a10u, 0x10187f4cu}, {0x10502a14u, 0x10187f4cu}, {0x10502a18u, 0x10187f4cu},
    {0x10502a1cu, 0x10187f4cu}, {0x10502a20u, 0x10187f5cu}, {0x10502a24u, 0x10187f4cu},
    {0x10502a28u, 0x10187f4cu}, {0x10502a2cu, 0x10187f4cu}, {0x10502a30u, 0x10187f4cu},
    {0x10502a34u, 0x10187f5cu}, {0x10502a38u, 0x10187f5cu}, {0x10502a3cu, 0x10187f5cu},
    {0x10502a40u, 0x10187f5cu}, {0x10502a44u, 0x10187f5cu}, {0x10502a48u, 0x10187f5cu},
    {0x10502a4cu, 0x10187f5cu}, {0x10502a50u, 0x10187f4cu}, {0x10502a54u, 0x10187f5cu},
    {0x10502a58u, 0x10187be8u}, {0x10502a5cu, 0x10187be8u}, {0x10502a60u, 0x10187f5cu},
    {0x10502a64u, 0x10187f5cu}, {0x10502a68u, 0x10187be8u}, {0x10502a6cu, 0x10187be8u},
    {0x10502a70u, 0x10187f4cu}, {0x10502a74u, 0x10187be8u}, {0x10502a78u, 0x10187f5cu},
    {0x10502a7cu, 0x10187be8u}, {0x10502a80u, 0x10187f5cu}, {0x10502a84u, 0x10187be8u},
    {0x10502a88u, 0x10187f5cu}, {0x10502a8cu, 0x10187be8u}, {0x10502a90u, 0x10187f4cu},
    {0x10502a94u, 0x10187be8u}, {0x10502a98u, 0x10187be8u}, {0x10502a9cu, 0x10187f5cu},
    {0x10502aa0u, 0x10187f5cu}, {0x10502aa4u, 0x10187be8u}, {0x10502aa8u, 0x10187be8u},
    {0x10502aacu, 0x10187f5cu}, {0x10502ab0u, 0x10187f4cu}, {0x10502ab4u, 0x10187f5cu},
    {0x10502ab8u, 0x10187f5cu}, {0x10502abcu, 0x10187be8u}, {0x10502ac0u, 0x10187f5cu},
    {0x10502ac4u, 0x10187f5cu}, {0x10502ac8u, 0x10187f5cu}, {0x10502accu, 0x10187be8u},
    {0x10502ad0u, 0x10187f4cu}, {0x10502ad4u, 0x10187f5cu}, {0x10502ad8u, 0x10187be8u},
    {0x10502adcu, 0x10187f5cu}, {0x10502ae0u, 0x10187f5cu}, {0x10502ae4u, 0x10187f5cu},
    {0x10502ae8u, 0x10187be8u}, {0x10502aecu, 0x10187f5cu}, {0x10502af0u, 0x10187f4cu},
    {0x10502af4u, 0x10187be8u}, {0x10502af8u, 0x10187f5cu}, {0x10502afcu, 0x10187f5cu},
    {0x10502b00u, 0x10187f5cu}, {0x10502b04u, 0x10187be8u}, {0x10502b08u, 0x10187f5cu},
    {0x10502b0cu, 0x10187f5cu}, {0x10502b10u, 0x10187f4cu}, {0x10502b14u, 0x10187be8u},
    {0x10502b18u, 0x10187be8u}, {0x10502b1cu, 0x10187be8u}, {0x10502b20u, 0x10187be8u},
    {0x10502b24u, 0x10187becu}, {0x10502b28u, 0x10187becu}, {0x10502b2cu, 0x10187becu},
}};

} // namespace detail_actStaticInitBatch05
#endif

void initActorStatic_029f3e48() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch05;
    writeGuestU32(0x104fbc68u, 0x00000000u);
    writeGuestU32(0x104fbc74u, 0x008004efu);
    writeGuestU8(0x104fbc78u, 0x00u);
    writeGuestU8(0x104fbc79u, 0xfeu);
    writeGuestU32(0x104fbc6cu, readGuestU32(0x10185150u));
    writeGuestU32(0x104fbc70u, readGuestU32(0x10185154u));
    botw::abi::call<void>(kFnConstructArray, botw::guest_to_host<void>(0x104fbc7cu), 96u, 240u,
                          0x029f4f38u);
    botw::abi::call<void>(kFnRegisterAtExit, botw::guest_to_host<void>(0x104634d4u));
    writeGuestU32(0x104fbc60u, 0x00000006u);
    writeGuestU32(0x104fbc64u, 0x10184e04u);
    for (const StaticEnumTable& table : kEnums_029f3e48)
        initEnumTable(table);
#endif
}

void initActorStatic_02a049f4() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch05;
    writeGuestU32(0x10501a60u, 0x00000000u);
    writeGuestU32(0x10501a6cu, 0x008004efu);
    writeGuestU8(0x10501a70u, 0x00u);
    writeGuestU8(0x10501a71u, 0xfeu);
    writeGuestU32(0x10501a64u, readGuestU32(0x101868b4u));
    writeGuestU32(0x10501a68u, readGuestU32(0x101868b8u));
    const u64 initTime = botw::abi::call<u64>(kFnOSGetTime);
    writeGuestU32(0x10501a50u, static_cast<u32>(initTime >> 32));
    writeGuestU32(0x10501a54u, static_cast<u32>(initTime & 0xffffffffu));
    writeGuestU32(0x10501a40u, 0x0000002du);
    writeGuestU32(0x10501a44u, 0x104635acu);
    writeGuestU32(0x10501a48u, 0x00000003u);
    writeGuestU32(0x10501a4cu, 0x104635a0u);
    writeGuestU32(0x10501a58u, 0x00000000u);
    writeGuestU32(0x10501a5cu, 0x00000000u);
    for (const StaticCopy& copy : kCopies_02a049f4_2)
        writeGuestU32(copy.dst, readGuestU32(copy.src));
    for (const StaticEnumTable& table : kEnums_02a049f4)
        initEnumTable(table);
#endif
}

void initActorStatic_02a0b664() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch05;
    writeGuestU32(0x10501d30u, 0x00000000u);
    writeGuestU32(0x10501d3cu, 0x008004efu);
    writeGuestU8(0x10501d40u, 0x00u);
    writeGuestU8(0x10501d41u, 0xfeu);
    for (const StaticCopy& copy : kCopies_02a0b664_0)
        writeGuestU32(copy.dst, readGuestU32(copy.src));
    for (const StaticEnumTable& table : kEnums_02a0b664)
        initEnumTable(table);
#endif
}

void initActorStatic_02a2a9e0() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch05;
    writeGuestU32(0x105029d0u, 0x00000000u);
    writeGuestU32(0x105029d4u, 0x00000000u);
    writeGuestU32(0x105029d8u, 0x00000000u);
    writeGuestU32(0x105029dcu, 0x00000000u);
    writeGuestU32(0x105029e0u, 0x00000000u);
    writeGuestU32(0x105029ecu, 0x008004efu);
    writeGuestU8(0x105029f0u, 0x00u);
    writeGuestU8(0x105029f1u, 0xfeu);
    for (const StaticCopy& copy : kCopies_02a2a9e0_0)
        writeGuestU32(copy.dst, readGuestU32(copy.src));
    for (const StaticEnumTable& table : kEnums_02a2a9e0)
        initEnumTable(table);
#endif
}

} // namespace uking

BOTW_EXPORT(0x029f3e48, &uking::initActorStatic_029f3e48);
BOTW_EXPORT(0x02a049f4, &uking::initActorStatic_02a049f4);
BOTW_EXPORT(0x02a0b664, &uking::initActorStatic_02a0b664);
BOTW_EXPORT(0x02a2a9e0, &uking::initActorStatic_02a2a9e0);
