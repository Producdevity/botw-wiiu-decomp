#include "Game/Actor/AI/aiAnchorRangeSelectTwoAction.h"

namespace uking::ai {

bool AnchorRangeSelectTwoAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0285070cu, this, heap);
}

void AnchorRangeSelectTwoAction::leave_() { botw::abi::call<void>(0x028508dcu, this); }

bool AnchorRangeSelectTwoAction::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool AnchorRangeSelectTwoAction::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x024cc058, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02851b44u>);
BOTW_EXPORT(0x024cc0ac, &AnchorRangeSelectTwoAction::init_);
BOTW_EXPORT(0x024cc0b8, &AnchorRangeSelectTwoAction::leave_);
BOTW_EXPORT(0x024cc2c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024cc304, &aiPostLeave);

BOTW_EXPORT(0x024cc310, &AnchorRangeSelectTwoAction::isFinished);
BOTW_EXPORT(0x024cc374, &AnchorRangeSelectTwoAction::isFailed);

} // namespace uking::ai
