// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSealNoticePlayerSound.h"

namespace uking::behavior {

void SealNoticePlayerSound::enter() { *mSealCount = static_cast<s32>(*mSealCount) + 1; }

void SealNoticePlayerSound::leave() { *mSealCount = static_cast<s32>(*mSealCount) - 1; }

BOTW_EXPORT(0x029d2ac0, &SealNoticePlayerSound::enter);
BOTW_EXPORT(0x029d2ad8, &SealNoticePlayerSound::leave);

} // namespace uking::behavior
