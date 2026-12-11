// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEquipment.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct EquipOwnerView {
    gptr<const be<u32>> mVtable;
};

struct PlayerMgrEquipView {
    BOTW_PAD(0x00, 0x90);
    gptr<EquipOwnerView> mEquipOwner;
};
BOTW_CHECK_OFFSET(PlayerMgrEquipView, mEquipOwner, 0x90);

struct SafeStringRaw {
    gptr<const char> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct FixedString64Local {
    gptr<char> mStringTop;
    gptr<const be<u32>> mVtable;
    be<s32> mBufferSize;
    char mBuffer[64];

    void init() {
        mStringTop = gptr<char>::from_raw(botw::host_to_guest(mBuffer));
        mVtable = gptr<const be<u32>>::from_raw(0x10263950u);
        mBufferSize = 64;
        botw::abi::call<void>(0x030b0fbcu, this);
        *mStringTop = '\0';
        mVtable = gptr<const be<u32>>::from_raw(0x1018e444u);
    }
};
BOTW_CHECK_SIZE(FixedString64Local, 0x4c);

bool safeStringEquals(FixedString64Local* lhs_str, SafeStringRaw* rhs_str) {
    const u32 a1 = static_cast<u32>(lhs_str->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(a1, lhs_str);
    const u32 a2 = static_cast<u32>(lhs_str->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(a2, lhs_str);
    const u32 a3 = static_cast<u32>(rhs_str->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(a3, rhs_str);

    const char* lhs = static_cast<const char*>(lhs_str->mStringTop);
    const char* rhs = static_cast<const char*>(rhs_str->mStringTop);
    if (lhs == rhs)
        return true;
    for (u32 i = 0; i <= 0x80000u; ++i) {
        if (lhs[i] != rhs[i])
            return false;
        if (lhs[i] == '\0')
            return true;
    }
    return false;
}
#endif
} // namespace

s32 CheckEquipment::doQuery() {
#if BOTW_GUEST_LAYOUT
    const auto* mgr = static_cast<const PlayerMgrEquipView*>(
        *botw::guest_to_host<gptr<const PlayerMgrEquipView>>(0x1046cd00u));
    if (!mgr)
        return 0;
    auto* owner = static_cast<EquipOwnerView*>(mgr->mEquipOwner);
    if (!owner)
        return 0;

    botw::GuestLocal<FixedString64Local> equip_name;
    equip_name->init();
    auto* target = reinterpret_cast<SafeStringRaw*>(&mEquipItemName);

    static constexpr u32 kSlots[3] = {0x34u, 0x3cu, 0x44u};
    for (u32 slot : kSlots) {
        *equip_name->mStringTop = '\0';
        const u32 get_fn = static_cast<u32>(owner->mVtable[slot / 4u]);
        botw::abi::call<void>(get_fn, owner, equip_name.ptr());
        if (safeStringEquals(equip_name.ptr(), target))
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

void CheckEquipment::loadParams() { getDynamicParam(&mEquipItemName, "EquipItemName"); }

void CheckEquipment::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "EquipItemName");
}

BOTW_EXPORT(0x02a593f0, &CheckEquipment::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a59670, void (CheckEquipment::*)(const evfl::QueryArg&),
                     &CheckEquipment::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a596b4, void (CheckEquipment::*)(), &CheckEquipment::loadParams);

} // namespace uking::query
