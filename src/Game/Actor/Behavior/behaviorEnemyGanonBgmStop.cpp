// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEnemyGanonBgmStop.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::behavior {

void EnemyGanonBgmStop::enter() { mStopped = 0; }

void EnemyGanonBgmStop::calc() {
    const auto* state = uking::action::detail::vcallAt<const be<s32>*>(
        uking::action::detail::ptrOf(mActor), 0xe8, 0x2bc);
    if (state != nullptr && static_cast<s32>(*state) == 0 && mStopped == 0) {
        mStopped = 1;
        if (botw::abi::call<s32>(0x0351a3a0u) != 0)
            botw::abi::call<void>(0x03534dfcu, 1.0f);
    }
}

BOTW_EXPORT(0x029b9428, &EnemyGanonBgmStop::enter);
BOTW_EXPORT(0x029b9434, &EnemyGanonBgmStop::calc);

} // namespace uking::behavior
