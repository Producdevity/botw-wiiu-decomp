// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeHoverASPlay.h"

namespace uking::action {

bool OnetimeHoverASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895ccu, 0x104895c8u, 0x1008a654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x1008a644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x1008a634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a614u>>(type);
}

BOTW_EXPORT(0x02343e5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);
BOTW_EXPORT(0x02344080, &OnetimeHoverASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
