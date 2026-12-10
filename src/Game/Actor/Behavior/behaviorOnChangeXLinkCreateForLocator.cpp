// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateForLocator.h"

namespace uking::behavior {

void OnChangeXLinkCreateForLocator::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029caa70u, this);
    getStaticParam(&mEmitSourceType, "EmitSourceType");
    getStaticParam(&mTargetLocaterName, "TargetLocaterName");
#endif
}

BOTW_EXPORT(0x029cbc88, &OnChangeXLinkCreateForLocator::loadParams);

} // namespace uking::behavior
