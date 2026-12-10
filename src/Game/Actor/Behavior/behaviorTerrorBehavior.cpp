// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorTerrorView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mTerrorCtrl;
};
BOTW_CHECK_OFFSET(ActorTerrorView, mTerrorCtrl, 0x388);
#endif
} // namespace

bool TerrorBehavior::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03177824u, &mTerrorEmitter);
#endif
    return true;
}

void TerrorBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorTerrorView*>(static_cast<const void*>(mActor));
    if (auto* ctrl = static_cast<void*>(actor->mTerrorCtrl))
        botw::abi::tail_call<void>(0x03177734u, ctrl, &mTerrorEmitter);
#endif
}

bool TerrorBehavior::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (auto* emitter = static_cast<void*>(mTerrorEmitter)) {
        if (botw::abi::call<s32>(0x03485c18u, emitter) != 0)
            return false;
    }
#endif
    return true;
}

BOTW_EXPORT(0x0332cdb4, &TerrorBehavior::init_);
BOTW_EXPORT(0x0332cf80, &TerrorBehavior::leave);
BOTW_EXPORT(0x0332d350, &TerrorBehavior::updateForPreDelete);

} // namespace uking::behavior
