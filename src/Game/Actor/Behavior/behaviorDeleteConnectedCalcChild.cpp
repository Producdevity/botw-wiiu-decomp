// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDeleteConnectedCalcChild.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ChildActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ChildActorView, mVtable, 0xe8);
#endif
} // namespace

void DeleteConnectedCalcChild::enter() {
#if BOTW_GUEST_LAYOUT
    auto* child = botw::abi::call<ChildActorView*>(0x0378af4cu, static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10485cd8u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10485cdcu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017a804u;
    }
    if (!child)
        return;
    const u32 check_fn = static_cast<u32>(child->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, child, rtti) != 0) {
        botw::abi::call<void>(0x0378b19cu, static_cast<void*>(mActor), 0u);
        botw::abi::call<void>(0x03797a04u, child, 1u, 0u, 0u);
    }
#endif
}

BOTW_EXPORT(0x029b5a5c, &DeleteConnectedCalcChild::enter);

} // namespace uking::behavior
