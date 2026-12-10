// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLynelBreathShoot.h"

namespace uking::action {

bool ForkLynelBreathShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c00u, 0x10488c04u, 0x10055770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488bf8u, 0x10488bfcu, 0x10055760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055740u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055730u>>(type);
}

bool ForkLynelBreathShoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02227bf0u, this, heap);
}
void ForkLynelBreathShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02227bf8u, this, params);
}
void ForkLynelBreathShoot::calc_() { botw::abi::tail_call<void>(0x02227c68u, this); }
void ForkLynelBreathShoot::leave_() { botw::abi::tail_call<void>(0x02227ce8u, this); }

void ForkLynelBreathShoot::loadParams_() {
    botw::abi::call<void>(0x02227cecu, this);
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mShootDir_s, "ShootDir");
}

BOTW_EXPORT(0x02211984, &ForkLynelBreathShoot::loadParams_);
BOTW_EXPORT(0x02211974, &ForkLynelBreathShoot::init_);
BOTW_EXPORT(0x02211978, &ForkLynelBreathShoot::enter_);
BOTW_EXPORT(0x0221197c, &ForkLynelBreathShoot::calc_);
BOTW_EXPORT(0x02211980, &ForkLynelBreathShoot::leave_);
BOTW_EXPORT(0x02211920, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02227b90u>);
BOTW_EXPORT(0x02211f30, &ForkLynelBreathShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
