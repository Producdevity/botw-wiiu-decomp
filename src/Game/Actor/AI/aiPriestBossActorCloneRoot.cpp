// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorCloneRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossActorCloneRoot::loadParams_() {
    botw::abi::call<void>(0x0280b620u, this); // base::loadParams_
    getStaticParam(&mDisappearXLinkEventKey_s, "DisappearXLinkEventKey");
}

bool PriestBossActorCloneRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0280b220u, this, heap);
}

void PriestBossActorCloneRoot::leave_() { botw::abi::call<void>(0x0280b61cu, this); }

BOTW_EXPORT(0x027ff0b8, &PriestBossActorCloneRoot::loadParams_);

BOTW_EXPORT(0x027fee88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0280ad8cu>);
BOTW_EXPORT(0x027ff040, &PriestBossActorCloneRoot::init_);
BOTW_EXPORT(0x027ff0b4, &PriestBossActorCloneRoot::leave_);
BOTW_EXPORT(0x027ff378, &aiHandlePendingChildChange);

} // namespace uking::ai
