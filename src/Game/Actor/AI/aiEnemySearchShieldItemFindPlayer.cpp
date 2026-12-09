// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySearchShieldItemFindPlayer.h"

namespace uking::ai {

void EnemySearchShieldItemFindPlayer::loadParams_() {
    botw::abi::call<void>(0x026f977cu, this); // uking::ai::LandHumEnemyFindPlayer::loadParams_
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mSearchObjectDist_s, "SearchObjectDist");
    getStaticParam(&mItemChaseableSpd_s, "ItemChaseableSpd");
    getStaticParam(&mItemChasealeRot_s, "ItemChasealeRot");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
}

BOTW_EXPORT(0x025f1770, &EnemySearchShieldItemFindPlayer::loadParams_);

} // namespace uking::ai
