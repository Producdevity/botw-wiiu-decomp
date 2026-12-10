// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCharacterControllerFormChange.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct CharacterCtrlFormView {
    BOTW_PAD(0x00, 0x1e0);
    be<u32> mCurrentFormIdx;
};
BOTW_CHECK_OFFSET(CharacterCtrlFormView, mCurrentFormIdx, 0x1e0);
#endif
} // namespace

bool CharacterControllerFormChange::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    mTargetFormIdx = botw::abi::call<s32>(0x029b3700u, this, static_cast<u32>(*mFormTypeParam));
#endif
    return true;
}

void CharacterControllerFormChange::enter() {
#if BOTW_GUEST_LAYOUT
    auto* ctrl = botw::abi::call<CharacterCtrlFormView*>(0x037966a8u, static_cast<void*>(mActor));
    mPrevFormIdx = 0xffffffffu;
    if (!ctrl)
        return;
    const s32 target = static_cast<s32>(mTargetFormIdx);
    const u32 current = static_cast<u32>(ctrl->mCurrentFormIdx);
    mPrevFormIdx = current;
    if (target < 0)
        return;
    if (current != static_cast<u32>(target))
        botw::abi::call<void>(0x0344a830u, ctrl, static_cast<u32>(target));
#endif
}

void CharacterControllerFormChange::leave() {
#if BOTW_GUEST_LAYOUT
    if (*mResetOnLeave == 0)
        return;
    auto* ctrl = botw::abi::call<CharacterCtrlFormView*>(0x037966a8u, static_cast<void*>(mActor));
    if (!ctrl)
        return;
    const u32 prev = static_cast<u32>(mPrevFormIdx);
    if (static_cast<u32>(ctrl->mCurrentFormIdx) != prev)
        botw::abi::call<void>(0x0344a830u, ctrl, prev);
#endif
}

BOTW_EXPORT(0x029b37ac, &CharacterControllerFormChange::init_);
BOTW_EXPORT(0x029b37e8, &CharacterControllerFormChange::enter);
BOTW_EXPORT(0x029b384c, &CharacterControllerFormChange::leave);

} // namespace uking::behavior
