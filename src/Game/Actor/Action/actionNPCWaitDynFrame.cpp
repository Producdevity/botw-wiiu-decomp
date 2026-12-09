// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWaitDynFrame.h"

namespace uking::action {

bool NPCWaitDynFrame::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ee4u, 0x10489ee8u, 0x10088710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489edcu, 0x10489ee0u, 0x10088700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489eccu, 0x10489ed0u, 0x100886f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100886e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100886d0u>>(type);
}

BOTW_EXPORT(0x0233b78c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0233c12cu>);
BOTW_EXPORT(0x0233bf4c, &NPCWaitDynFrame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
