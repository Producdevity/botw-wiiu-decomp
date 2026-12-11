// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBossBgm.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct BossBgmArg {
    be<u32> mFirst;
    be<u32> mSecond;
};
BOTW_CHECK_SIZE(BossBgmArg, 0x08);
#endif
} // namespace

void BossBgm::enter() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x1046378cu);
    const u32 id = botw::abi::call<u32>(0x029b1e18u, this);
    botw::GuestLocal<BossBgmArg> arg{};
    arg->mFirst = id;
    arg->mSecond = id;
    botw::abi::call<void>(0x02a06ee0u, botw::guest_to_host<void>(mgr + 0x338u),
                          static_cast<void*>(mActor), arg.ptr());
#endif
}

void BossBgm::leave() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x1046378cu);
    botw::abi::tail_call<void>(0x02a0718cu, botw::guest_to_host<void>(mgr + 0x338u),
                               static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029b1e7c, &BossBgm::enter);
BOTW_EXPORT(0x029b1ec8, &BossBgm::leave);

} // namespace uking::behavior
