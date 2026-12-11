// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetCookItemInDemo.h"

namespace uking::action {

bool SetCookItemInDemo::init_(sead::Heap* heap) { return true; }

void SetCookItemInDemo::loadParams_() {
    getDynamicParam(&mSetNum_d, "SetNum");
    getDynamicParam(&mPorchItemName01_d, "PorchItemName01");
    getDynamicParam(&mPorchItemName02_d, "PorchItemName02");
    getDynamicParam(&mPorchItemName03_d, "PorchItemName03");
    getDynamicParam(&mPorchItemName04_d, "PorchItemName04");
    getDynamicParam(&mPorchItemName05_d, "PorchItemName05");
}

bool SetCookItemInDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a48cu, 0x1048a490u, 0x1009a0b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a0a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a098u>>(type);
}

BOTW_EXPORT(0x0239fb88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239fe24, &SetCookItemInDemo::init_);
BOTW_EXPORT(0x0239fe2c, &SetCookItemInDemo::loadParams_);
BOTW_EXPORT(0x023a0e88, &SetCookItemInDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
