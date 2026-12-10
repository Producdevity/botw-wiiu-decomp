// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterUpDownMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WaterUpDownMove::loadParams_() {
    botw::abi::call<void>(0x0245ae00u, this); // uking::action::WaterDepthMoveBase::loadParams_
    getStaticParam(&mStartDepth_s, "StartDepth");
    getStaticParam(&mTargetDepth_s, "TargetDepth");
}

bool WaterUpDownMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afb8u, 0x1048afbcu, 0x100bc1ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048af2cu, 0x1048af30u, 0x100bc1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc1bcu>>(type);
}

bool WaterUpDownMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245a998u, this, heap);
}
void WaterUpDownMove::calc_() { botw::abi::tail_call<void>(0x0245ac58u, this); }
void WaterUpDownMove::leave_() { botw::abi::tail_call<void>(0x0245adc4u, this); }

void WaterUpDownMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0245ab4cu, this);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mStartDepth_s), 0x0);
    detail::writeField<f32>(this, 0x3c, fval_1);
}

BOTW_EXPORT(0x02462598, &WaterUpDownMove::enter_);
BOTW_EXPORT(0x02462594, &WaterUpDownMove::init_);
BOTW_EXPORT(0x024625d0, &WaterUpDownMove::calc_);
BOTW_EXPORT(0x024625d4, &WaterUpDownMove::leave_);
BOTW_EXPORT(0x024625d8, &WaterUpDownMove::loadParams_);

BOTW_EXPORT(0x02462540, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0245a92cu>);
BOTW_EXPORT(0x02462704, &WaterUpDownMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024624d0, &constructActionWithPad<WaterUpDownMove, 0x100bc214u, 0x0245a838u, 0x44u>);

} // namespace uking::action
