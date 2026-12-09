#include "Game/Actor/AI/aiNewRangeSelect.h"

namespace uking::ai {

bool NewRangeSelect::init_(sead::Heap* heap) { return true; }

void NewRangeSelect::leave_() {}

bool NewRangeSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool NewRangeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02787c90, &NewRangeSelect::init_);
BOTW_EXPORT(0x02787fa0, &NewRangeSelect::leave_);

BOTW_EXPORT(0x0293099c, &NewRangeSelect::isFinished);
BOTW_EXPORT(0x02930a00, &NewRangeSelect::isFailed);

} // namespace uking::ai
