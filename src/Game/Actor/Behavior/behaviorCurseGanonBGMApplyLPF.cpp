// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCurseGanonBGMApplyLPF.h"

namespace uking::behavior {

void CurseGanonBGMApplyLPF::enter() { mBgm = nullptr; }

void CurseGanonBGMApplyLPF::calc() {
    if (mBgm)
        return;

#if BOTW_GUEST_LAYOUT
    u32 bgm = botw::abi::call<u32>(0x0351a350u);
    mBgm = gptr<void>::from_raw(bgm);
    if (bgm)
        botw::abi::call<void>(0x0351ca68u, bgm, static_cast<f32>(*mLPF_s));
#endif
}

void CurseGanonBGMApplyLPF::leave() { mBgm = nullptr; }

void CurseGanonBGMApplyLPF::loadParams() { getStaticParam(&mLPF_s, "LPF"); }

BOTW_EXPORT(0x029b558c,
            (&ksys::act::ai::Behavior::constructBehavior<CurseGanonBGMApplyLPF, 0x1017a6d4u, 8u>));
BOTW_EXPORT(0x029b55fc, &ksys::act::ai::Behavior::destroyBehaviorDefault);
BOTW_EXPORT(0x029b5618, &CurseGanonBGMApplyLPF::enter);
BOTW_EXPORT(0x029b5624, &CurseGanonBGMApplyLPF::calc);
BOTW_EXPORT(0x029b5674, &CurseGanonBGMApplyLPF::leave);
BOTW_EXPORT(0x029b5680, &CurseGanonBGMApplyLPF::loadParams);

} // namespace uking::behavior
