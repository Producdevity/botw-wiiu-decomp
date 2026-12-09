#include "Game/Actor/AI/aiForestGiantFindPlayer.h"

namespace uking::ai {

void ForestGiantFindPlayer::leave_() { botw::abi::call<void>(0x02653030u, this); }

void ForestGiantFindPlayer::loadParams_() { botw::abi::call<void>(0x02653034u, this); }

BOTW_EXPORT(0x0261fff0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02652fd0u>);
BOTW_EXPORT(0x02620210, &ForestGiantFindPlayer::leave_);
BOTW_EXPORT(0x0262048c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026204c8, &aiPostLeave);

BOTW_EXPORT(0x02620214, &ForestGiantFindPlayer::loadParams_);

} // namespace uking::ai
