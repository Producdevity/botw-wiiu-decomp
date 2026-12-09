// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLynelBreathShoot.h"

namespace uking::action {

bool ForkLynelBreathShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c00u, 0x10488c04u, 0x10055770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488bf8u, 0x10488bfcu, 0x10055760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055740u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055730u>>(type);
}

BOTW_EXPORT(0x02211920, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02227b90u>);
BOTW_EXPORT(0x02211f30, &ForkLynelBreathShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
