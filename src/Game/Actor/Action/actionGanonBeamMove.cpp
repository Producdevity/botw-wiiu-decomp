// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeamMove.h"

namespace uking::action {

bool GanonBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f60u, 0x10488f5cu, 0x1005ee1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x1005ee0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005edfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005edecu>>(type);
}

bool GanonBeamMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02110a84u, this, heap);
}
void GanonBeamMove::calc_() { botw::abi::tail_call<void>(0x02110eb8u, this); }
void GanonBeamMove::leave_() { botw::abi::tail_call<void>(0x021115a4u, this); }

void GanonBeamMove::loadParams_() {
    botw::abi::call<void>(0x021115a8u, this);
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

BOTW_EXPORT(0x0223cb58, &GanonBeamMove::loadParams_);
BOTW_EXPORT(0x0223ca5c, &GanonBeamMove::init_);
BOTW_EXPORT(0x0223cb50, &GanonBeamMove::calc_);
BOTW_EXPORT(0x0223cb54, &GanonBeamMove::leave_);
BOTW_EXPORT(0x0223ca08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021108f0u>);
BOTW_EXPORT(0x0223ce9c, &GanonBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
