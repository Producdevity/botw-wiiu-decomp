// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCLerpDynAS.h"

namespace uking::action {

bool NPCLerpDynAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d58u, 0x10489d5cu, 0x10084224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489d50u, 0x10489d54u, 0x10084214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100841f4u>>(type);
}

BOTW_EXPORT(0x023195c4, &NPCLerpDynAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
