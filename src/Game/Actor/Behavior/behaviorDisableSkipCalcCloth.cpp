// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDisableSkipCalcCloth.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ClothView {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ClothView, mFlags, 0x10);

struct ActorClothView {
    BOTW_PAD(0x00, 0x3b0);
    gptr<ClothView> mCloth;
};
BOTW_CHECK_OFFSET(ActorClothView, mCloth, 0x3b0);
#endif
} // namespace

void DisableSkipCalcCloth::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorClothView*>(static_cast<const void*>(mActor));
    ClothView* cloth = actor->mCloth;
    if (!cloth)
        return;
    cloth->mFlags = static_cast<u32>(cloth->mFlags) | 0x02u;
#endif
}

void DisableSkipCalcCloth::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorClothView*>(static_cast<const void*>(mActor));
    ClothView* cloth = actor->mCloth;
    if (!cloth)
        return;
    cloth->mFlags = static_cast<u32>(cloth->mFlags) & ~0x02u;
#endif
}

BOTW_EXPORT(0x029b7078, &DisableSkipCalcCloth::enter);
BOTW_EXPORT(0x029b709c, &DisableSkipCalcCloth::leave);

} // namespace uking::behavior
