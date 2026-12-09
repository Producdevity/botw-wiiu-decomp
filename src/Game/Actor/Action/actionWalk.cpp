// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Walk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae74u, 0x1048ae78u, 0x100b8668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x100b8658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b8648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8628u>>(type);
}

BOTW_EXPORT(0x0244bdc4, &Walk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0244bc5c, &constructActionWithPad<Walk, 0x100b8688u, 0x022f88ccu, 0x80u>);

} // namespace uking::action
