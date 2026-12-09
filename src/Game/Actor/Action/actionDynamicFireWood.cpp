// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDynamicFireWood.h"

namespace uking::action {

bool DynamicFireWood::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880e8u, 0x104880ecu, 0x10036ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880e0u, 0x104880e4u, 0x10036ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880d8u, 0x104880dcu, 0x10036ec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10036eb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10036ea4u>>(type);
}

BOTW_EXPORT(0x0217bb64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d0aa8u>);
BOTW_EXPORT(0x0217bddc, &DynamicFireWood::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
