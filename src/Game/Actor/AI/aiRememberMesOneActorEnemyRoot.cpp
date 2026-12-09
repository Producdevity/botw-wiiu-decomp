// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRememberMesOneActorEnemyRoot.h"

namespace uking::ai {

void RememberMesOneActorEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mRememberKey_s, "RememberKey");
}

BOTW_EXPORT(0x028711b0, &RememberMesOneActorEnemyRoot::loadParams_);

} // namespace uking::ai
