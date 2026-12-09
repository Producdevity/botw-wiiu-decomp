// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAmbushThrown.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AmbushThrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048737cu, 0x10487380u, 0x10016908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487374u, 0x10487378u, 0x100168f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100168e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100168d8u>>(type);
}

BOTW_EXPORT(0x020bf698, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0236fffcu>);
BOTW_EXPORT(0x020bf810, &AmbushThrown::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020bf634, &constructActionWithPad<AmbushThrown, 0x10016920u, 0x0236ff5cu, 0x18u>);

} // namespace uking::action
