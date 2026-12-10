// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceRagdollConfig.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kAddList = 0x03ad41f4u;
#endif
} // namespace

bool RagdollConfig::parse_(u8* data, u32, sead::Heap*) {
    if (!data)
        return false;

#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<sead::SafeString> list_name(botw::guest_rodata_cstr("ConfigRoot"));
        botw::abi::call<void>(kAddList, static_cast<agl::utl::IParameterList*>(this), &mConfig,
                              &*list_name);
    }

    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, &*archive, data);
    botw::GuestLocal<agl::utl::ResParameterArchive> archive_copy(*archive);
    applyResParameterArchiveVirtual(*archive_copy);
#endif
    return true;
}

BOTW_EXPORT(0x0393d030, &RagdollConfig::parse_);

} // namespace ksys::res
