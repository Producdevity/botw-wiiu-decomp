// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace xlink2 {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kUserGetSystem = 0x03b9e7e0u;
static constexpr u32 kSystemAddError = 0x03b9cb08u;

u64 makePropertyBitMask(u32 idx) {
    auto ppc_slw = [](u32 v, u32 s) -> u32 { return (s & 0x20u) ? 0u : (v << (s & 0x1fu)); };
    auto ppc_srw = [](u32 v, u32 s) -> u32 { return (s & 0x20u) ? 0u : (v >> (s & 0x1fu)); };
    const u32 lo = ppc_slw(1u, idx);
    const u32 hi = ppc_slw(1u, idx + 32u) | ppc_srw(1u, 32u - idx);
    return (static_cast<u64>(hi) << 32) | static_cast<u64>(lo);
}
#endif

} // namespace

struct PropertyDefinition {
    BOTW_PAD(0x00, 0x4c);
    be<u32> mType;
};
BOTW_CHECK_OFFSET(PropertyDefinition, mType, 0x4c);

struct UserForProperty {
    BOTW_PAD(0x00, 0x28);
    be<u16> mNumLocalProperty;
    BOTW_PAD(0x2a, 0x02);
    gptr<gptr<PropertyDefinition>> mpPropertyDefinitions;
};
BOTW_CHECK_OFFSET(UserForProperty, mNumLocalProperty, 0x28);
BOTW_CHECK_OFFSET(UserForProperty, mpPropertyDefinitions, 0x2c);

class UserInstance {
  public:
    void setPropertyValueInt(u32 idx, u32 val);
    void setPropertyValueFloat(u32 idx, f32 val);

    BOTW_PAD(0x00, 0x18);
    gptr<UserForProperty> mpUser;
    BOTW_PAD(0x1c, 0x14);
    be<u64> mPropertyChangedBitFlag;
    gptr<be<u32>> mpPropertyValues;
};
BOTW_CHECK_OFFSET(UserInstance, mpUser, 0x18);
BOTW_CHECK_OFFSET(UserInstance, mPropertyChangedBitFlag, 0x30);
BOTW_CHECK_OFFSET(UserInstance, mpPropertyValues, 0x38);

void UserInstance::setPropertyValueInt(u32 idx, u32 val) {
#if BOTW_GUEST_LAYOUT
    auto* sys = botw::abi::call<u8*>(kUserGetSystem, mpUser.get());
    if (sys[0x50] == 0)
        return;
    be<u32>* values = mpPropertyValues.get();
    if (!values) {
        auto* err_sys = botw::abi::call<void*>(kUserGetSystem, mpUser.get());
        botw::abi::call<void>(kSystemAddError, err_sys, 29u, mpUser.get(),
                              botw::guest_to_host<const char>(0x103c7010u));
        return;
    }
    const u32 num_props = static_cast<u16>(mpUser->mNumLocalProperty);
    if (idx >= num_props) {
        auto* err_sys = botw::abi::call<void*>(kUserGetSystem, mpUser.get());
        UserForProperty* user = mpUser.get();
        botw::abi::call<void>(kSystemAddError, err_sys, 29u, user,
                              botw::guest_to_host<const char>(0x103c7038u), idx,
                              static_cast<u32>(static_cast<u16>(user->mNumLocalProperty)));
        return;
    }
    PropertyDefinition* def = mpUser->mpPropertyDefinitions.get()[idx].get();
    if (static_cast<u32>(def->mType) == 2u) {
        auto* err_sys = botw::abi::call<void*>(kUserGetSystem, mpUser.get());
        botw::abi::call<void>(kSystemAddError, err_sys, 30u, mpUser.get(),
                              botw::guest_to_host<const char>(0x103c6ff0u), idx);
        return;
    }
    if (static_cast<u32>(values[idx]) != val) {
        values[idx] = val;
        mPropertyChangedBitFlag =
            static_cast<u64>(mPropertyChangedBitFlag) | makePropertyBitMask(idx);
    }
#else
    (void)idx;
    (void)val;
#endif
}

void UserInstance::setPropertyValueFloat(u32 idx, f32 val) {
#if BOTW_GUEST_LAYOUT
    auto* sys = botw::abi::call<u8*>(kUserGetSystem, mpUser.get());
    if (sys[0x50] == 0)
        return;
    auto* values = reinterpret_cast<be<f32>*>(mpPropertyValues.get());
    if (!values) {
        auto* err_sys = botw::abi::call<void*>(kUserGetSystem, mpUser.get());
        botw::abi::call<void>(kSystemAddError, err_sys, 29u, mpUser.get(),
                              botw::guest_to_host<const char>(0x103c7088u));
        return;
    }
    const u32 num_props = static_cast<u16>(mpUser->mNumLocalProperty);
    if (idx >= num_props) {
        auto* err_sys = botw::abi::call<void*>(kUserGetSystem, mpUser.get());
        UserForProperty* user = mpUser.get();
        botw::abi::call<void>(kSystemAddError, err_sys, 29u, user,
                              botw::guest_to_host<const char>(0x103c70b0u), idx,
                              static_cast<u32>(static_cast<u16>(user->mNumLocalProperty)));
        return;
    }
    PropertyDefinition* def = mpUser->mpPropertyDefinitions.get()[idx].get();
    if (static_cast<u32>(def->mType) != 2u) {
        auto* err_sys = botw::abi::call<void*>(kUserGetSystem, mpUser.get());
        botw::abi::call<void>(kSystemAddError, err_sys, 30u, mpUser.get(),
                              botw::guest_to_host<const char>(0x103c7064u), idx);
        return;
    }
    if (static_cast<f32>(values[idx]) != val) {
        values[idx] = val;
        mPropertyChangedBitFlag =
            static_cast<u64>(mPropertyChangedBitFlag) | makePropertyBitMask(idx);
    }
#else
    (void)idx;
    (void)val;
#endif
}

BOTW_EXPORT(0x03b9fc80, &UserInstance::setPropertyValueInt);
BOTW_EXPORT(0x03b9fe0c, &UserInstance::setPropertyValueFloat);

} // namespace xlink2
