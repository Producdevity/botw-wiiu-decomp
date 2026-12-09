// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatTalk.h"

namespace uking::action {

void EnemyFortressChatTalk::loadParams_() {
    getStaticParam(&mTryNum_s, "TryNum");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mTimeOut_s, "TimeOut");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

BOTW_EXPORT(0x02186940, &EnemyFortressChatTalk::loadParams_);

} // namespace uking::action
