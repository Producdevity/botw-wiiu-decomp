// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLynelBodyFitToGroundNormal.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct LynelFitUnitView {
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x04, 0x12c);
    be<f32> mFitRate;
};
BOTW_CHECK_OFFSET(LynelFitUnitView, mVtable, 0x00);
BOTW_CHECK_OFFSET(LynelFitUnitView, mFitRate, 0x130);
#endif
} // namespace

void LynelBodyFitToGroundNormal::enter() {
#if BOTW_GUEST_LAYOUT
    auto* unit = static_cast<LynelFitUnitView*>(mUnitHolder->get());
    auto* guard = botw::guest_to_host<be<u32>>(0x1048cb54u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048cb58u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017d750u;
    }
    if (!unit)
        return;
    const u32 check_fn = static_cast<u32>(unit->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, unit, rtti) != 0) {
        unit->mFitRate = *mFitRate;
        botw::abi::call<void>(0x02b3b73cu, unit, static_cast<void*>(mActor));
    }
#endif
}

void LynelBodyFitToGroundNormal::leave() {
#if BOTW_GUEST_LAYOUT
    auto* unit = static_cast<LynelFitUnitView*>(mUnitHolder->get());
    auto* guard = botw::guest_to_host<be<u32>>(0x1048cb54u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048cb58u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017d750u;
    }
    if (!unit)
        return;
    const u32 check_fn = static_cast<u32>(unit->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, unit, rtti) != 0)
        botw::abi::call<void>(0x02b3b7c0u, unit, static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029c5010, &LynelBodyFitToGroundNormal::enter);
BOTW_EXPORT(0x029c50b8, &LynelBodyFitToGroundNormal::leave);

} // namespace uking::behavior
