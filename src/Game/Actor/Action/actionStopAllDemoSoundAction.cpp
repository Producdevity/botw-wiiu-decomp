#include "Game/Actor/Action/actionStopAllDemoSoundAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StopAllDemoSoundAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049012cu, 0x104940dcu, 0x102d3ef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d3ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d3ed0u>>(type);
}

void StopAllDemoSoundAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<f32>(this, 0x10, 1.0f);
}

void StopAllDemoSoundAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    f32 fval_3 = detail::readField<f32>(this, 0x10);
    if (fval_3 > 0.0f) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x10), -1.0f);
        return;
    } else {
        botw::abi::call<void>(0x0350e9a0u, this);
        detail::setFinished(this);
        mFlags.set(Flag_Changeable);
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x10), -1.0f);
        return;
    }
}

BOTW_EXPORT(0x0350e990, &StopAllDemoSoundAction::enter_);
BOTW_EXPORT(0x0350ea70, &StopAllDemoSoundAction::calc_);
BOTW_EXPORT(0x0350e934, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0350ebf4, &StopAllDemoSoundAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
