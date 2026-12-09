#include "Game/Actor/AI/aiPriestBossActorNormalRoot.h"

namespace uking::ai {

void PriestBossActorNormalRoot::leave_() { botw::abi::call<void>(0x0280c42cu, this); }

BOTW_EXPORT(0x0280b61c, &PriestBossActorNormalRoot::leave_);
BOTW_EXPORT(0x0280b9ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280ba28, &aiPostLeave);

} // namespace uking::ai
