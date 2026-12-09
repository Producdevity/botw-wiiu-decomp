// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBeetleSubject.h"

namespace uking::action {

void PlayerBeetleSubject::loadParams_() { getStaticParam(&mAimRange_s, "AimRange"); }

BOTW_EXPORT(0x02c64c40, &PlayerBeetleSubject::loadParams_);

} // namespace uking::action
