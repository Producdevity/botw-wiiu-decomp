// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorWeaponChemicalReset.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtableView, mVtable, 0xe8);
#endif
} // namespace

void WeaponChemicalReset::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorVtableView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10486330u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486334u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10184224u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    const u32 get_equip_fn = static_cast<u32>(actor->mVtable[0x314 / 4]);
    botw::abi::call<void>(get_equip_fn, actor);
    botw::GuestLocal<be<s32>> mode;
    *mode = 2;
    auto* guard2 = botw::guest_to_host<be<u32>>(0x10486440u);
    auto* rtti2 = botw::guest_to_host<be<u32>>(0x104864a4u);
    for (s32 i = 0; i < 6; ++i) {
        const u32 get_fn = static_cast<u32>(actor->mVtable[0x314 / 4]);
        void* equip = botw::abi::call<void*>(get_fn, actor);
        auto* weapon = botw::abi::call<ActorVtableView*>(0x033bccd8u, equip, i);
        if (static_cast<u32>(*guard2) == 0u) {
            *guard2 = 1u;
            *rtti2 = 0x10184214u;
        }
        if (weapon) {
            const u32 check_w = static_cast<u32>(weapon->mVtable[3]);
            if (botw::abi::call<s32>(check_w, weapon, rtti2) != 0)
                botw::abi::call<void>(0x024a0748u, weapon, mode.ptr());
        }
    }
#endif
}

BOTW_EXPORT(0x029e38c4, &WeaponChemicalReset::enter);

} // namespace uking::behavior
