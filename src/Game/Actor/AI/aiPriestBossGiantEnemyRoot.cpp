// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossGiantEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossGiantEnemyRoot::leave_() {
    botw::abi::call<void>(0x02800648u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));
    auto* dmg1 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    virtualCall<void>(dmg1, 0x1cu, 11u, mField1ec);
    auto* dmg2 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    virtualCall<void>(dmg2, 0x1cu, 11u, mField238);
}

void PriestBossGiantEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x0280068cu, this); // uking::ai::PriestBossActorEnemyRoot::loadParams_
    getStaticParam(&mInvalidateIronBallDamageFrame_s, "InvalidateIronBallDamageFrame");
    getAITreeVariable(&mPriestBossDownSideASPlaying_a, "PriestBossDownSideASPlaying");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x0281f404, &PriestBossGiantEnemyRoot::leave_);
BOTW_EXPORT(0x0281f488, &PriestBossGiantEnemyRoot::loadParams_);

BOTW_EXPORT(0x02820890, &aiHandlePendingChildChange);

} // namespace uking::ai
