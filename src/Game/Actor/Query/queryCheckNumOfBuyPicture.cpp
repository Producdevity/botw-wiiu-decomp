// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckNumOfBuyPicture.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringView {
    be<u32> mStringTop;
    be<u32> mVtable;
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct PictureAlbumView {
    BOTW_PAD(0x00, 0x1cc);
    be<s32> mBought[15];
    be<s32> mTotal[15];
};
BOTW_CHECK_OFFSET(PictureAlbumView, mBought, 0x1cc);
BOTW_CHECK_OFFSET(PictureAlbumView, mTotal, 0x208);

struct GameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<PictureAlbumView>> mAlbumPtr;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mAlbumPtr, 0x710);
#endif
} // namespace

s32 CheckNumOfBuyPicture::doQuery() {
#if BOTW_GUEST_LAYOUT
    const s32 req_count = botw::abi::call<s32>(0x02e1ab6cu, 0);
    botw::GuestLocal<be<u32>> key_ptr;
    botw::abi::call<void>(0x02e1aafcu, key_ptr.ptr(), 0);
    s32 available = 0;
    auto mgr = *botw::guest_to_host<const gptr<GameDataMgrView>>(0x1046d5b0u);
    if (mgr != nullptr) {
        botw::GuestLocal<SafeStringView> str;
        str->mStringTop = *key_ptr;
        str->mVtable = 0x10263910u;
        const u32 idx = botw::abi::call<u32>(0x03075fd0u, str.ptr());
        auto* album = static_cast<PictureAlbumView*>(*mgr->mAlbumPtr);
        const u32 clamped = idx < 15u ? idx : 0u;
        const s32 total = static_cast<s32>(album->mTotal[clamped]);
        const s32 bought = static_cast<s32>(album->mBought[clamped]);
        const s32 extra = botw::abi::call<s32>(0x03076348u, idx);
        available = (total - bought) - extra;
    }
    return req_count <= available ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a695c8, &CheckNumOfBuyPicture::doQuery);

} // namespace uking::query
