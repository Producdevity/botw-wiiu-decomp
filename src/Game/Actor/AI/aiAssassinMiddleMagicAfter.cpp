// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleMagicAfter.h"

namespace uking::ai {

void AssassinMiddleMagicAfter::loadParams_() {
    botw::abi::call<void>(0x0292107cu, this); // base::loadParams_
    getAITreeVariable(&mIsInterseptAttack_a, "IsInterseptAttack");
}

BOTW_EXPORT(0x02500394, &AssassinMiddleMagicAfter::loadParams_);

} // namespace uking::ai
