// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsOnInstEventFlag.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorFlagsView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ActorFlagsView, mFlags, 0x364);
#endif
} // namespace

s32 IsOnInstEventFlag::doQuery() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorFlagsView*>(static_cast<const void*>(mActor));
    return static_cast<s32>((static_cast<u32>(actor->mFlags) >> 3) & 1u);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a9cde0, &IsOnInstEventFlag::doQuery);

} // namespace uking::query
