// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBeastRoot.h"

namespace uking::ai {

bool GanonBeastRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c120u, 0x1048c11cu, 0x100fcb28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fcb18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fcb08u>>(type);
}

BOTW_EXPORT(0x026396f8, &GanonBeastRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
