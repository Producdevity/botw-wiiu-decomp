// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseElectricParalysis.h"

namespace uking::action {

bool HorseElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487468u, 0x1048746cu, 0x1006beb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006bea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006be98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006be88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006be78u>>(type);
}

void HorseElectricParalysis::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
    getStaticParam(&mCanRiddenWhenLeave_s, "CanRiddenWhenLeave");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mThrowOffAttackRigidBodyName_s, "ThrowOffAttackRigidBodyName");
    getDynamicParam(&mIsEnableThrowOffAttack_d, "IsEnableThrowOffAttack");
}

BOTW_EXPORT(0x02280d48, &HorseElectricParalysis::loadParams_);
BOTW_EXPORT(0x02280790, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022811e8, &HorseElectricParalysis::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
