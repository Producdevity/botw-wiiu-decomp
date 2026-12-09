#include "Game/Actor/AI/aiSwitchHitOnce.h"

namespace uking::ai {

bool SwitchHitOnce::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02913cb0u, this, heap);
}

void SwitchHitOnce::leave_() { botw::abi::call<void>(0x02913f44u, this); }

BOTW_EXPORT(0x02914464, &SwitchHitOnce::init_);
BOTW_EXPORT(0x029144c4, &SwitchHitOnce::leave_);
BOTW_EXPORT(0x02914514, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02914550, &aiPostLeave);
BOTW_EXPORT(0x029146a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02913c5cu>);

BOTW_EXPORT(0x02914400, (&constructAiZero<SwitchHitOnce, 0x02913bdcu, 0x101632d8u, 0x0u>));

} // namespace uking::ai
