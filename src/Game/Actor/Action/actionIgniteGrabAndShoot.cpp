// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIgniteGrabAndShoot.h"

namespace uking::action {

bool IgniteGrabAndShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048962cu, 0x10489628u, 0x10070ea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10070e90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10070e80u>>(type);
}

BOTW_EXPORT(0x022a3bc8, &IgniteGrabAndShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
