#include "Game/Actor/AI/aiRangeLineReachSelectTwoAction.h"

namespace uking::ai {

bool RangeLineReachSelectTwoAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0285070cu, this, heap);
}

void RangeLineReachSelectTwoAction::leave_() { botw::abi::call<void>(0x028508dcu, this); }

bool RangeLineReachSelectTwoAction::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool RangeLineReachSelectTwoAction::isFailed() const {
    return forwardOrFlagBool<0x02u, 0x24u>(this);
}

void RangeLineReachSelectTwoAction::loadParams_() { botw::abi::call<void>(0x02851b98u, this); }

BOTW_EXPORT(0x0284f1d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02851b44u>);
BOTW_EXPORT(0x0284f22c, &RangeLineReachSelectTwoAction::init_);
BOTW_EXPORT(0x0284f238, &RangeLineReachSelectTwoAction::leave_);
BOTW_EXPORT(0x0284f368, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284f3a4, &aiPostLeave);

BOTW_EXPORT(0x0284f3b0, &RangeLineReachSelectTwoAction::isFinished);
BOTW_EXPORT(0x0284f414, &RangeLineReachSelectTwoAction::isFailed);

BOTW_EXPORT(0x0284f23c, &RangeLineReachSelectTwoAction::loadParams_);

} // namespace uking::ai
