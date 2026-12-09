// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressSimpleAction.h"

namespace uking::action {

void EnemyFortressSimpleAction::loadParams_() {
    botw::abi::call<void>(0x02225540u, this); // base::loadParams_
    getStaticParam(&mNoRequestTime_s, "NoRequestTime");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

BOTW_EXPORT(0x02188458, &EnemyFortressSimpleAction::loadParams_);

} // namespace uking::action
