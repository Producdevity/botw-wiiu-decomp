// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetXLinkProperty.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorXLinkView {
    BOTW_PAD(0x00, 0x398);
    gptr<void> mXLink;
};
BOTW_CHECK_OFFSET(ActorXLinkView, mXLink, 0x398);
#endif
} // namespace

void SetXLinkProperty::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorXLinkView*>(static_cast<const void*>(mActor));
    void* xlink = static_cast<void*>(actor->mXLink);
    if (!xlink)
        return;
    if (static_cast<s32>(*mPropertyType) != 0)
        return;
    botw::abi::tail_call<void>(0x038288fcu, xlink, 27u, 0u, static_cast<f32>(*mEnterValue));
#endif
}

void SetXLinkProperty::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorXLinkView*>(static_cast<const void*>(mActor));
    void* xlink = static_cast<void*>(actor->mXLink);
    if (!xlink)
        return;
    if (static_cast<s32>(*mPropertyType) != 0)
        return;
    botw::abi::tail_call<void>(0x038288fcu, xlink, 27u, 0u, static_cast<f32>(*mLeaveValue));
#endif
}

BOTW_EXPORT(0x029da51c, &SetXLinkProperty::enter);
BOTW_EXPORT(0x029da558, &SetXLinkProperty::leave);

} // namespace uking::behavior
