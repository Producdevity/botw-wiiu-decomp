// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsSuccessEndLastDemoAction.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorAiView {
    BOTW_PAD(0x00, 0x390);
    gptr<void> mAi;
};
BOTW_CHECK_OFFSET(ActorAiView, mAi, 0x390);

struct ActionVtableView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(ActionVtableView, mVtable, 0x0c);
#endif
} // namespace

s32 IsSuccessEndLastDemoAction::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorAiView*>(static_cast<void*>(mActor));
    if (!actor)
        return 0;
    void* ai = static_cast<void*>(actor->mAi);
    if (!ai)
        return 0;
    auto* action = botw::abi::call<ActionVtableView*>(0x030eaf24u, ai);
    if (!action)
        return 0;
    const u32 fn = *botw::guest_to_host<be<u32>>(action->mVtable.raw() + 0x2cu);
    return botw::abi::call<s32>(fn, action) != 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa28ac, &IsSuccessEndLastDemoAction::doQuery);

} // namespace uking::query
