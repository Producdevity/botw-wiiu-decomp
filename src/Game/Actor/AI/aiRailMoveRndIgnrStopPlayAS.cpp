#include "Game/Actor/AI/aiRailMoveRndIgnrStopPlayAS.h"

namespace uking::ai {

bool RailMoveRndIgnrStopPlayAS::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028488f0u, this, heap);
}

void RailMoveRndIgnrStopPlayAS::leave_() { botw::abi::call<void>(0x028488fcu, this); }

void RailMoveRndIgnrStopPlayAS::loadParams_() { botw::abi::call<void>(0x02848900u, this); }

BOTW_EXPORT(0x0284b58c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0284889cu>);
BOTW_EXPORT(0x0284b5e0, &RailMoveRndIgnrStopPlayAS::init_);
BOTW_EXPORT(0x0284b69c, &RailMoveRndIgnrStopPlayAS::leave_);
BOTW_EXPORT(0x0284b9c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284b9fc, &aiPostLeave);

BOTW_EXPORT(0x0284b6a0, &RailMoveRndIgnrStopPlayAS::loadParams_);

} // namespace uking::ai
