// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::evt {

struct DemoInfoData {
    BOTW_PAD(0x000, 0x4e0);
    sead::SafeString mSkipType;
};
BOTW_CHECK_OFFSET(DemoInfoData, mSkipType, 0x4e0);

class DemoInfo {
  public:
    bool isForbidSkip() const;

    gptr<DemoInfoData> mData;
};
BOTW_CHECK_OFFSET(DemoInfo, mData, 0x00);

bool DemoInfo::isForbidSkip() const {
#if BOTW_GUEST_LAYOUT
    const DemoInfoData* data = mData.get();
    if (!data)
        return false;

    const sead::SafeString& skip_type = data->mSkipType;
    botw::GuestLocal<sead::SafeString> forbid(sead::SafeString::fromGuestAddr(0x1028f448u));

    skip_type.callAssureTermination();
    skip_type.callAssureTermination();
    const u32 forbid_assure_fn =
        static_cast<u32>(*botw::guest_to_host<const be<u32>>(forbid->mVtable.raw() + 0x1cu));
    botw::abi::call<void>(forbid_assure_fn, forbid.ptr());

    const char* a = skip_type.mStringTop.get();
    const char* b = forbid->mStringTop.get();
    if (a == b)
        return true;

    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
#else
    return false;
#endif
}

BOTW_EXPORT(0x031b8050, &DemoInfo::isForbidSkip);

} // namespace ksys::evt
