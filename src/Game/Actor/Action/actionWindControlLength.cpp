// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindControlLength.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WindControlLength::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871d8u, 0x104871dcu, 0x100129a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104871d0u, 0x104871d4u, 0x10012998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10012978u>>(type);
}

BOTW_EXPORT(0x02093ff4, &WindControlLength::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02093db0,
            &constructActionWithPad<WindControlLength, 0x100129ccu, 0x0246812cu, 0x108u>);

} // namespace uking::action
