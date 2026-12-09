// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorCloneRoot.h"

namespace uking::ai {

void PriestBossActorCloneRoot::loadParams_() {
    botw::abi::call<void>(0x0280b620u, this); // base::loadParams_
    getStaticParam(&mDisappearXLinkEventKey_s, "DisappearXLinkEventKey");
}

BOTW_EXPORT(0x027ff0b8, &PriestBossActorCloneRoot::loadParams_);

} // namespace uking::ai
