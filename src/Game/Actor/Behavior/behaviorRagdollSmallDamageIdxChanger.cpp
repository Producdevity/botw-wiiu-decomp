// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorRagdollSmallDamageIdxChanger.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ASListActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mASList;
};
BOTW_CHECK_OFFSET(ASListActorView, mASList, 0x394);

struct ASPredicate {
    be<u32> mFlags;
    be<u32> mFn;
};
BOTW_CHECK_SIZE(ASPredicate, 0x08);
#endif
} // namespace

void RagdollSmallDamageIdxChanger::calc() {
#if BOTW_GUEST_LAYOUT
    if (*mEnableCheckParam == 0)
        return;
    const auto* actor = reinterpret_cast<const ASListActorView*>(static_cast<void*>(mActor));
    botw::GuestLocal<ASPredicate> pred{};
    pred->mFlags = 0x0000ffffu;
    pred->mFn = 0x03716640u;
    const s32 hit =
        botw::abi::call<s32>(0x0370f324u, actor->mASList.raw(), 5u, 0u, 0u, 0u, pred.ptr(), 1u);
    if (hit != 0)
        botw::abi::call<void>(0x029d0028u, this);
    else
        botw::abi::call<void>(0x029cff60u, this);
#endif
}

void RagdollSmallDamageIdxChanger::enter() {
#if BOTW_GUEST_LAYOUT
    mApplied = 0;
    botw::abi::tail_call<void>(0x029cff60u, this);
#endif
}

BOTW_EXPORT(0x029d001c, &RagdollSmallDamageIdxChanger::enter);

BOTW_EXPORT(0x029d00dc, &RagdollSmallDamageIdxChanger::calc);

} // namespace uking::behavior
