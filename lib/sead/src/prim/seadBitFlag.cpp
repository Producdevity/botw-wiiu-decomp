// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "prim/seadBitFlag.h"

#include "botw/abi.h"

namespace sead {

namespace {

// Shifts by 32 to 63 give zero on PowerPC, and only the low 6 bits of the count are used.
u32 makeBit(u32 bit) { return (bit & 0x20u) != 0 ? 0 : 1u << (bit & 0x1fu); }

[[maybe_unused]] bool isOnBit16(const BitFlag16* flags, u32 bit) {
    return flags->isOn(static_cast<u16>(makeBit(bit)));
}

/// Bit of a 64-bit flag field that is a part of a larger object. Invalid words read the first one.
template <u32 Offset> [[maybe_unused]] bool isOnLongBit64(const u8* object, s32 bit) {
    constexpr u32 cNumWords = 2;
    const s32 word = bit / 32;
    const auto* words = reinterpret_cast<const be<u32>*>(object + Offset);
    const u32 value = words[static_cast<u32>(word) < cNumWords ? word : 0];
    return (value & makeBit(static_cast<u32>(bit - word * 32))) != 0;
}

} // namespace

BOTW_EXPORT(0x030fe9d0, &isOnBit16);
BOTW_EXPORT(0x03797790, &isOnLongBit64<0x36cu>);

} // namespace sead
