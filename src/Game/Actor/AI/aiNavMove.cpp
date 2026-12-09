#include "Game/Actor/AI/aiNavMove.h"

namespace uking::ai {

bool NavMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0277e8a4, &NavMove::isChangeable);

} // namespace uking::ai
