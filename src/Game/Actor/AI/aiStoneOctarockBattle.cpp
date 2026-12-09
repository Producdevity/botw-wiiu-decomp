#include "Game/Actor/AI/aiStoneOctarockBattle.h"

namespace uking::ai {

bool StoneOctarockBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0289d434u, this, heap);
}

void StoneOctarockBattle::leave_() { botw::abi::call<void>(0x0289d7e8u, this); }

bool StoneOctarockBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

void StoneOctarockBattle::loadParams_() { botw::abi::call<void>(0x0289d7ecu, this); }

BOTW_EXPORT(0x02900a90, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0289d3e0u>);
BOTW_EXPORT(0x02900ae4, &StoneOctarockBattle::init_);
BOTW_EXPORT(0x02900af0, &StoneOctarockBattle::leave_);
BOTW_EXPORT(0x02900c90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02900ccc, &aiPostLeave);
BOTW_EXPORT(0x02900cd8, &StoneOctarockBattle::isChangeable);

BOTW_EXPORT(0x02900a2c, (&constructAiZero<StoneOctarockBattle, 0x0289d338u, 0x1015f67cu, 0x0u>));
BOTW_EXPORT(0x02900af4, &StoneOctarockBattle::loadParams_);

} // namespace uking::ai
