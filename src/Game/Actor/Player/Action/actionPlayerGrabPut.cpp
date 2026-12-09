// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabPut.h"

namespace uking::action {

void PlayerGrabPut::loadParams_() { getStaticParam(&mPutStartFrmae_s, "PutStartFrmae"); }

BOTW_EXPORT(0x02c9050c, &PlayerGrabPut::loadParams_);

} // namespace uking::action
