// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseDangerAvoidRun.h"

namespace uking::action {

void BattleCloseDangerAvoidRun::loadParams_() {
    botw::abi::call<void>(0x021082a0u,
                          this); // uking::action::BattleCloseExplosivesAvoidRun::loadParams_
    getStaticParam(&mAvoidSubAngle_s, "AvoidSubAngle");
}

BOTW_EXPORT(0x02107650, &BattleCloseDangerAvoidRun::loadParams_);

} // namespace uking::action
