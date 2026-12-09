#include "Game/Actor/AI/aiAirOctaRoot.h"

namespace uking::ai {

void AirOctaRoot::leave_() { botw::abi::call<void>(0x0315a5e0u, this); }

BOTW_EXPORT(0x024c6274, &AirOctaRoot::leave_);
BOTW_EXPORT(0x024c63cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c6408, &aiPostLeave);

BOTW_EXPORT(0x024c5d68, (&constructAiZero<AirOctaRoot, 0x0315942cu, 0x100c8478u, 0x8u>));

} // namespace uking::ai
