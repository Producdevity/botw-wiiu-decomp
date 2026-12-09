// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoCreateDrop.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool KokkoCreateDrop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489834u, 0x10489838u, 0x10075794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487d50u, 0x10487d54u, 0x10075784u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075764u>>(type);
}

BOTW_EXPORT(0x022c5ad0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0214bb48u>);
BOTW_EXPORT(0x022c5c74, &KokkoCreateDrop::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022c5a6c, &constructActionWithPad<KokkoCreateDrop, 0x100757acu, 0x0214bae4u, 0x0u>);

} // namespace uking::action
