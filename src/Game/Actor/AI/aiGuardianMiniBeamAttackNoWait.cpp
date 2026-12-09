#include "Game/Actor/AI/aiGuardianMiniBeamAttackNoWait.h"

namespace uking::ai {

bool GuardianMiniBeamAttackNoWait::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026a4aecu, this, heap);
}

void GuardianMiniBeamAttackNoWait::leave_() { botw::abi::call<void>(0x02684548u, this); }

BOTW_EXPORT(0x026868fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02682ef0u>);
BOTW_EXPORT(0x02686950, &GuardianMiniBeamAttackNoWait::init_);
BOTW_EXPORT(0x026869c8, &GuardianMiniBeamAttackNoWait::leave_);
BOTW_EXPORT(0x02686d08, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02686d44, &aiPostLeave);

} // namespace uking::ai
