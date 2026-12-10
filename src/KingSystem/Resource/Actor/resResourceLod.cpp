// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceLod.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kAddObj = 0x03ad425cu;
#endif
} // namespace

bool Lod::parse_(u8* data, u32, sead::Heap*) {
    mDisableOutScreenCalcStop.init(false, "DisableOutScreenCalcStop", "", &mHeader);
    mDisableXLinkSkip.init(false, "DisableXLinkSkip", "", &mHeader);
    mDisableCalcSkipFrame.init(4, "DisableCalcSkipFrame", "", &mHeader);
    mDisableConstActor.init(false, "DisableConstActor", "", &mHeader);
    mDistanceScale.init(1.0f, "DistanceScale", "", &mHeader);
    mDisableBehaviorSkip.init(false, "DisableBehaviorSkip", "", &mHeader);
    mDisableCalcRescueDistLimit.init(false, "DisableCalcRescueDistLimit", "", &mHeader);

#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<sead::SafeString> obj_name(botw::guest_rodata_cstr("Header"));
        botw::abi::call<void>(kAddObj, static_cast<agl::utl::IParameterList*>(this), &mHeader,
                              &*obj_name);
    }

    if (data) {
        botw::GuestLocal<agl::utl::ResParameterArchive> archive;
        auto* ret = botw::abi::call<agl::utl::ResParameterArchive*>(
            agl::utl::kResParameterArchiveCtor, &*archive, data);
        struct ArchiveArg {
            agl::utl::ResParameterArchive archive;
            be<u32> pad;
        };
        botw::GuestLocal<ArchiveArg> archive_copy;
        archive_copy->archive = *ret;
        archive_copy->pad = 0u;
        applyResParameterArchiveVirtual(archive_copy->archive);
    }
#else
    (void)data;
#endif
    return true;
}

BOTW_EXPORT(0x0393b754, &Lod::parse_);

} // namespace ksys::res
