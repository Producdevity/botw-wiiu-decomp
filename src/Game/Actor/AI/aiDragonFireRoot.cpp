#include "Game/Actor/AI/aiDragonFireRoot.h"

namespace uking::ai {

void DragonFireRoot::leave_() { botw::abi::call<void>(0x0257a32cu, this); }

void DragonFireRoot::loadParams_() { botw::abi::call<void>(0x0257a494u, this); }

BOTW_EXPORT(0x0256e924, &DragonFireRoot::leave_);
BOTW_EXPORT(0x0256f3a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0256f3dc, &aiPostLeave);

BOTW_EXPORT(0x0256e928, &DragonFireRoot::loadParams_);

} // namespace uking::ai
