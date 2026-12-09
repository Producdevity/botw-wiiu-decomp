// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRun.h"

namespace uking::action {

void BattleCloseExplosivesAvoidRun::loadParams_() {
    botw::abi::call<void>(0x020f464cu, this); // base::loadParams_
    getStaticParam(&mDamageIgnoreDist_s, "DamageIgnoreDist");
}

BOTW_EXPORT(0x021082a0, &BattleCloseExplosivesAvoidRun::loadParams_);

} // namespace uking::action
