// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "hkClass.h"

#include <new>

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kTlsKeyAddr = 0x1045cc14u;
constexpr u32 kTlsGetAddr = 0x04005288u;
#endif

hkClass* allocateClass() {
#if BOTW_GUEST_LAYOUT
    const u32 tls = botw::abi::call<u32>(kTlsGetAddr, kTlsKeyAddr);
    const u32 router = *botw::guest_to_host<be<u32>>(tls);
    const u32 heap = *botw::guest_to_host<be<u32>>(router + 0x2cu);
    const u32 vtable = *botw::guest_to_host<be<u32>>(heap);
    const u32 alloc_fn = *botw::guest_to_host<be<u32>>(vtable + 0x14u);
    return botw::abi::call<hkClass*>(alloc_fn, heap, static_cast<u32>(sizeof(hkClass)));
#else
    return static_cast<hkClass*>(::operator new(sizeof(hkClass)));
#endif
}

} // namespace

hkClass* hkClass::construct(hkClass* self, const char* name, const hkClass* parent, s32 object_size,
                            const hkClass** implemented_interfaces, s32 num_implemented_interfaces,
                            const hkClassEnum* declared_enums, s32 num_declared_enums,
                            const hkClassMember* declared_members, s32 num_declared_members,
                            const void* defaults, const hkCustomAttributes* attributes, u32 flags,
                            s32 described_version) {
    (void)implemented_interfaces;
    if (self == nullptr) {
        self = allocateClass();
        if (self == nullptr)
            return nullptr;
    }

    self->mName = name;
    self->mParent = parent;
    self->mObjectSize = object_size;
    self->mNumImplementedInterfaces = num_implemented_interfaces;
    self->mDeclaredEnums = declared_enums;
    self->mNumDeclaredEnums = num_declared_enums;
    self->mDeclaredMembers = declared_members;
    self->mNumDeclaredMembers = num_declared_members;
    self->mDefaults = defaults;
    self->mAttributes = attributes;
    self->mFlags = flags;
    self->mDescribedVersion = described_version;
    return self;
}

BOTW_EXPORT(0x03f78708, &hkClass::construct);
