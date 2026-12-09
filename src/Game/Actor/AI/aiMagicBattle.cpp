// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMagicBattle.h"

namespace uking::ai {

void MagicBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mMagicName_s, "MagicName");
    getStaticParam(&mMagicPer_s, "MagicPer");
    getStaticParam(&mAttackPowDirect_s, "AttackPowDirect");
}

BOTW_EXPORT(0x02756d78, &MagicBattle::loadParams_);

} // namespace uking::ai
