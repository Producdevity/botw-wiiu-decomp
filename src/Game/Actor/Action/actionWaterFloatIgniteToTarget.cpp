// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatIgniteToTarget.h"

namespace uking::action {

bool WaterFloatIgniteToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af64u, 0x1048af60u, 0x100bb450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f9cu, 0x10489fa0u, 0x100bb440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bb430u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bb420u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bb410u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bb400u>>(type);
}

BOTW_EXPORT(0x0245edc0, &WaterFloatIgniteToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
