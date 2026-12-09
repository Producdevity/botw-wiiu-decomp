#include "Game/Actor/AI/aiPriestBossShadowCloneEnemyRoot.h"

namespace uking::ai {

bool PriestBossShadowCloneEnemyRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0280034cu, this, heap);
}

void PriestBossShadowCloneEnemyRoot::loadParams_() { botw::abi::call<void>(0x0280068cu, this); }

BOTW_EXPORT(0x0283bc38, &PriestBossShadowCloneEnemyRoot::init_);
BOTW_EXPORT(0x0283c3ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283c3e8, &aiPostLeave);

BOTW_EXPORT(0x0283bf0c, &PriestBossShadowCloneEnemyRoot::loadParams_);

} // namespace uking::ai
