// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKokkoRoot.h"

namespace uking::ai {

void KokkoRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mStartSpecialAttackCount_s, "StartSpecialAttackCount");
    getStaticParam(&mAvoidCountActorName_s, "AvoidCountActorName");
}

BOTW_EXPORT(0x026e797c, &KokkoRoot::loadParams_);

} // namespace uking::ai
