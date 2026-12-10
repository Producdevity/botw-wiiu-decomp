// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnLeaveResetAttackInterval.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AttackIntervalActorView {
    BOTW_PAD(0x00, 0x9f4);
    be<f32> mIntervalTimerA;
    be<f32> mIntervalTimerB;
    be<f32> mIntervalTimerC;
    BOTW_PAD(0xa00, 0x84);
    u8 mIntervalMgr;
};
BOTW_CHECK_OFFSET(AttackIntervalActorView, mIntervalTimerA, 0x9f4);
BOTW_CHECK_OFFSET(AttackIntervalActorView, mIntervalTimerB, 0x9f8);
BOTW_CHECK_OFFSET(AttackIntervalActorView, mIntervalTimerC, 0x9fc);
BOTW_CHECK_OFFSET(AttackIntervalActorView, mIntervalMgr, 0xa84);
#endif
} // namespace

void OnLeaveResetAttackInterval::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<AttackIntervalActorView*>(static_cast<void*>(mActor));
    if (!actor)
        return;
    const s32 interval = botw::abi::call<s32>(0x02001e54u, &actor->mIntervalMgr, 1.0f);
    const f32 interval_f = static_cast<f32>(interval);
    actor->mIntervalTimerA = interval_f;
    actor->mIntervalTimerB = interval_f;
    actor->mIntervalTimerC = -1.0f;
#endif
}

BOTW_EXPORT(0x029cc5a8, &OnLeaveResetAttackInterval::leave);

} // namespace uking::behavior
