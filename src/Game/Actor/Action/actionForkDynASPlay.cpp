// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDynASPlay.h"

namespace uking::action {

bool ForkDynASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a5cu, 0x10488a60u, 0x100510e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048888cu, 0x10488890u, 0x100510d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100510c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100510b4u>>(type);
}

BOTW_EXPORT(0x021fe9a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eadecu>);
BOTW_EXPORT(0x021fee00, &ForkDynASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
