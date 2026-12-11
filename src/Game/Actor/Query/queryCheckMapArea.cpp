// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckMapArea.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringRaw {
    gptr<const u8> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct MapAreaMgrView {
    BOTW_PAD(0x00, 0x114);
    be<u32> mField114;
};
BOTW_CHECK_OFFSET(MapAreaMgrView, mField114, 0x114);

struct ActorPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(ActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorPosView, mPosZ, 0x224);
#endif
} // namespace

s32 CheckMapArea::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<MapAreaMgrView>>(0x1046d6acu);
    if (!mgr)
        return 0;
    botw::GuestLocal<gptr<const u8>> area_cstr;
    *area_cstr = gptr<const u8>::from_raw(0x10263a00u);
    const auto* actor = reinterpret_cast<const ActorPosView*>(static_cast<const void*>(mActor));
    const f32 pos_x = static_cast<f32>(actor->mPosX);
    (void)static_cast<f32>(actor->mPosY);
    const f32 pos_z = static_cast<f32>(actor->mPosZ);
    const s32 area_id = botw::abi::call<s32>(0x032af85cu, static_cast<MapAreaMgrView*>(mgr),
                                             &mgr->mField114, pos_x, pos_z);
    botw::abi::call<void>(0x032aefa4u, static_cast<MapAreaMgrView*>(mgr), area_id, area_cstr.ptr());

    botw::GuestLocal<SafeStringRaw> area_str;
    area_str->mStringTop = *area_cstr;
    area_str->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);

    auto* target = reinterpret_cast<SafeStringRaw*>(&mMapAreaName);
    const u32 term_t1 = static_cast<u32>(target->mVtable[7]);
    botw::abi::call<void>(term_t1, target);
    const u32 term_t2 = static_cast<u32>(target->mVtable[7]);
    botw::abi::call<void>(term_t2, target);

    const u32 term_a = static_cast<u32>(area_str->mVtable[7]);
    const auto lhs_ptr = target->mStringTop;
    botw::abi::call<void>(term_a, area_str.ptr());

    if (lhs_ptr.raw() == area_str->mStringTop.raw())
        return 1;
    const u8* lhs = static_cast<const u8*>(target->mStringTop);
    const u8* rhs = static_cast<const u8*>(area_str->mStringTop);
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = lhs[i];
        const u8 c2 = rhs[i];
        if (c1 != c2)
            return 0;
        if (c1 == nul)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

void CheckMapArea::loadParams() { getDynamicParam(&mMapAreaName, "MapAreaName"); }

void CheckMapArea::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "MapAreaName");
}

BOTW_EXPORT(0x02a670a8, &CheckMapArea::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a6721c, void (CheckMapArea::*)(const evfl::QueryArg&),
                     &CheckMapArea::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a67260, void (CheckMapArea::*)(), &CheckMapArea::loadParams);

} // namespace uking::query
