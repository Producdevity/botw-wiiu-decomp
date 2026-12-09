// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCMakeArtifact.h"

namespace uking::action {

bool NPCMakeArtifact::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d60u, 0x10489d64u, 0x10084380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084350u>>(type);
}

BOTW_EXPORT(0x02319d9c, &NPCMakeArtifact::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
