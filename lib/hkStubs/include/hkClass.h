// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

// Reflection data of a Havok type.
class hkClass {
  public:
    // Allocates the object when `self` is null.
    static hkClass* construct(hkClass* self, const char* name, const hkClass* parent,
                              s32 object_size, const hkClass** implemented_interfaces,
                              s32 num_implemented_interfaces, const hkClassEnum* declared_enums,
                              s32 num_declared_enums, const hkClassMember* declared_members,
                              s32 num_declared_members, const void* defaults,
                              const hkCustomAttributes* attributes, u32 flags,
                              s32 described_version);

    gptr<const char> mName;
    gptr<const hkClass> mParent;
    be<s32> mObjectSize;
    be<s32> mNumImplementedInterfaces;
    gptr<const hkClassEnum> mDeclaredEnums;
    be<s32> mNumDeclaredEnums;
    gptr<const hkClassMember> mDeclaredMembers;
    be<s32> mNumDeclaredMembers;
    gptr<const void> mDefaults;
    gptr<const hkCustomAttributes> mAttributes;
    be<u32> mFlags;
    be<s32> mDescribedVersion;
};
BOTW_CHECK_SIZE(hkClass, 0x30);

namespace hk {

// Constructs one of the game's static hkClass objects. All objects are given by address.
// The constructor takes more arguments than botw::abi::call can pass (8), so it has to be called
// directly.
[[maybe_unused]] inline void registerHkClass(u32 self, u32 name, u32 parent, u32 object_size,
                                             u32 implemented_interfaces,
                                             u32 num_implemented_interfaces, u32 declared_enums,
                                             u32 num_declared_enums, u32 declared_members,
                                             u32 num_declared_members, u32 defaults, u32 attributes,
                                             u32 flags, u32 described_version) {
#if BOTW_GUEST_LAYOUT
    hkClass::construct(botw::guest_to_host<hkClass>(self), botw::guest_to_host<const char>(name),
                       botw::guest_to_host<const hkClass>(parent), static_cast<s32>(object_size),
                       botw::guest_to_host<const hkClass*>(implemented_interfaces),
                       static_cast<s32>(num_implemented_interfaces),
                       botw::guest_to_host<const hkClassEnum>(declared_enums),
                       static_cast<s32>(num_declared_enums),
                       botw::guest_to_host<const hkClassMember>(declared_members),
                       static_cast<s32>(num_declared_members),
                       botw::guest_to_host<const void>(defaults),
                       botw::guest_to_host<const hkCustomAttributes>(attributes), flags,
                       static_cast<s32>(described_version));
#else
    (void)self;
    (void)name;
    (void)parent;
    (void)object_size;
    (void)implemented_interfaces;
    (void)num_implemented_interfaces;
    (void)declared_enums;
    (void)num_declared_enums;
    (void)declared_members;
    (void)num_declared_members;
    (void)defaults;
    (void)attributes;
    (void)flags;
    (void)described_version;
#endif
}

} // namespace hk
