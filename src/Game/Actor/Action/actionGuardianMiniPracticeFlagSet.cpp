// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniPracticeFlagSet.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void GuardianMiniPracticeFlagSet::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    auto* comp = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (comp == nullptr)
        return;
    if (detail::vcallAt<s32>(comp, 0x1c, 0x24) <= 0)
        return;

    auto* state_ptr = detail::ptrOf(mGuardianMiniPracticeState_a);
    *state_ptr = static_cast<s32>(*state_ptr) - 1;

    auto* mgr = botw::abi::call<void*>(0x03519850u);
    if (mgr == nullptr)
        return;

    switch (static_cast<u32>(*state_ptr)) {
    case 1:
        botw::abi::call<void>(0x035185c8u, mgr);
        break;
    case 2:
        botw::abi::call<void>(0x03518524u, mgr);
        break;
    case 3:
        botw::abi::call<void>(0x03518480u, mgr);
        break;
    default:
        break;
    }
}

void GuardianMiniPracticeFlagSet::leave_() {
    const auto* state_ptr = detail::ptrOf(mGuardianMiniPracticeState_a);
    switch (static_cast<u32>(*state_ptr)) {
    case 0:
        botw::abi::tail_call<void>(0x02e178b4u, 1u, 0u);
        break;
    case 1:
        botw::abi::tail_call<void>(0x02e17894u, 1u, 0u);
        break;
    case 2:
        botw::abi::tail_call<void>(0x02e17884u, 1u, 0u);
        break;
    case 3:
        botw::abi::tail_call<void>(0x02e178a4u, 1u, 0u);
        break;
    default:
        break;
    }
}

void GuardianMiniPracticeFlagSet::loadParams_() {
    getAITreeVariable(&mGuardianMiniPracticeState_a, "GuardianMiniPracticeState");
}

bool GuardianMiniPracticeFlagSet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489330u, 0x10489334u, 0x10069714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100696f4u>>(type);
}

BOTW_EXPORT(0x02274310, &constructAction<GuardianMiniPracticeFlagSet, 0x10069748u>);
BOTW_EXPORT(0x0227437c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022743e4, &GuardianMiniPracticeFlagSet::enter_);
BOTW_EXPORT(0x022744c0, &GuardianMiniPracticeFlagSet::leave_);
BOTW_EXPORT(0x02274510, &GuardianMiniPracticeFlagSet::loadParams_);
BOTW_EXPORT(0x02274630, &GuardianMiniPracticeFlagSet::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
