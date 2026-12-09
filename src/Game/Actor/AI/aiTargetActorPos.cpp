#include "Game/Actor/AI/aiTargetActorPos.h"

namespace uking::ai {

bool TargetActorPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetActorPos::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0292f008, &TargetActorPos::isFinished);
BOTW_EXPORT(0x0292f044, &TargetActorPos::isFailed);

} // namespace uking::ai
