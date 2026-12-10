// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyRiseLookingTarget.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LevelFlyRiseLookingTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048995cu, 0x10489960u, 0x10079730u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048994cu, 0x10489950u, 0x10079720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079700u>>(type);
}

bool LevelFlyRiseLookingTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e4908u, this, heap);
}
void LevelFlyRiseLookingTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022e4910u, this, params);
}
void LevelFlyRiseLookingTarget::calc_() { botw::abi::tail_call<void>(0x022e4a0cu, this); }
void LevelFlyRiseLookingTarget::leave_() { botw::abi::tail_call<void>(0x022e50f4u, this); }
void LevelFlyRiseLookingTarget::loadParams_() { botw::abi::tail_call<void>(0x022e50f8u, this); }

BOTW_EXPORT(0x022e4520, &LevelFlyRiseLookingTarget::init_);
BOTW_EXPORT(0x022e4524, &LevelFlyRiseLookingTarget::enter_);
BOTW_EXPORT(0x022e4528, &LevelFlyRiseLookingTarget::calc_);
BOTW_EXPORT(0x022e452c, &LevelFlyRiseLookingTarget::leave_);
BOTW_EXPORT(0x022e4530, &LevelFlyRiseLookingTarget::loadParams_);
BOTW_EXPORT(0x022e44cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e48b4u>);
BOTW_EXPORT(0x022e4638, &LevelFlyRiseLookingTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022e4468,
            &constructActionWithPad<LevelFlyRiseLookingTarget, 0x10079744u, 0x022e4748u, 0x68u>);

} // namespace uking::action
