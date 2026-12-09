// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatImmobile.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaterFloatImmobile::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bb6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bb6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bb6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bb69cu>>(type);
}

bool WaterFloatImmobile::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245ca08u, this, heap);
}

void WaterFloatImmobile::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0245ca10u, this, params);
}

void WaterFloatImmobile::leave_() { botw::abi::tail_call<void>(0x0245cc48u, this); }

void WaterFloatImmobile::loadParams_() {
    botw::abi::call<void>(0x0245cc9cu, this); // uking::action::WaterFloatBase::loadParams_
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngleReduceRatio_s, "AngleReduceRatio");
}

BOTW_EXPORT(0x0245f294, &WaterFloatImmobile::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0245f004, &WaterFloatImmobile::init_);
BOTW_EXPORT(0x0245f008, &WaterFloatImmobile::enter_);
BOTW_EXPORT(0x0245f134, &WaterFloatImmobile::leave_);
BOTW_EXPORT(0x0245f138, &WaterFloatImmobile::loadParams_);

BOTW_EXPORT(0x0245ef94,
            &constructActionWithPad<WaterFloatImmobile, 0x100bb708u, 0x0245c95cu, 0x24u>);

} // namespace uking::action
