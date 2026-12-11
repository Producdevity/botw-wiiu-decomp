// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasSetItem.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrView {
    BOTW_PAD(0x00, 0x700);
    gptr<gptr<void>> mFlagMgr;
    u8 mFlag704;
    BOTW_PAD(0x705, 0x07);
    gptr<gptr<void>> mTypeMgr;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgr, 0x700);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlag704, 0x704);
BOTW_CHECK_OFFSET(GameDataMgrView, mTypeMgr, 0x70c);
#endif
} // namespace

s32 HasSetItem::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<GameDataMgrView>>(0x1046d5b0u);
    if (!mgr)
        return 0;
    const s32 type =
        botw::abi::call<s32>(0x0320f57cu, static_cast<void*>(*mgr->mTypeMgr), &mItemName);
    if (type == 0) {
        botw::GuestLocal<u8> val;
        *val = 0u;
        if (botw::abi::call<s32>(0x0320fa14u, static_cast<void*>(*mgr->mFlagMgr), val.ptr(),
                                 &mItemName, static_cast<u32>(mgr->mFlag704), 1u) != 0) {
            return static_cast<s32>(*val);
        }
        return 0;
    }
    if (type == 1) {
        botw::GuestLocal<be<s32>> val;
        *val = 0;
        if (botw::abi::call<s32>(0x0320fadcu, static_cast<void*>(*mgr->mFlagMgr), val.ptr(),
                                 &mItemName, static_cast<u32>(mgr->mFlag704), 1u) != 0) {
            return static_cast<s32>(*val) >= static_cast<s32>(*mCount) ? 1 : 0;
        }
    }
    return 0;
#else
    return 0;
#endif
}

void HasSetItem::loadParams() {
    getDynamicParam(&mCount, "Count");
    getDynamicParam(&mItemName, "ItemName");
}

void HasSetItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
    loadString(arg.param_accessor, "ItemName");
}

BOTW_EXPORT(0x02a90258, &HasSetItem::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a90348, void (HasSetItem::*)(const evfl::QueryArg&),
                     &HasSetItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a903d0, void (HasSetItem::*)(), &HasSetItem::loadParams);

} // namespace uking::query
