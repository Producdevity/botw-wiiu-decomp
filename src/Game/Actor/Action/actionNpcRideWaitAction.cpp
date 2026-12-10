// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcRideWaitAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NpcRideWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489dc8u, 0x10489dccu, 0x10085288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489dc0u, 0x10489dc4u, 0x10085278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085258u>>(type);
}

void NpcRideWaitAction::leave_() { botw::abi::tail_call<void>(0x03329004u, this); }

void NpcRideWaitAction::loadParams_() {
    botw::abi::call<void>(0x03329040u, this);
    getDynamicParam(&mGearSpeed_d, "GearSpeed");
}

void NpcRideWaitAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mGearSpeed_d), 0x0);
    botw::abi::call<void>(0x03713060u, val_1, 10u, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mGearSpeed_d), 0x0);
    detail::writeField<f32>(this, 0x20, fval_3);
    botw::abi::call<void>(0x03328eb8u, this);
}

BOTW_EXPORT(0x0231d9e0, &NpcRideWaitAction::enter_);
BOTW_EXPORT(0x0231dd50, &NpcRideWaitAction::loadParams_);
BOTW_EXPORT(0x0231dd4c, &NpcRideWaitAction::leave_);
BOTW_EXPORT(0x0231e178, &NpcRideWaitAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
