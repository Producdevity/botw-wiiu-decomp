// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleUniqueTalk.h"

namespace uking::action {

void SimpleUniqueTalk::loadParams_() { getDynamicParam(&mMstxtName_d, "MstxtName"); }

BOTW_EXPORT(0x023bb15c, &SimpleUniqueTalk::loadParams_);

} // namespace uking::action
