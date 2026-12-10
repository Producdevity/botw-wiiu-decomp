// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFixedMagneSliderBlock.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FixedMagneSliderBlock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f44u, 0x10486f48u, 0x1000db84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f38u, 0x10486f3cu, 0x1000db74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000db64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000db54u>>(type);
}

bool FixedMagneSliderBlock::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d24a8u, this, heap);
}
void FixedMagneSliderBlock::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021d24d8u, this, params);
}
void FixedMagneSliderBlock::calc_() { botw::abi::tail_call<void>(0x021d24f4u, this); }
void FixedMagneSliderBlock::leave_() { botw::abi::tail_call<void>(0x021d2674u, this); }
void FixedMagneSliderBlock::loadParams_() { botw::abi::tail_call<void>(0x021d26d4u, this); }

BOTW_EXPORT(0x0207aa74, &FixedMagneSliderBlock::init_);
BOTW_EXPORT(0x0207aa78, &FixedMagneSliderBlock::enter_);
BOTW_EXPORT(0x0207aa7c, &FixedMagneSliderBlock::calc_);
BOTW_EXPORT(0x0207aa80, &FixedMagneSliderBlock::leave_);
BOTW_EXPORT(0x0207aa84, &FixedMagneSliderBlock::loadParams_);
BOTW_EXPORT(0x0207aa20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d2430u>);
BOTW_EXPORT(0x0207aec4, &FixedMagneSliderBlock::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0207a9bc,
            &constructActionWithPad<FixedMagneSliderBlock, 0x1000dbb4u, 0x021d2360u, 0x2cu>);

} // namespace uking::action
