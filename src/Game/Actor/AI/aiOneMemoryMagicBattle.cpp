#include "Game/Actor/AI/aiOneMemoryMagicBattle.h"

namespace uking::ai {

void OneMemoryMagicBattle::leave_() { botw::abi::call<void>(0x02756d44u, this); }

bool OneMemoryMagicBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x027e37a8, &OneMemoryMagicBattle::leave_);
BOTW_EXPORT(0x027e3b3c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e3b78, &aiPostLeave);
BOTW_EXPORT(0x027e3b84, &OneMemoryMagicBattle::isChangeable);

} // namespace uking::ai
