// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRangeHeightSelectTwoAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RangeHeightSelectTwoAction::loadParams_() {
    botw::abi::call<void>(0x02851b98u, this); // base::loadParams_
    getStaticParam(&mMaxY_s, "MaxY");
    getStaticParam(&mMinY_s, "MinY");
}

bool RangeHeightSelectTwoAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0285070cu, this, heap);
}

void RangeHeightSelectTwoAction::leave_() { botw::abi::call<void>(0x028508dcu, this); }

BOTW_EXPORT(0x0284edc4, &RangeHeightSelectTwoAction::loadParams_);

BOTW_EXPORT(0x0284ed60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02851b44u>);
BOTW_EXPORT(0x0284edb4, &RangeHeightSelectTwoAction::init_);
BOTW_EXPORT(0x0284edc0, &RangeHeightSelectTwoAction::leave_);
BOTW_EXPORT(0x0284ef24, &aiHandlePendingChildChange);

} // namespace uking::ai
