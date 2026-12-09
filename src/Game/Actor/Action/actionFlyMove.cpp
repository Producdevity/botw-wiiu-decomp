// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyMove.h"

namespace uking::action {

bool FlyMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886e4u, 0x104886e8u, 0x100489e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x100489d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100489c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100489b8u>>(type);
}

BOTW_EXPORT(0x021da3f8, &FlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
