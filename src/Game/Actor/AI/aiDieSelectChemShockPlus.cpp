#include "Game/Actor/AI/aiDieSelectChemShockPlus.h"

namespace uking::ai {

bool DieSelectChemShockPlus::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02563de0u, this, heap);
}

void DieSelectChemShockPlus::leave_() { botw::abi::call<void>(0x02563decu, this); }

void DieSelectChemShockPlus::loadParams_() { botw::abi::call<void>(0x02563df0u, this); }

BOTW_EXPORT(0x02564354, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02563d8cu>);
BOTW_EXPORT(0x025643a8, &DieSelectChemShockPlus::init_);
BOTW_EXPORT(0x025643b4, &DieSelectChemShockPlus::leave_);
BOTW_EXPORT(0x02564468, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025644a4, &aiPostLeave);

BOTW_EXPORT(0x025642f0, (&constructAiZero<DieSelectChemShockPlus, 0x02563d28u, 0x100e0d38u, 0x0u>));
BOTW_EXPORT(0x025643b8, &DieSelectChemShockPlus::loadParams_);

} // namespace uking::ai
