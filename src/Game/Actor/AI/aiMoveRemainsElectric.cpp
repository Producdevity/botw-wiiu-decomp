// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveRemainsElectric.h"

namespace uking::ai {

void MoveRemainsElectric::loadParams_() {
    botw::abi::call<void>(0x02849d20u, this); // uking::ai::RailMoveRemains::loadParams_
    getStaticParam(&mReactiveRange_s, "ReactiveRange");
    getStaticParam(&mDemoCallWaitTime_s, "DemoCallWaitTime");
    getStaticParam(&mCannonOffset_s, "CannonOffset");
    getStaticParam(&mWeakPointOffset_s, "WeakPointOffset");
    getMapUnitParam(&mIsJoinRemainsBattle_m, "IsJoinRemainsBattle");
}

BOTW_EXPORT(0x02778a4c, &MoveRemainsElectric::loadParams_);

} // namespace uking::ai
