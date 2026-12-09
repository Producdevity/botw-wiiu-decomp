// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimMove.h"

namespace uking::action {

bool SwimMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aaacu, 0x1048aab0u, 0x100ad110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f20u, 0x10489f1cu, 0x100ad100u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100ad0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ad0e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ad0d0u>>(type);
}

BOTW_EXPORT(0x0240fbbc, &SwimMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
