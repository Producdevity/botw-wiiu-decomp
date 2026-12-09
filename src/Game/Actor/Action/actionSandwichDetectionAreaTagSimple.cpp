// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwichDetectionAreaTagSimple.h"

namespace uking::action {

bool SandwichDetectionAreaTagSimple::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487184u, 0x10487188u, 0x10011d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x10011cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011cd0u>>(type);
}

BOTW_EXPORT(0x0209188c, &SandwichDetectionAreaTagSimple::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
