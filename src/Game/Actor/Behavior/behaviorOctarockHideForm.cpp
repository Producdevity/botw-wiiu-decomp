// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOctarockHideForm.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct VtableObjectView {
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(VtableObjectView, mVtable, 0x00);
#endif
} // namespace

void OctarockHideForm::calc() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x10488cc8u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10488cccu);
    if (botw::abi::call<s32>(0x02953354u, static_cast<void*>(mActor), 19, 0, 0, 0) != 0) {
        auto* unit = static_cast<VtableObjectView*>(mUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *rtti = 0x1017e680u;
            *guard = 1u;
        }
        if (!unit)
            return;
        const u32 check_fn = static_cast<u32>(unit->mVtable[3]);
        if (botw::abi::call<s32>(check_fn, unit, rtti) != 0)
            botw::abi::call<void>(0x02b4412cu, unit);
        return;
    }
    if (botw::abi::call<s32>(0x02953444u, static_cast<void*>(mActor), 19, 0, 0, 0) != 0) {
        auto* unit = static_cast<VtableObjectView*>(mUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *rtti = 0x1017e680u;
            *guard = 1u;
        }
        if (!unit)
            return;
        const u32 check_fn = static_cast<u32>(unit->mVtable[3]);
        if (botw::abi::call<s32>(check_fn, unit, rtti) != 0)
            botw::abi::call<void>(0x02b442fcu, unit);
    }
#endif
}

void OctarockHideForm::leave() {
#if BOTW_GUEST_LAYOUT
    auto* unit = static_cast<VtableObjectView*>(mUnitHolder->get());
    auto* guard = botw::guest_to_host<be<u32>>(0x10488cc8u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10488cccu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017e680u;
    }
    if (!unit)
        return;
    const u32 check_fn = static_cast<u32>(unit->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, unit, rtti) != 0)
        botw::abi::call<void>(0x02b442fcu, unit);
#endif
}

BOTW_EXPORT(0x029c9a60, &OctarockHideForm::calc);
BOTW_EXPORT(0x029c9bb8, &OctarockHideForm::leave);

} // namespace uking::behavior
