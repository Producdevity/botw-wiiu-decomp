// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

namespace uking::detail_playerUnit02d20b30Part2 {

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

#if BOTW_GUEST_LAYOUT
constexpr u32 kConstZeroAddr = 0x101e0114u;
constexpr u32 kConstActionTimerAddr = 0x101e0118u;
constexpr u32 kConstOneAddr = 0x101e011cu;
constexpr u32 kConstHalfAddr = 0x101e03a4u;
constexpr u32 kConstStatic114cAddr = 0x101e114cu;
constexpr u32 kConstStatic1150Addr = 0x101e1150u;
constexpr u32 kConstStatic1154Addr = 0x101e1154u;
constexpr u32 kConstStatic1158Addr = 0x101e1158u;

constexpr u32 kEnumElemCtorAddr = 0x02d218ecu;
constexpr u32 kParseEnumEntriesAddr = 0x03c6d9acu;
constexpr u32 kConstructArrayAddr = 0x0420cbd8u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline u32 readGuestU32(u32 addr) {
    botw::be<u32> value{};
    std::memcpy(&value, botw::guest_to_host<const void>(addr), sizeof(value));
    return static_cast<u32>(value);
}

inline void writeGuestU32(u32 addr, u32 value) {
    const botw::be<u32> beValue(value);
    std::memcpy(botw::guest_to_host<void>(addr), &beValue, sizeof(beValue));
}

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

struct EnumTableSpec {
    u32 outerGuard;
    u32 tableDst;
    u32 innerGuard;
    u32 entriesBuf;
    u32 entryCount;
    u32 valuesStr;
    u32 typeName;
    u32 valGuard = 0u;
    u32 valArr = 0u;
    u32 valCount = 0u;
    std::array<u32, 7> vals{};
};

inline void initEnumTable(const EnumTableSpec& spec) {
    if (readGuestU32(spec.outerGuard) != 0u) {
        return;
    }
    writeGuestU32(spec.outerGuard, 1u);
    for (u32 i = 0u; i < 4u; ++i) {
        writeGuestU32(spec.tableDst + i * 4u, 0u);
    }
    if (spec.valGuard != 0u) {
        writeGuestU32(spec.tableDst + 0x10u, 0u);
        writeGuestU32(spec.tableDst + 0x14u, 0u);
        if (readGuestU32(spec.valGuard) == 0u) {
            writeGuestU32(spec.valGuard, 1u);
            for (u32 k = 0u; k < spec.valCount; ++k) {
                writeGuestU32(spec.valArr + k * 4u, spec.vals[k]);
            }
        }
    }
    if (readGuestU32(spec.innerGuard) == 0u) {
        writeGuestU32(spec.innerGuard, 1u);
        callVoid(kConstructArrayAddr, guestPtr(spec.entriesBuf), spec.entryCount, 8u,
                 kEnumElemCtorAddr);
    }
    const u32 entriesEnd = spec.entriesBuf + spec.entryCount * 8u;
    botw::GuestLocal<GuestSpan> range;
    range->begin = spec.entriesBuf;
    range->end = entriesEnd;
    const u32 valuesLen =
        static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.valuesStr)));
    botw::GuestLocal<GuestStringView> valuesSv;
    valuesSv->data = spec.valuesStr;
    valuesSv->length = valuesLen;
    callVoid(kParseEnumEntriesAddr, range.ptr(), valuesSv.ptr());

    const u32 typeLen =
        static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.typeName)));
    writeGuestU32(spec.tableDst + 0x00u, spec.typeName);
    writeGuestU32(spec.tableDst + 0x04u, typeLen);
    writeGuestU32(spec.tableDst + 0x08u, spec.entriesBuf);
    writeGuestU32(spec.tableDst + 0x0cu, entriesEnd);
    if (spec.valGuard != 0u) {
        writeGuestU32(spec.tableDst + 0x10u, spec.valArr);
        writeGuestU32(spec.tableDst + 0x14u, spec.valArr + spec.valCount * 4u);
    }
}
#endif

} // namespace uking::detail_playerUnit02d20b30Part2

namespace uking {

void initPlayerNormalStatics_02d20b30() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02d20b30Part2;

    const u32 cZero = readGuestU32(kConstZeroAddr);
    const u32 cNegOne = readGuestU32(kConstActionTimerAddr);
    const u32 cOne = readGuestU32(kConstOneAddr);
    const u32 cHalf = readGuestU32(kConstHalfAddr);
    const u32 c114c = readGuestU32(kConstStatic114cAddr);
    const u32 c1150 = readGuestU32(kConstStatic1150Addr);
    const u32 c1154 = readGuestU32(kConstStatic1154Addr);
    const u32 c1158 = readGuestU32(kConstStatic1158Addr);

    writeGuestU32(0x10522f0cu, 0u);
    writeGuestU32(0x10522f10u, c1154);
    writeGuestU32(0x10522f14u, c1158);
    writeGuestU32(0x10522f18u, c114c);
    writeGuestU32(0x10522f1cu, c1150);
    writeGuestU32(0x10522f20u, 0x008004efu);
    writeGuestU32(0x10522f24u, 0u);
    writeGuestU32(0x10522f28u, 0u);
    writeGuestU32(0x10522f2cu, 0u);
    writeGuestU32(0x10522f30u, 0u);
    writeGuestU8(0x10522f34u, 0x00u);
    writeGuestU8(0x10522f35u, 0xfeu);

    enum class ValKind : u8 { Z, N, O, H, S };
    constexpr ValKind Z = ValKind::Z;
    constexpr ValKind N = ValKind::N;
    constexpr ValKind O = ValKind::O;
    constexpr ValKind H = ValKind::H;
    constexpr ValKind S = ValKind::S;
    constexpr std::array<ValKind, 97> kFloatTable = {
        Z, Z, Z, O, Z, Z, Z, H, H, H, H, O, H, H, H, H, O, O, O, O, O, O, O, H, O,
        Z, Z, O, O, Z, Z, H, Z, O, Z, O, Z, O, Z, H, Z, Z, O, O, Z, Z, O, H, O, O,
        Z, O, O, O, Z, H, O, Z, O, O, O, Z, O, H, Z, O, O, O, Z, O, O, H, Z, Z, Z,
        Z, S, S, S, O, Z, Z, Z, O, Z, Z, Z, O, N, Z, Z, Z, N, Z, Z, Z, N,
    };
    const std::array<u32, 5> kValues = {cZero, cNegOne, cOne, cHalf, c1150};
    for (u32 idx = 0u; idx < kFloatTable.size(); ++idx) {
        writeGuestU32(0x10522f38u + idx * 4u, kValues[static_cast<u8>(kFloatTable[idx])]);
    }

    initEnumTable(
        {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x101dffd8u, 0x101e0004u});
    initEnumTable(
        {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x101e0080u, 0x101e0010u});
    initEnumTable(
        {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x101dff28u, 0x101dff50u});
    initEnumTable({0x104869ccu,
                   0x10499d24u,
                   0x104869f0u,
                   0x104869f4u,
                   7u,
                   0x101e001cu,
                   0x101dff04u,
                   0x104869d0u,
                   0x104869d4u,
                   7u,
                   {0u, 1u, 2u, 3u, 0u, 1u, 2u}});
    initEnumTable(
        {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x101dff60u, 0x101dff88u});
    initEnumTable(
        {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x101dff94u, 0x101dff10u});
#endif
}

BOTW_EXPORT(0x02d20b30, &initPlayerNormalStatics_02d20b30);

} // namespace uking
