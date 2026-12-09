// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleMagicAfter.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinMiddleMagicAfter::loadParams_() {
    botw::abi::call<void>(0x0292107cu, this); // base::loadParams_
    getAITreeVariable(&mIsInterseptAttack_a, "IsInterseptAttack");
}

bool AssassinMiddleMagicAfter::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0292106cu, this, heap);
}

BOTW_EXPORT(0x02500394, &AssassinMiddleMagicAfter::loadParams_);

BOTW_EXPORT(0x02500250, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02921018u>);
BOTW_EXPORT(0x025002a4, &AssassinMiddleMagicAfter::init_);
BOTW_EXPORT(0x02500474, &aiHandlePendingChildChange);

} // namespace uking::ai
