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

struct FixedSafeString64Raw {
    gptr<char> mStringTop;
    gptr<const be<u32>> mVtable;
    be<s32> mBufferSize;
    char mBuffer[64];
};
BOTW_CHECK_SIZE(FixedSafeString64Raw, 0x4c);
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

void PauseMenuDataMgr::initInventoryForOpenWorldDemo() {
#if BOTW_GUEST_LAYOUT
    if (*botw::guest_to_host<u8>(0x10463e6au) == 0u)
        return;

    botw::abi::call<void>(0x02eae5c0u, this);

    void* info = static_cast<void*>(*botw::guest_to_host<gptr<void>>(0x1046ca84u));

    botw::GuestLocal<FixedSafeString64Raw> unused;
    unused->mStringTop = gptr<char>::from_raw(botw::host_to_guest(unused->mBuffer));
    unused->mVtable = gptr<const be<u32>>::from_raw(0x10263950u);
    unused->mBufferSize = 64;
    botw::abi::call<void>(0x030b0fbcu, unused.ptr());
    unused->mVtable = gptr<const be<u32>>::from_raw(0x1021b4f4u);

    botw::GuestLocal<SafeStringRaw> empty_src;
    empty_src->mStringTop = gptr<const char>::from_raw(0x1021b7e0u);
    empty_src->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);
    const u32 assure_fn = static_cast<u32>(empty_src->mVtable[7]);
    botw::abi::call<void>(assure_fn, empty_src.ptr());
    if (static_cast<const char*>(unused->mStringTop) !=
        static_cast<const char*>(empty_src->mStringTop)) {
        botw::abi::call<void>(assure_fn, empty_src.ptr());
        const char* src_cstr = static_cast<const char*>(empty_src->mStringTop);
        s32 len = 0;
        while (len <= 0x80000 && src_cstr[len] != '\0')
            ++len;
        if (len > 0x80000)
            len = 0;
        const s32 cap = static_cast<s32>(unused->mBufferSize);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(0x04004fd0u, static_cast<char*>(unused->mStringTop), src_cstr,
                              static_cast<u32>(len), 0u);
        unused->mBuffer[len] = '\0';
    }
    unused->mVtable = gptr<const be<u32>>::from_raw(0x1021b524u);

    const auto add_weapon = [&](const char* item_name) {
        const char* resolved =
            botw::abi::call<const char*>(0x02ec0228u, this, botw::guest_rodata_cstr(item_name));
        const s32 life = info ? botw::abi::call<s32>(0x0310d4b4u, info, resolved) : 30;
        botw::GuestLocal<SafeStringRaw> name_str;
        name_str->mStringTop = gptr<const char>::from_raw(botw::host_to_guest(resolved));
        name_str->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);
        botw::abi::call<void>(0x02ebfcf4u, this, name_str.ptr(), life, 0);
        botw::abi::call<void>(0x02eb5d38u, this);
    };

    add_weapon("Weapon_Sword_001");
    add_weapon("Weapon_Shield_001");
    add_weapon("Weapon_Bow_001");

    const auto add_armor = [&](const char* item_name) {
        botw::GuestLocal<be<u32>> flag{0u};
        const char* resolved = botw::abi::call<const char*>(
            0x02ec0230u, this, botw::guest_rodata_cstr(item_name), flag.ptr(), unused.ptr());
        botw::GuestLocal<SafeStringRaw> name_str;
        name_str->mStringTop = gptr<const char>::from_raw(botw::host_to_guest(resolved));
        name_str->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);
        botw::abi::call<void>(0x02ebfcf4u, this, name_str.ptr(), 0, 0);
        botw::abi::call<void>(0x02eb5d38u, this);
    };

    add_armor("Armor_001_Head");
    add_armor("Armor_116_Upper");
    add_armor("Armor_001_Lower");

    for (s32 i = 0; i < 10; ++i) {
        botw::GuestLocal<SafeStringRaw> arrow_str;
        arrow_str->mStringTop = gptr<const char>::from_raw(
            botw::host_to_guest(botw::guest_rodata_cstr("Obj_ArrowBundle_A_01")));
        arrow_str->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);
        botw::abi::call<void>(0x02ebfcf4u, this, arrow_str.ptr(), 1, 0);
        botw::abi::call<void>(0x02eb5d38u, this);
    }

    if (botw::abi::call<void*>(0x037d36acu) == nullptr) {
        struct DebugItem {
            const char* name;
            s32 count;
        };
        static constexpr DebugItem kDebugItems[] = {
            {"Obj_BombArrow_A_01", 100},  {"Obj_AncientArrow_A_01", 100},
            {"Obj_FireArrow_A_01", 100},  {"Obj_ElectricArrow_A_01", 100},
            {"Obj_IceArrow_A_01", 100},   {"PlayerStole2", 1},
            {"Obj_DRStone_Get", 1},       {"GameRomHorseSaddle_01", 1},
            {"GameRomHorseSaddle_02", 1}, {"GameRomHorseSaddle_03", 1},
            {"GameRomHorseSaddle_04", 1}, {"GameRomHorseSaddle_05", 1},
            {"GameRomHorseReins_01", 1},  {"GameRomHorseReins_02", 1},
            {"GameRomHorseReins_03", 1},  {"GameRomHorseReins_04", 1},
            {"GameRomHorseReins_05", 1},  {"Weapon_Lsword_056", 1},
            {"Weapon_Spear_001", 1},      {"Weapon_Lsword_032", 1},
            {"Weapon_Shield_002", 1},     {"Weapon_Bow_002", 1},
            {"Weapon_Bow_027", 1},        {"Weapon_Sword_070", 1},
            {"Weapon_Sword_043", 1},      {"Weapon_Sword_006", 1},
        };
        for (const auto& item : kDebugItems) {
            botw::GuestLocal<SafeStringRaw> name_str;
            name_str->mStringTop =
                gptr<const char>::from_raw(botw::host_to_guest(botw::guest_rodata_cstr(item.name)));
            name_str->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);
            botw::abi::call<void>(0x02b7a2ccu, name_str.ptr(), item.count);
        }
    }

    botw::abi::call<void>(0x02ec00a4u, this);
#endif
}

BOTW_EXPORT(0x02ebb970, &PauseMenuDataMgr::getFromShop);
BOTW_EXPORT(0x02ec0238, &PauseMenuDataMgr::initInventoryForOpenWorldDemo);

} // namespace uking::ui
