// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/UI/uiPauseMenuDataMgr.h"

#include "botw/abi.h"

namespace uking::ui {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringRaw {
    gptr<const char> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct ByamlIterLocal {
    gptr<const void> mData;
    gptr<const void> mRootNode;
};
BOTW_CHECK_SIZE(ByamlIterLocal, 0x08);
#endif
} // namespace

bool PauseMenuDataMgr::getFromShop(const sead::SafeString& name, s32 value,
                                   const act::WeaponModifierInfo* modifier) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030bb668u, mCritSection);

    const s32 type = botw::abi::call<s32>(0x02eae914u, &name, 0);

    botw::GuestLocal<ByamlIterLocal> iter;
    botw::abi::call<void>(0x0396bd98u, iter.ptr());

    const auto* name_raw = reinterpret_cast<const SafeStringRaw*>(&name);
    const u32 assure_fn = static_cast<u32>(name_raw->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(assure_fn, &name);

    auto* info_mgr_slot = botw::guest_to_host<gptr<void>>(0x1046ca84u);
    botw::abi::call<void>(0x0310e564u, static_cast<void*>(*info_mgr_slot), iter.ptr(),
                          static_cast<const char*>(name_raw->mStringTop), 1u);

    const bool is_special = botw::abi::call<s32>(0x0396bf60u, iter.ptr()) != 0 &&
                            botw::abi::call<s32>(0x0310e678u, static_cast<void*>(*info_mgr_slot),
                                                 iter.ptr(), 0x9b44906fu) != 0;
    if (is_special) {
        botw::abi::call<void>(0x02eb3df0u, this, &name, type, mItemList, value, 0, modifier, 0);
    } else {
        const bool is_zero_val =
            botw::abi::call<s32>(0x0396bf60u, iter.ptr()) != 0 &&
            botw::abi::call<s32>(0x0310e678u, static_cast<void*>(*info_mgr_slot), iter.ptr(),
                                 0x216a3a63u) != 0;
        if (is_zero_val) {
            botw::abi::call<void>(0x02eb3df0u, this, &name, type, mItemList, 0, 0, modifier, 0);
        } else if (type < 4 && type != 2) {
            const u32 assure_fn2 = static_cast<u32>(name_raw->mVtable[0x1cu / 4u]);
            botw::abi::call<void>(assure_fn2, &name);
            s32 life =
                botw::abi::call<s32>(0x02b7688cu, static_cast<const char*>(name_raw->mStringTop));
            if (modifier != nullptr) {
                const s32 bonus = (static_cast<u32>(modifier->flags) & 2u) != 0u
                                      ? static_cast<s32>(modifier->value)
                                      : 0;
                life += bonus;
            }
            botw::abi::call<void>(0x02eb3df0u, this, &name, type, mItemList, life, 0, modifier, 0);
        } else {
            botw::abi::call<void>(0x02eb3df0u, this, &name, type, mItemList, 1, 0, modifier, 0);
        }
    }

    auto* record_mgr = static_cast<void*>(*botw::guest_to_host<gptr<void>>(0x1046fefcu));
    botw::GuestLocal<SafeStringRaw> key;
    key->mStringTop = gptr<const char>::from_raw(0x1021b7a0u);
    key->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);
    botw::abi::call<void>(0x034de3d0u, record_mgr, key.ptr(), &name);
    botw::abi::call<void>(0x02eb3764u, this, mItemList);
    botw::abi::call<void>(0x030bb69cu, mCritSection);
    return true;
#else
    (void)name;
    (void)value;
    (void)modifier;
    return false;
#endif
}

BOTW_EXPORT(0x02ebb970, &PauseMenuDataMgr::getFromShop);

} // namespace uking::ui
