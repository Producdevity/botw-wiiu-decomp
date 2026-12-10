// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBeastGanonBgmCtrl.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AiCtrlStateView {
    BOTW_PAD(0x00, 0xac);
    be<s32> mState;
};
BOTW_CHECK_OFFSET(AiCtrlStateView, mState, 0xac);

struct ActorAiCtrlView {
    BOTW_PAD(0x00, 0x390);
    gptr<AiCtrlStateView> mAiCtrl;
};
BOTW_CHECK_OFFSET(ActorAiCtrlView, mAiCtrl, 0x390);
#endif
} // namespace

bool BeastGanonBgmCtrl::init_(sead::Heap*) {
    mBgmStarted = 0;
    return true;
}

void BeastGanonBgmCtrl::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorAiCtrlView*>(static_cast<const void*>(mActor));
    if (static_cast<s32>(actor->mAiCtrl->mState) == 5)
        botw::abi::tail_call<void>(0x029b05b8u, this);
#endif
}

void BeastGanonBgmCtrl::calc() {
#if BOTW_GUEST_LAYOUT
    if (mBgmStarted == 0)
        botw::abi::tail_call<void>(0x029b05b8u, this);
#endif
}

bool BeastGanonBgmCtrl::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<void*>(0x0351a08cu))
        botw::abi::call<void>(0x0353427cu, ctrl, 0.0f);
#endif
    return true;
}

BOTW_EXPORT(0x029b05a8, &BeastGanonBgmCtrl::init_);
BOTW_EXPORT(0x029b06a4, &BeastGanonBgmCtrl::enter);
BOTW_EXPORT(0x029b06bc, &BeastGanonBgmCtrl::calc);
BOTW_EXPORT(0x029b0710, &BeastGanonBgmCtrl::updateForPreDelete);

} // namespace uking::behavior
