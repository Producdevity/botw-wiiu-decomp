// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsSoldOut.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringRaw {
    gptr<const u8> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct ActorSub39cView {
    BOTW_PAD(0x00, 0xb0);
    be<u32> mValB0;
};
BOTW_CHECK_OFFSET(ActorSub39cView, mValB0, 0xb0);

struct ShopNpcActorView {
    BOTW_PAD(0x00, 0x04);
    be<u32> mField04;
    BOTW_PAD(0x08, 0xe0);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x2b0);
    gptr<ActorSub39cView> mSub39c;
    BOTW_PAD(0x3a0, 0x75c);
    be<u32> mShopData;
};
BOTW_CHECK_OFFSET(ShopNpcActorView, mField04, 0x04);
BOTW_CHECK_OFFSET(ShopNpcActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ShopNpcActorView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(ShopNpcActorView, mShopData, 0xafc);
#endif
} // namespace

s32 IsSoldOut::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<SafeStringRaw> def_str;
    def_str->mStringTop = gptr<const u8>::from_raw(0x1019fa04u);
    def_str->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);

    auto* table = reinterpret_cast<SafeStringRaw*>(&mTableName);
    const u32 term_t1 = static_cast<u32>(table->mVtable[7]);
    botw::abi::call<void>(term_t1, table);
    const u32 term_t2 = static_cast<u32>(table->mVtable[7]);
    botw::abi::call<void>(term_t2, table);

    const u32 term_d = static_cast<u32>(def_str->mVtable[7]);
    const auto lhs_ptr = table->mStringTop;
    botw::abi::call<void>(term_d, def_str.ptr());

    bool use_default = true;
    if (lhs_ptr.raw() != def_str->mStringTop.raw()) {
        const u8* lhs = static_cast<const u8*>(table->mStringTop);
        const u8* rhs = static_cast<const u8*>(def_str->mStringTop);
        const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
        bool equal = false;
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = lhs[i];
            const u8 c2 = rhs[i];
            if (c1 != c2)
                break;
            if (c1 == nul) {
                equal = true;
                break;
            }
        }
        if (!equal && lhs[0] != nul)
            use_default = false;
    }

    if (use_default)
        return botw::abi::call<s32>(0x03075c38u) != 0 ? 1 : 0;

    auto* actor = reinterpret_cast<ShopNpcActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1019f808u;
    }
    if (!actor)
        return 0;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return 0;
    auto* shop = &actor->mShopData;
    const u32 val_b0 = static_cast<u32>(actor->mSub39c->mValB0);
    if (botw::abi::call<s32>(0x02e4ae9cu, shop, val_b0, &actor->mField04, &mTableName, 0u) == 0)
        return 0;
    return botw::abi::call<s32>(0x02e4cd0cu, shop) != 0 ? 1 : 0;
#else
    return 0;
#endif
}

void IsSoldOut::loadParams() { getDynamicParam(&mTableName, "TableName"); }

void IsSoldOut::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "TableName");
}

BOTW_EXPORT(0x02aa1bb4, &IsSoldOut::doQuery);
BOTW_EXPORT_OVERLOAD(0x02aa1d78, void (IsSoldOut::*)(const evfl::QueryArg&),
                     &IsSoldOut::loadParams);
BOTW_EXPORT_OVERLOAD(0x02aa1dbc, void (IsSoldOut::*)(), &IsSoldOut::loadParams);

} // namespace uking::query
