// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkBeastGanonMessageDialogCtrl.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkBeastGanonMessageDialogCtrl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889a0u, 0x104889a4u, 0x1004f4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488990u, 0x10488994u, 0x1004f4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f480u>>(type);
}

bool ForkBeastGanonMessageDialogCtrl::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021f6398u, this, heap);
}
void ForkBeastGanonMessageDialogCtrl::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021f64ecu, this, params);
}

void ForkBeastGanonMessageDialogCtrl::loadParams_() {
    botw::abi::call<void>(0x021f6598u, this);
    getAITreeVariable(&mGanonBeastVoiceSequenceCount_a, "GanonBeastVoiceSequenceCount");
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
}

BOTW_EXPORT(0x021f7270, &ForkBeastGanonMessageDialogCtrl::loadParams_);
BOTW_EXPORT(0x021f7160, &ForkBeastGanonMessageDialogCtrl::init_);
BOTW_EXPORT(0x021f7164, &ForkBeastGanonMessageDialogCtrl::enter_);
BOTW_EXPORT(0x021f710c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021f6280u>);
BOTW_EXPORT(0x021f73cc, &ForkBeastGanonMessageDialogCtrl::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021f709c,
    &constructActionWithPad<ForkBeastGanonMessageDialogCtrl, 0x1004f524u, 0x021f61f8u, 0x8u>);

} // namespace uking::action
