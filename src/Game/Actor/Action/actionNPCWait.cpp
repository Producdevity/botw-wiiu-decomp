// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWait.h"

namespace uking::action {

bool NPCWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489eccu, 0x10489ed0u, 0x10088434u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100883f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100883e4u>>(type);
}

BOTW_EXPORT(0x0233ab60, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0233b034, &NPCWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
