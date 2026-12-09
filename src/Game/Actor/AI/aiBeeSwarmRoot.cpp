#include "Game/Actor/AI/aiBeeSwarmRoot.h"

namespace uking::ai {

bool BeeSwarmRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0290e1b8u, this, heap);
}

void BeeSwarmRoot::leave_() { botw::abi::call<void>(0x0290e21cu, this); }

void BeeSwarmRoot::loadParams_() { botw::abi::call<void>(0x0290e220u, this); }

BOTW_EXPORT(0x02510214, &BeeSwarmRoot::init_);
BOTW_EXPORT(0x02510330, &BeeSwarmRoot::leave_);
BOTW_EXPORT(0x025105a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025105e4, &aiPostLeave);

BOTW_EXPORT(0x02510000, (&constructAiZero<BeeSwarmRoot, 0x0290e0d0u, 0x100d4270u, 0x0u>));
BOTW_EXPORT(0x02510334, &BeeSwarmRoot::loadParams_);

} // namespace uking::ai
