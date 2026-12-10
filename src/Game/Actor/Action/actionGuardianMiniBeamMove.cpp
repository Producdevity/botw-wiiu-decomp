// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniBeamMove.h"

#include "Game/Actor/Action/actionCommon.h"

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

void GuardianMiniBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02110b50u, this);
    detail::writeField<u32>(this, 0x58, static_cast<u32>(0u));
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        botw::abi::call<void>(0x0226ee18u, this);
        return;
    }
    botw::abi::call<void>(0x0348cfa4u, val_1, 0.0f);
    botw::abi::call<void>(0x0226ee18u, this);
}

BOTW_EXPORT(0x0226ee34, &GuardianMiniBeamMove::enter_);
BOTW_EXPORT(0x0226f7e4, &GuardianMiniBeamMove::loadParams_);

BOTW_EXPORT(0x0226eb70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021108f0u>);
BOTW_EXPORT(0x0226f940, &GuardianMiniBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
