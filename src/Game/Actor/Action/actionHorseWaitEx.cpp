// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseWaitEx.h"

namespace uking::action {

bool HorseWaitEx::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895c0u, 0x104895c4u, 0x1006fea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x1006fe90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fe80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fe70u>>(type);
}

bool HorseWaitEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d3658u, this, heap);
}

void HorseWaitEx::loadParams_() {
    botw::abi::call<void>(0x032d44e0u, this); // uking::action::HorseWaitAction::loadParams_
    getStaticParam(&mKeepFrame_s, "KeepFrame");
}

BOTW_EXPORT(0x0229fafc, &HorseWaitEx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0229f01c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d3604u>);
BOTW_EXPORT(0x0229f070, &HorseWaitEx::init_);
BOTW_EXPORT(0x0229f948, &HorseWaitEx::loadParams_);

} // namespace uking::action
