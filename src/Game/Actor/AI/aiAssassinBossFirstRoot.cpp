#include "Game/Actor/AI/aiAssassinBossFirstRoot.h"

namespace uking::ai {

bool AssassinBossFirstRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024f5ed4u, this, heap);
}

void AssassinBossFirstRoot::loadParams_() { botw::abi::call<void>(0x024f6a10u, this); }

BOTW_EXPORT(0x024f1000, &AssassinBossFirstRoot::init_);
BOTW_EXPORT(0x024f1624, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f1660, &aiPostLeave);

BOTW_EXPORT(0x024f131c, &AssassinBossFirstRoot::loadParams_);

} // namespace uking::ai
