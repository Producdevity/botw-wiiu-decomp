#include "Game/Actor/AI/aiGuardianBezierRailMove.h"

namespace uking::ai {

bool GuardianBezierRailMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0284bc70u, this, heap);
}

void GuardianBezierRailMove::loadParams_() { botw::abi::call<void>(0x0284bf68u, this); }

BOTW_EXPORT(0x02678ec4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0284bc1cu>);
BOTW_EXPORT(0x02678f18, &GuardianBezierRailMove::init_);
BOTW_EXPORT(0x026792c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026792fc, &aiPostLeave);

BOTW_EXPORT(0x02678e60, (&constructAiZero<GuardianBezierRailMove, 0x0284bb90u, 0x10106cd8u, 0x0u>));
BOTW_EXPORT(0x02679048, &GuardianBezierRailMove::loadParams_);

} // namespace uking::ai
