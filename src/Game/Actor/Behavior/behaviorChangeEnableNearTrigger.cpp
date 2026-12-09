// Verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorChangeEnableNearTrigger.h"

namespace uking::behavior {

namespace {

u8* getNearTriggerCtrl(gptr<ksys::act::Actor> actor) {
#if BOTW_GUEST_LAYOUT
    u32 ctrl_addr = *botw::guest_to_host<be<u32>>(actor.raw() + 0x404u);
    return ctrl_addr ? botw::guest_to_host<u8>(ctrl_addr) : nullptr;
#else
    (void)actor;
    return nullptr;
#endif
}

} // namespace

void ChangeEnableNearTrigger::enter() {
    u8* ctrl = getNearTriggerCtrl(mActor);
    if (!ctrl)
        return;

    auto* flag = ctrl + 0xB0u;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<u8*>(&mPrevDisable) = *flag;
    *flag = static_cast<u8>(*reinterpret_cast<const u8*>(mEnable_s.get()) ^ 1u);
#else
    mPrevDisable = *flag != 0;
    *flag = !*mEnable_s;
#endif
}

void ChangeEnableNearTrigger::leave() {
#if BOTW_GUEST_LAYOUT
    if (*reinterpret_cast<const u8*>(mIsRestoreWhenLeave_s.get()) == 0)
        return;
#else
    if (!*mIsRestoreWhenLeave_s)
        return;
#endif

    u8* ctrl = getNearTriggerCtrl(mActor);
    if (!ctrl)
        return;

#if BOTW_GUEST_LAYOUT
    *(ctrl + 0xB0u) = static_cast<u8>(*reinterpret_cast<const u8*>(&mPrevDisable) ^ 1u);
#else
    *(ctrl + 0xB0u) = !mPrevDisable;
#endif
}

void ChangeEnableNearTrigger::loadParams() {
    getStaticParam(&mEnable_s, "Enable");
    getStaticParam(&mIsRestoreWhenLeave_s, "IsRestoreWhenLeave");
}

BOTW_EXPORT(
    0x0332c9d4,
    (&ksys::act::ai::Behavior::constructBehavior<ChangeEnableNearTrigger, 0x102b1af0u, 9u>));
BOTW_EXPORT(0x0332ca48, &ksys::act::ai::Behavior::destroyBehaviorDefault);
BOTW_EXPORT(0x0332ca64, &ChangeEnableNearTrigger::enter);
BOTW_EXPORT(0x0332ca94, &ChangeEnableNearTrigger::leave);
BOTW_EXPORT(0x0332cac4, &ChangeEnableNearTrigger::loadParams);

} // namespace uking::behavior
