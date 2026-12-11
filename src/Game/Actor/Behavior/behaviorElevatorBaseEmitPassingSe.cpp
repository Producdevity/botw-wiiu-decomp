// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorElevatorBaseEmitPassingSe.h"

namespace uking::behavior {

void ElevatorBaseEmitPassingSe::enter() {
#if BOTW_GUEST_LAYOUT
    mIsPassing = botw::abi::call<u8>(0x029b7948u, this);
#endif
}

void ElevatorBaseEmitPassingSe::calc() {
#if BOTW_GUEST_LAYOUT
    const u32 passed = botw::abi::call<u32>(0x029b7948u, this);
    if (static_cast<u32>(mIsPassing) == passed)
        return;
    const u8 flag = *botw::guest_to_host<const u8>(0x10463499u);
    if (flag != 0u) {
        auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x1046d3acu));
        if (botw::abi::call<s32>(0x031ca674u, mgr) == 0) {
            mIsPassing = static_cast<u8>(passed);
            return;
        }
    }
    const auto* se_name = botw::guest_to_host<const char>(0x1017b4bcu);
    botw::abi::call<void>(0x0383e968u, static_cast<void*>(mActor), se_name, 1u, 0u);
    mIsPassing = static_cast<u8>(passed);
#endif
}

BOTW_EXPORT(0x029b7a9c, &ElevatorBaseEmitPassingSe::enter);
BOTW_EXPORT(0x029b7acc, &ElevatorBaseEmitPassingSe::calc);

} // namespace uking::behavior
