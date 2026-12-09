#include "Game/Actor/AI/aiHorseRiddenStatusSelector.h"

namespace uking::ai {

bool HorseRiddenStatusSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool HorseRiddenStatusSelector::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02772b10, &HorseRiddenStatusSelector::isFinished);

BOTW_EXPORT(0x02772b4c, &HorseRiddenStatusSelector::isFailed);

} // namespace uking::ai
