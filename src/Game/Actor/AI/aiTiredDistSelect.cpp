#include "Game/Actor/AI/aiTiredDistSelect.h"

namespace uking::ai {

bool TiredDistSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02921c58u, this, heap);
}

void TiredDistSelect::leave_() { botw::abi::call<void>(0x02921c64u, this); }

bool TiredDistSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TiredDistSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02937580, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02921c04u>);
BOTW_EXPORT(0x029375d4, &TiredDistSelect::init_);
BOTW_EXPORT(0x029375e0, &TiredDistSelect::leave_);
BOTW_EXPORT(0x0293780c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02937848, &aiPostLeave);

BOTW_EXPORT(0x02937854, &TiredDistSelect::isFinished);
BOTW_EXPORT(0x029378b8, &TiredDistSelect::isFailed);

BOTW_EXPORT(0x02937514, (&constructAiZero<TiredDistSelect, 0x02921ba0u, 0x1016ad10u, 0x4u>));

} // namespace uking::ai
