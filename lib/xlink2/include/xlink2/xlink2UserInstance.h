// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "xlink2/xlink2ResourceAccessor.h"

namespace xlink2 {

struct PropertyDefinition {
    BOTW_PAD(0x00, 0x4c);
    be<u32> mType;
};
BOTW_CHECK_OFFSET(PropertyDefinition, mType, 0x4c);

class User {
  public:
    BOTW_PAD(0x00, 0x28);
    be<u16> mNumProperty;
    BOTW_PAD(0x2a, 0x02);
    gptr<gptr<const PropertyDefinition>> mpPropertyDefinitions;
};
BOTW_CHECK_OFFSET(User, mNumProperty, 0x28);
BOTW_CHECK_OFFSET(User, mpPropertyDefinitions, 0x2c);

union PropertyValue {
    be<s32> s32Val;
    be<f32> f32Val;
};
BOTW_CHECK_SIZE(PropertyValue, 0x04);

class UserInstance {
  public:
    static constexpr u32 kUserGetSystem = 0x03b9e7e0u;
    static constexpr u32 kSystemAddError = 0x03b9cb08u;

    void setPropertyValue(u32 idx, s32 val);
    void setPropertyValue(u32 idx, f32 val);

    BOTW_PAD(0x00, 0x18);
    gptr<User> mpUser;
    BOTW_PAD(0x1c, 0x14);
    be<u64> mPropertyChangeFlag;
    gptr<PropertyValue> mpPropertyValues;
};
BOTW_CHECK_OFFSET(UserInstance, mpUser, 0x18);
BOTW_CHECK_OFFSET(UserInstance, mPropertyChangeFlag, 0x30);
BOTW_CHECK_OFFSET(UserInstance, mpPropertyValues, 0x38);

} // namespace xlink2
