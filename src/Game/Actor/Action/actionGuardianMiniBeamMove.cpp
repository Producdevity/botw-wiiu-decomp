// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniBeamMove.h"

namespace uking::action {

void GuardianMiniBeamMove::loadParams_() {
    botw::abi::call<void>(0x021115a8u, this); // uking::action::BeamMove::loadParams_
    getStaticParam(&mReboundDeccel_s, "ReboundDeccel");
}

bool GuardianMiniBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892a8u, 0x104892a4u, 0x1006848cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x1006847cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006846cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006845cu>>(type);
}

BOTW_EXPORT(0x0226f7e4, &GuardianMiniBeamMove::loadParams_);

BOTW_EXPORT(0x0226eb70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021108f0u>);
BOTW_EXPORT(0x0226f940, &GuardianMiniBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
