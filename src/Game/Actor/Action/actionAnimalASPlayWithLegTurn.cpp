// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalASPlayWithLegTurn.h"

namespace uking::action {

bool AnimalASPlayWithLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873c0u, 0x104873bcu, 0x10016ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10016fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016fc0u>>(type);
}

bool AnimalASPlayWithLegTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e7c74u, this, heap);
}

void AnimalASPlayWithLegTurn::loadParams_() {
    botw::abi::call<void>(0x021e810cu, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x020c2444, &AnimalASPlayWithLegTurn::loadParams_);
BOTW_EXPORT(0x020c1da0, &AnimalASPlayWithLegTurn::init_);
BOTW_EXPORT(0x020c28d8, &AnimalASPlayWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
