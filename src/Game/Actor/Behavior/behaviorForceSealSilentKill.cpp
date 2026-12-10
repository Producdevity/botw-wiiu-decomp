// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorForceSealSilentKill.h"

namespace uking::behavior {

void ForceSealSilentKill::enter() { *mSealCount = static_cast<s32>(*mSealCount) + 1; }

void ForceSealSilentKill::leave() { *mSealCount = static_cast<s32>(*mSealCount) - 1; }

BOTW_EXPORT(0x029bc184, &ForceSealSilentKill::enter);
BOTW_EXPORT(0x029bc19c, &ForceSealSilentKill::leave);

} // namespace uking::behavior
