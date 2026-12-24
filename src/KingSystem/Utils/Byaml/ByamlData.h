// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/mem.h"

namespace al {

enum class ByamlDataType : u8 {
    String = 0xa0,
    Array = 0xc0,
    Hash = 0xc1,
    StringTable = 0xc2,
    Bool = 0xd0,
    Int = 0xd1,
    Float = 0xd2,
    UInt = 0xd3,
    Null = 0xff,
};

// Hash node entry: a 24-bit index into the hash key table followed by the 8-bit value type.
struct ByamlHashPair {
    s32 getKey() const { return static_cast<s32>(mKeyAndType >> 8); }
    ByamlDataType getType() const { return static_cast<ByamlDataType>(mKeyAndType & 0xffu); }
    u32 getValue() const { return mValue; }

    be<u32> mKeyAndType;
    be<u32> mValue;
};
BOTW_CHECK_SIZE(ByamlHashPair, 8);

struct ByamlData {
    void set(const ByamlHashPair* pair) {
        mType = pair->getType();
        mValue = pair->getValue();
    }

    u32 getValue() const { return mValue; }
    ByamlDataType getType() const { return mType; }

    be<u32> mValue = 0;
    ByamlDataType mType = ByamlDataType{};
};
BOTW_CHECK_SIZE(ByamlData, 8);
BOTW_CHECK_OFFSET(ByamlData, mType, 4);

} // namespace al
