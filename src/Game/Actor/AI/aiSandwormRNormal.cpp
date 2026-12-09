#include "Game/Actor/AI/aiSandwormRNormal.h"

namespace uking::ai {

bool SandwormRNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02884bf4u, this, heap);
}

void SandwormRNormal::leave_() { botw::abi::call<void>(0x02884c00u, this); }

void SandwormRNormal::loadParams_() { botw::abi::call<void>(0x02884c04u, this); }

BOTW_EXPORT(0x02887cc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02884ba0u>);
BOTW_EXPORT(0x02887d14, &SandwormRNormal::init_);
BOTW_EXPORT(0x02887d20, &SandwormRNormal::leave_);
BOTW_EXPORT(0x02887e5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02887e98, &aiPostLeave);

BOTW_EXPORT(0x02887c5c, (&constructAiZero<SandwormRNormal, 0x02884b3cu, 0x1014dc44u, 0x0u>));
BOTW_EXPORT(0x02887d24, &SandwormRNormal::loadParams_);

} // namespace uking::ai
