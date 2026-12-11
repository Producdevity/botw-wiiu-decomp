// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLynelStandBody.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct LynelUnitView {
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x04, 0x04);
    be<f32> mStandValue;
};
BOTW_CHECK_OFFSET(LynelUnitView, mVtable, 0x00);
BOTW_CHECK_OFFSET(LynelUnitView, mStandValue, 0x08);
#endif
} // namespace

void LynelStandBody::enter() {
#if BOTW_GUEST_LAYOUT
    auto* unit = static_cast<LynelUnitView*>(mUnitHolder->get());
    auto* guard = botw::guest_to_host<be<u32>>(0x1048cb54u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048cb58u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017d974u;
    }
    if (!unit)
        return;
    const u32 check_fn = static_cast<u32>(unit->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, unit, rtti) != 0)
        unit->mStandValue = *botw::guest_to_host<const be<f32>>(0x1017d984u);
#endif
}

void LynelStandBody::leave() {
#if BOTW_GUEST_LAYOUT
    auto* unit = static_cast<LynelUnitView*>(mUnitHolder->get());
    auto* guard = botw::guest_to_host<be<u32>>(0x1048cb54u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048cb58u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017d974u;
    }
    if (!unit)
        return;
    const u32 check_fn = static_cast<u32>(unit->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, unit, rtti) != 0)
        unit->mStandValue = *botw::guest_to_host<const be<f32>>(0x1017d988u);
#endif
}

BOTW_EXPORT(0x029c5d64, &LynelStandBody::enter);
BOTW_EXPORT(0x029c5df8, &LynelStandBody::leave);

} // namespace uking::behavior
