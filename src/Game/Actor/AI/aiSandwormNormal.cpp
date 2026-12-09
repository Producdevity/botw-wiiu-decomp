#include "Game/Actor/AI/aiSandwormNormal.h"

namespace uking::ai {

bool SandwormNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02507b74u, this, heap);
}

void SandwormNormal::leave_() { botw::abi::call<void>(0x02507d78u, this); }

void SandwormNormal::loadParams_() { botw::abi::call<void>(0x02507e5cu, this); }

BOTW_EXPORT(0x02884ba0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02507b20u>);
BOTW_EXPORT(0x02884bf4, &SandwormNormal::init_);
BOTW_EXPORT(0x02884c00, &SandwormNormal::leave_);
BOTW_EXPORT(0x028855a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028855dc, &aiPostLeave);

BOTW_EXPORT(0x02884b3c, (&constructAiZero<SandwormNormal, 0x02507a70u, 0x1014d534u, 0x0u>));
BOTW_EXPORT(0x02884c04, &SandwormNormal::loadParams_);

} // namespace uking::ai
