#include "Game/Actor/AI/aiKeeseDieSelect.h"

namespace uking::ai {

bool KeeseDieSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025643a8u, this, heap);
}

void KeeseDieSelect::leave_() { botw::abi::call<void>(0x025643b4u, this); }

void KeeseDieSelect::loadParams_() { botw::abi::call<void>(0x025643b8u, this); }

BOTW_EXPORT(0x026df008, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02564354u>);
BOTW_EXPORT(0x026df05c, &KeeseDieSelect::init_);
BOTW_EXPORT(0x026df068, &KeeseDieSelect::leave_);
BOTW_EXPORT(0x026df3a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026df3e4, &aiPostLeave);

BOTW_EXPORT(0x026defa4, (&constructAiZero<KeeseDieSelect, 0x025642f0u, 0x10115f30u, 0x0u>));
BOTW_EXPORT(0x026df06c, &KeeseDieSelect::loadParams_);

} // namespace uking::ai
