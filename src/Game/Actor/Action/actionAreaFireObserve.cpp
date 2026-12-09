// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaFireObserve.h"

namespace uking::action {

bool AreaFireObserve::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048764cu, 0x10487650u, 0x1001be80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487644u, 0x10487648u, 0x1001be70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001be60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001be50u>>(type);
}

BOTW_EXPORT(0x020de13c, &AreaFireObserve::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
