// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSealNoPlayerNotice.h"

namespace uking::behavior {

void SealNoPlayerNotice::enter() { *mSealCount = static_cast<s32>(*mSealCount) + 1; }

void SealNoPlayerNotice::leave() { *mSealCount = static_cast<s32>(*mSealCount) - 1; }

BOTW_EXPORT(0x029d29ac, &SealNoPlayerNotice::enter);
BOTW_EXPORT(0x029d29c4, &SealNoPlayerNotice::leave);

} // namespace uking::behavior
