#include "Game/Actor/AI/aiAnimalEscapeAfterDamage.h"

namespace uking::ai {

bool AnimalEscapeAfterDamage::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024d1accu, this, heap);
}

void AnimalEscapeAfterDamage::leave_() { botw::abi::call<void>(0x024d395cu, this); }

void AnimalEscapeAfterDamage::loadParams_() { botw::abi::call<void>(0x024d3aacu, this); }

BOTW_EXPORT(0x024d1274, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024d1a78u>);
BOTW_EXPORT(0x024d12c8, &AnimalEscapeAfterDamage::init_);
BOTW_EXPORT(0x024d12d4, &AnimalEscapeAfterDamage::leave_);
BOTW_EXPORT(0x024d1750, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024d178c, &aiPostLeave);

BOTW_EXPORT(0x024d12d8, &AnimalEscapeAfterDamage::loadParams_);

} // namespace uking::ai
