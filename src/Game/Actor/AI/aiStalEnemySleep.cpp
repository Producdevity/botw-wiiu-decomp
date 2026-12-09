// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemySleep.h"

namespace uking::ai {

void StalEnemySleep::loadParams_() {
    botw::abi::call<void>(0x028e85b4u, this); // base::loadParams_
    getStaticParam(&mUseAwarenessWakeUp_s, "UseAwarenessWakeUp");
    getStaticParam(&mUseNoticeActiveWakeUp_s, "UseNoticeActiveWakeUp");
}

BOTW_EXPORT(0x028f64e0, &StalEnemySleep::loadParams_);

} // namespace uking::ai
