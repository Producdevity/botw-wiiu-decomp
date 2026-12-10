// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStepGuardJust.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerStepGuardJust::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490048u, 0x104910e4u, 0x101d9764u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9724u>>(type);
}

void PlayerStepGuardJust::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

bool PlayerStepGuardJust::isFinished() const {
    return botw::abi::tail_call<bool>(0x02d82148u, detail::ptrOf(mActor));
}

void PlayerStepGuardJust::calc_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mActor), 0x900);
    if (val_1 == 0) {
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    botw::abi::call<void>(0x02d4dfb0u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerStepGuardJust::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cdca8c, &PlayerStepGuardJust::isFinished);
BOTW_EXPORT(0x02cdcb38, &PlayerStepGuardJust::calc_);
BOTW_EXPORT(0x02cdd008, &PlayerStepGuardJust::isChangeable);
BOTW_EXPORT(0x02cdcb7c, &PlayerStepGuardJust::loadParams_);
BOTW_EXPORT(0x02cdce74, &PlayerStepGuardJust::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdcfb4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdca20,
            &constructActionWithPad<PlayerStepGuardJust, 0x101d97a4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
