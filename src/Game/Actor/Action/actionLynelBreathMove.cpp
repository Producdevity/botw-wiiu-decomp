// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelBreathMove.h"

namespace uking::action {

bool LynelBreathMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899e8u, 0x104899e4u, 0x1007ab94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007ab84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007ab74u>>(type);
}

BOTW_EXPORT(0x022ebfe0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ec874, &LynelBreathMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
