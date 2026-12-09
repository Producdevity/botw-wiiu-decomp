// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySearchShieldItemFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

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

bool EnemySearchShieldItemFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void EnemySearchShieldItemFindPlayer::leave_() { botw::abi::call<void>(0x026f9748u, this); }

BOTW_EXPORT(0x025f1770, &EnemySearchShieldItemFindPlayer::loadParams_);

BOTW_EXPORT(0x025f047c, &EnemySearchShieldItemFindPlayer::init_);
BOTW_EXPORT(0x025f176c, &EnemySearchShieldItemFindPlayer::leave_);
BOTW_EXPORT(0x025f1d58, &aiHandlePendingChildChange);

} // namespace uking::ai
