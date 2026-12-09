// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetCookItemInDemo.h"

namespace uking::action {

bool SetCookItemInDemo::init_(sead::Heap* heap) { return true; }

bool SetCookItemInDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a48cu, 0x1048a490u, 0x1009a0b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a0a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a098u>>(type);
}

BOTW_EXPORT(0x0239fb88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239fe24, &SetCookItemInDemo::init_);
BOTW_EXPORT(0x023a0e88, &SetCookItemInDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
