// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRodEnemyFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RodEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x026f977cu, this); // uking::ai::LandHumEnemyFindPlayer::loadParams_
    getStaticParam(&mMagicPer_s, "MagicPer");
    getStaticParam(&mMagicIntervalIntensity_s, "MagicIntervalIntensity");
    getStaticParam(&mMagicCheckInterval_s, "MagicCheckInterval");
    getStaticParam(&mRodWeaponIdx_s, "RodWeaponIdx");
    getStaticParam(&mMagicAttackDir_s, "MagicAttackDir");
}

bool RodEnemyFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void RodEnemyFindPlayer::leave_() { botw::abi::call<void>(0x026f9748u, this); }

BOTW_EXPORT(0x028763a0, &RodEnemyFindPlayer::loadParams_);

BOTW_EXPORT(0x02875ed0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026f7208u>);
BOTW_EXPORT(0x02875f24, &RodEnemyFindPlayer::init_);
BOTW_EXPORT(0x0287639c, &RodEnemyFindPlayer::leave_);
BOTW_EXPORT(0x02876d88, &aiHandlePendingChildChange);

} // namespace uking::ai
