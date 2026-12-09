// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemHide.h"

namespace uking::action {

void SystemHide::loadParams_() {
    getStaticParam(&mIsOnAttention_s, "IsOnAttention");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0241a21c, &SystemHide::loadParams_);

} // namespace uking::action
