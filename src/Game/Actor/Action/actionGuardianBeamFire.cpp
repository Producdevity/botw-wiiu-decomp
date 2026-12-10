// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianBeamFire.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GuardianBeamFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489298u, 0x10489294u, 0x10068150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x10068140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10068130u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10068120u>>(type);
}

void GuardianBeamFire::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02110b50u, this, params);
}
void GuardianBeamFire::calc_() { botw::abi::tail_call<void>(0x02110eb8u, this); }
void GuardianBeamFire::leave_() { botw::abi::tail_call<void>(0x021115a4u, this); }

void GuardianBeamFire::loadParams_() {
    botw::abi::call<void>(0x021115a8u, this);
    getStaticParam(&mSpeed_s, "Speed");
    getDynamicParam(&mEyePos_d, "EyePos");
}

BOTW_EXPORT(0x0226dd2c, &GuardianBeamFire::loadParams_);
BOTW_EXPORT(0x0226dd20, &GuardianBeamFire::enter_);
BOTW_EXPORT(0x0226dd24, &GuardianBeamFire::calc_);
BOTW_EXPORT(0x0226dd28, &GuardianBeamFire::leave_);
BOTW_EXPORT(0x0226dcc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021108f0u>);
BOTW_EXPORT(0x0226e228, &GuardianBeamFire::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0226dc58, &constructActionWithPad<GuardianBeamFire, 0x10068188u, 0x02110818u, 0x34u>);

} // namespace uking::action
