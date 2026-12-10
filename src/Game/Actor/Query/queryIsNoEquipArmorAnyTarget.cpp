// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsNoEquipArmorAnyTarget.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorLinkConstDataAccess {
    u8 mUnknown0;
    BOTW_PAD(0x01, 3);
    gptr<void> mProc;
    u8 mUnknown8;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkConstDataAccess, 0x0c);
#endif
} // namespace

s32 IsNoEquipArmorAnyTarget::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ActorLinkConstDataAccess> acc;
    acc->mUnknown0 = 0;
    acc->mUnknown8 = 0;
    acc->mProc = nullptr;
    botw::abi::call<void>(0x02d41c94u, acc.ptr());
    const s32 ret = botw::abi::call<s32>(0x02d3aab8u, acc.ptr());
    botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
    return ret;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a9b1a0, &IsNoEquipArmorAnyTarget::doQuery);

} // namespace uking::query
