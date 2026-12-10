// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAnimalUnitIgnoreStickXLimit.h"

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

void AnimalUnitIgnoreStickXLimit::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorVtableView*>(static_cast<const void*>(mActor));
    const u32 fn = static_cast<u32>(actor->mVtable[0x424u / 4u]);
    if (auto* flags = botw::abi::call<be<u32>*>(fn, static_cast<void*>(mActor)))
        *flags = static_cast<u32>(*flags) | 0x100u;
#endif
}

void AnimalUnitIgnoreStickXLimit::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorVtableView*>(static_cast<const void*>(mActor));
    const u32 fn = static_cast<u32>(actor->mVtable[0x424u / 4u]);
    if (auto* flags = botw::abi::call<be<u32>*>(fn, static_cast<void*>(mActor)))
        *flags = static_cast<u32>(*flags) & ~0x100u;
#endif
}

BOTW_EXPORT(0x029af4cc, &AnimalUnitIgnoreStickXLimit::enter);
BOTW_EXPORT(0x029af51c, &AnimalUnitIgnoreStickXLimit::leave);

} // namespace uking::behavior
