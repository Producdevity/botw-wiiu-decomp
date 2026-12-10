// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEmitAttackBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EmitAttackBase::loadParams_() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mAttackMinPower_s, "AttackMinPower");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mRange_m, "Range");
    getMapUnitParam(&mRigidBodyName_m, "RigidBodyName");
}

bool EmitAttackBase::init_(sead::Heap* heap) { return true; }

bool EmitAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x10038468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10038448u>>(type);
}

void EmitAttackBase::leave_() {
    botw::abi::call<void>(0x02c1a1fcu, detail::ptrOf(mActor), 0u);
    botw::abi::call<void>(0x02c19cc4u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x021820c8, &EmitAttackBase::leave_);
BOTW_EXPORT(0x02182104, &EmitAttackBase::loadParams_);

BOTW_EXPORT(0x02181ae8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02181b3c, &EmitAttackBase::init_);
BOTW_EXPORT(0x021824b4, &EmitAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
