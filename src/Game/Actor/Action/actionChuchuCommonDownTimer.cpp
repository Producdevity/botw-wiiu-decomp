// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChuchuCommonDownTimer.h"

namespace uking::action {

bool ChuchuCommonDownTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c88u, 0x10487c8cu, 0x1002c068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1002c058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c038u>>(type);
}

bool ChuchuCommonDownTimer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ChuchuCommonDownTimer::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mMinWaitFrame_s, "MinWaitFrame");
    getAITreeVariable(&mChemicalChuchuCommonDownTime_a, "ChemicalChuchuCommonDownTime");
}

BOTW_EXPORT(0x0214427c, &ChuchuCommonDownTimer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02143fa0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x02143ff4, &ChuchuCommonDownTimer::init_);
BOTW_EXPORT(0x02144120, &ChuchuCommonDownTimer::loadParams_);

} // namespace uking::action
