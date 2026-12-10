// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCapturedActElectricParalyisis.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CapturedActElectricParalyisis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b38u, 0x10487b3cu, 0x10028f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b30u, 0x10487b34u, 0x10028f2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10028f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10028f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028eecu>>(type);
}

bool CapturedActElectricParalyisis::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02181400u, this, heap);
}

void CapturedActElectricParalyisis::loadParams_() {
    botw::abi::call<void>(0x02181538u, this);
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
}

void CapturedActElectricParalyisis::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02181408u, this);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mPauseDelayFrames_s), 0x0);
    if (!(fval_1 < 0.0f)) {
        detail::writeField<f32>(this, 0x24, fval_1);
        detail::writeField<f32>(this, 0x28, fval_1);
        detail::writeField<f32>(this, 0x2c, -1.0f);
        return;
    } else {
        detail::writeField<f32>(this, 0x2c, 0.0f);
        detail::writeField<f32>(this, 0x28, 1.0f);
        detail::writeField<f32>(this, 0x24, 1.0f);
        return;
    }
}

BOTW_EXPORT(0x02131948, &CapturedActElectricParalyisis::enter_);
BOTW_EXPORT(0x02131b78, &CapturedActElectricParalyisis::loadParams_);
BOTW_EXPORT(0x02131944, &CapturedActElectricParalyisis::init_);
BOTW_EXPORT(0x02131cac, &CapturedActElectricParalyisis::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
