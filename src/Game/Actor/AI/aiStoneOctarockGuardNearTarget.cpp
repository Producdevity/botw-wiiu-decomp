#include "Game/Actor/AI/aiStoneOctarockGuardNearTarget.h"

namespace uking::ai {

bool StoneOctarockGuardNearTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026d5be4u, this, heap);
}

void StoneOctarockGuardNearTarget::leave_() { botw::abi::call<void>(0x026d5dd8u, this); }

BOTW_EXPORT(0x02900f5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026d5b90u>);
BOTW_EXPORT(0x02900fb0, &StoneOctarockGuardNearTarget::init_);
BOTW_EXPORT(0x029010ac, &StoneOctarockGuardNearTarget::leave_);
BOTW_EXPORT(0x02901394, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029013d0, &aiPostLeave);

} // namespace uking::ai
