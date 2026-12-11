// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsCurrentMainFieldStage.h"

namespace uking::query {

s32 IsCurrentMainFieldStage::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> main_field(sead::SafeString::fromGuestAddr(0x1019ca28u));
    auto* stage_name = botw::abi::call<sead::SafeString*>(0x02c4fe8cu);
    stage_name->callAssureTermination();
    stage_name->callAssureTermination();
    main_field->callAssureTermination();
    const char* lhs = stage_name->cstr();
    const char* rhs = main_field->cstr();
    if (lhs == rhs)
        return 1;
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 a = static_cast<u8>(lhs[i]);
        const u8 b = static_cast<u8>(rhs[i]);
        if (a != b)
            return 0;
        if (a == nul)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a95b04, &IsCurrentMainFieldStage::doQuery);

} // namespace uking::query
