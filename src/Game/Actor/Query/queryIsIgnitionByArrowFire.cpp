// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsIgnitionByArrowFire.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtableView, mVtable, 0xe8);

struct ChemStatusView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ChemStatusView, mFlags, 0x08);
#endif
} // namespace

s32 IsIgnitionByArrowFire::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorVtableView*>(static_cast<void*>(mActor));
    const u32 fn = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x30cu);
    const auto* chem = botw::abi::call<const ChemStatusView*>(fn, actor);
    if (!chem)
        return 0;
    return ((static_cast<u32>(chem->mFlags) >> 22) & 1u) != 0u ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a995fc, &IsIgnitionByArrowFire::doQuery);

} // namespace uking::query
