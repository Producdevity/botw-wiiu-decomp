// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToReferenceAnchor.h"

namespace uking::action {

bool WarpPlayerToReferenceAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aed4u, 0x1048aed8u, 0x100b99c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b99b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b99a8u>>(type);
}

BOTW_EXPORT(0x02453260, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02453830, &WarpPlayerToReferenceAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
