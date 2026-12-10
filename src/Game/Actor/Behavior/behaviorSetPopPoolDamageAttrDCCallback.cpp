// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetPopPoolDamageAttrDCCallback.h"

namespace uking::behavior {

void SetPopPoolDamageAttrDCCallback::enter() {
#if BOTW_GUEST_LAYOUT
    mResolvedAttrA = botw::abi::call<u32>(0x029d8b80u, this, static_cast<u32>(*mAttrParamA));
    mResolvedAttrB = botw::abi::call<u32>(0x029d8b80u, this, static_cast<u32>(*mAttrParamB));
    botw::abi::call<void>(0x029d4ca0u, this);
#endif
}

BOTW_EXPORT(0x029d8b9c, &SetPopPoolDamageAttrDCCallback::enter);

} // namespace uking::behavior
