#include "Game/Actor/AI/aiChemicalEnemyFindPlayer.h"

namespace uking::ai {

void ChemicalEnemyFindPlayer::leave_() { botw::abi::call<void>(0x026f9748u, this); }

void ChemicalEnemyFindPlayer::loadParams_() { botw::abi::call<void>(0x026f977cu, this); }

BOTW_EXPORT(0x0253baa4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026f7208u>);
BOTW_EXPORT(0x0253bd38, &ChemicalEnemyFindPlayer::leave_);
BOTW_EXPORT(0x0253c2c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253c304, &aiPostLeave);
BOTW_EXPORT(0x0253bd3c, &ChemicalEnemyFindPlayer::loadParams_);

} // namespace uking::ai
