// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDisableGiantArmorWeakPoint.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringView {
    gptr<const char> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(SafeStringView, mStringTop, 0x00);
BOTW_CHECK_OFFSET(SafeStringView, mVtable, 0x04);

void setArmorWeakPointEnabled(ksys::act::ai::Behavior* self, s32 part_idx, u32 toggle_fn) {
    auto* part_name = botw::abi::call<SafeStringView*>(0x02b65cb8u, self->mActor.raw(), part_idx);
    const u32 actor_raw = self->mActor.raw();
    auto* layer_name = botw::abi::call<SafeStringView*>(0x02c19610u);
    const u32 layer_term_fn = static_cast<u32>(layer_name->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(layer_term_fn, layer_name);
    const u32 part_term_fn = static_cast<u32>(part_name->mVtable[0x1cu / 4u]);
    const u32 layer_cstr = layer_name->mStringTop.raw();
    botw::abi::call<void>(part_term_fn, part_name);
    const u32 part_cstr = part_name->mStringTop.raw();
    auto* body = botw::abi::call<void*>(0x037a7f44u, actor_raw, layer_cstr, part_cstr);
    if (body)
        botw::abi::call<void>(toggle_fn, body);
}
#endif
} // namespace

void DisableGiantArmorWeakPoint::enter() {
#if BOTW_GUEST_LAYOUT
    setArmorWeakPointEnabled(this, static_cast<s32>(*mPartIdxParam), 0x03485f68u);
#endif
}

void DisableGiantArmorWeakPoint::leave() {
#if BOTW_GUEST_LAYOUT
    setArmorWeakPointEnabled(this, static_cast<s32>(*mPartIdxParam), 0x03485e4cu);
#endif
}

BOTW_EXPORT(0x029b6e08, &DisableGiantArmorWeakPoint::enter);
BOTW_EXPORT(0x029b6ea8, &DisableGiantArmorWeakPoint::leave);

} // namespace uking::behavior
