// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterUpDownDrivenPreAttack.h"

namespace uking::action {

bool WaterUpDownDrivenPreAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afb4u, 0x1048afb0u, 0x100bc074u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048afa8u, 0x1048afacu, 0x100bc064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc044u>>(type);
}

bool WaterUpDownDrivenPreAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024611d4u, this, heap);
}
void WaterUpDownDrivenPreAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x024611dcu, this, params);
}
void WaterUpDownDrivenPreAttack::calc_() { botw::abi::tail_call<void>(0x0246144cu, this); }
void WaterUpDownDrivenPreAttack::leave_() { botw::abi::tail_call<void>(0x024618d8u, this); }

void WaterUpDownDrivenPreAttack::loadParams_() {
    botw::abi::call<void>(0x02461918u, this);
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02461cb0, &WaterUpDownDrivenPreAttack::loadParams_);
BOTW_EXPORT(0x02461ca0, &WaterUpDownDrivenPreAttack::init_);
BOTW_EXPORT(0x02461ca4, &WaterUpDownDrivenPreAttack::enter_);
BOTW_EXPORT(0x02461ca8, &WaterUpDownDrivenPreAttack::calc_);
BOTW_EXPORT(0x02461cac, &WaterUpDownDrivenPreAttack::leave_);
BOTW_EXPORT(0x02461c4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02461168u>);
BOTW_EXPORT(0x024623d4, &WaterUpDownDrivenPreAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
