// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerZoraJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerZoraJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900d8u, 0x1049117cu, 0x101ddc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ddc1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ddc0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ddbfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ddbecu>>(type);
}

void PlayerZoraJump::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void PlayerZoraJump::calc_() {
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x260);
    if (fval_1 > 0.00999999978f) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02cfbd24, &PlayerZoraJump::calc_);
BOTW_EXPORT(0x02cfbd74, &PlayerZoraJump::loadParams_);
BOTW_EXPORT(0x02cfc3b0, &PlayerZoraJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfc4f0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
