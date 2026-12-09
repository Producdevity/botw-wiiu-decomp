#include "Game/Actor/AI/aiEnemyNoticeSoundSensitiveTimer.h"

namespace uking::ai {

bool EnemyNoticeSoundSensitiveTimer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025d0030u, this, heap);
}

void EnemyNoticeSoundSensitiveTimer::leave_() { botw::abi::call<void>(0x025d029cu, this); }

BOTW_EXPORT(0x025d05d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025cffdcu>);
BOTW_EXPORT(0x025d0624, &EnemyNoticeSoundSensitiveTimer::init_);
BOTW_EXPORT(0x025d06ec, &EnemyNoticeSoundSensitiveTimer::leave_);
BOTW_EXPORT(0x025d07c4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025d0800, &aiPostLeave);

} // namespace uking::ai
