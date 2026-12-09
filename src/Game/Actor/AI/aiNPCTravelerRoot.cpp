// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravelerRoot.h"

namespace uking::ai {

void NPCTravelerRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getStaticParam(&mIsRiderChangableAction_s, "IsRiderChangableAction");
}

BOTW_EXPORT(0x027d0ffc, &NPCTravelerRoot::loadParams_);

} // namespace uking::ai
