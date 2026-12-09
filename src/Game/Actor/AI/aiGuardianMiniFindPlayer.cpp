#include "Game/Actor/AI/aiGuardianMiniFindPlayer.h"

namespace uking::ai {

void GuardianMiniFindPlayer::loadParams_() { botw::abi::call<void>(0x026f977cu, this); }

BOTW_EXPORT(0x0268b57c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026f7208u>);
BOTW_EXPORT(0x0268b72c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0268b768, &aiPostLeave);

BOTW_EXPORT(0x0268b518, (&constructAiZero<GuardianMiniFindPlayer, 0x026f70fcu, 0x10109e50u, 0x0u>));
BOTW_EXPORT(0x0268b5d0, &GuardianMiniFindPlayer::loadParams_);

} // namespace uking::ai
