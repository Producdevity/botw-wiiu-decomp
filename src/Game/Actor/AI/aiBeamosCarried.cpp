#include "Game/Actor/AI/aiBeamosCarried.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

bool BeamosCarried::updateForPreDelete() { return callSubobject<0x38u, 0x02b1b9f0u, bool>(this); }

void BeamosCarried::leave_() { botw::abi::call<void>(0x024bdc6cu, this); }

BOTW_EXPORT(0x0250d36c, &BeamosCarried::leave_);
BOTW_EXPORT(0x0250d440, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250d47c, &aiPostLeave);

BOTW_EXPORT(0x0250d074, (&constructAiZero<BeamosCarried, 0x024bdb84u, 0x100d3600u, 0x8u>));

BOTW_EXPORT(0x0250d60c, &BeamosCarried::updateForPreDelete);

} // namespace uking::ai
