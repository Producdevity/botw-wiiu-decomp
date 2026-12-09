// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardReady.h"

namespace uking::action {

void PlayerWakeBoardReady::loadParams_() {
    getDynamicParam(&mCreateSelf_d, "CreateSelf");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

BOTW_EXPORT(0x02cf57d8, &PlayerWakeBoardReady::loadParams_);

} // namespace uking::action
