// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleAzitoRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinMiddleAzitoRoot::loadParams_() {
    botw::abi::call<void>(0x02673084u, this); // base::loadParams_
    getStaticParam(&mEntryPoint_s, "EntryPoint");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mLikeItem_s, "LikeItem");
}

BOTW_EXPORT(0x024fb9e0, &AssassinMiddleAzitoRoot::loadParams_);

BOTW_EXPORT(0x024fdc94, &aiHandlePendingChildChange);

} // namespace uking::ai
