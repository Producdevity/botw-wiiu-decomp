// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPictureBookVacancy.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
bool safeStringEquals(const sead::SafeString& lhs, const sead::SafeString& rhs) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    rhs.callAssureTermination();
    if (lhs.mStringTop.raw() == rhs.mStringTop.raw())
        return true;

    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    const char* a = lhs.cstr();
    const char* b = rhs.cstr();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c = static_cast<u8>(a[i]);
        if (c != static_cast<u8>(b[i]))
            return false;
        if (c == nul)
            return true;
    }
    return false;
}
#endif
} // namespace

s32 CheckPictureBookVacancy::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    if (!mgr_addr)
        return 0;

    u32 flag_addr = 0x101926b4u;
    botw::GuestLocal<sead::SafeString> cat_key(sead::SafeString::fromGuestAddr(0x101926e8u));
    if (safeStringEquals(mCategory, *cat_key)) {
        flag_addr = 0x101926f4u;
    } else {
        *cat_key = sead::SafeString::fromGuestAddr(0x1019269cu);
        if (safeStringEquals(mCategory, *cat_key)) {
            flag_addr = 0x101926c4u;
        } else {
            *cat_key = sead::SafeString::fromGuestAddr(0x101926a4u);
            if (safeStringEquals(mCategory, *cat_key)) {
                flag_addr = 0x101926d4u;
            } else {
                *cat_key = sead::SafeString::fromGuestAddr(0x10192708u);
                if (safeStringEquals(mCategory, *cat_key)) {
                    flag_addr = 0x10192714u;
                } else {
                    *cat_key = sead::SafeString::fromGuestAddr(0x101926acu);
                    if (safeStringEquals(mCategory, *cat_key))
                        flag_addr = 0x10192728u;
                }
            }
        }
    }

    botw::GuestLocal<sead::SafeString> flag(sead::SafeString::fromGuestAddr(flag_addr));
    const u32 id = botw::abi::call<u32>(0x03075fd0u, flag.ptr());
    const s32 vacancy = botw::abi::call<s32>(0x0307650cu, id);
    return vacancy >= static_cast<s32>(*mVacancyNum) ? 1 : 0;
#else
    return 0;
#endif
}

void CheckPictureBookVacancy::loadParams() {
    getDynamicParam(&mVacancyNum, "VacancyNum");
    getDynamicParam(&mCategory, "Category");
}

void CheckPictureBookVacancy::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "VacancyNum");
    loadString(arg.param_accessor, "Category");
}

BOTW_EXPORT(0x02a6ab00, &CheckPictureBookVacancy::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a6aec8, void (CheckPictureBookVacancy::*)(const evfl::QueryArg&),
                     &CheckPictureBookVacancy::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6af50, void (CheckPictureBookVacancy::*)(),
                     &CheckPictureBookVacancy::loadParams);

} // namespace uking::query
