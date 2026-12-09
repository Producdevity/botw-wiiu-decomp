// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoNoAnimDrivenTurn.h"

namespace uking::action {

bool DemoNoAnimDrivenTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e60u, 0x10487e64u, 0x1003094cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1003093cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003092cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003091cu>>(type);
}

BOTW_EXPORT(0x02159508, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02226e7cu>);
BOTW_EXPORT(0x0215a0dc, &DemoNoAnimDrivenTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
