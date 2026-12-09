// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBlownOff.h"

namespace uking::action {

void BlownOff::loadParams_() {
    getStaticParam(&mAddTime_s, "AddTime");
    getStaticParam(&mLifeReflexRatio_s, "LifeReflexRatio");
    getStaticParam(&mImpulseRatio_s, "ImpulseRatio");
    botw::abi::call<void>(0x0236c0a4u, this); // uking::action::Ragdoll::loadParams_
}

bool BlownOff::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x10026618u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x100265e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100265c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100265b0u>>(type);
}

bool BlownOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0236adf8u, this, heap);
}

BOTW_EXPORT(0x0211bb9c, &BlownOff::init_);
BOTW_EXPORT(0x0211bf18, &BlownOff::loadParams_);

BOTW_EXPORT(0x0211c414, &BlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
