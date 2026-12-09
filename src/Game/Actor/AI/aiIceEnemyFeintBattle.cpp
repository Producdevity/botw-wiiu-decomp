#include "Game/Actor/AI/aiIceEnemyFeintBattle.h"

namespace uking::ai {

bool IceEnemyFeintBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

void IceEnemyFeintBattle::loadParams_() { botw::abi::call<void>(0x025a8b90u, this); }

BOTW_EXPORT(0x026cbd04, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025a872cu>);
BOTW_EXPORT(0x026cc304, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026cc340, &aiPostLeave);
BOTW_EXPORT(0x026cc34c, &IceEnemyFeintBattle::isChangeable);

BOTW_EXPORT(0x026cbca0, (&constructAiZero<IceEnemyFeintBattle, 0x025a86c0u, 0x10112ba0u, 0x0u>));
BOTW_EXPORT(0x026cc164, &IceEnemyFeintBattle::loadParams_);

} // namespace uking::ai
