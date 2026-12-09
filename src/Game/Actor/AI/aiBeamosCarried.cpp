#include "Game/Actor/AI/aiBeamosCarried.h"

namespace uking::ai {

void BeamosCarried::leave_() { botw::abi::call<void>(0x024bdc6cu, this); }

BOTW_EXPORT(0x0250d36c, &BeamosCarried::leave_);
BOTW_EXPORT(0x0250d440, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250d47c, &aiPostLeave);

BOTW_EXPORT(0x0250d074, (&constructAiZero<BeamosCarried, 0x024bdb84u, 0x100d3600u, 0x8u>));

} // namespace uking::ai
