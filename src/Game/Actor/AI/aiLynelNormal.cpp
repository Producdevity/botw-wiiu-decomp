#include "Game/Actor/AI/aiLynelNormal.h"

namespace uking::ai {

void LynelNormal::leave_() { botw::abi::call<void>(0x026fb110u, this); }

BOTW_EXPORT(0x027474d8, &LynelNormal::leave_);
BOTW_EXPORT(0x02747c88, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02747cc4, &aiPostLeave);

} // namespace uking::ai
